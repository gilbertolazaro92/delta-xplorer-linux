#!/usr/bin/env python3
"""Hito gráfico explícito. Nunca compila. Mesa GL1.4, Xvfb y audio dummy; datos aislados."""
import argparse, os, re, shutil, subprocess, sys, tempfile
from pathlib import Path
p=argparse.ArgumentParser(description=__doc__)
p.add_argument('--binary',default='./delta-xplorer')
p.add_argument('--full',action='store_true',help='Añadir interfaz/altillo/subsuelo y rutas sin audio')
p.add_argument('--mouse-only',action='store_true',help='Probar integración de ratón relativo en SDL/OpenGL')
p.add_argument('--pause-only',action='store_true',help='Probar el menú de pausa en SDL/OpenGL')
p.add_argument('--elevated-only',action='store_true',help='Previsualizar escena elevada en SDL/OpenGL')
p.add_argument('--elevated-recovery-only',action='store_true',help='Probar recuperación de caída en SDL/OpenGL')
p.add_argument('--inside-xvfb',action='store_true',help=argparse.SUPPRESS)
a=p.parse_args();root=Path(__file__).resolve().parents[1]
binary=Path(a.binary).resolve()
if not binary.is_file():p.error('No existe el binario; compilar explícitamente antes del hito')
if not a.inside_xvfb:
 if not shutil.which('xvfb-run'):p.error('Falta xvfb-run; no se instalan dependencias automáticamente')
 args=['xvfb-run','-a',sys.executable,str(Path(__file__).resolve()),'--inside-xvfb','--binary',str(binary)]+(['--full'] if a.full else [])+(['--mouse-only'] if a.mouse_only else [])+(['--pause-only'] if a.pause_only else [])+(['--elevated-only'] if a.elevated_only else [])+(['--elevated-recovery-only'] if a.elevated_recovery_only else [])
 raise SystemExit(subprocess.run(args,cwd=root).returncode)
cases=[('clima '+mode,['--clima',mode,'--fotogramas','15','--diagnostico'],{}) for mode in ['despejado','lluvia','nieve','niebla','tormenta']]
cases += [('sala amueblada',['--sala','5','--fotogramas','30','--diagnostico'],{}),('integración',['--prueba-integracion','--diagnostico'],{})]
if a.full:
 cases += [('salto sonoro',['--prueba-salto-sonoro','--sin-ajustes','--volumen','35','--diagnostico'],{}),('truenos',['--prueba-truenos','--sin-ajustes','--volumen','35','--diagnostico'],{}),('cielo nocturno',['--noche','--sin-ajustes','--calidad','baja','--clima','despejado','--fotogramas','15','--diagnostico'],{}),('cielo en niebla',['--noche','--sin-ajustes','--clima','niebla','--fotogramas','15','--diagnostico'],{}),('plano ampliado',['--prueba-plano','--diagnostico'],{}),('viaje metro',['--prueba-metro','--diagnostico'],{}),('interfaz',['--prueba-interfaz'],{}),('altillo',['--prueba-alturas'],{}),('subsuelo',['--prueba-subsuelo'],{}),('audio no disponible',['--fotogramas','15','--diagnostico'],{'SDL_AUDIODRIVER':'arena_no_driver'}),('audio desactivado',['--sin-audio','--fotogramas','15','--diagnostico'],{'SDL_AUDIODRIVER':'arena_no_driver'})]
if a.mouse_only:cases=[('ratón relativo',['--prueba-raton','--sin-audio','--sensibilidad-raton','0.2'],{})]
if a.pause_only:cases=[('menú pausa',['--prueba-menu-pausa','--sin-ajustes'],{})]
if a.elevated_only:cases=[('vista elevada',['--prueba-vista-elevada','--sin-ajustes','--sin-audio'],{}),('vista elevada nocturna',['--prueba-vista-elevada','--sin-ajustes','--sin-audio','--noche'],{})]
if a.elevated_recovery_only:cases=[('recuperación elevada',['--prueba-recuperacion-elevada','--sin-ajustes','--sin-audio','--diagnostico'],{})]
for name,args,extra in cases:
 with tempfile.TemporaryDirectory(prefix='dx-smoke-') as data:
  env=dict(os.environ,XDG_DATA_HOME=data,SDL_AUDIODRIVER='dummy',MESA_GL_VERSION_OVERRIDE='1.4',LIBGL_ALWAYS_SOFTWARE='1');env.update(extra)
  result=subprocess.run([str(binary),*args],cwd=root,env=env,text=True,stdout=subprocess.PIPE,stderr=subprocess.STDOUT,timeout=45)
  if result.returncode or 'Error OpenGL' in result.stdout:print(result.stdout);raise SystemExit('FALLO: '+name)
  if name=='menú pausa':assert 'Menú pausa: hover/click SDL, navegación arriba/abajo y activar con Espacio comprobados' in result.stdout,result.stdout
  if name=='recuperación elevada':assert 'Recuperación elevada: caída bajo -8m, retorno apoyado y diagnóstico validados' in result.stdout,result.stdout
  if name=='vista elevada':
   match=re.search(r'Vista elevada GL: (\d+) lotes compactados, (\d+) sectores visibles, (\d+) rangos luz, (\d+) depth-pixels, física exterior/movimiento/salto validados',result.stdout)
   assert match and int(match[1])>0 and int(match[2])>0 and int(match[4])>=100,result.stdout
   if name.endswith('nocturna'):assert int(match[3])>0,result.stdout
  if name=='ratón relativo':
   marker='Ratón integración: giro, límites y liberar/recapturar comprobados'
   assert marker in result.stdout,result.stdout
   # A fresh process with the same data directory must use the saved sensitivity.
   restored=subprocess.run([str(binary),'--prueba-raton','--sin-audio'],cwd=root,env=env,text=True,stdout=subprocess.PIPE,stderr=subprocess.STDOUT,timeout=45)
   if restored.returncode or marker not in restored.stdout:print(restored.stdout);raise SystemExit('FALLO: sensibilidad persistida del ratón')
  if name.startswith('clima '):
   door=re.search(r'Puertas sobre fachada: (\d+) \| Triángulos de accesos: (\d+)',result.stdout);assert door and int(door[1])>0 and int(door[2])==14*int(door[1]),result.stdout
  if name=='integración':
   assert 'Integración: clima/pausa/partida/sala5/retorno comprobados | Audio: callback y pasos comprobados' in result.stdout,result.stdout
   m=re.search(r'Audio PCM: (\d+) muestras \| Callbacks: (\d+) \| Pasos: (\d+)',result.stdout);assert m and all(int(v)>0 for v in m.groups()),result.stdout
  if name=='salto sonoro':assert 'Salto sonoro integración: un impacto, pausa y carga comprobados' in result.stdout,result.stdout
  if name=='truenos':assert 'Truenos integración: programación y callback comprobados' in result.stdout,result.stdout
  if name=='cielo nocturno':assert 'Cielo último fotograma: 48 estrellas enviadas | 12 triángulos celestes' in result.stdout,result.stdout
  if name=='cielo en niebla':assert 'Cielo último fotograma: 0 estrellas enviadas | 0 triángulos celestes' in result.stdout,result.stdout
  if name=='plano ampliado':assert 'Plano: pausa/destino/ruta/cierre/foco/R/F9/clic comprobados' in result.stdout,result.stdout
  if name=='viaje metro':assert 'Viaje metro: embarque/pausa/F5 bloqueado/F9/llegada/partida/salida comprobados' in result.stdout,result.stdout
  if name.startswith('audio '):
   assert 'Audio: no disponible/desactivado' in result.stdout,result.stdout
   if name=='audio desactivado':assert 'Audio no disponible;' not in result.stdout,result.stdout
  print('Correcto: '+name,flush=True)
print('Hito gráfico completado: '+str(len(cases))+' escenarios. Audio dummy: no es validación auditiva ni del hardware objetivo.')
