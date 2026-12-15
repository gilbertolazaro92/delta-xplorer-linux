#!/usr/bin/env python3
"""Solo fuentes por defecto; --binary --arch i686|x86_64 construye el ELF solicitado."""
from pathlib import Path
import argparse, subprocess, tempfile, shutil, tarfile, struct, re
p=argparse.ArgumentParser(description=__doc__)
p.add_argument('--binary',action='store_true')
p.add_argument('--arch',choices=['x86_64','i686'],default='x86_64')
a=p.parse_args();r=Path(__file__).resolve().parents[1];version=(r/'VERSION').read_text().strip().split('-')[0]
if a.arch!='x86_64' and not a.binary:p.error('--arch requiere --binary')
if a.binary:
 target='i686' if a.arch=='i686' else 'all';exe=r/('delta-xplorer-i686' if a.arch=='i686' else 'delta-xplorer')
 subprocess.run(['make',target],cwd=r,check=True)
 data=exe.read_bytes();elf_class,machine=(1,3) if a.arch=='i686' else (2,62)
 if len(data)<20 or data[:4]!=b'\x7fELF' or data[4]!=elf_class or data[5]!=1 or struct.unpack_from('<H',data,18)[0]!=machine:
  raise SystemExit('El ELF no corresponde a '+a.arch+'; se cancela para no etiquetarlo incorrectamente.')
 symbols=subprocess.check_output(['objdump','-T',str(exe)],text=True)
 requirements=[]
 for prefix in ['GLIBC','GLIBCXX']:
  versions=set(re.findall(r'\b'+prefix+r'_([0-9.]+)',symbols))
  if versions:requirements.append(prefix+'_'+max(versions,key=lambda x:tuple(map(int,x.split('.')))))
 metadata='ARQUITECTURA: '+a.arch+' | ELF '+str(32 if elf_class==1 else 64)+' bits\nSímbolos observados: '+', '.join(requirements)+'\n\n'
 name=f'DeltaXplorer-Linux-{version}-{a.arch}'
 with tempfile.TemporaryDirectory(prefix='dx-paquete-') as tmp:
  destdir=Path(tmp)/name;destdir.mkdir();shutil.copy2(exe,destdir/'delta-xplorer');subprocess.run(['strip',str(destdir/'delta-xplorer')],check=True)
  shutil.copytree(r/'assets',destdir/'assets');(destdir/'LEEME.txt').write_text(metadata+(r/'LEEME-binario.txt').read_text())
  (destdir/'iniciar.sh').write_text('#!/bin/sh\nset -eu\nBASE=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)\nexec "$BASE/delta-xplorer" "$@"\n');(destdir/'iniciar.sh').chmod(0o755)
  dest=r.parent/(name+'.tar.gz')
  with tarfile.open(dest,'w:gz') as t:t.add(destdir,arcname=name)
  print(dest)
source=r.parent/f'DeltaXplorer-Linux-etapa{version.split(".")[-1]}-fuentes.tar.gz'
with tarfile.open(source,'w:gz') as t:
 for name in ['src','tests','tools','assets','Makefile','README.md','ESTADO.md','VERSION','LEEME-binario.txt']:
  t.add(r/name,arcname='delta-xplorer-linux/'+name,filter=lambda info:None if '__pycache__' in Path(info.name).parts else info)
print(source)
