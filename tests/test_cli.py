"""Run synthetic-data smoke tests against already-built demo executables."""
import os
from pathlib import Path
import subprocess
import sys

root = Path(__file__).resolve().parent.parent
suffix = '.exe' if os.name == 'nt' else ''

def run(program, data):
    return subprocess.run([str(root / 'build' / (program + suffix))], input=data,
                          stdout=subprocess.PIPE, stderr=subprocess.PIPE, timeout=10)

cases = [
    ('AES short', 'aes_demo', b'Hello AES!\n', b'Decrypted text: Hello AES!'),
    ('AES empty', 'aes_demo', b'\n', b'Decrypted text: '),
    ('AES 127 bytes', 'aes_demo', b'A' * 127 + b'\n', b'Decrypted text: ' + b'A' * 127),
    ('Caesar encrypt', 'caesar', b'Abc XYZ!\n3\nc\n', b'Def ABC!'),
    ('Caesar decrypt', 'caesar', b'Def ABC!\n3\nd\n', b'Abc XYZ!'),
    ('Frequency short input', 'frequency_analysis', b'aba\n', b'NbOccurence: 2'),
]
failed = False
for name, exe, input_data, expected in cases:
    result = run(exe, input_data)
    ok = result.returncode == 0 and expected in result.stdout
    print(f'{name}: {"PASS" if ok else "FAIL"}')
    failed |= not ok
result = run('caesar', b'text\n26\nc\n')
ok = result.returncode != 0
print(f'Caesar invalid key: {"PASS" if ok else "FAIL"}')
failed |= not ok
sys.exit(1 if failed else 0)
