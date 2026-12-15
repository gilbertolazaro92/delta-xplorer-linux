#!/usr/bin/env python3
"""Reinicios reales y recuperación de ajustes. Nunca compila; datos siempre aislados."""
import argparse, os, shutil, subprocess, sys, tempfile
from pathlib import Path
p=argparse.ArgumentParser(description=__doc__)
p.add_argument('--binary',default='./delta-xplorer')
p.add_argument('--inside-xvfb',action='store_true',help=argparse.SUPPRESS)
a=p.parse_args();root=Path(__file__).resolve().parents[1];binary=Path(a.binary).resolve()
if not binary.is_file():p.error('No existe el ejecutable')
if not a.inside_xvfb:
 if not shutil.which('xvfb-run'):p.error('Falta xvfb-run')
 raise SystemExit(subprocess.run(['xvfb-run','-a',sys.executable,str(Path(__file__).resolve()),'--inside-xvfb','--binary',str(binary)],cwd=root).returncode)
with tempfile.TemporaryDirectory(prefix='dx-perfil-') as tmp:
 data=Path(tmp);cfg=data/'DeltaXplorer'/'Linux'/'ajustes.cfg'
 env=dict(os.environ,XDG_DATA_HOME=tmp,SDL_AUDIODRIVER='dummy',MESA_GL_VERSION_OVERRIDE='1.4',LIBGL_ALWAYS_SOFTWARE='1')
 def run(expected,*args):
  r=subprocess.run([str(binary),'--fotogramas','3','--diagnostico',*args],cwd=root,env=env,text=True,stdout=subprocess.PIPE,stderr=subprocess.STDOUT,timeout=30)
  assert r.returncode==0 and 'Error OpenGL' not in r.stdout,r.stdout
  assert 'Ajustes: '+expected in r.stdout,r.stdout
  return r.stdout
 defaults='800x600 | Calidad: 0 | Mapa: 1 | Silencio: 0 | Volumen: 35 %'
 run(defaults);assert cfg.read_text().split()==['DXCFG1','800','600','0','35','1','0'];print('Correcto: defaults y creación al salir',flush=True)
 cfg.write_text('DXCFG1\n640 480 1 61 0 1\n')
 run('640x480 | Calidad: 1 | Mapa: 0 | Silencio: 1 | Volumen: 61 %');print('Correcto: perfil restaurado al reiniciar',flush=True)
 override='1024x600 | Calidad: 0 | Mapa: 0 | Silencio: 1 | Volumen: 12 %'
 run(override,'--resolucion','1024x600','--calidad','baja','--volumen','12');assert cfg.read_text().split()==['DXCFG1','1024','600','0','12','0','1'];print('Correcto: CLI prevalece y se guarda',flush=True)
 run(override);print('Correcto: nuevo reinicio conserva CLI guardada',flush=True)
 original=cfg.read_bytes();run(defaults,'--sin-ajustes');assert cfg.read_bytes()==original;print('Correcto: bypass conserva perfil válido',flush=True)
 corrupt=b'DXCFG999\narchivo corrupto\n';cfg.write_bytes(corrupt)
 output=run(defaults);assert cfg.read_bytes()==corrupt and 'F10: reemplazar' in output;print('Correcto: corrupto conservado sin autoscritura',flush=True)
 run(defaults,'--prueba-ajustes');assert cfg.read_text().split()==['DXCFG1','800','600','0','35','1','0'];print('Correcto: F10 reemplaza corrupto explícitamente',flush=True)
 cfg.write_bytes(corrupt);run(defaults,'--sin-ajustes','--prueba-ajustes');assert cfg.read_bytes()==corrupt;print('Correcto: bypass bloquea F10',flush=True)
 cfg.unlink();run('640x480 | Calidad: 1 | Mapa: 1 | Silencio: 0 | Volumen: 0 %','--sin-ajustes','--resolucion','640x480','--calidad','media','--volumen','0');assert not cfg.exists();print('Correcto: bypass ausente no crea perfil',flush=True)
 cfg.write_text('DXCFG1\n800 600 0 35 1 0\n');original=cfg.read_bytes();blocked=Path(str(cfg)+'.tmp');blocked.mkdir();(blocked/'conservar').write_text('test')
 output=run('800x600 | Calidad: 0 | Mapa: 1 | Silencio: 0 | Volumen: 15 %','--volumen','15');assert cfg.read_bytes()==original and 'No se guardaron ajustes:' in output and (blocked/'conservar').exists();print('Correcto: fallo de escritura conserva archivo y no aborta',flush=True)
print('Perfiles: 10 escenarios/reinicios aprobados. GL software/audio dummy, no hardware objetivo.')
