"""Exporta geometría de modelos ya integrados; no descarga ni recrea modelos."""
from pathlib import Path
import json,struct,math,shutil,argparse
p=argparse.ArgumentParser(description=__doc__);p.add_argument("--check",action="store_true",help="Verificar DXM/licencias sin escribir archivos");args=p.parse_args()
root=Path(__file__).resolve().parents[1];web=root.parent/'delta-xplorer'
# Dimensions match the wrappers already integrated in the web project.
MODELS=[
 ('24-small-table.js','mesa','smallTable',(1.1,.75,.8),'LICENSE-small-table.txt'),
 ('23-dungeon-chair.js','silla','dungeonChair',(.46,.995,.49),'LICENSE-dungeon-chair.txt'),
 ('20-bed.js','cama','kenneyBed',(1.5,.85,2.),'LICENSE-bed.txt'),
 ('21-sofa.js','sofa','kenneySofa',(1.9,1.02,.85),'LICENSE-sofa.txt'),
 ('16-houseplant.js','planta','houseplant',(.6,.92,.6),'LICENSE-houseplant.txt'),
 ('16-floor-lamp.js','lampara','kenneyFloorLamp',(.34,1.71,.34),'LICENSE-floor-lamp.txt')
]
for source,name,key,dims,license in MODELS:
 text=(web/'src'/source).read_text();start=text.index('DX.'+key+'=')+len('DX.'+key+'=');model,_=json.JSONDecoder().raw_decode(text[start:]);vertices=[]
 for part in model['parts']:
  material=model['materials'][int(part['key'][len(key):])]
  for pos,normal in zip(part['p'],part['n']):
   p=[pos[k]*dims[k] for k in range(3)];n=[normal[k]/dims[k] for k in range(3)];length=math.sqrt(sum(v*v for v in n)) or 1;n=[v/length for v in n];shade=.55+.45*max(0,n[1]*.8+n[0]*.35+n[2]*.3)
   vertices.append((*p,*[min(1,max(0,c*shade)) for c in material]))
 if len(vertices)!=model["triangles"]*3:raise ValueError("Recuento de modelo inesperado: "+name)
 payload=b'DXM1'+struct.pack('<I',len(vertices))+b''.join(struct.pack('<6f',*v) for v in vertices)
 output=root/'assets'/(name+'.dxm');license_output=root/'assets'/license
 if args.check:
  if output.read_bytes()!=payload or license_output.read_bytes()!=(web/'assets'/license).read_bytes():raise SystemExit('Exportación/licencia desactualizada: '+name)
 else:
  output.write_bytes(payload);shutil.copyfile(web/'assets'/license,license_output)
 print(name,len(vertices)//3,'triángulos', 'verificado' if args.check else 'exportado')
