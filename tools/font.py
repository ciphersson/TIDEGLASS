"""Read the active Linux console's 8x16 font locally."""
import ctypes, fcntl, struct, sys
buf=ctypes.create_string_buffer(65536)
fmt='IIIII P'
with open('/dev/tty8','rb') as console:
    info=fcntl.ioctl(console,0x4b72,struct.pack(fmt,1,0,32,32,512,ctypes.addressof(buf)))
_,_,w,h,n,_=struct.unpack(fmt,info)
if (w,h)!=(8,16) or n<256:
    sys.exit('Select an 8x16 console font first.')
sys.stdout.buffer.write(buf.raw[:8192])
