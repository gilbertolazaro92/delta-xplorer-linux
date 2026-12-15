# Recursos nativos DXM1

Formato little-endian: firma ASCII `DXM1`, contador uint32 de vértices y seis flotantes IEEE754 de 32 bits por vértice (posición XYZ, color RGB). Triángulos no indexados. Sin texturas, shaders ni dependencias de decodificación. No es un formato de archivo procedente del autor: lo genera `tools/export_assets.py` desde los modelos previamente integrados en el proyecto web hermano.

Mesa: Small Table de Quaternius, 804 triángulos, escala 1,10 × 0,75 × 0,80 m.
Silla: Chair del Modular Dungeon de Quaternius, 1298 triángulos, escala 0,46 × 0,995 × 0,49 m.

Todos CC0. Véanse las licencias individuales con enlaces de procedencia. Los originales GLB y sus conversores siguen en `../delta-xplorer/assets/`; el paquete nativo incluye solo los derivados necesarios y licencias.

Se conservan los triángulos y colores suministrados, se aplica escala y sombreado estático por normales al exportar. Los materiales PBR no se reproducen. No se ha simplificado ni recreado la geometría. La carga valida firma, tamaño exacto, contador, atributos finitos, rango RGB y límite de 300000 vértices por archivo antes de aceptar el recurso.

Mesa: 57896 bytes. Silla: 93464 bytes. Los archivos se cargan una vez al inicio; no se vuelven a leer en cada transición.

## Ronda 15 — sala amueblada

| Archivo | Autor/modelo ya integrado | Triángulos | Escala ancho/alto/fondo (m) |
|---|---|---:|---|
| cama.dxm | Kenney, Bed Double | 264 | 1,50 / 0,85 / 2,00 |
| sofa.dxm | Kenney, Lounge Sofa | 128 | 1,90 / 1,02 / 0,85 |
| planta.dxm | Quaternius, Houseplant | 245 | 0,60 / 0,92 / 0,60 |
| lampara.dxm | Kenney, Lamp Round Floor | 76 | 0,34 / 1,71 / 0,34 |

Cuatro derivados: 713 triángulos / 51368 bytes de archivos DXM (incluidas cabeceras). Licencias copiadas literalmente de los modelos ya integrados en web; no se descargan sustitutos. Mesa/silla permanecen idénticas a 0.10. La lámpara nativa es decorativa con sombreado estático: no conserva emisión/unlit de su pantalla web ni proyecta luz.

`python3 tools/export_assets.py --check` compara derivados y licencias sin escribir archivos; necesita el proyecto web hermano como fuente. Compilar/ejecutar el nativo NO lo necesita: los DXM están incluidos. La exportación normal regenera los seis modelos.
