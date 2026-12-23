"""Create one local pair, then commit only that reviewed pair. Never pushes."""
import argparse,datetime as dt,hashlib,os,re,struct,subprocess,sys,zlib
from pathlib import Path

repo=Path(__file__).resolve().parents[1]
os.chdir(repo)
def fail(reason):
    raise SystemExit(reason)
def git(*args):
    return subprocess.check_output(['git',*args],text=True).strip()
def clean_png(data):
    # Only the unfiltered truecolor PNG format produced by Tideglass.
    if data[:8]!=b'\x89PNG\r\n\x1a\n' or len(data)>9000000: fail('Unexpected image')
    pos=8
    def read(tag):
        nonlocal pos
        n=struct.unpack_from('>I',data,pos)[0]
        block=data[pos+4:pos+8+n]
        pos+=12+n
        if block[:4]!=tag or zlib.crc32(block)!=struct.unpack_from('>I',data,pos-4)[0]:
            fail('Unexpected PNG chunk or bad checksum')
        return block[4:]
    hdr=read(b'IHDR')
    if hdr!=struct.pack('>IIBBBBB',1920,1080,8,2,0,0,0):fail('Expected 1080p RGB')
    dec=zlib.decompressobj()
    pixels=bytearray(dec.decompress(read(b'IDAT'),5761*1080+1))
    if not dec.eof or len(pixels)!=5761*1080 or any(pixels[::5761]): fail('Unsupported pixels')
    if read(b'IEND') or pos!=len(data): fail('Extra PNG data')
    # Mask report, captions, alerts and clocks. Keep the artwork and title.
    for x,y,w,h in [(0,375,546,330),(0,788,1920,292),(1390,400,516,280),(600,0,1320,148),(0,95,600,53)]:
        for row in range(y,y+h):
            start=row*5761+1+3*x
            pixels[start:start+3*w]=bytes([3,14,24])*w
    def chunk(tag,body):
        return struct.pack('>I',len(body))+tag+body+struct.pack('>I',zlib.crc32(tag+body))
    return data[:8]+chunk(b'IHDR',hdr)+chunk(b'IDAT',zlib.compress(pixels))+chunk(b'IEND',b'')
def check(text):
    patterns=[r'(?:\d{1,3}\.){3}\d{1,3}',r'(?:[\da-f]{0,4}:){2,}[\da-f:]+',
      r'@|https?://|/home/|/root/|\.local\b|\\Users\\',r'gh[pousr]_|github_pat_|sk-[\w-]{8,}|AKIA[A-Z0-9]{16}',
      r'password|passphrase|bearer|authorization|secret|api[ _-]?key|token|private key|[A-Za-z0-9_+=/-]{48,}',
      r'!\[|\]\(|<[^>]+>']
    if any(re.search(pattern,text,re.I) for pattern in patterns):fail('Sensitive or embedded content suspected. Review a separate public copy.')
parser=argparse.ArgumentParser()
parser.add_argument('action',choices=['prepare','review','commit'])
parser.add_argument('--date',default=str(dt.date.today()))
parser.add_argument('--source',type=Path,default=Path.home()/'pi-mission')
parser.add_argument('--approve',help='Exact review digest printed by prepare')
args=parser.parse_args()
day=dt.date.fromisoformat(args.date)
out=Path('daily')/str(day)
photo=out/'screen.png'
entry=out/'log.md'
if out.parent.is_symlink() or out.is_symlink():fail('Unsafe destination')
if args.action=='prepare':
    if out.exists(): print('Already prepared. Review the existing pair.'); sys.exit(0)
    logs=args.source/'Captins Log'
    index=(day-dt.date(2026,12,23)).days+1
    src=logs/f'Captins_Log-Tideglass-0.0.{index}.md'
    shots=sorted((args.source/'screenshots').glob(f'*-{day}_*.png'))
    if not shots or not src.is_file():fail('Missing matching local photo or log')
    if src.is_symlink() or shots[-1].is_symlink():fail('Unexpected symlink')
    text=src.read_text().replace(os.uname().nodename,'the Pi')
    check(text)
    picture=clean_png(shots[-1].read_bytes())
    out.mkdir(parents=True)
    photo.write_bytes(picture)
    entry.write_text(text)
if any(p.is_symlink() or not p.is_file() for p in (photo,entry)):fail('Expected two regular files')
check(entry.read_text())
if clean_png(photo.read_bytes())!=photo.read_bytes():fail('Unexpected image content')
digest=hashlib.sha256(photo.read_bytes()+entry.read_bytes()).hexdigest()
print('Review',photo,entry,'\nDigest',digest)
if args.action=='commit':
    if args.approve!=digest:fail('Review both files and supply --approve with the exact digest')
    if git('diff','--cached','--name-only') or git('ls-files','--',str(out)):fail('Staged changes or existing date')
    git('add','--',str(photo),str(entry))
    if set(git('diff','--cached','--name-only').splitlines())!={str(photo),str(entry)}:fail('Unexpected staging')
    print(git('commit','-m',f'Tideglass daily journal {day}','--',str(photo),str(entry)))
