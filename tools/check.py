#!/usr/bin/env python3
"""Pruebas de lógica incrementales; nunca construye el juego ni inicia gráficos."""
import argparse, hashlib, json, os, shlex, subprocess
from pathlib import Path
p=argparse.ArgumentParser(description=__doc__)
p.add_argument('tests',nargs='*',help='Nombres sin .cpp; vacío: todas')
p.add_argument('--i686',action='store_true')
p.add_argument('--sanitize',action='store_true')
p.add_argument('--force-run',action='store_true',help='Ejecutar también los tests ya aprobados')
a=p.parse_args();root=Path(__file__).resolve().parents[1];os.chdir(root)
names=a.tests or sorted(x.stem for x in Path('tests').glob('*.cpp'))
compiler=shlex.split(os.environ.get('CXX','g++'))
flags=['-std=c++11','-Wall','-Wextra','-Wpedantic']+(['-O1','-g','-fsanitize=address,undefined','-fno-omit-frame-pointer'] if a.sanitize else ['-O2'])
if a.i686:flags+=['-m32','-march=i686','-mfpmath=387']
cache=root/'.cache'/'checks'/('i686' if a.i686 else 'x64')/('san' if a.sanitize else 'normal');cache.mkdir(parents=True,exist_ok=True)
version=subprocess.check_output(compiler+['--version'])
runner=Path(__file__).read_bytes()
resources=json.loads((root/'tests/resources.json').read_text())
for name in names:
 if name not in {x.stem for x in Path('tests').glob('*.cpp')}:p.error('Suite desconocida: '+name)
 source=Path('tests')/(name+'.cpp');binary=cache/name;record=cache/(name+'.json')
 dep=subprocess.check_output(compiler+flags+['-MM',str(source)],text=True).replace('\\\n',' ').split(':',1)[1]
 h=hashlib.sha256(version+runner+repr(compiler+flags).encode())
 for file in sorted(set(shlex.split(dep)+resources.get(name,[]))):
  (root/file).resolve().relative_to(root)
  h.update(file.encode());h.update(Path(file).read_bytes())
 digest=h.hexdigest();previous=json.loads(record.read_text()) if record.exists() else {}
 fresh=previous.get('digest')==digest and binary.exists()
 if fresh and not a.force_run:print(name+': reutilizado (última ejecución aprobada)',flush=True);continue
 if record.exists():record.unlink()
 if not fresh:subprocess.run(compiler+flags+[str(source),'-o',str(binary)],check=True)
 print(name+': ejecutar',flush=True);subprocess.run([str(binary)],check=True)
 record.write_text(json.dumps({'digest':digest}))
