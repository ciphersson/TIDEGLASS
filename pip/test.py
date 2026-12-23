"""Offline smoke tests. No server, device access or model download."""
import itertools
import json
import runpy
import subprocess
import tempfile
from pathlib import Path
from types import SimpleNamespace

preview = subprocess.check_output(['./tideglass', '--pip-preview'])
original = Path('preview.ppm').read_bytes()
assert len(preview) == len(original) and original != preview
assert preview.startswith(b'P6\n1920 1080\n255\n')

consult = runpy.run_path('pip/talk')['consult']
env = consult.__globals__
with tempfile.TemporaryDirectory() as work:
    for key in ('state', 'display', 'backup'):
        env[key] = Path(work) / key
        env[key].mkdir()
    dance = dict(reply='I will swim in a circle.', color='mint', move='orbit', pace='steady')

    def fake_client(*args, **kwargs):
        packet = dict(choices=[dict(message=dict(content=json.dumps(dance)))],
                      usage=dict(completion_tokens=24))
        return SimpleNamespace(request=lambda *args: None, close=lambda: None,
                               getresponse=lambda: SimpleNamespace(status=200,
                                   read=lambda limit: json.dumps(packet).encode()))

    env.update(Client=fake_client, resources_ok=lambda: True)
    memory = env['state'] / 'memory.json'
    panel = env['display'] / 'bell.txt'
    for choices in itertools.product(env['colors'], env['moves'], env['speeds']):
        dance.update(zip(('color', 'move', 'pace'), choices))
        consult('What is your next dance?', 'test')
        rows = panel.read_text().splitlines()
        assert len(rows) == 9 and rows[0].split() == list(choices)
        assert memory.read_bytes() == (env['backup'] / 'memory.json').read_bytes()
    last = memory.read_bytes()
    dance['move'] = 'invalid'
    try:
        consult('Try another dance.', 'test')
    except ValueError:
        pass
    else:
        raise AssertionError('Invalid motion accepted')
    assert memory.read_bytes() == last and panel.read_text().startswith('ice dive quick')
    env['resources_ok'] = lambda: False
    consult('One more?', 'test')
    assert memory.read_bytes() == last
    assert (env['backup'] / 'prime-directive.md').read_bytes() == (env['state'] / 'prime-directive.md').read_bytes()
print('Pip preview, 48 dances, invalid motion, resource guard and journal copies passed.')
