# Delta Xplorer Linux — prototipo 0.82, ronda 82 — fuentes

Port nativo independiente y exclusivamente en español. Objetivo: eMachines EM250, Intel Atom N270, 2 GB RAM, Void Linux i686 y OpenGL 1.4. No usa navegador, Three.js, shaders ni bibliotecas modernas de renderizado. El XDC no se modifica.

## Compilar y probar

En Linux se necesitan `g++`, `make`, `pkg-config`, SDL2 y OpenGL de desarrollo.
En Debian/Ubuntu se pueden instalar con:

```sh
sudo apt install build-essential pkg-config libsdl2-dev libgl-dev
```

Compila con `make` y ejecuta las pruebas lógicas con `python3 tools/check.py`.
El ejecutable se genera como `delta-xplorer`; mantén `assets/` junto a él.
`make i686` requiere además toolchain y bibliotecas de 32 bits.

## Licencias

El código fuente de este proyecto se distribuye bajo GPL-3.0-only
(véase [LICENSE](LICENSE)). Los recursos de `assets/` tienen licencias propias;
consulta sus archivos `LICENSE-*.txt`.

## Ronda 82: material asignado bajo los pies

La previsualización elevada indica la clase de superficie que usa el clasificador de pasos ya existente: asfalto, pavimento, grama, madera o baldosa. Es una lectura del clasificador 2D basado en el plano del mundo, no inspección del material gráfico ni nueva física acústica. La suite `footsteps` comprueba los nombres; el HUD elevado deja visible la clasificación durante el recorrido.

## Ronda 81: distancia vertical al apoyo

La lectura elevada añade `DY`: separación vertical entre los pies y la superficie de apoyo que la física reconoce bajo el jugador. Al saltar o caer se puede observar la separación; si la física no encuentra apoyo, se muestra `--`. Se calcula solo en la previsualización y no altera soporte ni colisiones. La suite `elevated_hud` cubre separación positiva y ausencia de apoyo.

## Ronda 80: velocidad horizontal del jugador elevado

La lectura física agrega velocidad horizontal efectiva en m/s, calculada con el desplazamiento real del fotograma y su dt; al quedar detenido, indica cero. Valores no finitos o negativos no se muestran como medida válida. La suite `elevated_hud` verifica el redondeo, el desplazamiento a 7,75 m/s y casos inválidos. Es diagnóstico del prototipo, no un velocímetro calibrado de hardware.

## Ronda 79: estado de captura y minimapa

La ayuda del laboratorio elevado refleja en tiempo real si SDL tiene captura relativa de ratón y si el minimapa está visible, además de los controles de ronda 78. El bloque HUD se amplía y las métricas se desplazan para evitar solaparse. La suite `elevated_hud` cubre las cuatro combinaciones del estado mostrado; la captura se consulta desde SDL, no solo desde el toggle solicitado.

## Ronda 78: controles visibles en la vista elevada

El laboratorio muestra una línea de ayuda contextual con WASD para moverse, ratón para mirar, Espacio para saltar, R para reiniciar/recuperar y M para alternar captura. El panel se amplía únicamente en la vista elevada; las métricas se desplazan para no solaparse. La suite `elevated_hud` fija el texto y CI renderiza la escena con SDL/OpenGL. Las instrucciones no sustituyen la ayuda general ni implican paridad de controles completa.

## Ronda 77: velocidad vertical en la lectura elevada

La lectura elevada añade VY en m/s con dos decimales, junto a X/Y/Z y el estado APOYO/SUBIENDO/CAYENDO. Así se puede observar el impulso y el frenado al aterrizar durante la prueba del prototipo. La suite `elevated_hud` valida precisión, estados y entradas no finitas. No se guarda ni modifica la velocidad física.

## Ronda 76: lectura de posición en previsualización elevada

La vista elevada muestra una lectura compacta de X/Y/Z a una decimal y el estado APOYO/SUBIENDO/CAYENDO, más el atajo de salto. La utilidad de formato maneja datos no finitos con un aviso en lugar de presentarlos como coordenadas válidas. Solo cambia el HUD del laboratorio; no es una herramienta de navegación ni altera el estado físico.

## Ronda 75: smoke de recuperación por caída

Se añade `--prueba-recuperacion-elevada` para forzar en SDL/OpenGL una caída por debajo del umbral, exigir recuperación con apoyo seguro y comprobar el diagnóstico emitido. El smoke se ejecuta en CI. Es cobertura de integración del camino de recuperación, no una garantía de rescate en toda posición o semilla.

## Ronda 74: audio de aterrizaje exterior elevado

El impacto de aterrizaje ya puede dispararse también en la previsualización elevada, además de en interiores: se detecta la transición de caída a apoyo y se entrega el evento existente al motor de audio. Pausa y viaje de metro continúan excluyendo impactos; el modo normal y las reglas de otras salas no cambian. El efecto es el mismo generador sintético ya usado para aterrizajes, no una grabación de material exterior ni validación auditiva en hardware.

## Ronda 73: recuperación de caída en vista elevada

En `--vista-elevada`, si una caída experimental lleva al jugador por debajo de -8 m, el laboratorio intenta recolocarlo mediante `recoverExterior`: primero busca apoyo seguro en la posición actual, luego explora anillos locales acotados y finalmente accesos existentes. La recuperación pone al jugador en apoyo y reinicia velocidad vertical; si no encuentra lugar seguro, informa que se puede reiniciar con R. Solo afecta al modo de previsualización; no se altera el modo normal ni los datos guardados. No es una garantía de encontrar el punto más cercano ni de rescate en cualquier semilla.

## Ronda 72: física exterior en previsualización elevada

`--vista-elevada` ya permite recorrer experimentalmente el relieve con ExteriorPhysics: arranque apoyado en cota válida, colisiones con edificios/río/estructuras, pasos de tiempo fraccionados, gravedad y salto con Espacio. Se protege el perfil: F5/F9/Guardar/Cargar e interacción E se desactivan en este modo para no mezclar partidas planas/elevadas. Sigue siendo laboratorio exterior, sin interiores, metro o navegación completa; modo normal no cambia. El smoke GL desplaza al jugador en la rampa sintética y verifica que acaba en terreno no bloqueado.

## Ronda 71: validación de luces nocturnas elevadas

El smoke elevado ahora corre la escena de día y con `--noche`; comprueba que los dos modos rastericen geometría, y en el nocturno exige rangos de luces visibles separados en `ElevatedFramePlan`. Esto cubre integración del pase de luces, no equilibrio visual, brillo ni consumo/GPU reales.

## Ronda 70: evidencia de fragmentos de escena elevada

El smoke gráfico lee el depth-buffer tras dibujar la previsualización y exige al menos 100 píxeles con profundidad escrita, además de rangos/lotes visibles y ausencia de error GL. Distingue una llamada draw válida de una escena que no llegó a rasterizar geometría en Xvfb/Mesa. No mide fidelidad de color ni reemplaza inspección humana/GPU real.

## Ronda 69: previsualización OpenGL de escena elevada

`--vista-elevada` compone la escena elevada de la ciudad activa y la dibuja con OpenGL 1.4 mediante los rangos compactados de `ElevatedFramePlan`: buffer opaco, agua y luces nocturnas se mantienen separados. La altura de cámara se coloca sobre el terreno muestreado. Es una previsualización explícita, no sustituye movimiento/colisiones/visita/clima/UI de la ciudad plana ni activa la escena elevada para jugar. `--prueba-vista-elevada` valida en CI bajo Xvfb/Mesa que hay sectores/lotes visibles y que no hay error GL. El coste de generación, FPS y aspecto requieren inspección en hardware real antes de activar el render en juego.

## Ronda 68: foco de ratón y teclado independiente

El realce por puntero y el foco del recorrido ↑/↓ ahora tienen estados separados. La actividad de ratón prioriza visualmente el hover; movimiento sintético o salir de un botón no borra el foco de teclado. Click selecciona su acción; Espacio activa el foco, o el hover si aún no se ha navegado. La prueba integrada mezcla pausa/reanudación con los cambios de modo SDL y verifica la navegación/activación por Espacio sin modificar las reglas de Enter/Esc.

## Ronda 67: navegación de pausa con teclado

En pausa, flechas arriba/abajo recorren los nueve comandos con wrap y realce; Espacio activa el comando seleccionado (incluye guardar/cargar y ajustes). Enter/Esc siguen reanudando directamente y P sigue pausando/reanudando; Espacio salta como antes solo dentro de interiores y en juego activo. La suite recorre navegación adelante/atrás y el smoke SDL navega hasta Guardar y lo activa con Espacio.

## Ronda 66: realce de botones al pasar el puntero

Cada zona del menú de pausa se ilumina al pasar el puntero, también a escala HiDPI; al salir de las zonas se limpia el realce. Es solo indicación visual, no selecciona/ejecuta nada hasta click. El smoke SDL mueve el puntero por guardar, cargar, sensibilidad, volumen, silencio y continuar, verifica la acción bajo el puntero y luego hace click. Se conserva captura de ratón relativa fuera de pausa.

## Ronda 65: silencio desde pausa

Se añade botón Silenciar/Activar audio al menú. Queda visualmente resaltado cuando el audio está activo y muestra estado/no disponibilidad según exista dispositivo. Cambia el mismo control de audio que N y conserva la persistencia del ajuste de silencio ya existente; no altera el volumen. Smoke SDL con driver dummy abre dispositivo, silencia desde click, verifica estado y reanuda. Ocho acciones ahora ejercitadas con 134 casos HiDPI.

## Ronda 64: audio accesible desde pausa

El menú de pausa permite bajar/subir volumen en pasos de 10 puntos porcentuales, con límites 0–100 %, y refleja el nivel actual. Cambia el control del callback activo inmediatamente; se conserva el ajuste al guardar perfil al salir/F10, sin alterar semántica de silencio N ni preferencias. El smoke SDL verifica un incremento de 35 a 45 % sin dispositivo de audio; los botones tienen pruebas HiDPI.

## Ronda 63: guardar y cargar desde pausa

El menú de pausa agrega Guardar partida y Cargar partida. Usa las mismas rutinas/archivo DXSave actuales que F5/F9: los errores se muestran como aviso y no abortan; guardar durante un viaje de metro sigue bloqueado, y carga válida conserva la sesión pausada. El smoke SDL automatizado abre pausa, guarda, carga, cambia sensibilidad y reanuda mediante clicks. Seis zonas se prueban en escalas HiDPI, y se rechazan ventanas menores que el panel de 420×250.

## Ronda 62: menú de pausa con ratón

El overlay de pausa ahora ofrece botones Continuar, sensibilidad −/+, y Salir; P/Enter/Esc reanudan y [ / ] siguen ajustando. Perder captura al pausar deja el cursor disponible. `pause_menu.hpp` convierte posiciones lógicas a drawable y gestiona HiDPI/redimensionado sin macros gráficas; 74 casos cubren zonas de click y entradas inválidas a 1x/1,25x/1,5x/2x. CI ejecuta un smoke que pausa con P, sube sensibilidad con click y reanuda con otro click. Sigue sin pantalla inicial ni menú de juego completo.

## Ronda 61: sensibilidad persistente en ajustes

`ajustes.cfg` avanza de DXCFG1 a DXCFG2 para guardar la sensibilidad (0,01–1,0°/píxel) junto con las opciones previas. Se leen archivos DXCFG1 antiguos y se les aplica 0,12; al próximo guardado/F10 se escriben en DXCFG2. Precedencia CLI gana al perfil, `--sin-ajustes` evita lectura/escritura, y los cambios `[ / ]` se persisten al salir normalmente. El smoke SDL arranca con 0,2 y en un segundo proceso sin override comprueba el mismo giro. DXSAVE4 no cambia.

## Ronda 60: sensibilidad ajustable del ratón

La sensibilidad inicial es 0,12°/píxel; CLI `--sensibilidad-raton` acepta 0,01–1,0°/píxel con validación estricta. Las teclas `[` / `]` reducen/aumentan 0,02°/píxel, con topes y aviso en HUD. La ronda 61 persiste el valor en DXCFG2; consulta su apartado. La suite unitaria rechaza ocho valores mal formados/fuera de rango. Las flechas siguen sin cambiar.

## Ronda 59: liberar/recapturar durante la prueba interactiva

El smoke SDL amplía el recorrido: simula la tecla M para liberar el cursor, comprueba que movimiento posterior no cambie la vista y vuelve a capturarlo antes de verificar límites verticales. M actualiza el mensaje de estado y reporta fallos de captura. El workflow CI ejecuta `tools/smoke.py --mouse-only` con SDL/OpenGL bajo Xvfb/Mesa.

## Ronda 58: prueba SDL de mirada con ratón

Se añade `--prueba-raton`: inyecta eventos SDL de movimiento horizontal/vertical y afirma yaw, pitch y límites en el bucle de la aplicación. `tools/smoke.py --mouse-only` puede ejecutar este caso aislado con Xvfb/Mesa; el workflow de CI instala sus dependencias y corre el escenario tras compilar. Esto prueba la ruta SDL/OpenGL automatizada, no un ratón físico ni revisión visual del usuario.

## Ronda 57: mirada con el ratón al iniciar

La captura relativa del ratón se activa al abrir la ventana; moverlo gira yaw y cambia pitch, con velocidad de 0,12 grados por píxel y límites verticales ±75°. M libera o vuelve a capturar el cursor; pausa y plano urbano lo liberan temporalmente. Si SDL no admite captura, avisa y mantiene disponibles las flechas. La transformación vive en `mouse_look.hpp` y su suite comprueba acumulación, wrap, topes y datos inválidos. Sin prueba visual en SDL/GPU; la release v0.52 no incluye el cambio.

## Ronda 56: plan de cuadro a través de la sesión (solo fuentes)

`ElevatedRuntime.framePlan(aspect, farPlane, nightLights)` expone un único punto de consulta CPU: usa la escena cacheada, deriva la cámara del jugador actual y entrega rangos filtrados/compactados separados por buffer. La prueba de sesión verifica planes día/noche y rangos visibles sin modificar estado. Batería completa aprobada; esto todavía no sustituye ni activa el bucle gráfico SDL/OpenGL existente.

## Ronda 55: plan de dibujo por pasada (solo fuentes)

`elevatedFramePlan` combina filtrado por frustum y compactación; retorna listas independientes de rangos opacos, agua y luces, además de sectores/rangos para métricas. El llamador puede enviar cada lista a su buffer correcto y omitir luces durante el día. La suite valida límites de los tres buffers, conteos y pases día/noche en nueve ciudades. 47 suites aprobadas; aún no hay consumidor OpenGL integrado.

## Ronda 54: compactación de rangos visibles (solo fuentes)

`coalesceElevatedDrawRanges` une solamente rangos consecutivos, del mismo buffer y capa, evitando sectores ocultos y preservando los vértices/subdraw exactos. La muestra Habana n=12 pasa de 491 rangos visibles a 360; la batería cubre igualdad de conteos por buffer, discontinuidades y fronteras entre buffers. 47 suites aprobadas. Sin integración con llamadas OpenGL aún: el consumidor debe aplicar la compactación.

## Ronda 53: los rangos indican el buffer de origen (solo fuentes)

`ElevatedDrawRange` ahora distingue explícitamente buffer opaco, agua o luces además de la capa y el rango. Así el pase nocturno ya no parece un rango de edificios dentro del buffer opaco: el consumidor dirige luces al arreglo correcto. Pruebas de nueve ciudades comprueban que todos los rangos de luces apuntan al buffer de luces y que el pase diurno no emite rangos de ese buffer. Suite completa aprobada. La release v0.52 no incluye este cambio de fuentes.

## Ronda 52: caché concurrente de escena elevada (solo fuentes)

La caché lazy de geometría de `ElevatedRuntime` se inicializa ahora con `std::call_once`; múltiples lectores concurrentes reciben la misma escena inmutable, incluso en el primer acceso. Copias comparten el bloque cacheado; la carga de otra sesión intercambia también dicho bloque, manteniendo separados mundo y geometría. Ocho lectores concurrentes probados y batería completa de 47 suites aprobada.

La release binaria **v0.52** ya está publicada para [i686](https://github.com/gilbertolazaro92/delta-xplorer-linux/releases/download/v0.52/DeltaXplorer-Linux-0.52-i686.tar.gz) y [x86-64](https://github.com/gilbertolazaro92/delta-xplorer-linux/releases/download/v0.52/DeltaXplorer-Linux-0.52-x86_64.tar.gz). Compilada/empaquetada en runner Ubuntu 22.04; ELF verificados por arquitectura. No equivale a prueba gráfica ni certificación Void/EM250.

## Ronda 51: validación segura de rangos elevados (solo fuentes)

El selector `elevatedVisibleRanges` valida capas, límites de buffers en múltiplos de tres, rangos de luces y AABB finitas/ordenadas antes de devolver rangos filtrados por cámara. Las luces se pueden excluir para el pase diurno; geometría, agua y luces conservan buffers separados. Casos de índices desbordados y cotas NaN se rechazan, y la suite completa de 47 pruebas x64 pasa.

Se intentó compilar x86-64 e i686 localmente, pero este entorno carece de `pkg-config`/cabeceras SDL2 y de cabeceras multilib C++; no se obtuvieron ELF locales. `.github/workflows/release.yml` configura build en runners Debian para ambas arquitecturas y publica `v*` automáticamente tras completar ambos paquetes. No descargar artefactos binarios de versiones previas como sustituto.

## Ronda 47: ensamblado de escena elevada y fachadas compartidas (solo fuentes)

ElevatedScene ensambla terreno, terrazas/laterales, césped/senderos, caminos y marcadores de acceso, edificios/puertas/ventanas/cornisas/luces nocturnas, orillas/puentes y marcadores de estación con cotas derivadas de CityElevation. Agua en buffer/capa separada, todavía de color plano opaco, sin reflejos/transparencia. No incorpora todavía pintura vial adaptada al relieve ni sustituye el generador de interiores/cielo/clima del render existente: **no es escena de paridad completa**. No elimina esas funciones del render plano actual.

Geometría de terreno/equipamiento se agrupa en celdas60m por triángulo; edificios mantienen su sector y las luces asociadas. Cada sector tiene rango y límites3D calculados sobre vértices finales trasladados. No hay una llamada por triángulo/parche. Los parques sustituyen la tapa completa por un anillo44/36m y césped interior, evitando una superficie de acera coplanar debajo. Senderos mantienen+0,006m sobre césped; profundidad/parpadeo pendientes de gráfico. Cajas auxiliares sin fondo invisible.

FacadeMesh extrae el generador anterior de main a una función compartida para escena plana y elevada. **Main fuente ya usa la función común**, sin activar relieve. Se verifica contra copia congelada del emisor anterior:60 casos, formas0..4/ventanas/cornisas/luces;113.436 vértices comparados en x64 y115.044 en i686, equivalentes dentro de tolerancia en cada arquitectura. Cantidades pueden variar por aritmética x87; no exigir igualdad de mallas entre arquitecturas.

ElevatedRuntime.sceneMesh expone ensamblado a demanda desde su mismo World inmutable. Es una operación de construcción, no por fotograma; crea buffers temporales y de salida. No cachea automáticamente ni sube datos a GPU. Aún falta adaptar pintura vial, conectar bucle/UI/audio/render y validar visualmente antes de activar conjunto.

Pruebas facade_mesh/elevated_scene/elevated_runtime x64/i686-x87/ASan+UBSan aprobadas. Nueve ciudades2/6/12,2.892 edificios/107 parques; cobertura de rangos sin duplicados, límites conteniendo todos sus vértices/luces, cotas, fachadas compartidas y área de acera/césped sin tapa superpuesta.747.252 triángulos revisados en x64 (753.918 i686). Habana:519 sectores,47.372 triángulos y3.410.784 bytes de vértices x64;47.434/3.415.248 i686. Incluye capas opacas/agua/luces; no RAM máxima, incremento neto ni FPS. Sesión conjunta mantiene2.871 ticks/tres visitas/tres viajes de ronda46. Regresiones en ESTADO.

**Sin activación del mundo elevado en main y sin prueba gráfica nueva.** Render plano conserva su flujo; fachadas compartidas y cámara43 fuente-integradas pendientes de gráfico. Últimos binarios0.32 excluyen33–47; no recompilación del juego. **47 suites registradas**, solo las indicadas ejecutadas. XDC/Drive intactos.

## Ronda 46: sesión elevada conjunta sin gráficos (solo fuentes)

ElevatedRuntime reúne World/CityElevation/ExteriorPhysics, interiores/visitas, metro, V5, cámara, estado meteorológico/reloj, audio de ambiente/pasos/metro y guía elevada bajo un propietario. Simula entradas normalizadas, velocidad4/8m/s, yaw/pitch limitados, petición de salto y física correspondiente. Pausa detiene movimiento/reloj/clima/viaje; dt0 no simula, datos inválidos se rechazan antes de modificar estado. Input.jump es petición de evento: el llamador debe emitirla al pulsar, no mantenerla si quiere evitar saltos sucesivos al aterrizar.

Bloquea desplazamiento/salto durante metro, pero permite mirar. Interact centraliza entrada/salida o embarque en andén, cambia la física de sala y limpia la guía. DXSAVE5 se guarda mediante protección de metro. load construye/valida sesión nueva antes de intercambiarla: un fallo conserva mundo, estado, pausa y demás datos existentes. Carga correcta sustituye cachés del mundo, reinicia eventos y pausa/guía; reconstruye estación desde regreso cuando corresponde. Mundo/estado expuestos solo para lectura; física/clave de clima cacheadas, sin regenerar ciudad por tick.

La guía se construye perezosamente bajo demanda, conserva instantánea inmutable compartible entre copias y actualiza punto/distancia restante en3D; no autowalk ni recálculo por desvío. Construcción inicial puede ser costosa y es síncrona, no ejecutarla cada frame. Consulta cámara desde cuerpo actual. Genera snapshot AudioControl para ambiente/pasos/aterrizaje/metro/llegada, sin abrir dispositivo ni sintetizar/escuchar audio en esta ronda; eventos de trueno y enlace al callback siguen pendientes de orquestación final. Los materiales peatonales conservan clasificación nativa existente, sin nuevo clasificador de montaña/cauce.

Prueba elevated_runtime x64/i686-x87/ASan+UBSan: **2.871 ticks, tres edificios y tres viajes completos** con descenso físico por escalera, pausa, congelación al viajar, llegada, guardado/carga, ascenso/salida; tres semillas. Además movimiento/jump/aterrizaje, cámara, snapshot de audio, guía sin movimiento automático, copia independiente, carga fallida sin pérdida, cambio de semilla/cachés, opciones/clima/reloj, entradas/volumen inválidos. No test gráfico ni certificación de rendimiento. Copia puede compartir solo instantáneas inmutables, no estado jugable mutable.

**Integración lógica conjunta, aún sin conectar al bucle gráfico/main.** No dibuja la ciudad elevada, no activa el conjunto en ejecutables ni menú. Siguiente fase: ensamblar escena/sectores elevados y conectar UI/bucle/guía/audio con revisión gráfica y medición real. Cámara43 sigue fuente-integrada en render plano. Últimos binarios0.32 sin33–46; no recompilación del juego. **45 suites registradas**, solo las indicadas en ESTADO ejecutadas esta ronda. DXSAVE4/DXCFG1 jugables actuales intactos. XDC/Drive intactos.

## Ronda 45: metro con regreso elevado y guardado protegido (solo fuentes)

ElevatedMetro adapta MetroService existente a ElevatedVisit/CityElevation/DXSAVE5. Identifica estación mediante regreso exterior validado a menos de2m, sin asumir estación0 si es desconocida; conserva instantánea física de solo lectura al sincronizar (no reconstruye índice por fotograma). Permite elección de destino y embarque únicamente desde andén, con cuerpo apoyado y sin velocidad vertical. Interacción E y cambio de destino rechazados mientras se viaja.

Pausa no consume tiempo; el cuerpo local no se desplaza durante el traslado. Si el llamador mueve/alterara el cuerpo durante viaje, update devuelve InvalidSession sin avanzar. En llegada comprueba/reconstruye destino exterior seguro y su identidad de estación antes de confirmar simultáneamente servicio y regreso. No toca la cota local del andén ni orientación actual; yaw de salida se reinicia a0 como en servicio original. Devuelve Idle/Paused/Travelling/Arrived/Blocked/InvalidSession, no mensajes gráficos. Si destino está bloqueado o fallback pierde identidad, mantiene servicio/sesión previos y permite cancelar al origen. Necesita ciudad coherente; regenerar/sincronizar adaptador al cambiar de mundo.

El método save rechaza guardar mientras riding, antes de abrir archivo. Parado delega al escritor V5. Después de cargar, sync reconstruye estación a partir del regreso; no se serializa servicio en marcha ni elección de próximo destino. El bucle futuro debe usar este guardado protegido y bloquear movimiento durante viaje; invocar directamente writeElevatedSave no conoce el estado del servicio y no puede aplicar esa protección. DXSAVE5 no cambia de formato esta ronda.

Pruebas elevated_metro x64/i686-x87/ASan+UBSan: **108 viajes dirigidos** (todos los pares distintos de cuatro estaciones, tres semillas y tamaños2/6/12), **36 guardados/cargas V5** de tamaño6 tras llegar, nueve entradas reales por adaptador. Cotas de regreso, pausa, identidad, cuerpo/orientación local, salida exterior, selección/embarque inválidos, guardado protegido sin alterar archivo, cuerpo modificado, destino bloqueado, cancelación y dt inválido. Regresión en ESTADO.

**Sigue siendo traslado temporizado en sala compartida**, no trenes/túneles/horarios nuevos. No conectado a main ni activado conjunto elevado. La parte lógica de metro ya tiene adaptador de cotas; faltan orquestación/escena/bucle e integración gráfica/UI/audio/guía, revisión visual/transitabilidad y rendimiento Atom real. Últimos binarios0.32, excluyen33–45; no recompilación de juego. **44 suites registradas**, solo las indicadas ejecutadas esta ronda. XDC/Drive intactos.

## Ronda 44: comprobación peatonal elevada y grafo dirigido (solo fuentes)

elevatedWalkClear comprueba tramos con x/y/z inicial y final, apoyo real, subpasos horizontales<=0,05m y simulación del controlador exterior. Rechaza pasos bloqueados, desplazamientos que la física no consigue, ascenso mayor que escalón nativo0,205m, separación descendente>0,21m, extremos sin apoyo/altura compatible y pies bajo el agua. Puede aceptar pequeños descensos que no acepta al subir: las conexiones se prueban en cada sentido, no se suponen simétricas. No añade natación, salto automático, escalada o rutas por el metro.

Combina simulación con barridos de cápsula por huellas rectangulares/octogonales y volúmenes con intervalo vertical. Usa candidatos de ambos extremos de cada subtramo del índice39, comprueba ordenX-antes-Z y obstáculos/barreras de río. Trata la salida desde el borde de una plataforma para no confundir el alejamiento con entrar en su pared; tangencias restantes conservadoras. Incluye paredes mucho más finas que el tamaño de subpaso. Es comprobación conservadora/discretizada, no prueba analítica continua de todas las superficies ni garantía de que toda ruta jugable sea aceptada.

ElevatedRouteGraph conserva una instantánea física e incorpora nodos de cruces viales con cota/puente y aristas dirigidas verificadas. Cada consulta prueba tramo directo y conecta cada extremo a hasta ocho cruces próximos; Dijkstra busca sobre ese grafo. Devuelve puntos elevados y suma de distancias3D entre puntos, no longitud exacta sobre cada ondulación. Sin simplificación no verificada, sin movimiento automático. Es heurístico: puede fallar aunque exista camino, no garantiza ruta globalmente más corta, pavimento exclusivo ni accesibilidad de todos los edificios/parques. Construcción/consulta a demanda, no por frame; coste real Atom pendiente.

Pruebas elevated_route x64/i686-x87/ASan+UBSan aprobadas: nueve ciudades (tres semillas, tamaños2/6/12), **69 puentes en ambos sentidos,27 rutas con tramos vueltos a comprobar,681 nodos y2.328 conexiones dirigidas**. Agua, extremos inválidos/alturas incorrectas, muros de0,001m, desnivel asimétrico, rutas directas/grafo y longitudes. Incluye el tamaño máximo12; no es cobertura exhaustiva de todas las semillas o destinos.

**No conectado al mapa/HUD ni a main.** No reemplaza todavía PedestrianRoute plano ni altera su comportamiento. Conjunto elevado sigue desactivado; pendientes metro/integración y gráfico/transitabilidad/rendimiento real. Cámara43 permanece fuente-integrada, pendiente de gráfico. Últimos binarios0.32, sin33–44; no recompilación de juego. **43 suites registradas**, solo las indicadas en ESTADO ejecutadas esta ronda. XDC/Drive intactos.

## Ronda 43: cámara y visibilidad con cotas (fuentes, integración de render pendiente de gráfico)

ViewFrame centraliza ojos a feetY+1,65m, ejes ortonormales, matriz de vista OpenGL de función fija, proyección y pruebas de visibilidad. Conserva las convenciones de yaw/pitch existentes (pitch positivo hacia abajo), FOV60 y near0,1. No suaviza ni añade balanceo, tercera persona o cámara libre. Admite terrazas, saltos e interiores por cota del cuerpo, sin inferir altura de suelo ni cambiar física.

meshBounds calcula límites3D de rangos de vértices y mergeBounds combina geometría diurna y luces. El render fuente usa glLoadMatrixd y seis planos de frustum contra AABB, en vez del descarte horizontal aproximado basado en altura desde cero. Los límites se calculan una vez al generar ciudad, incluyendo puertas/detalles/luces; consulta sin asignaciones por sector. Usa el far real de proyección (visibilidad de niebla+20m), por lo que puede enviar geometría adicional frente al radio antiguo. No es oclusión por edificios ni garantiza mejor FPS.

**Cambios conectados a main.cpp en fuentes**, no compilados ni verificados gráficamente aún. No activa Terrain/River/CityElevation ni DXSAVE5. Los sectores del futuro mundo elevado deberán regenerar sus límites desde su geometría ya trasladada, no reutilizar límites planos. ViewFrame validada matemáticamente, no certificación de rasterización/driver.

Corrección de ronda38: las cajas de acera de main tienen top -0,01m (-0,07+0,06), no -0,04m. sidewalkOffset pasa de base+0,22 a **base+0,19** para llegar a terraza+0,18. La prueba anterior repetía la premisa equivocada; corregida contra las dimensiones reales. Afecta solo adaptador elevado aún desactivado. Las tapas nuevas de ronda40 ya tenían la cota correcta. Las notas históricas previas sobre+0,22/-.04 quedan sustituidas por esta corrección.

view_frame y city_elevation x64/i686-x87/ASan+UBSan aprobadas: **700 vistas,25.200 proyecciones** comparadas con las fórmulas de Rx*Ry*T, **17.629 muestras visibles** sin descarte falso, conservación al elevar cámara/escena conjuntamente, tangencias near/far, planos horizontales/verticales, vistas desde cotas-3..80m,77.112 vértices de terreno contenidos y siete errores rechazados. No exhaustivo ni prueba OpenGL ejecutada. Regresiones indicadas en ESTADO. **42 suites registradas**, solo las indicadas ejecutadas.

Últimos binarios0.32 sin33–43; no recompilación del juego esta ronda. Próximo hito debe revisar cámara/culling, fachadas33, senderos34 y uniones. Conjunto elevado sigue pendiente de rutas/metro/integración y validación gráfica/transitabilidad/rendimiento real. XDC/Drive intactos.

## Ronda 42: persistencia elevada DXSAVE5 (solo fuentes, no activada)

ElevatedSave guarda semilla y cuadrícula6x6, opciones/calidad/mapa/hora/reloj/clima completo, orientación actual/de regreso, interior/variante, cuerpo y regreso exterior con x/y/z, velocidad vertical y apoyo. Estado elevado separado de Save/DXSAVE4; los antiguos readSave/writeSave y DXCFG1 no cambian. El lector antiguo rechaza V5. Los campos horizontales redundantes del Visit se derivan del returnPoint al leer, sin dos fuentes de verdad en archivo. La procedencia importedLegacy es solo de ejecución.

writeElevatedSave valida antes de escribir, usa temporal en la misma ruta y renombra al completar. **Rechaza sobrescribir archivos existentes que no empiecen por DXSAVE5**, por lo que importar una partida antigua exige escribir V5 en otro archivo. Los fallos de validación/E/S probados conservan el archivo previo y no dejan temporal. Esto no implementa bloqueo concurrente, copias históricas ni fsync/durabilidad frente a corte eléctrico.

readElevatedSave acepta V5 y delega V1–4 al importador elevado41 sin cambiar sus bytes. Comprueba tamaño<=4096, cabecera, cuadrícula, booleanos, rangos, datos sobrantes, finitud, clima, colisiones, suelo exterior, apoyo declarado y regreso seguro. Permite cuerpo exterior en salto/caída, pero no bajo el terreno; el regreso es estable/apoyado. Permite cinco interiores, altillo y salto interior. Usa locale clásico y9 dígitos para float/17 para double; no reeleva ni recoloca silenciosamente los archivos V5. Validación estructural/geométrica, sin checksum ni protección contra edición intencional.

Pruebas elevated_save x64, i686/x87 y ASan/UBSan aprobadas: **25 ciclos** de guardado/carga/importación (tres semillas UTF-8, exterior, salto, cinco interiores y V1–4); recuperación exacta del estado probado, reanudación determinista del salto, clima interrumpido y regreso. **34 rechazos** de corrupción/estado inválido; además incompatibilidad del lector antiguo conV5, protección de V1–4, fallo de escritura y conservación de partida previa. Regresión x64 elevated_restore/elevated_visit/save/settings aprobada.

**Sin conexión al menú/bucle/archivo habitual del juego.** No se crea ni convierte la partida del usuario. DXSAVE4 sigue siendo el formato jugable actual. El diseño/código de persistencia elevada ya existe; quedan su integración, cámara/rutas/metro, pruebas gráficas/transitabilidad y medición real antes de activar conjunto. Últimos binarios0.32, sin33–42; no se recompila juego. **41 suites registradas**, solo las indicadas ejecutadas esta ronda. XDC/Drive intactos.

## Ronda 41: restauración antigua y visitas con cotas (solo fuentes)

ElevatedRestore prepara en memoria un Save antiguo validado para una ciudad elevada de seis manzanas por lado con la misma semilla. Conserva una copia del Save original y separa el cuerpo actual del punto de regreso exterior. Posiciones exteriores se apoyan en terreno/puentes con velocidad vertical cero; posiciones interiores, incluido altillo o salto, conservan x/y/z y velocidad. No elige cubiertas o barandillas como destino de restauración. Mantiene orientación, hora/reloj, calidad, mapa y clima en el estado original.

Si la posición está bloqueada, prueba768 candidatos como máximo en24 anillos de0,5m hasta12m; después prueba accesos ordenados por distancia con desempate estable. Es recuperación determinista, no garantía de punto más cercano o ruta transitable. Puede trasladar al jugador a otro lugar si hace falta; movedBody/movedReturn indican cambios horizontales, no la mera elevación de cota. Sin destino válido, rechaza sin modificar el Player de salida. No busca fuera de límites ni acepta datos no finitos. El fallback usa accesos ya generados, no crea edificios o rutas.

ElevatedVisit adapta la interacción de edificios y estaciones existentes: registra el regreso con su altura, entra en el interior correspondiente, valida el destino antes de confirmar y vuelve a apoyar la salida en exterior seguro. Exige proximidad y altura, no permite entrar desde una cubierta/aire ni salir desde encima de la puerta. Conserva yaw de regreso y pitch. No añade trayectos de tren, túneles ni estaciones nuevas. Se reconstruye el controlador al interactuar, no por fotograma; coste real pendiente de medir.

Pruebas elevated_restore/elevated_visit x64, i686/x87 y ASan/UBSan aprobadas: **111 exteriores,36 recolocaciones,15 interiores** (cinco variantes, altillo y salto); archivos reales DXSAVE1–4 sin cambiar sus bytes; determinismo, regresos, puentes sin promoción a techos/barandillas, recuperación local/fallback y fallo total. **105 edificios,12 estaciones y315 rechazos** de interacción; entrada/salida/cotas/orientación/interiores restaurados. Prueba lógica, no validación gráfica ni de accesibilidad general.

**No hay nuevo formato de guardado ni escritura de estado elevado.** save.hpp permanece intacto; el serializador antiguo sigue exigiendo exterior plano. Nunca pasar las coordenadas adaptadas a writeSave: estos adaptadores son preparación unidireccional en memoria y todavía no están conectados al menú/bucle del juego. Falta diseñar la persistencia de alturas/velocidad/apoyo y retorno elevado antes de activar el conjunto.

Sin recompilar juego: últimos binarios0.32, excluyen33–41. Falta cámara, rutas, metro y revisión gráfica/transitabilidad de uniones. **40 suites registradas**, solo las indicadas en ESTADO ejecutadas esta ronda. XDC/Drive intactos.

## Ronda 40: superficies y laterales de terrazas (solo fuentes)

TerraceMesh genera tapas de44x44m sobre las cotas originales de manzana (+0,18m) y laterales hasta los bordes de la malla real de terreno. Los segmentos toman sus extremos de TerrainMesh, incluidos los cortes del refinado del río. Las alturas entre extremos se interpolan sobre la arista del triángulo del terreno, no sobre una nueva muestra curva incompatible. Si la arista cruza la cota de acera, divide la unión para evitar quads invertidos; descarta triángulos degenerados y orienta caras al exterior.

CityElevation.groundMesh exporta terreno y terrazas conjuntamente. Es una **sustitución futura de las antiguas cajas de acera**, no una capa para superponer sobre ellas. Las tapas cubren íntegramente la manzana; césped/senderos/puertas conservan los offsets de ronda38. No genera fondos invisibles de las terrazas, rampas artificiales ni modifica Terrain/cityHeight, física o cotas originales. Cierra laterales geométricos, no garantiza que un desnivel alto sea transitable.

Comprueba compatibilidad de vértices/parches con el Terrain recibido y cobertura de44m por lado antes de devolver resultado. Malla incompatible/incompleta se rechaza. Validación terrace_mesh y city_elevation x64, i686/x87 y ASan/UBSan: nueve terrenos, **7.500 segmentos,14.772 triángulos,1.332 extremos de cruce**; área de tapas, perímetros sin huecos/solapes en la muestra, correspondencia con aristas reales de terreno, alturas y orientación exterior. Habana estándar:72 triángulos superiores y908 laterales,70.560 bytes de vértices, no activos en juego. Estos datos incluyen las tapas que sustituirán geometría anterior, no son incremento neto de RAM.

No certifica ausencia general de T-junctions ni continuidad a nivel de píxel: la malla de terreno conserva su topología original y falta revisión gráfica. Tampoco cambia la convención estricta de cityHeight en el borde exacto de manzana. El problema de uniones geométricas se aborda con estas superficies; transitabilidad, cámara, rutas, metro y partidas siguen pendientes.

**Sin activación en main/render/guardados.** Sin recompilar juego ni prueba gráfica nueva; últimos binarios0.32, excluyen33–40. **38 suites registradas**, solo las indicadas en ESTADO ejecutadas esta ronda. XDC/Drive intactos.

## Ronda 39: índice espacial de volúmenes elevados (solo fuentes)

ElevatedIndex conserva geometría propia e inmutable desde fuera; agrupa los volúmenes en celdas de16m y añade un margen de0,26m para cubrir el radio nativo0,25m. El índice es conservador: entrega candidatos, y circleVolume conserva la comprobación exacta rectangular/octogonal. Soporta coordenadas negativas y bordes de celda. Las consultas no crean vectores ni duplican geometría; las copias del controlador no conservan punteros al original.

ExteriorPhysics utiliza la fase amplia para colisión lateral, apoyo en cubiertas y choque inferior. setBuildings valida y reemplaza geometría+índice conjuntamente; un error conserva el estado previo. Se elimina la modificación pública directa de volúmenes que podría dejar el índice obsoleto. CityElevation exporta el controlador con índice ya construido. Barreras, franjas y superficies de río conservan su lógica anterior; no están incluidas en este índice.

Pruebas elevated_index/city_elevation/exterior_physics aprobadas en x64, i686/x87 y ASan/UBSan. **36.000 consultas** comparadas con recorrido completo, **33.237 casos de borde**, mismas colisiones y soporte en nueve ciudades. **49.437 candidatos frente a26.232.000 volúmenes** del recorrido completo (0,188461% de la muestra); no representa un factor de aceleración temporal ni FPS medidos. También copias independientes, vaciado, rechazo de geometría inválida sin perder estado y bordes octogonales. Se mantienen las pruebas de2.892 edificios/6.558 volúmenes/107 parques y138 cruces de puentes de rondas38/37.

El índice impone límites explícitos: hasta20.000 volúmenes, coordenadas de origen±1.920m, ancho/profundidad/altura<=128m y base±1.000m; geometría rectangular u octogonal válida. Está diseñado para el radio nativo fijo, no para consultas arbitrarias de mayor radio. No hay serialización del índice ni cambio de partidas.

**Sigue sin activarse el conjunto elevado en el juego.** Quedan uniones calzada/aceras, cámara, rutas, metro y compatibilidad de partidas; falta medir rendimiento real y revisar gráficos. No se recompila el juego: últimos binarios0.32, sin33–39. **37 suites registradas**, solo las indicadas en ESTADO ejecutadas esta ronda. XDC/Drive intactos.

## Ronda 38: cotas urbanas y volúmenes físicos (solo fuentes, no activado)

CityElevation construye una instantánea derivada de World sin modificarlo: base de cada manzana, base de edificios sobre terraza (+0,18 m), volúmenes y puntos de acceso elevados. Verifica tamaño, centros de manzana, índices, geometría y accesos dentro de su terraza. Exporta un ExteriorPhysics con copias independientes de terreno/río y volúmenes de edificios. No adapta archivos de partida.

La traslación de mallas conserva x/z y colores; entrega copias, sin acumulación de desplazamientos. Offsets específicos: acera base+0,22 (su top nativo -0,04 pasa a terraza +0,18), césped/senderos base+0,16 (césped top0,02 pasa a+0,18; senderos quedan+0,006 sobre él), edificio/puerta/luces base+0,18. No utilizar indiscriminadamente el mismo desplazamiento para todos los objetos. Los bordes exactos de manzana siguen la convención estricta del original cityHeight: falta resolver las uniones calzada/acera antes de activar.

ExteriorPhysics añade volúmenes elevados con contorno rectangular u octogonal real, colisión lateral según altura, soporte sobre cubiertas y choque inferior con volúmenes elevados. Conserva formas L/U/escalonadas mediante sus múltiples volúmenes. No sustituye octógonos por cajas. Las consultas recorren los volúmenes: **falta fase amplia/optimización para Atom**, no hay FPS ni rendimiento EM250 certificados.

Pruebas city_elevation y exterior_physics x64, i686/x87 y ASan/UBSan aprobadas: nueve ciudades, **2.892 edificios, 6.558 volúmenes, 107 parques, 2.892 puertas y 25 octógonos**. Cotas/accesos/apoyo estable, mallas de senderos/puertas/prismas/detalles y luces octogonales, cubiertas, esquinas libres de octógonos, techos, copias independientes y errores; se mantienen los138 cruces/91.080 pasos de ronda37. Regresión x64 world (250 semillas), entrance_facade, park y save aprobada. **36 suites registradas, solo las indicadas ejecutadas esta ronda.** Main sintaxis x64/i686 verificada, sin enlace ni ejecución gráfica.

**No conectado al mundo jugable.** No se reconstruye el juego: últimos binarios0.32, sin33–38. Quedan uniones de cotas/calzada/acera, optimización, cámara, rutas, metro y partidas antes de activar el conjunto; ventanas/parques siguen pendientes de revisión gráfica. XDC/Drive intactos.

## Ronda 37: controlador físico exterior (solo fuentes, no activado)

ExteriorPhysics utiliza terreno y superficies de río para pendientes, terrazas y puentes; incorpora gravedad, salto sin doble salto, escalones de hasta 0,205 m, deslizamiento por ejes ante muros, caída y aterrizaje, y choque inferior con techos. Subdivide el movimiento a <=0,05 m y el tiempo a <=0,005 s, con límites de entrada (dt<=0,25 s, desplazamiento por eje<=2 m). place busca apoyo y rechaza colocaciones bloqueadas sin modificar al jugador; no es migración de partidas ni búsqueda automática de un destino alternativo.

Conserva el radio nativo 0,25 m y altura 1,65 m. Construye colisión continua de ambas barandillas por puente como protección nativa añadida; no afirma paridad exacta de la física JS. Admite volúmenes sólidos adicionales en coordenadas de mundo, pero **todavía no carga edificios/torres/metro de World**. No añade natación, flotación, pendientes máximas caminables, malla de navegación ni adaptación de cámara. Barreras de ribera son restricciones en planta heredadas de River.

**No conectado al bucle jugable, render ni guardados.** Relieve/río/física nuevos continúan aislados hasta adaptar cotas de edificios/aceras/parques/accesos, rutas y compatibilidad de partidas. Physics interior existente queda intacta. Últimos ejecutables:0.32; no contienen33–37. Sin recompilar el juego.

Pruebas exterior_physics x64, i686/x87 y ASan/UBSan aprobadas: tres semillas, tamaños2/6/12, **138 cruces bidireccionales y91.080 pasos de cruce**, protección de ambas barandillas, salto/antidoble salto/caída/aterrizaje, escalón permitido y rechazado, muro/deslizamiento, techo, subida/bajada de cuatro bordes de terraza, límites y entradas inválidas. Regresiones x64 river/terrain/physics aprobadas. **35 suites registradas; solo las indicadas ejecutadas esta ronda.** Sin pruebas gráficas nuevas, sin medir GPU/FPS o EM250 real. Las cifras de pasos son validación lógica, no tiempo real certificado.

## Ronda 36: agua, puentes y soporte (solo fuentes; módulo no activado)

River conserva franjas de agua de 15 m hasta half+340, orillas de tierra, N+1 puentes con tablero, dos barandillas y diez postes, tres superficies de apoyo por puente y dos barreras de ribera por manzana. RiverMesh genera colores planos compatibles con OpenGL 1.4; añade tapas visibles de rampa que el original definía solo como apoyo. No es una simulación hidráulica ni agua transparente/reflejante.

support reproduce la selección de altura del jugador **solo para terreno y superficies de río**, con tolerancia de 0,62 m; no incluye torres/metro. blockedBank consulta las barreras con radio configurable (0,25 m por defecto), sin afirmar paridad con la colisión original del jugador de radio 0,34 m. Los módulos no están instanciados en World/render/física: **todavía no hay río ni puentes jugables**. Sin cambios de partidas.

Validación river x64, i686/x87 y ASan/UBSan: **5.508 registros del JS original**, 2.898 consultas de soporte, tres semillas y tamaños 2/6/12; geometría, cotas, barreras, cruces y orientación. reference_river.cjs extrae buildRiverAndBridges y P.groundAt de la web preservada; CSV incluido, Node/web solo para regenerar. Rampas dibujadas son ampliación nativa, no copia visual exacta. Habana: 70 franjas, siete puentes, 21 superficies, 12 barreras; 1.400 triángulos/100.800 bytes, sin coste activo en el juego.

Regresión x64 terrain/physics/heights/save aprobada. **34 suites registradas; no se afirma haberlas ejecutado todas en esta ronda.** No se recompila el juego: últimos ejecutables 0.32, sin rondas 33–36. Validación gráfica de fachadas/parques y futura integración completa de cotas/soporte/rutas/partidas siguen pendientes. El apartado 35 conserva su estado histórico; agua/puentes ya están implementados como preparación en esta ronda, no activados.

## Ronda 35: base de relieve y cauce portados del XDC (solo fuentes, no activados)

**No se ha activado el relieve bajo la ciudad ni construido ejecutable 0.35.** Últimos binarios probados: 0.32 i686/x86-64; tampoco incluyen rondas 33/34. Esta ronda prepara un bloque de paridad importante sin dejar edificios flotando o romper la física/partida actual.

### Implementado como módulo independiente

- Terrain: 16 controles iniciales del mismo RNG/semilla del original, interpolación de controles 4x4 y nodos en cruces; relieve suave con desvanecimiento central. Cotas bilineales dentro/fuera de ciudad y elevación exterior de montañas, conservando los clamps del JavaScript (incluido N-0,001).
- riverX y height: eje serpenteante de dos senos, profundidad máxima 1,25 m, núcleo de semiancho 4,5 m y transición suave hasta 7 m. Es **cauce excavado, no agua renderizada**. Cotas de manzana y consulta de terraza (+0,18 m) portadas por separado. No incluye todavía forjados de puentes/torres ni selección de soporte del jugador.
- terrainMesh: terreno hasta half+360 m; cortes cada 20 m más límites exactos de manzanas de 44 m. Omite su interior, refina a <=10 m las celdas anchas próximas al río y mantiene categorías asfalto/tierra/césped del JS. Topología, muestras y selección de materiales coinciden con el oráculo en la muestra; los colores planos son nativos iniciales, no texturas originales.
- Malla con orientación superior y metadatos por parche para integración futura. Habana estándar: **4.284 parches, 8.568 triángulos, 616.896 bytes** de vértices (~602 KiB). No se carga ni dibuja en el mundo actual, por lo que estas cifras no son incremento de RAM/FPS del juego 0.32/0.35. No hay coste por frame añadido al juego.
- Coordenadas finitas limitadas a ±10.000 m, tamaños 2..12, controles [-1,1] y límites validados. RNG local no altera la secuencia de edificios existentes. Sin cambios de World, colisiones, alturas guardadas o formatos DXSAVE4/DXCFG1.

### Referencia y pruebas realizadas

Nuevo tools/reference_terrain.cjs extrae las cláusulas reales de 40-city.js (incluyendo buildTerrain y hash2), no reescribe las fórmulas en el oráculo. Requiere Node y el árbol web adyacente solo para regenerar; tests/terrain_reference.csv ya incluido permite ejecutar C++ sin Node ni web. El web se lee, no modifica. Regeneración determinista comprobada.

Suite terrain x86-64, i686/x87 y ASan/UBSan x86-64 aprobada: **144 controles, 1.512 muestras de altura y nueve mallas contra JS**, tres semillas (incluye UTF-8/emoji), tamaños 2/6/12. **88.926 triángulos** revisados: áreas/categorías coincidentes, vaciados de manzana, alturas en vértices, continuidad de alturas compartidas y orientación superior. Pruebas adicionales de tamaños impares, transición de cauce, terrazas, campo plano y valores inválidos. No prueba continuidad geométrica libre de T-junctions de toda malla; el refinado sigue el algoritmo original.

RNG/plan/world/save x86-64 regresión aprobada. Main -fsyntax-only x86-64/i686 sin warnings. **33 suites registradas; solo las indicadas ejecutadas esta ronda.** El módulo de terreno se compila en tests, no se incluye/instancia en el render o física del juego. Sin ejecución gráfica nueva.

### Lo que falta para activarlo

Integrar cotas en aceras/edificios/senderos/accesos, agua y puentes, soporte/cámara/gravedad exterior, colisiones del cauce, navegación con pendientes y partidas antiguas. Después validar visualmente y medir en hito i686. Aplicar solo la malla sobre el mundo plano sería incorrecto; se mantiene desactivada. No presentar esta ronda como río/relieve ya jugables. XDC y Drive intactos.

## Ronda 34: senderos de parques y destino cercano (solo fuentes)

**Sin construir ejecutable 0.34. Últimos binarios probados: 0.32 i686/x86-64**; tampoco contienen ventanas de ronda 33. Se mantienen las rondas de fuentes sin recompilar por versión.

- Cada manzana de parque incorpora cuatro senderos de 2,4 m de ancho, conectados a las aceras en los bordes ±22 m, y una plaza central 6x6 m. Cinco rectángulos sin solape de área: 218,4 m² pavimentados por parque. La geometría original de césped permanece; caminos a y=0,026 m, sobre su superficie de 0,02 m. No hay escalones/colisiones nuevas ni modificación de edificios, parcelas o semilla.
- Senderos de una sola cara, **10 triángulos/720 bytes por parque**. Ciudad Habana estándar: 10 parques => **100 triángulos/7.200 bytes** nuevos. Se integran en el sector existente de manzana, sin llamada independiente por sendero ni generación por frame. Es presupuesto de malla, no FPS medidos.
- Minimap y plano muestran césped verde y trazado pavimentado. Leyenda actualizada. El dibujo añade cinco quads por parque más su superficie verde, independiente de mallas 3D; sin texturas/dependencias nuevas.
- **L**, en exterior o con plano abierto, fija el centro del parque más cercano por distancia euclídea y calcula ruta con el planificador existente. No promete el menor recorrido peatonal entre todos los parques; rutas pueden usar calles/espacio libre y no exclusivamente senderos. Si no hay parque elegible, conserva destino anterior y avisa. Pausa manual fuera del plano impide seleccionar como en G/K. Al llegar usa Destino alcanzado, no E para acceder.
- Sonido de pasos coherente con sendero/plaza (pavimento) y resto de núcleo de parque (césped). Clasificación por fórmula sin asignaciones ni barrido de edificios en audio por frame. Puertas/interiores/colisión/partidas/ajustes siguen intactos.
- No se han añadido árboles, bancos u otros modelos sustitutos. Vegetación y mobiliario exactos seleccionados siguen pendientes; estos son trazados nativos iniciales, no paridad completa con parques del XDC.

### Validación de ronda 34

park y footsteps aprobadas x86-64, i686/x87 y ASan/UBSan x86-64: **107 parques y rutas en nueve ciudades** (tres semillas, tamaños 2/6/12), senderos/plaza sin solapes y dentro de manzana, área, normales hacia arriba, superficie libre de colisión, clasificación de pasos y selector de parque cercano/ausente/NaN. Cada ruta generada se comprueba segmento a segmento; auditoría del mundo conservada. Navigation (2.887 accesos) y pedestrian_route (152 rutas y adicionales) x86-64 regresión aprobadas.

Main -fsyntax-only ambas arquitecturas sin warnings. **32 suites registradas; solo las indicadas ejecutadas esta ronda.** --prueba-plano amplía su final con L y aserciones de destino/ruta de parque para próximo hito; escenario no ejecutado con estos cambios. No enlace ni ejecución gráfica 0.34. Pendientes aspecto día/noche/clima/mapa, profundidad de senderos y comportamiento de L dentro de la aplicación, más fachadas 0.33 y rendimiento real. XDC y Drive intactos.

### Cuánto falta (estimación de alcance, no medición)

Aproximadamente **45–50 % completado / 50–55 % pendiente** respecto a un port con paridad amplia frente al XDC. La base nativa y muchas funciones tienen validación integrada en 0.32; los porcentajes no se derivan de contar versiones o tests. Falta sobre todo paridad urbana/materiales/terreno/río, contenido e interacciones interiores, metro con tren/túneles/animaciones y optimización/validación en Void i686/EM250. No hay plazo de calendario fiable sin concretar esos bloques y medir el hardware objetivo. No aumentar porcentaje por cada retoque pequeño; reevaluar en hitos de contenido/prueba.

## Ronda 33: ventanas completas y fachadas octogonales (solo fuentes)

**Sin construir ejecutable 0.33. Últimos ejecutables probados: 0.32 i686/x86-64**; no contienen esta ampliación de fachadas. El hito anterior validó rondas 20–31 y sigue disponible.

- Los edificios octogonales reciben ventanas en sus ocho caras y cornisas superiores, antes ausentes. Cada ventana y cornisa usa un quad/dos triángulos con orientación exterior; disposición por longitud real de arista y rejilla vertical compartida. Desplazamientos pequeños fuera de la cara, sin nuevos materiales/texturas/modelos externos.
- Ventanas iluminables de octágonos se incorporan al pase nocturno y al mismo sector de edificio. No añaden llamadas de dibujo por ventana ni luz real/sombras: conservan la técnica de color nocturno existente.
- Fachadas rectangulares y fragmentos expuestos usan un generador común: se elimina el corte fijo de ocho filas. Filas desde y=3 m cada 3,2 m hasta la cornisa, con hasta 40 filas candidatas y cinco columnas por fragmento. En alturas actuales <=108,8 m, hasta 33 filas efectivas. No se agregan huecos físicos, reflejos o transparencia.
- Márgenes laterales, alto de ventana 1,25 m y separación superior preservados. La planta baja queda libre de ventanas por debajo de 3 m, manteniendo separación respecto a puerta de hasta 2,25 m. Cornisa octogonal a h-0,18. Sin cambios de semilla, huellas, colisión, accesos, partidas/perfil o recursos. Tratamiento nativo inicial, no paridad exacta de fachadas originales.
- Solo generación al crear ciudad; usa los sectores/lotes existentes. Ambas calidades comparten esta geometría. No se promete coste cero o rendimiento Atom: falta medir. En Habana estándar, incremento **1.246 triángulos diurnos y 89.712 bytes** de vértices (~88 KiB); pase nocturno añade otros 798 triángulos más que 0.32 en esa muestra (~56 KiB de vértices). Estas cifras son geometría generada, no toda visible cada frame.

### Validación de ronda 33

facade_windows x86-64, i686/x87 y ASan/UBSan x86-64 aprobada. Comprueba paneles/fragmentos, cotas hasta 128 m, filas altas, límites, no solapes de ventanas dentro de panel, separación vertical de puertas, caras octogonales expuestas, winding exterior y correspondencia de luces con caras. Muestra de tres ciudades: **21.527 ventanas x64 / 21.631 i686**, seis octágonos; diferencias de límites float/x87 en ventanas de fragmentos, no se exige igualdad de malla entre arquitecturas. Tolerancias explícitas en pruebas de color/dimensiones.

Habana estándar: x64 6.843 ventanas/4.534 iluminables; i686 6.862/4.546. Incremento diurno coincide en ambas. Regresiones surfaces (32.640 muestras), octagon (7.400), entrance_facade (2.890 puertas) y visibility x86-64 aprobadas. Main -fsyntax-only x86-64/i686 sin warnings. **31 suites registradas; solo las indicadas ejecutadas esta ronda**, no batería completa.

Sin enlace/ejecución gráfica 0.33. Pendientes revisión de torres completas/octágonos día/noche, profundidad/parpadeo, cornisas y coste GPU/memoria en el próximo hito. No atribuir estos cambios a los binarios 0.32 ni invalidar la validación previa de otras funciones. XDC y Drive intactos.

## Ronda 32: hito integrado i686 y x86-64

**Ejecutables 0.32 construidos y probados en ambas arquitecturas.** Integran rondas 20–31: perfil persistente, navegación/rutas con barrido y simplificación, señalización vial, plano ampliado/clics, cielo, audio de metro/truenos/materiales/aterrizajes y puertas sobre fachadas. Los apartados de rondas anteriores son un registro histórico: sus notas de integración pendiente quedan actualizadas por este hito, no implican que 0.32 carezca de esas funciones.

### Implementación y ajustes de esta ronda

- Nuevo tools/profile_smoke.py: diez lanzamientos reales del juego con datos temporales, nunca compila ni altera perfiles personales. --prueba-ajustes inyecta F10 para comprobar recuperación explícita de archivo corrupto y bloqueo bajo --sin-ajustes.
- Fondo opaco oscuro del plano ampliado: elimina distracción de la escena 3D alrededor del mapa. Marcadores azules de accesos reducidos de 0,7 a 0,18 m para no tapar la puerta; no cambia radio E, rutas o colisiones. Inspección visual puntual de plano/ruta, puerta y luna/estrellas i686 a 800x600. No es revisión de todas las fachadas/resoluciones.
- Construcción de hito tras doce rondas de fuentes, no compilación en cada versión. Makefile incremental conserva dependencias; próximas rondas pueden seguir como fuentes hasta otro hito/petición.

### Pruebas ejecutadas

- **30 suites de lógica completas** realmente ejecutadas x86-64 e i686/x87 y las 30 con ASan/UBSan x86-64; no solo reutilización de resultados. Sin incidencias detectadas.
- **18 escenarios gráficos por arquitectura** con Xvfb, Mesa OpenGL 1.4 software y audio dummy: cinco climas, sala amueblada, integración clima/partida/audio, salto/aterrizaje/P/F9, programación/callback de truenos, cielo nocturno/despejado y niebla, plano/teclas/clic/foco/R/F9, viaje de metro, interfaz/resoluciones, altillo, subsuelo y audio ausente/desactivado.
- **10 escenarios de perfil por arquitectura**, lanzamientos separados: creación por defecto, restauración, precedencia CLI y persistencia al reiniciar, bypass de archivo válido, corrupto sin autoscritura, F10 reemplaza corrupto, bypass impide F10, bypass no crea archivo ausente y fallo de escritura conserva perfil/no aborta.
- Paquetes finales extraídos: repetir smoke --full y profile_smoke contra el ejecutable empaquetado de cada arquitectura; lanzadores iniciar.sh y diagnóstico también verificados. Herramientas nunca compilan por sí mismas.

Comandos (con binario ya construido):
```
python3 tools/smoke.py --binary ./delta-xplorer-i686 --full
python3 tools/profile_smoke.py --binary ./delta-xplorer-i686
python3 tools/check.py --i686 --force-run
python3 tools/check.py --force-run
python3 tools/check.py --sanitize --force-run
```
Para x86-64 usar ./delta-xplorer. SDL2/GL/Xvfb y multilib necesarios según prueba; no se instalan automáticamente. profile_smoke y smoke aíslan XDG_DATA_HOME. Los escenarios preparados en rondas 20–31 ya se han ejecutado en este hito.

### Límites que permanecen

No probado en Void ni en EM250/Atom/GPU reales. Audio dummy valida callback y mezcla, **no escucha, timbre, balance o latencia física**. No hay promesa de FPS/consumo en hardware objetivo. HiDPI matemático cubierto, pero compositor/escalado físico no validado. Las capturas puntuales no certifican ausencia de parpadeo/ocultación en todas las situaciones.

Binarios glibc compilados en Debian 13; no universales ni musl. El LEEME empaquetado informa arquitectura y símbolos GLIBC/GLIBCXX observados. i686 conserva -m32 -march=i686 -mfpmath=387 y /lib/ld-linux.so.2. Si tu Void no satisface versiones/dependencias, compilar fuentes allí; no reemplazar libc ni copiar bibliotecas Debian.

Metro continúa siendo transporte temporizado en sala compartida, sin tren 3D/túneles. Cielo y audio estilizados; ciudad/terreno/río/interiores aún sin paridad completa. DXSAVE4 y DXCFG1 sin cambio de formato. XDC y Drive intactos.

## Ronda 31: puertas colocadas sobre fachadas (solo fuentes)

Sin construir ejecutable 0.31. Último i686 probado: 0.19; último x86-64: 0.17. No incluyen rondas 20–31.

- Accesos exteriores con puerta opaca azulada, marco, travesaño, tirador y umbral, integrados en la malla del edificio. Geometría arquitectónica propia, sin sustituir modelos de mobiliario seleccionados ni añadir recursos/licencias externos. No pretende reproducir exactamente las puertas del XDC.
- Busca arista expuesta próxima al punto de interacción existente entre los volúmenes de cada edificio (cajas y octágonos). Centra el vano dentro de la arista evitando esquinas y descarta franjas ocultas por otro volumen mediante nueve muestras a lo ancho. Ancho máximo 1,1 m, alto 2,25 m; omite conservadoramente si no encuentra una solución a <=1,15 m del acceso. Esto no certifica ausencia de todo solape geométrico entre muestras.
- Puerta y marco ligeramente separados de la pared; umbral a 0,036 m, por encima del sendero de acceso (0,03 m). Cada acceso son **7 quads/14 triángulos**, solo caras visibles, sin cajas completas, transparencias o animación.
- Conserva marcador azul previo, interacción E, rutas, colisiones y retorno interior/exterior. No abre un hueco físico ni anima hojas: E sigue siendo transición a sala. No cambia generación/semilla de edificios ni partidas/perfil.
- Se genera una vez con ciudad y comparte su sector/culling: **sin llamada de dibujo independiente por puerta**. En Habana estándar: **168 puertas, 2.352 triángulos, 169.344 bytes** adicionales (unos 165 KiB). No supone coste cero de generación/render ni FPS comprobados. Stdout diagnóstico incluye puertas colocadas y triángulos.

### Validación de ronda 31

entrance_facade x86-64, i686/x87 y ASan/UBSan x86-64 aprobada: **2.890 puertas en nueve ciudades**, incluidas **32 octogonales**, ninguna omitida en esa muestra. Comprueba exposición muestreada, proximidad al acceso, normales/orientación de triángulos, dimensiones/atributos, 42 vértices por puerta y E correcto desde los puntos originales; auditoría de mundo permanece válida. Tolerancia dimensional explícita para redondeo x87. No demuestra cobertura de todas las semillas.

Regresiones interior (portales de 30 ciudades), octagon (7.400 muestras), navigation (2.887 accesos) y save x86-64 aprobadas. Main -fsyntax-only ambas arquitecturas sin warnings. 30 suites registradas; no todas ejecutadas. Smoke Python sintaxis comprobada; casos de clima ahora verifican contadores de puertas >0/triángulos consistentes en próximo binario. Mantiene **18 escenarios preparados, no ejecutados**.

Sin juego compilado/ejecutado 0.31. Pendientes fachada real, paredes compuestas, extremos/esquinas, umbrales, parpadeo por profundidad, contraste día/noche y coste de generación/GPU; acumulado de rondas 20–31 necesita hito integrado. Sin nuevas pruebas Void/EM250/escucha/FPS. XDC y Drive intactos.

## Ronda 30: materiales de pasos y aterrizajes (solo fuentes)

Sin construir ejecutable 0.30. Último i686 probado: 0.19; último x86-64: 0.17. No incluyen rondas 20–30.

- **Cinco timbres procedurales**: asfalto, pavimento, césped, madera y baldosa. Cambian frecuencia, mezcla tonal/ruido, duración y ganancia, no cadencia de marcha/carrera. Timbre fijado al iniciar cada paso para evitar cambios a mitad de cola al cruzar superficies. No grabaciones, recursos o dependencias nuevas.
- Exterior: bandas de carretera de 16 m => asfalto, núcleo verde 36x36 de parques => césped, resto => pavimento. Localización de manzana por índice, sin recorrer edificios cada fotograma. Interior: salas 1/3/5 => madera, salas 2/4 (metro) => baldosa. Son tratamientos sonoros iniciales, no detección por textura/objeto ni garantía de materiales originales: escaleras/muebles conservan el timbre de su sala.
- Impacto de aterrizaje al pasar de vuelo a suelo en física interior; velocidad descendente aproximada a partir de vy y paso de simulación. Umbral de 1,5 m/s evita impactos por ajustes pequeños/escalones. Fuerza acotada, timbre de superficie y envolvente de hasta 160 ms. Sin daño, vibración ni cambio de salto/colisión.
- Estado previo se toma después de procesar accesos/carga: no interpreta un cambio de sala o carga en suelo como caída. R/F9 y acceso correcto cancelan voz anterior mediante serial de fuerza cero; cargar en vuelo permite un impacto al aterrizar físicamente después. Pausa/silencio descartan voz/eventos como en otros sonidos; no cola pendiente al reanudar.
- No cambia controles, ajustes ni DXSAVE4. Núcleo mono S16/22050, sin asignaciones o archivos en callback. Diagnóstico stdout añade contador de aterrizajes iniciados, no confirmación de reproducción física/escucha.

### Validación de ronda 30

footsteps x86-64, i686/x87 y ASan/UBSan x86-64 aprobada: cinco timbres y cadencia conservada, PCM por bloques equivalente, clasificación de carreteras/aceras/parques y cinco salas, salto físico con exactamente un evento, umbral, pausa/silencio/reset y límites al mezclar. Regresiones **audio, metro_audio y thunder** aprobadas en esas tres variantes; physics x86-64 aprobada. Main sintaxis x86-64/i686 sin warnings. 29 suites registradas; no toda la batería ejecutada.

Preparada --prueba-salto-sonoro: salto, pausa/reanudación y F9 con comprobación de carga/estado y exactamente un impacto iniciado por callback. smoke --full pasa a **18 escenarios preparados**; Python sintaxis comprobada. Escenario NO ejecutado ni juego 0.30 construido. Pendientes escucha/balance, coherencia con superficies visibles y eventos reales, además de validación integrada acumulada 20–30 y coste en EM250. No afirmar latencia/FPS/dispositivo real. XDC y Drive intactos.

## Ronda 29: truenos procedurales sin destellos (solo fuentes)

Sin construir ejecutable 0.29. Último i686 probado: 0.19; último x86-64: 0.17. No incluyen rondas 20–29.

- Truenos ligados a la intensidad interpolada de tormenta (umbral 20 %) y al tiempo meteorológico. Ventanas de 18 segundos simulados, con instante variable entre +3 y +12,99 s según hash de semilla/ventana. Intensidad variable; el intervalo entre eventos puede variar aproximadamente 8–28 s. No consume RNG de ciudad, reloj real o archivos. Sin rayos/destellos, música, grabaciones o efectos visuales nuevos.
- Síntesis mono procedural: ruido filtrado, ataque corto y retumbo modulado de hasta 3,5 segundos de audio, mezclado con lluvia/viento/pasos y limitado como antes. Sin asignaciones, bloqueos o trigonometría en callback (usa operaciones aritméticas/floor para modulación). El tiempo de audio avanza con muestras, no acelerado con pruebas de simulación.
- Solo exterior y audio habilitado/volumen positivo para programar. Pausa (incluido plano), N, interiores y dispositivo ausente no acumulan eventos atrasados. Pausa/silencio/interior cancelan un retumbo activo en callback; no reaparece al volver. Cambiar a clima no tormentoso impide eventos nuevos, pero permite terminar un retumbo ya iniciado si sigues fuera. No atenúa por techos exteriores, distancia o propagación real.
- Serial identifica evento único entre callbacks. R y carga correcta cancelan evento anterior/sin reproducir historial; contador de eventos conserva diagnóstico acumulado de sesión. El programador también descarta saltos de tiempo >1 s, retrocesos o cambio de semilla en vez de generar una ráfaga de eventos pendientes. Sin nuevo estado en DXSAVE4 o ajustes.cfg.
- Stdout diagnóstico distingue eventos programados y truenos iniciados en callback. Ninguno prueba escucha ni reproducción por hardware real. P/N/F7/F8 y --sin-audio siguen siendo los controles; no opción nueva de usuario para truenos por separado.

### Validación de ronda 29

Nueva suite thunder x86-64, i686/x87 y ASan/UBSan x86-64 aprobada: programación determinista para pasos .1/.05 s, **320 cruces/supresiones** (semillas/ventanas/pausa/interior/desactivación), ausencia de eventos en despejado, cancelación/reset/saltos/NaN, PCM equivalente entre bloques, evento único, cola terminada, límites al mezclar y fuerza inválida. La carga se cubre mediante reset y saltos del programador, no aún con F9 en aplicación. Regresiones audio, metro_audio y weather x86-64 aprobadas. Main -fsyntax-only ambas arquitecturas sin warnings; smoke Python sintaxis correcta. 28 suites registradas; no toda la batería ejecutada.

Preparada --prueba-truenos (160 frames dt=.1) con contador del programador y arranques de callback. smoke --full pasa a **17 escenarios preparados**, no ejecutados, y usa audio dummy; aun ejecutado no demostraría calidad sonora. No juego compilado/ejecutado 0.29 ni escucha. Pendientes balance/timbre/clics, integración de pausa/plano/F9/interiores y acumulado de rondas 20–29; sin pruebas nuevas Void/EM250/FPS/latencia. XDC y Drive intactos.

## Ronda 28: sol, luna y estrellas (solo fuentes)

Sin construir ejecutable 0.28. Último i686 probado: 0.19; último x86-64: 0.17. No incluyen rondas 20–28.

- Sol y luna ligados a hora/ciclo existentes: sol por el este al amanecer, alto al mediodía y oeste al anochecer; luna opuesta. Órbita decorativa inclinada, no astronomía real: sin latitud/fecha, fases, eclipses o estaciones. No cambia el guardado de hora ni la iluminación ambiental anterior.
- Campo fijo de **96 estrellas deterministas**, subconjunto de 48 en baja. Distribuidas sobre hemisferio superior, brillo estático sin parpadeos/titilación. Se genera una vez mediante hashes, sin consumir RNG de ciudad ni asignaciones por fotograma. No gira como firmamento astronómico.
- Desvanecimiento continuo de astros en horizonte y estrellas con la noche. Atenuación según pesos interpolados de clima: despejado 100 %, lluvia 20 %, nieve 15 %, tormenta 3 %, niebla 0 %. Es ocultación global aproximada, no nubes volumétricas o locales.
- Discos de sol/luna sin texturas/shaders, 12 triángulos en baja/20 en media; como máximo un astro sobre el horizonte. **Máximo 48 puntos +12 triángulos en baja, 96 +20 en media.** Angularmente ampliados por legibilidad, luna llena estilizada sin fases. Color mezclado con fondo, sin nuevas transparencias o halos.
- Dibujo centrado en cámara antes de la ciudad, sin escribir profundidad; geometría opaca posterior debe ocultar el cielo. Solo exterior, sin paralaje al caminar; rotación acompaña la mirada. Usa OpenGL fijo 1.4 con restauración de estado, sin mallas persistentes ni recursos nuevos. Sin sombras direccionales, reflejos o cambios de colisión.
- Diagnóstico stdout añade estrellas/triángulos **enviados** en el último fotograma, no necesariamente visibles en pantalla. T/C/--noche y pausa existentes determinan la hora; no controles ni formato nuevos.

### Validación de ronda 28

sky_objects x86-64, i686/x87 y ASan/UBSan x86-64 aprobada: **1.442 estados hora/calidad**, direcciones unitarias/opuestas y período 24 h, amanecer/mediodía/atardecer, hemisferio/brillos de 96 estrellas, planos/radios de discos incluso en polos, presupuestos, exclusión sol/luna simultáneos, niebla y transición gradual, rechazo de datos inválidos. Regresión weather x86-64 aprobada (cinco modos, 4.800 partículas y transiciones). Main -fsyntax-only x86-64/i686 sin warnings. 27 suites registradas; no todas ejecutadas.

Añadidos dos escenarios futuros a smoke --full: noche despejada (48 estrellas/12 triángulos en baja) y noche con niebla (0/0), con aserciones de diagnóstico. Ahora **16 escenarios preparados**, no ejecutados. Sintaxis Python comprobada. Pendientes apariencia, discos/horizonte, ocultación por edificios, orientación, contraste nocturno, estado GL y coste real; también integración acumulada 20–28. Sin construir ni ejecutar juego 0.28, ni validación Void/EM250/GPU reales. XDC y Drive intactos.

## Ronda 27: selección de destinos con ratón (solo fuentes)

Sin construir ejecutable 0.27. Último i686 probado: 0.19; último x86-64: 0.17. No incluyen rondas 20–27.

- Con plano abierto (**O**), **clic izquierdo dentro del cuadrado** fija un punto de suelo y calcula ruta desde el jugador. No selecciona en el minimapa ni mueve/teletransporta al jugador. Un punto bloqueado por la colisión o el límite de mundo se rechaza conservando destino/ruta anteriores; no se ajusta silenciosamente a una calle o puerta cercana.
- Clic fuera del cuadrado no cambia destino. **Clic derecho en cualquier parte de la ventana mientras el plano está abierto** elimina destino/ruta, igual que Retroceso. Fuera del plano ambos botones se ignoran para esta función. La simulación sigue pausada mientras se elige.
- Diferencia coordenadas lógicas SDL (origen superior izquierdo) y viewport OpenGL en píxeles de dibujo (origen inferior izquierdo). Se consultan dimensiones actuales por clic para soportar resolución, tamaño, pantalla completa y escalado HiDPI, sin usar el preset antiguo. Dimensiones/valores inválidos no modifican la salida de conversión.
- Destino rotulado Punto del plano con coordenadas redondeadas a metros, aunque se conserva el punto real sin redondear para ruta. Puntos libres sin ruta detectada quedan marcados con aviso sin ruta; U reintenta. Llegada muestra **Destino alcanzado**, no E para acceder. G/K restablecen la semántica de estación/acceso y su indicación E al llegar.
- Sigue sin zoom/arrastre, selección de edificios por nombre ni persistencia de puntos. No cambia formatos, colisiones, ratón para mirar o trazado de rutas. Sin recursos/dependencias nuevos. El coste de búsqueda solo se paga al seleccionar/recalcular, no por mover el cursor.

### Validación de ronda 27

Nueva suite map_picking aprobada x86-64, i686/x87 y ASan/UBSan x86-64: **92.290 posiciones** dentro/fuera del cuadrado para tres resoluciones lógicas y escalas de dibujo 1x, 1,25x, 1,5x, 2x y 3x. Comprueba transformación/inversión vertical, límites, salida intacta ante error, rechazo de NaN/puntos bloqueados/exteriores sin perder objetivo, ruta a punto libre, semántica de llegada y retorno a G/K. Regresiones city_map (180 distribuciones), navigation (2.887 accesos) y pedestrian_route (152 rutas y casos adicionales) x86-64 aprobadas. Main -fsyntax-only x86-64/i686 sin warnings. 26 suites registradas; no toda la batería ejecutada.

Se amplió --prueba-plano con clic sobre calle, clic fuera, clic derecho y clic con plano cerrado, con aserciones; smoke --full mantiene 14 escenarios preparados para el próximo binario compatible. Python sintaxis comprobada. **No se ejecutó ese escenario ni el juego 0.27.** Pendientes clics reales, HiDPI de SDL/GPU/compositor, cambios de ventana, captura de ratón, legibilidad y validación integrada de rondas 20–27. Las pruebas matemáticas no prueban hardware real ni interfaz gráfica. XDC y Drive intactos.

## Ronda 26: plano urbano ampliado con pausa (solo fuentes)

Sin construir ejecutable 0.26. Último i686 probado: 0.19; último x86-64: 0.17. No incluyen rondas 20–26.

- **O** abre/cierra un plano urbano cuadrado ampliado desde el exterior. Reutiliza geometría del minimapa, sin crear mallas o recursos duplicados: edificios, posición/orientación, estaciones y ruta/destino. Norte arriba, cardinales N/S/O/E, estaciones numeradas y lista lateral cuando cabe; leyenda de colores y controles. No admite clic, zoom o arrastre.
- Al abrir guarda la pausa anterior y pausa movimiento, reloj, clima, metro y audio. Al cerrar restaura la pausa anterior, no reanuda una sesión ya pausada. **P** no quita la pausa mientras el plano está abierto: cerrar con O primero. Una pérdida de foco fuerza que siga pausado después de cerrar. La captura de ratón se libera/restaura según pausa y opción de ratón existente.
- **G/K/U** permiten seleccionar/recalcular estando abierto; Retroceso elimina la guía. No se calculan rutas al abrir sin necesidad. Tab sigue controlando solo el minimapa: no cierra ni oculta el plano. Ayuda, métricas y panel central de pausa se ocultan temporalmente para no taparlo; conservan sus opciones al cerrar. La guía aparece bajo los controles si hay destino.
- R y una carga de partida correcta cierran plano y limpian ruta como antes. Una carga fallida deja el plano abierto. F5/F10 siguen disponibles: partida y ajustes, sin guardar el estado del plano. No se abre desde interiores; si una carga lleva a interior, ya lo habrá cerrado. Salida con Esc como antes.
- Marco ampliado reserva espacio superior de HUD y leyenda inferior. En 640x480: 300 px frente a 160 px de minimapa; 800x600/1024x600: 420 px. En ventanas muy pequeñas se omite si no queda espacio; no se alteran los presets de resolución. No es un plano de interiores ni una visualización de calles/texturas detallada. No hay nuevas colisiones ni cambios de formato.

### Validación de ronda 26

city_map x86-64, i686/x87 y ASan/UBSan x86-64 aprobada: **180 distribuciones**, dimensiones objetivo y extremas, contención/reservas de viewport, apertura exterior, cierre idempotente, selección mientras abierto, pausa previa y pérdida de foco. Simulación de clima/metro congelada mientras la pausa del plano está activa. Navigation x86-64 (2.887 accesos) aprobada; sintaxis main ambas arquitecturas sin warnings. 25 suites registradas; no toda la batería ejecutada.

Preparado **--prueba-plano** (30 fotogramas): teclas O/G/K/U/P/Tab/H/Retroceso, reinicio, guardar/cargar y foco con aserciones. tools/smoke.py --full lo incluye: pasa de 13 a 14 escenarios para el próximo binario compatible. Solo sintaxis Python comprobada: escenario gráfico **no ejecutado**; el ejecutable antiguo 0.19 no admite esta nueva prueba y debe usar su herramienta de ronda 19. Pendientes legibilidad, posiciones de etiquetas, render/estado GL, entradas reales, ratón, estabilidad del plano y validación acumulada 20–26. Sin promesas de rendimiento o hardware real. XDC y Drive intactos.

## Ronda 25: barrido geométrico y simplificación de rutas (solo fuentes)

Sin construir ejecutable 0.25. Último i686 probado: 0.19; último x86-64: 0.17. No incluyen rondas 20–25.

- Nueva comprobación de **cápsula contra huella convexa**: segmento del centro del jugador con radio 25 cm frente a cada caja/octágono de la geometría urbana. Revisa interiores de extremos, cruces de aristas y distancias mínimas entre segmentos. No depende de que una muestra puntual caiga sobre el obstáculo. Intermedios double, tangencias rechazadas conservadoramente y tolerancia numérica de 1e-9 m²; no es aritmética exacta ni garantía para geometría no soportada.
- Se conservan además muestras <=10 cm y posiciones intermedias X-antes-de-Z para compatibilidad con World::move. Usa descarte por cajas envolventes antes de comprobar volúmenes; no cambia colisiones del jugador ni edificios. El planificador sigue siendo exterior y plano, no resuelve escaleras/interiores/tráfico. La búsqueda puede fallar aunque exista un camino fuera de su grafo.
- Tras Dijkstra se intenta unir cada punto con el más lejano visible, suprimiendo puntos/rodeos solo cuando el nuevo tramo supera ambas comprobaciones. Conserva el destino. No aumenta longitud respecto a la ruta de grafo; no promete camino global óptimo ni igual elección entre arquitecturas. Campos rawPoints/rawLength permiten contrastar resultado con ruta original.
- Corrección del minimapa: al estar fuera de ruta (>4 m), dibuja el segmento planificado desde su ancla, **no una conexión desde el jugador al siguiente punto que podría atravesar edificios**. Permanece la posición del jugador y el aviso U para recalcular. Dentro del margen, la guía sigue siendo orientativa: movimiento manual, desviaciones y aproximación a puntos no son un piloto automático certificado.
- Sin nuevas teclas, dependencias, recursos o formato de guardado. Cálculo geométrico/simplificación solo al seleccionar o recalcular; no se añade búsqueda de colisiones al bucle gráfico. Coste/latencia en Atom sin medir.

### Validación de ronda 25

walk_clearance y pedestrian_route aprobadas x86-64, i686/x87 y ASan/UBSan x86-64. Barrido: **2.400 segmentos** contra cajas/octágonos comparados con hasta 2.049 muestras densas por caso, simetría, contacto tangente, segmentos degenerados/colineales, pared fina a radio cero y datos inválidos. El oráculo denso verifica que contactos muestreados no se pierdan; no constituye una demostración formal para todos los casos.

Regresión de rutas: 152 rutas en tres ciudades y casos de tamaño 2/12, desvío real, barrera cerrada, progreso, distancia, extremos inválidos; cada segmento recorrido con World::move <=8 cm. Simplificación no aumenta longitud y conserva destino/transitabilidad. En muestra de accesos más desvío: x86-64 elimina 285 puntos y 8,63 m de rodeos; i686 elimina 284 y 23,19 m. Diferencias de redondeo/elección de ruta; no se exige igualdad de rutas entre arquitecturas. Navigation x86-64 (2.887 accesos) aprobada. Sintaxis main x86-64/i686 sin warnings. 24 suites registradas; no se corrieron todas esta ronda.

Sin compilación o ejecución gráfica del juego: pendientes mapa fuera de ruta, simplificación/progresión de guía, latencia y validación integrada de rondas 20–25. Sin nuevas pruebas de hardware/sonido/FPS. XDC y Drive intactos.

## Ronda 24: rutas peatonales orientativas (solo fuentes)

Sin construir ejecutable 0.24. Último i686 probado: 0.19; último x86-64: 0.17. No incluyen rondas 20–24.

- **G/K** conservan selección de estación/acceso cercano y ahora calculan una ruta. **U** recalcula desde la posición actual; Retroceso elimina destino y ruta. Movimiento manual, sin piloto automático. K sigue eligiendo por distancia euclídea al acceso, no por longitud de ruta.
- Grafo de intersecciones y conexiones ortogonales a calles mediante proyecciones de origen/destino; Dijkstra obtiene el menor coste de ese grafo. Si el segmento directo está libre se usa directamente. No es el camino global más corto ni un navmesh universal: puede atravesar espacio libre de parcelas, parques y calzada, no solo aceras. No considera tráfico, alturas ni interiores.
- Segmentos muestreados cada **10 cm o menos** con el mismo radio de colisión de jugador (25 cm); comprueba también la posición intermedia X-antes-de-Z de su movimiento. Es verificación discreta, no prueba matemática de barrido continuo. Sin ruta válida detectada: aviso y cruz de destino, sin dibujar un segmento directo supuestamente transitable.
- Minimapa dibuja los segmentos restantes; panel indica distancia restante por puntos y rumbo hacia el siguiente. Avanza puntos a menos de 1 m; la llegada final conserva radio de interacción de 1,2 m. A más de 4 m del segmento actual, indica **fuera de ruta: pulsa U**. El segmento desde la posición real al próximo punto puede cruzar obstáculos al desviarse: seguir el aviso y recalcular, no interpretarlo como nueva ruta validada.
- Búsqueda solo al seleccionar o recalcular, nunca cada fotograma; actualización de puntos y suma de longitud restante sin consultas de colisión en el bucle gráfico. Memoria temporal acotada por tamaño 2..12. No se midió latencia de búsqueda en Atom y puede producir una pausa breve.
- Dentro de edificios se oculta, al salir conserva objetivo/ruta. Tras viajar, si queda desfasada, usar U. R/F9/cambio de ciudad y Retroceso limpian ruta. No se guarda ni cambia DXSAVE4/ajustes.cfg. H oculta el panel, Tab solo el mapa; pausa impide seleccionar/recalcular/progresar.

### Validación de ronda 24

Nueva suite pedestrian_route x86-64, i686/x87 y ASan/UBSan x86-64 aprobada: **152 rutas** de estaciones/accesos en tres ciudades; ningún fallo de búsqueda en esa muestra. Cada segmento se valida y se recorre con World::move en pasos <=8 cm; longitud, final, avance de puntos y desvío comprobados. Además rutas en tamaños 2 y 12, desvío real alrededor de edificio, barrera completa con extremos transitables que devuelve sin ruta, objetivo bloqueado, mundo exterior y NaN. No demuestra alcanzabilidad de todos los accesos. Regresión navigation x86-64 (2.887 accesos) aprobada. Main -fsyntax-only x86-64/i686 sin warnings. 23 suites registradas; no todas ejecutadas esta ronda.

Pendiente de integración gráfica: selección/recalcular/pausa, progresión real, líneas del mapa y panel, llegada a accesos, entrada/salida/viaje/R/F9 y coste de búsqueda en hardware. Las rondas 20–24 siguen sin ejecución completa del juego. XDC y Drive intactos.

## Ronda 23: señalización horizontal urbana (solo fuentes)

Sin construir ejecutable 0.23. Último i686 probado: 0.19; último x86-64: 0.17. No incluyen rondas 20–23.

- Ejes discontinuos amarillos, líneas de borde claras, pasos de peatones a ambos extremos de los tramos y líneas de detención en carriles opuestos. Se orientan para ambas direcciones de la cuadrícula de calles de 16 m/intervalos de 60 m. Tratamiento nativo inicial, no afirmación de reproducción exacta de la señalización del XDC.
- Cruces centrales despejados y pintura recortada al perímetro del mundo. Los pasos son marcas visuales; no hay semáforos, vehículos, prioridad simulada, rutas de peatones ni nuevas colisiones. Las líneas de detención siguen una distribución de circulación por la derecha, sin modificar la física del jugador.
- Cada rectángulo usa una sola cara de dos triángulos, no cajas. Altura -0,014 m, por encima de las dos bandas de asfalto (-0,03/-0,02 m) y por debajo de aceras (-0,01 m). Sin texturas, transparencias o dependencias nuevas. Separación geométrica comprobada; falta confirmar ausencia de parpadeo a distancia en GPU real.
- Grupos por tramo integrados en el descarte de sectores existente, sin regeneración por fotograma. La ciudad estándar añade **84 grupos, 1.572 quads, 3.144 triángulos y 226.368 bytes de vértices** (unos 221 KiB). Son máximos generados, no necesariamente enviados cada fotograma. Ambas calidades muestran las marcas; no se han medido FPS ni tiempo de generación nuevos en Atom. F4 añade contador de superficies de pintura vial.

### Validación de ronda 23

Suite road_markings x86-64, i686/x87 y ASan/UBSan x86-64 aprobada: **28.028 superficies** para tamaños 2..12, límites, dimensiones positivas, ausencia de duplicados y solapes dentro de grupos, tipos, triángulos orientados hacia arriba, contención en esfera de descarte, altura/color y presupuesto estándar. Comprobados solapes entre grupos en ciudad estándar. Muestras sobre calzada transitables en tres semillas; se excluye del chequeo de paso del jugador la franja exterior menor que su radio, aunque sí se valida el recorte de pintura al mundo. Regresión navigation (2.887 accesos) y world (250 semillas) x86-64 aprobadas. Sintaxis main x86-64/i686 limpia. 22 suites registradas; no se ejecutaron todas esta ronda.

Pendiente de ejecución gráfica: contraste día/noche y clima, estabilidad de profundidad a distancia, extremos del mundo, descarte sin desapariciones y rendimiento real. También siguen pendientes las integraciones de ajustes/navegación/audio de rondas 20–22. No se compiló ni ejecutó el juego 0.23. XDC y Drive intactos.

## Ronda 22: ambiente sonoro de metro (solo fuentes)

Sin construir ejecutable 0.22. Último i686 probado: 0.19; último x86-64: 0.17. No incluyen funciones de rondas 20–22.

- Ventilación procedural en el acceso subterráneo: intensidad proporcional a profundidad entre vestíbulo y suelo (-2,4 m), independiente de lluvia/viento exteriores. Las otras salas mantienen su comportamiento previo.
- Rodadura durante el traslado: motor grave, ruido filtrado y juntas rítmicas. Velocidad sonora con rampa de arranque/frenado de hasta dos segundos (20 % de duración en viajes cortos). Es una envolvente de sonido, no simulación física del tren ni cambio de duración/ruta. No añade tren 3D, túneles ni audio espacial.
- Aviso de llegada de dos tonos cortos, un solo evento por llegada. Contador serial evita repetición entre callbacks; pausa/silencio descartan avisos en lugar de acumularlos. No suena al cargar una partida ni al seleccionar destino. Solo se sintetiza en interior; las llegadas del juego suceden en el metro.
- Intensidades ambientales suavizadas para entrada/salida/transición. P detiene audio inmediatamente como antes, N silencia y F7/F8 cambian volumen global, respetando ajustes de ronda 20. Viajar no genera pasos. La rodadura cae al llegar, mientras permanece la ventilación.
- Núcleo mono 22050 Hz S16, sin grabaciones ni ficheros adicionales. Osciladores triangulares sin trigonometría, reserva de memoria, archivos o bloqueos en callback. El hilo principal entrega instantánea de controles bajo el bloqueo SDL existente. El bloque de ambiente nuevo se omite cuando sus ganancias son despreciables; no se han medido costes ni FPS en Atom.

### Validación de ronda 22

Nueva suite metro_audio y regresión audio aprobadas en x86-64, i686/x87 y ASan/UBSan x86-64. Comprueban profundidad, rampa de arranque/frenado, llegada, ambiente exterior excluido, límites PCM, NaN, desvanecimiento, pausa/silencio/volumen y equivalencia muestra a muestra entre bloques dentro de cada arquitectura. Aviso único, nuevo evento, cambio de serial y descarte en pausa/silencio comprobados. Regresión metro x86-64 (12 rutas) aprobada. Main -fsyntax-only x86-64/i686 limpio. 21 suites registradas; no toda la batería ejecutada esta ronda.

Sin enlace/ejecución gráfica, dispositivo real ni escucha de esta mezcla. Pendiente revisar balance, timbre, clics perceptibles y latencia, además de integración en viajes/pausa/F9/salida y perfiles/navegación de rondas anteriores. No se garantiza realismo ferroviario, calidad sonora o rendimiento sobre EM250 con pruebas numéricas. XDC y Drive intactos.

## Ronda 21: orientación a estaciones y accesos (solo fuentes)

Sin construir ejecutable 0.21. Último i686 probado: 0.19; último x86-64: 0.17. Estos binarios no incluyen navegación ni perfil de ajustes.

- **G**, desde el exterior y sin pausa: recorre Centro Norte, Centro Sur, Terminal Norte y Terminal Sur. **K** fija el acceso de edificio más cercano a la posición actual (distancia euclídea, no distancia a su centro). **Retroceso/Borrar** quita la guía. Sin nuevas dependencias ni recursos.
- Panel exterior: nombre, metros en línea recta redondeados hacia arriba, izquierda/derecha/frente/detrás según el ángulo de cámara. A menos de 1,2 m indica llegada y E para acceder, igual que el radio de interacción. No accede ni mueve al jugador automáticamente.
- Minimapa: línea turquesa hacia el destino y cruz en el punto objetivo, manteniendo marcas de estación y orientación del jugador. El panel se sitúa bajo métricas para no tapar el minimapa. Tab oculta el mapa pero no la guía textual; H oculta temporalmente el panel de guía mientras muestra ayuda.
- Es una **guía directa, no un buscador de caminos**: no evita edificios ni calcula rutas peatonales, no promete accesibilidad por el segmento dibujado. No existe plano navegable de interiores. Dentro se oculta; al salir vuelve el objetivo exterior, incluso si se ha viajado a otra estación. R y cargar una partida limpian el objetivo, pues la ciudad puede cambiar. No se persiste en ajustes ni en DXSAVE4.
- La búsqueda de accesos ocurre solo al pulsar K; no recorre edificios por fotograma. La lectura de guía y su dibujo son de coste constante por fotograma. No se han medido FPS nuevos en hardware real.

### Validación de ronda 21

Nueva suite navigation x86-64, i686/x87 y ASan/UBSan: nueve ciudades (tres semillas × tamaños 2,6,12), **2.887 accesos** seleccionados y comprobados con interacción; mínimo euclídeo desde origen; ciclo de estaciones; limpieza y mundo vacío; rumbos cardinales, vueltas completas, umbral de llegada y rechazo de NaN/infinito. Regresión metro (12 rutas) y settings (72 combinaciones) x86-64 aprobadas. Main analizado con -fsyntax-only en ambas arquitecturas, sin warnings. 20 suites registradas; no toda la batería ejecutada esta ronda.

Sin enlace ni ejecución del juego: panel, marcas del mapa y teclas quedan pendientes de comprobación gráfica, junto con el arranque de ajustes de ronda 20. No confundir pruebas de lógica con validación visual. En el próximo hito, probar tamaños 640x480/800x600/1024x600, Tab/H/F3, entrada/salida, viaje, pausa y R/F9, con XDG_DATA_HOME aislado.

## Ronda 20: ajustes persistentes y arranque de recuperación (solo fuentes)

**Sin construir ejecutable 0.20.** Último i686 probado: 0.19; último x86-64: 0.17. No contienen los ajustes nuevos. Se ha analizado sintaxis de main en ambas arquitecturas sin generar binario; ventana/audio/perfil requieren ejecución en el siguiente hito.

- `ajustes.cfg` separado de `partida.dxsave`, en el mismo SDL_GetPrefPath (habitualmente `~/.local/share/DeltaXplorer/Linux/`). Formato limitado DXCFG2: resolución predefinida, calidad, volumen entero 0..100, silencio, minimapa y sensibilidad ratón 0,01..1,0°/px. Lee DXCFG1 previo usando el valor por defecto 0,12 y lo convierte al siguiente guardado. Sin semilla, posiciones, clima ni estado de viaje. DXSAVE4 no cambia.
- Lectura **antes de crear ventana/abrir audio**, para aplicar tamaño y volumen de arranque. Resoluciones admitidas: 640x480, 800x600 y 1024x600. Se conserva el último preset elegido, no el tamaño arbitrario de un arrastre de ventana; pantalla completa y captura de ratón no se restauran automáticamente.
- Guardado en salida normal si falta el archivo o cambiaron ajustes; no escribe por fotograma. **F10** guarda explícitamente, también estando en un trayecto porque no es la partida. Escritura temporal + rename: validación antes de tocar el archivo previo; no garantiza fsync ante corte eléctrico ni coordinación entre instancias simultáneas.
- Un archivo inexistente es normal. Archivo ilegible, desconocido, fuera de rango, truncado, con datos sobrantes o >256 bytes: aviso y valores seguros; se desactiva autoscritura para conservarlo. F10 permite sustituirlo explícitamente si el destino es escribible.
- **`--sin-ajustes`** no lee ni escribe `ajustes.cfg`, ni permite F10. Inicia los valores de perfil por defecto más opciones explícitas. No impide guardar partidas, diagnósticos o viajar. `--sin-audio` sigue siendo de sesión y no se convierte en preferencia persistente.
- Precedencia de arranque: defaults < archivo válido < `--resolucion`, `--calidad`, `--volumen`. Los valores efectivos se pueden guardar al salir, incluidas esas opciones; para probar sin persistir, usar --sin-ajustes. Se mantiene la semántica anterior de F9/--cargar: calidad y minimapa de la partida restaurada prevalecen después; volumen/resolución no pertenecen a la partida.
- Aviso de silencio restaurado, ayuda con F10 y diagnóstico con perfil/resolución/volumen/ruta. Si falla la escritura, se informa y no se aborta la salida del juego. Salidas por error no realizan autoguardado de perfil.

### Pruebas realizadas

Suite `settings` x86-64 e i686/x87: 72 roundtrips, archivo ausente sin modificar salida, corrupción/sobretamaño, ocho combinaciones de prioridad CLI, límites y conservación del archivo previo ante validación fallida. Temporales eliminados tras escritura exitosa. ASan/UBSan x86-64 aprobados. Main `-fsyntax-only` x86-64/i686 sin warnings.

19 suites registradas; esta ronda solo ejecuta settings y su variante sanitizada, no la batería completa. No enlace ni ejecución gráfica 0.20. Pendiente: reinicio real entre procesos, prioridad CLI y F9 en aplicación, F10, corrupción conservada, --sin-ajustes sin cambios en archivo, resolución/volumen iniciales y regresión de pruebas con datos aislados. El wrapper smoke ya usa XDG_DATA_HOME temporal por escenario; las pruebas manuales también deben aislarlo.

## Ronda 19: viajes integrados y binario i686

Compilación i686 solicitada expresamente: se entrega **ELF32 EM_386** construido con `-m32 -march=i686 -mfpmath=387`, enlazado en Debian 13. Intérprete `/lib/ld-linux.so.2`; símbolos observados GLIBC_2.38 y GLIBCXX_3.4.32. No es un paquete Void, ni musl, ni universal: falta prueba en EM250/Void real y sus bibliotecas. No reemplazar libc; si no es compatible, compilar localmente las fuentes. La entrega x86-64 anterior sigue siendo 0.17; no se construyó x86-64 0.19.

### Incorporado y cerrado en integración

- `--prueba-metro`: escenario de 440 fotogramas con dt simulado de 0,1 s. Baja por física real, elige Terminal Norte, embarca, comprueba que F5 no sustituya la partida, pausa, cancela con F9, vuelve a viajar, llega, guarda/carga en destino, sube, sale y vuelve a cargar desde la calle correcta.
- Integrado en `tools/smoke.py --full`: 13 escenarios gráficos. La vista del andén continúa siendo una sala compartida estática; **no se añade tren 3D, movimiento por túneles ni metro original completo**.
- Nombre de estación y aviso E al acercarse a un marcador exterior. HUD de viaje añade segundos restantes además del porcentaje. No cambia DXSAVE4 ni la distribución de la ciudad.
- `tools/package.py --binary --arch i686` construye solo i686, comprueba clase/máquina/endianness del ELF, añade arquitectura y símbolos observados a LEEME y crea binario + fuentes. Sin --binary continúa siendo solo fuentes. `--binary --arch x86_64` conserva la opción anterior.
- `make i686` ahora depende de un objetivo de archivo real y de todos los headers: invocaciones posteriores sin cambios no vuelven a compilar. Comprobado después de la construcción.

### Validación realizada

- **18 suites de lógica ejecutadas de nuevo y aprobadas en i686/x87**. Caché usada para evitar recompilar suites inalteradas, pero con --force-run se volvieron a ejecutar todas.
- **13 escenarios gráficos i686 aprobados**: cinco climas, sala amueblada, integración acumulada, viaje, interfaz, altillo, subsuelo, audio no disponible y audio desactivado. GL1.4 Mesa/llvmpipe/Xvfb; audio dummy, sin escucha física. Viaje gráfico comprueba pausa/F5 bloqueado/F9/llegada/partida/salida. Vista temporal del HUD durante traslado revisada y captura retirada al entregar.
- Sanitizadores x86-64 metro/save/audio conservan aprobación para sus dependencias sin cambios. No prueba auditiva ni medición de latencia/FPS del Atom.
- Binario i686: clase/máquina e intérprete revisados con readelf, dependencias de símbolos con objdump. El paquete final se extrajo y aprobó también los 13 escenarios de la misma matriz.

Para empaquetar explícitamente en un hito:

```sh
python3 tools/package.py --binary --arch i686
python3 tools/smoke.py --binary ./delta-xplorer-i686 --full
```

Pendiente principal: ejecución física en Void/EM250, escucha real, perfilar memoria/FPS, más contenido y paridad urbana, tren visible/túneles/estaciones completas. La versión 0.19 no los da por resueltos.

## Ronda 18: primeros viajes entre accesos de metro (solo fuentes)

**No se ha generado ejecutable 0.18.** Último binario validado 0.17, sin viajes. Se hizo análisis sintáctico de main en ambas arquitecturas, no compilación/enlace del juego. Los viajes requieren prueba gráfica en el siguiente hito.

- Cuatro estaciones lógicas: Centro Norte/Sur conservan los accesos `(0,-12)` / `(0,12)`; Terminal Norte/Sur se colocan sobre una calle en extremos interiores de la ciudad. En el tamaño estándar son `(0,-168)` / `(0,168)`. Marcadores violetas exteriores y minimapa actualizados.
- Entra por un marcador, baja al andén, **J** cambia destino y **E junto a la marca violeta central** inicia el viaje, con apoyo en el suelo. Las 12 rutas dirigidas conectan todos los accesos. Duración simulada: seis segundos más distancia directa/18 m/s. No son horarios ni recorridos por vías.
- Traslado temporizado con progreso: permanece la vista de la sala y se bloquea desplazamiento/salto; se puede mirar alrededor. P congela trayecto/clima/audio. Al llegar, la salida del vestíbulo lleva a las coordenadas de la estación destino, no a la entrada original.
- **Alcance deliberadamente parcial:** sala geométrica compartida, sin tren 3D, túneles caminables, animación de desplazamiento, mapa de líneas, horarios, tráfico ferroviario ni audio de tren. Es transporte entre accesos reales de la ciudad, no metro completo equivalente al original.
- F5 durante trayecto se rechaza antes de escribir. Al llegar se guarda posición/estación a través del retorno exterior de `Visit`, sin ampliar DXSAVE4. F9 carga la partida anterior y cancela cualquier traslado; R reinicia ciudad y servicio. Elegir destino es estado de sesión, no persistente. `--sala 4` y partidas antiguas de subsuelo sin estación reconocible asumen Centro Norte para viajes; si no viajan conservan su retorno anterior.
- Los dos accesos y geometría física anteriores no cambian. Se añade una marca de suelo no bloqueante en el andén. Los terminales nuevos no añaden obstáculos de colisión a las calles. Estación/progreso en HUD y F4.

### Validación realizada

Suite nueva `metro`: las 12 rutas con portal, descenso físico, selección/embarque, bloqueo de cambio de destino en marcha, pausa, llegada única, persistencia al llegar, ascenso y retorno exterior correcto. Dos terminales nuevas libres de edificios en tamaños 2..12. Datos de entrada temporales inválidos rechazados.

x86-64: metro/subway/save/interior/furnishing/physics aprobadas. i686/x87: metro/subway/save aprobadas. ASan/UBSan: metro/save aprobadas. Main pasa `-fsyntax-only` en ambas arquitecturas sin warnings; **no es prueba de enlace ni ejecución gráfica**. 18 suites registradas, no batería completa esta ronda.

Pendiente del próximo hito: J/E con teclado, visibilidad de marca/terminales/HUD, bloqueo real de F5 en viaje, cancelación F9, llegada/salida y regresión gráfica de los cuatro accesos junto a clima/audio. No se ha compilado ni empaquetado binario nuevo; `tools/package.py` sigue generando solo fuentes por defecto.

## Ronda 17: hito de integración 0.11–0.16

Se realiza una compilación conjunta en este hito, **no se vuelve a compilar por cada versión**. Se restauraron dependencias SDL2/GL/multilib/Xvfb del entorno Debian y se construyó x86-64 e i686/x87 con advertencias habilitadas. Se entrega binario x86-64 actualizado y fuentes. El objetivo sigue siendo Void i686/Atom, no validado físicamente.

### Implementación del banco de integración

- `--prueba-integracion`: 160 fotogramas, paso simulado fijo de 0,1 s. Recorre cambios/interrupción de clima, B, pausa/reanudación, F5/F9 durante transición, volumen/silencio, calidad/minimapa, entrada/salida/carga de sala 5 y desplazamiento real con pasos. Empieza mirando una torre si la semilla tiene alguna.
- Comprueba que la pausa no avance clima, restaura mezcla/hora climática/objetivo, verifica variante de sala y retorno, y exige muestras/callbacks/pasos si se abrió audio. Datos de prueba sobrescriben la ranura: **usar XDG_DATA_HOME temporal** o el wrapper de abajo.
- Contadores PCM y callback en motor; leídos con dispositivo pausado al terminar. Al salir normalmente, se pausa/cierra audio explícitamente antes de destruir el motor. Rutas de error siguen cerrando vía SDL_Quit.
- `tools/smoke.py`: nunca compila, usa una sola sesión Xvfb, Mesa software GL1.4, audio dummy y carpetas de usuario temporales aisladas. Modo completo: 12 escenarios, incluidos cinco climas, sala 5, integración, interfaz, altillo, subsuelo, driver inválido y --sin-audio. Comprueba retorno correcto, ausencia de error GL y ejecución efectiva del callback/pasos en escenario integrado.

```sh
python3 tools/check.py                  # lógica incremental
python3 tools/check.py --i686
# Solo cuando toque un hito explícito:
make all i686
python3 tools/smoke.py --binary ./delta-xplorer --full
python3 tools/smoke.py --binary ./delta-xplorer-i686 --full
python3 tools/package.py --binary       # por defecto sin --binary sigue siendo solo fuentes
```

### Validación realizada en este hito

- Las 17 suites de lógica se ejecutaron y aprobaron en x86-64 y en i686/x87. Tras añadir instrumentación de audio se repitió su suite en ambas; las restantes aprobaciones se reutilizaron por hashes de dependencias sin cambios.
- 12 escenarios gráficos completos aprobados por arquitectura: 24 ejecuciones finales, GL1.4 Mesa software. Audio no disponible no impide arrancar y --sin-audio evita intentarlo. Prueba integrada verificó callback y al menos un paso en ambos binarios.
- ASan/UBSan: audio/octagon/save aprobados. Se revisaron capturas temporales de sala amueblada y torre/minimapa; se eliminarán tras entregar. No es una revisión visual exhaustiva de todas las semillas/climas.
- Habana i686: ciudad 25004 triángulos / 1800288 bytes, luces 8294 triángulos; ciudad+luces 2397456 bytes de vértices. Cinco salas juntas 709416 bytes de vértices. En x86-64 hay pequeñas diferencias decorativas por umbrales float documentadas anteriormente. No es RAM total, FPS del Atom ni benchmark comparativo.
- El binario Debian x86-64 usa símbolos GLIBC_2.38 / GLIBCXX_3.4.32: no universal, no musl/Void32. Compilar localmente para el objetivo; nunca sustituir libc para ejecutarlo.

**Pendiente real:** escucha de audio con dispositivo físico, latencia/calidad/niveles, y EM250/Void con GPU/controlador reales, memoria y FPS. Audio dummy solo valida ejecución del motor/SDL, no salida audible ni hardware. Se mantiene port parcial, no paridad completa con el original ni metro con trenes.

## Ronda 16: torre octogonal y huella compartida (solo fuentes)

**Sin compilar el juego.** Último binario probado 0.10. Validación gráfica/audio/i686 de 0.11–0.16 pendiente para el próximo hito.

- Forma 3: prisma regular de ocho lados con radio `min(ancho,fondo) * 0,49`, orientación y tapa según `Builder.prism/disc` originales. Malla de 24 triángulos: 16 laterales y ocho de cubierta, sin fondo enterrado. Sombreado plano de facetas, sin texturas ni ventanas nocturnas para esta forma (la cláusula original tampoco llama a `litGrid`). No es la fachada texturizada original.
- Primitiva compartida: vértices de huella para dibujo, círculo/polígono en colisiones, altura de cubierta para precipitación y triangulación del minimapa. Consulta de colisión contra segmentos, no contra la caja envolvente. Caja e índice espacial siguen sirviendo de filtro rápido. El extractor de superficies rectangulares rechaza prismas para evitar dibujarlos accidentalmente como cajas.
- Portales/pasarelas ajustados al extremo real de la torre sobre el eje de acceso. Queda a 0,65 m del borde; en esta orientación el eje termina en un vértice de la huella.
- Selección conservadora: solo edificios que antes eran forma 0, altura >=25,6 m, lado mínimo >=5 m y hash independiente par. L/U/retranqueos y parcelas/alturas/RNG/orden no cambian. La huella nueva queda inscrita en el rectángulo anterior: no añade obstáculos donde antes había espacio exterior libre. Esto conserva posiciones exteriores válidas anteriores por construcción; puede liberar esquinas.
- **No reproduce la selección/probabilidades originales.** El original usa una caja aproximada de colisión para la torre (`0,8 * ancho/fondo`); aquí se usa el octágono visible. Es una diferencia intencional de implementación, no paridad exacta de físicas.
- DXSAVE4 y cinco salas sin cambios. Diagnóstico añade conteo de torres octogonales. El minimapa usa triángulos de la huella real, sin asignaciones dinámicas nuevas por fotograma para construir polígonos.

### Validación realizada

`reference_octagon.cjs` ejecuta las funciones prism/disc y cláusula form===3 del JS real y genera fixtures incluidos en fuentes: tres mallas / 216 vértices. Tests verifican posiciones, orientación exterior, área analítica, proximidad a ocho caras, cubiertas y rechazo del camino de cajas. En 30 ciudades: 74 torres y 7400 muestras de compatibilidad exterior. Arquitectura conserva accesos de 100 ciudades; mundo audita 250 semillas.

x86-64: octagon/architecture/architecture_reference/surfaces/world/spatial/interior/save/furnishing aprobados, sin avisos de compilador. ASan/UBSan octagon/spatial/save aprobados. 17 suites registradas, no batería completa en esta ronda. No compilación del ejecutable del juego, gráficos ni i686. Orientación visible/minimapa, marcadores, lluvia en bordes y rendimiento en Atom pendientes.

Los fixtures ya van en el paquete y no requieren Node ni web para ejecutar los tests. Regenerarlos sí necesita Node y el proyecto web hermano. No cambia el XDC.

## Ronda 15: quinta sala con modelos originales integrados (solo fuentes)

**Sin recompilar el juego.** Próximo hito debe validar la integración acumulada 0.11–0.15 en gráficos/audio y x86-64/i686. Último binario probado: 0.10; no contiene esta sala.

- Quinta sala, entrada de prueba `--sala 5`, con cama y sofá Kenney, planta Quaternius y lámpara de pie Kenney: los mismos modelos ya integrados en web, sin buscar sustitutos. Cuatro licencias CC0 copiadas con sus enlaces de procedencia. No modifica web/XDC ni los modelos pendientes de banco/jardinera.
- Exportación DXM de 713 triángulos en total y 51368 bytes adicionales de archivos. Dimensiones y sombreado estático derivados de los wrappers web. Colores/materiales planos, sin texturas PBR. Lámpara decorativa, sin emisión ni luz proyectada.
- Distribución independiente con pasillo central y cuatro proxies AABB conservadores compartiendo posición/dimensiones con el dibujo; no se puede atravesar el mobiliario a nivel del suelo. Hojas, brazos y huecos también quedan dentro del proxy: no es colisión poligonal exacta ni interacción de sentarse/dormir.
- Uno de cada siete edificios (índices 6, 13, 20, ...) abre la nueva sala. Los demás conservan `i % 3`. Los dos accesos subterráneos y las cuatro salas anteriores no cambian. Sigue siendo una sala separada por portal, no distribución continua dentro del edificio.
- Guardado admite variante interna 4 (sala 5), manteniendo estructura DXSAVE4; una partida antigua que ya esté dentro de una sala conserva su variante/layout al cargar. Al volver a entrar desde fuera, los edificios seleccionados abren la nueva sala. Lectura V1/V2/V3 sigue disponible. **Versiones anteriores que no conocen la variante 4 la rechazan**: conservar copia de partidas antes de probar futuros binarios.
- Conteo de salas centralizado para carga/arrays/diagnóstico, sin suma fija de cuatro salas. Se precargan cinco salas: hay coste residente adicional pendiente de medir, aunque solo se dibuja la sala activa.
- Exportador `--check` compara DXM/licencias contra fuentes web sin escribir; exportación normal regenera seis modelos. La cache de tests ahora incluye recursos declarados en `tests/resources.json` y el propio runner: modificar/restaurar un modelo o licencia invalida su suite. No se necesita el proyecto web para ejecutar ni compilar el nativo.

### Validación realizada

x86-64: furnishing/interior/save/physics/subway aprobadas. Sanitizadores furnishing/save aprobados. Sala 5: mallas contenidas en proxies, 713 triángulos, licencias presentes, pasillo de ida/vuelta, guardado/carga y rechazo de posición dentro de mueble. 272 accesos amueblados comprobados en diez ciudades; suite interior conserva pruebas de portales de 30 ciudades. DXM/licencias reproducidos exactamente y mesa/silla idénticas al paquete 0.10. Cambio/restauración de licencia invalida cache, comprobado.

16 suites registradas; no se han ejecutado todas en esta ronda. No compilación del juego, gráficos ni i686. Revisión visual de orientación/colores/proporciones, prueba de nueva sala con clima/audio/partidas y coste residente pendientes.

## Ronda 14: audio procedural ligero (solo fuentes)

**Juego sin recompilar.** Integración SDL, escucha real y x86-64/i686 pendientes para el próximo hito. Último binario validado 0.10, sin estos cambios.

- Motor mono PCM signed 16-bit a 22050 Hz, búfer solicitado de 512 muestras, dentro del SDL2 ya existente. Viento/lluvia sintéticos y pasos: sin grabaciones, descargas, codecs ni licencias de terceros nuevas. No reproduce los sonidos originales del XDC ni añade música, trenes, truenos o sonido posicional.
- Mezcla ambiental sigue las proporciones meteorológicas, incluidas transiciones interrumpidas. Las salas silencian viento/lluvia pero mantienen pasos. No hay refugios/acústica exterior ni atenuación por tejados para el audio: la máscara visual de precipitación y el ambiente son sistemas separados.
- Pasos según distancia efectivamente recorrida y tiempo del fotograma: no por pulsar WASD contra un muro. Solo con apoyo en el suelo; en interiores dependen de `grounded`. Cadencia mayor al correr. Tono genérico, sin clasificar material de superficie, sin reverberación y sin sonido de salto/aterrizaje.
- **N** silencia/reactiva; **F7/F8** bajan/suben volumen en diez puntos porcentuales. Volumen inicial 35 %. `--volumen 0..100` configura inicio. `--sin-audio` evita inicializar/abrir audio durante toda la sesión. Sin dispositivo, el juego continúa con aviso, sin intentar reabrir por fotograma.
- Pausa o pérdida de foco (que pausa el juego) producen silencio. Al reanudar se restablece ganancia progresivamente. Volumen/silencio son de sesión, no modifican DXSAVE4 ni se persisten. Ajustes de volumen no deshacen el silencio de N.
- Callback sin asignaciones, archivos, llamadas de red, bloqueos propios ni funciones trigonométricas por muestra. Sintetiza ruido filtrado y un pulso de paso con envolvente; limita muestras a 80 % del rango PCM. Esto **no garantiza nivel acústico seguro**, que depende también del sistema/altavoces; comenzar con volumen bajo.
- El hilo principal copia parámetros bajo `SDL_LockAudioDevice`; el callback no lee mundo/partida ni consume RNG urbano. El motor vive hasta después de `SDL_Quit`, que detiene/cierra dispositivos antes de salir del ámbito. No leer contadores internos del motor desde el hilo principal sin sincronización.
- Diagnóstico/ayuda añaden disponibilidad, silencio y volumen. El presupuesto real de CPU/latencia aún no se ha medido en Atom.

### Pruebas realizadas

Suite `audio` x86-64 normal y ASan/UBSan: silencio/mute/pausa, ambiente interior, pasos caminando/corriendo, parada, apoyo al suelo, PCM acotado, entradas no finitas y mezcla climática. 66150 muestras renderizadas juntas coinciden exactamente con las mismas muestras por bloques de 317. Suite de clima/guardado reutilizada de cache válida. Quince suites registradas; **solo la nueva suite se ejecutó esta ronda**.

No se compiló el juego ni se abrió dispositivo SDL. Pendiente: sintaxis/enlace, escuchar calidad/niveles, verificar cierre y concurrencia SDL, ausencia de dispositivo, `--sin-audio`, N/F7/F8, pausa/foco, interiores, pasos contra muro/en aire y rendimiento real. Las rondas 11–14 necesitan ese hito de integración conjunto.

## Ronda 13: consultas espaciales y cubiertas (solo fuentes)

**Estimación global del port: 40–45 %.** Estimación orientativa del alcance, no cociente automático de funciones ni porcentaje validado en hardware. Base nativa, ciudad parcial, interiores/física/guardado/UI y clima en fuentes avanzados. Faltan paridad urbana y de contenido, metro real, audio, relieve/río, modelos/interiores y validación/optimización en Void i686/Atom. Las rondas 11–13 aún requieren validación gráfica; no se consideran cerradas a ese nivel.

- Índice de colisión derivado en celdas de 30 m. Cada huella se registra con margen de 0,26 m para consultas de hasta 0,25 m de radio. Consultas habituales sin asignaciones temporales: comprueban solo candidatos de la celda. Radios mayores, índice ausente, límite o cantidad de edificios cambiados usan barrido completo. Copias de World conservan índices por valor, no punteros hacia otro mundo.
- Generación y reconstrucción de geometría reconstruyen el índice. **Si se editan a mano edificios ya generados, llamar `rebuildGeometry()`**; no detecta cambios de coordenadas con la misma cantidad de edificios. Para huellas de prueba con geometría asignada a mano, llamar `rebuildCollisionIndex()` tras cambiar las huellas. `blockedLinear` mantiene referencia de barrido para tests.
- Consultas `coverHeight`/`aboveCover` usan los mismos volúmenes que colisión/dibujo. El render de precipitación descarta bases de partículas bajo la cubierta más alta o a menos de 3 cm del suelo. Respeta patios U/L y distintas alturas de retranqueos. No cambia RNG, edificios, partidas ni siluetas urbanas.
- Esto es una máscara vertical simplificada, **no** simulación de agua ni trazado de gotas oblicuas: cerca del borde de tejado puede ocultar toda una gota aunque parte del segmento quede arriba. No existen porches/puentes nuevos, salpicaduras, acumulación ni viento con colisión.
- Coordenadas/radios de consulta no finitos y radios negativos se rechazan de forma conservadora. Radio cero ahora comprueba interior estricto de la huella, en lugar de devolver libre siempre. El jugador sigue usando radio 0,25 m.
- F4/consola añaden celdas y partículas dibujadas/ocultas en el último fotograma. Los triángulos de escena siguen sin contar líneas/puntos meteorológicos.

### Validación y coste

Suite nueva `spatial`: 391904 consultas equivalentes al barrido, 2000 movimientos exactamente iguales, cubiertas/patios/retranqueos, límites de celdas, copias y fallback. 30 ciudades; en 60000 consultas muestreadas: 127651 edificios candidatos frente a 11488000 del barrido completo (promedio 2,13 frente a 191,47). Es trabajo candidato, no tests exactos ejecutados ni medición de FPS/Atom. El índice añade memoria y coste de construcción no medidos aún en hardware objetivo.

Pruebas x86-64 ejecutadas de spatial/world/architecture/surfaces/interior/save; weather reutilizada de cache aprobada. ASan/UBSan de spatial y save aprobados. Catorce suites registradas, no catorce ejecutadas en esta ronda. **Sin compilar el juego, sin pruebas gráficas ni i686.** Último binario validado: 0.10. DXSAVE4 no cambia respecto a 0.12.

## Ronda 12: clima persistente, automático y transiciones (solo fuentes)

No se ha compilado el juego. Último binario validado gráficamente: **0.10**, sin clima. Continúa pendiente la integración gráfica de 0.11/0.12 y validación i686 en el próximo hito de compilación.

- **B** activa/detiene clima automático; inicio con `--clima-auto`. Cada 90 segundos de simulación activa se selecciona otro modo, sin repetir inmediatamente el actual. La secuencia depende de la semilla y de un contador separado, sin consumir RNG urbano. B reinicia el contador de espera; V selecciona manualmente el siguiente modo y desactiva automatismo.
- Transiciones de cuatro segundos con interpolación suave de visibilidad, ambiente y cantidad de partículas. La mezcla de modos se conserva si V interrumpe una transición; lluvia y nieve pueden coexistir temporalmente. Se mantienen presupuestos globales: hasta 100 partículas en baja / 240 en media, también durante mezclas. No es interpolación física de gotas ni un fundido alpha.
- Pausa congela evolución y partículas. Dentro de salas sigue transcurriendo el tiempo meteorológico, pero sin efecto visual interior. Las esperas no dependen de la hora del día ni del tiempo real transcurrido con la aplicación cerrada.
- **DXSAVE4** conserva modo objetivo, automatismo, tiempo de partículas, espera, contador de secuencia, mezcla de origen y progreso de transición; F9 reanuda ese estado. V1/V2/V3 siguen siendo legibles: clima despejado/manual al cargarlas. Solo F5 escribe V4. **Binarios antiguos no leen V4**: conservar copia de la partida antes de probar una versión nueva si se necesita volver a 0.10.
- Validación de rangos, booleanos, secuencia de 32 bits, valores finitos y normalización de mezcla. Estado inválido no reemplaza la partida anterior. Guardado conserva escritura temporal + renombrado; no se añade garantía de fsync frente a corte eléctrico.
- Ayuda recorre su tamaño real: corrige lectura potencial fuera de límites introducida en 0.11 al cambiar la cantidad de líneas.

### Pruebas acotadas de esta ronda

`python3 tools/check.py weather save` y variante `--sanitize`, aprobadas en x86-64. Nuevos casos: interrupción continua de transición, 1000 cambios rápidos, 2000 cambios automáticos sin repetición inmediata, avance agrupado frente a pasos pequeños, conservación de transición al guardar/cargar, migración V1/V2/V3, estado inválido y archivos V4 truncados/sobrantes. Se mantienen 4800 muestras de partículas. La cache evita repetir suites sin cambios.

No se compiló el juego, no se reinstalaron dependencias y no se ejecutaron gráficos ni pruebas i686. Sintaxis/enlace de main, rendimiento real y revisión visual del clima continúan pendientes. No confundir pruebas unitarias aprobadas con validación completa de la aplicación.

## Ronda 11: clima ligero y flujo incremental (solo fuentes)

**No se ha compilado el juego ni creado binario 0.11.** El binario 0.10 sigue siendo el último validado gráficamente. Nueva política: fuentes por ronda, compilación completa únicamente cuando se solicite o en un hito acordado. Las pruebas unitarias sí construyen sus pequeños ejecutables, separados del juego.

### Clima de funciones fijas

V recorre Despejado → Lluvia → Nieve → Niebla → Tormenta. Inicio con `--clima despejado|lluvia|nieve|niebla|tormenta`. Cielo, ambiente, alcance de niebla y descarte se ajustan al modo. Partículas analíticas estables en coordenadas del mundo: sin asignaciones por fotograma, sin modificar RNG ni malla urbana. Lluvia mediante líneas, nieve mediante puntos opacos; sin texturas ni blending. Pausa congela el tiempo del efecto. No se dibuja precipitación ni se aplica el tinte meteorológico dentro de salas.

| Modo | Partículas baja / media |
|---|---:|
| Despejado / niebla | 0 / 0 |
| Lluvia | 80 / 180 |
| Nieve | 60 / 140 |
| Tormenta | 100 / 240 |

Clima manual y **solo de sesión**, no se guarda en DXSAVE3. No hay audio, rayos, reflejos, charcos, acumulación de nieve ni transiciones suaves. La tormenta es lluvia más rápida, viento y menor visibilidad. La prueba de profundidad oculta partículas detrás de la geometría visible, pero no existe simulación de techos/refugios en exteriores. No es paridad con todos los efectos del XDC.

### Flujo más rápido

```sh
python3 tools/check.py weather          # solo suite afectada
python3 tools/check.py weather          # reutiliza aprobación si no cambió nada
python3 tools/check.py weather --sanitize
python3 tools/check.py weather --i686   # requiere toolchain y cabeceras multilib
python3 tools/check.py                 # todas; recompila solo dependencias modificadas
python3 tools/check.py --force-run     # vuelve a ejecutar incluso las aprobadas
python3 tools/package.py               # únicamente fuentes, NO invoca make
python3 tools/package.py --binary      # compilación/binario explícitos, para hitos
```

`check.py` usa dependencias locales transitivas del compilador, versión del compilador, opciones y hashes de contenido; registra aprobación solo tras salida correcta. Cache local en `.cache/checks`, no incluida en entregas ni snapshots. Primera ejecución o cache eliminada requiere construir los tests solicitados. No sustituye regresión gráfica ni prueba real en hardware objetivo.

### Validación de esta ronda

Suite meteorológica x86-64 aprobada: cinco modos, parseo, presupuestos y 4800 muestras de partículas; ASan/UBSan sin incidencias. Reutilización de cache comprobada. Scripts Python comprobados sintácticamente. Se registra la suite 13 en Makefile; **no se han repetido las otras doce suites** porque no se alteró su lógica. Intentos i686 y análisis sintáctico del juego bloqueados por dependencias multilib/SDL2 de desarrollo ausentes en el entorno actual. No se instalaron ni se compiló el juego: integración gráfica y 32 bits pendientes para el próximo hito.

## Ronda 10: superficie exterior y coste geométrico

- Nuevo extractor de superficies de la unión de volúmenes: recorta paredes compartidas, fachadas tapadas y tejados bajo plantas superiores. No genera fondos enterrados de edificios. Mantiene patios, alturas y colisiones de la ronda anterior.
- Ventanas sobre paneles expuestos, con cuadrícula redistribuida por panel y límites de ocho filas/cinco columnas; sin ventanas detrás de alas ni dentro de retranqueos. Cornisas planas sobre bordes superiores de paneles, en lugar de cajas superpuestas. Detalle visual simplificado, no una réplica de fachadas originales.
- Diagnóstico F4 y consola: tiempo de generación de ciudad, paneles exteriores y bytes de vértices de ciudad más ventanas. No incluye capacidad reservada de vectores, salas, texturas ni RAM del proceso.
- Doce suites en 64/32 bits. Nueva suite: áreas analíticas, 100 uniones de cajas comparadas con ocupación de celdas independiente, 160 edificios y 32640 muestras de interior/exterior. Las coordenadas casi coincidentes de la referencia se agrupan a 0,0001 m para evitar celdas menores que la precisión float. Sanitizadores de superficies, arquitectura y guardado; regresiones gráficas i686 noche/interfaz/altillo/subsuelo.

### Comparación geométrica — Habana, i686/x87

| Métrica | 0.9 | 0.10 |
|---|---:|---:|
| Triángulos ciudad | 30012 | 25404 |
| Bytes vértices ciudad | 2160864 | 1829088 |
| Triángulos ventanas nocturnas | 10370 | 8566 |
| Bytes ciudad + ventanas | 2907504 | 2445840 |

En el paquete x86-64: 25366 triángulos de ciudad, 8542 de ventanas y 2441376 bytes combinados. Los umbrales float de colocación de ventanas producen pequeñas diferencias visuales entre x87 y x86-64; no se exige identidad de malla decorativa entre arquitecturas.

Reducción del 15,4 % de triángulos de ciudad y del 17,4 % de ventanas nocturnas. La redistribución visual de ventanas y sustitución de cornisas también contribuyen. No equivale a esa mejora de FPS. Extracción al generar la ciudad, no en cada fotograma. Sin validación real en EM250/Void. Torre octogonal, selección original completa, clima, audio y metro real continúan pendientes.

## Ronda 9: volúmenes y accesos

- Edificios en L, U y con retranqueos, además del bloque rectangular. Proporciones trasladadas de las cláusulas originales, con nueve referencias numéricas contra JavaScript. La selección usa un hash independiente: **no reproduce la distribución ni todas las excepciones originales**. Torre octogonal pendiente.
- Geometría de volúmenes en caché compartida por dibujo, colisiones y minimapa; los patios dejan de tratarse como bloques llenos. Portales anclados a paredes reales con margen para el radio del jugador y pasarela visual prolongada.
- Once suites de lógica en 64 y 32 bits/x87; barrido de accesos de 100 ciudades, nueve casos de referencia arquitectónica y sanitizadores de arquitectura/partidas. Regresiones gráficas i686: noche, interfaz, altillo y subsuelo en Mesa software OpenGL 1.4.
- Habana: 30012 triángulos / 2160864 bytes de vértices de ciudad; 10370 triángulos de ventanas nocturnas aparte. No es RAM total ni una medición de FPS. Aún existen caras internas y ventanas redundantes entre volúmenes: optimización pendiente.
- Binario de prueba x86-64 y fuentes actualizados; objetivo principal sigue siendo Void i686/Atom. Sin validación física en ese equipo. XDC sin cambios.

## Historial de la ronda 8

## Ronda 8: ciudad, día/noche y descarte de renderizado

- Fórmula de alturas del original trasladada a `city_style.hpp`: densidad radial, posibilidad de torre, cuantización a plantas de 3,20 m, factor de barrio y límites de familias histórica/deteriorada. 54 referencias numéricas generadas desde el JavaScript real. **No produce la misma ciudad completa:** usa el flujo RNG nativo, sin presupuestos, excepciones ni fachadas del original.
- Huellas, orden de edificios y accesos conservados. Se añaden paneles de ventanas y cornisa visual; son detalles nuevos simplificados, no las texturas ni arquitectura final del XDC. Ventanas limitadas a ocho filas/cinco columnas por cara para acotar coste.
- Cielo, niebla y ambiente de funciones fijas según hora. T avanza seis horas; C activa/detiene el ciclo (cinco minutos por día completo). `--noche` inicia a las 0 h. La pausa detiene el reloj.
- Algunas ventanas se iluminan por la noche con un lote de geometría sin iluminación. No proyectan luz, no hay sombras dinámicas, shaders ni texturas añadidas. Los interiores conservan luz ambiente estable para que la prueba sea legible.
- Descarte por distancia más planos laterales de cámara. Incorpora altura, inclinación y relación de aspecto para conservar torres. Con inclinación mayor de 45° se vuelve al descarte por distancia conservador. No es oclusión ni un frustum 3D completo.
- Guardado DXSAVE3 con hora y modo de ciclo; lectura de DXSAVE1/2 con mediodía fijo por defecto. No se reescriben archivos antiguos hasta guardar explícitamente.
- Herramienta de empaquetado: `python3 tools/package.py`. Compila, comprueba que el ELF es x86-64 y crea paquete binario y fuentes con los recursos/licencias. No incluye bibliotecas del sistema ni modifica el XDC.

### Coste y pruebas de esta ronda

Habana, inicio, perfil bajo y noche: 13 lotes visibles de 207; 2312 triángulos 3D enviados en el fotograma final de la prueba. Geometría total de ciudad: 23020 triángulos / 1657440 bytes de vértices; ventanas nocturnas aparte: 9428 triángulos / 678816 bytes. Salas juntas: 652032 bytes. Estos datos son del escenario de prueba, no uso total de RAM ni FPS del Atom. Más detalle aumenta geometría; el descarte limita lo dibujado, no elimina esos datos residentes.

Nueve suites: anteriores más alturas y visibilidad. Comprobación de 10637 puntos proyectados dentro de cámara sin falsos descartes en las muestras, pruebas de cielo y compatibilidad de guardado. Nuevas suites también en i686/x87; sanitizadores en visibilidad y guardado sin incidencias. Gráficos i686: noche, interfaz con T/C y guardado/carga, altillo y subsuelo completos, sin errores OpenGL 1.4 Mesa por software. Vista nocturna revisada temporalmente y corregida la actualización del color de niebla; captura eliminada.

### Nuevos controles

| Tecla | Acción |
|---|---|
| T | Avanzar seis horas |
| C | Activar/detener ciclo automático |

```sh
./iniciar.sh --noche
```

No se afirma todavía compatibilidad de controlador ni rendimiento en Void/EM250. La compilación x86-64 sigue requiriendo glibc ≥ 2.38 y GLIBCXX ≥ 3.4.32 observados en este entorno; no es para el equipo de 32 bits ni musl.

---

## Ronda 7: subsuelo y primera entrega binaria x86-64

Acceso subterráneo de prueba mediante dos marcadores violetas en la calle central, en (0,-12) y (0,12). Desde la aparición, caminar hacia delante unos 12 m y pulsar E junto al marcador. El minimapa los señala en violeta. Los edificios conservan sus accesos azules.

El vestíbulo está a cota 0, con escalera de doce peldaños de 0,20 m hasta un espacio subterráneo a -2,40 m. Volver a subir y pulsar E junto a la puerta violeta del vestíbulo restaura la posición exterior. El techo/suelo superior tiene abertura sobre la escalera. Cotas negativas, apoyo, cabeza, guardado y carga utilizan la misma base física de las salas anteriores.

**No hay trenes, vías transitables, líneas ni viajes entre estaciones.** Ambos accesos llevan al mismo espacio de prueba y devuelven al portal usado; no es la red de metro del original. El espacio subterráneo está separado por transición, no excavado físicamente en la ciudad. Mesa/silla originales, franjas orientativas y geometría simple, sin nuevas texturas ni dependencias.

```sh
./delta-xplorer --sala 4 --diagnostico
# Sobrescribe partida de prueba. No usar la carpeta de una partida real.
XDG_DATA_HOME=/tmp/dx-subsuelo ./delta-xplorer --prueba-subsuelo --diagnostico
```

La prueba automática dura 220 fotogramas: baja, guarda, carga, comprueba -2,40 m, vuelve a subir, comprueba cota 0 y sale mediante evento E. Ha pasado con OpenGL 1.4 Mesa por software en x86-64 e i686. Siete suites de lógica pasan en ambas arquitecturas; sanitizadores en física/guardado/subsuelo, sin incidencias.

### Progreso estimado

Aproximadamente **30–35 % del port completo**, valoración de alcance, no porcentaje medido de código ni promesa de calendario. La base técnica está más avanzada que la equivalencia del juego: faltan ciudad/arquitectura completas, gran parte de interiores/objetos, red de metro, audio, clima y validación/optimización en EM250.

### Compilación de prueba de 64 bits

Se entrega por separado un paquete `DeltaXplorer-Linux-0.7-x86_64.tar.gz` con ejecutable, recursos, licencias e iniciador. Es una compilación dinámica Debian 13 x86-64, probada aquí, **no un binario universal ni validado en Void**. Necesita Linux x86-64 con glibc y las bibliotecas SDL2/OpenGL del sistema. Símbolos mínimos observados en el ejecutable: GLIBC_2.38 y GLIBCXX_3.4.32; dependencias del sistema pueden imponer otros requisitos.

No sirve para el Void de 32 bits de la EM250 ni para sistemas musl. Si aparece un error de versión de GLIBC/GLIBCXX, compilar las fuentes en el sistema destino es la opción segura. No reemplazar la libc del sistema para intentar ejecutarlo.

---

## Novedades: ronda 6

- Motor vertical para interiores: posición de los pies, velocidad vertical, gravedad (12 m/s²), apoyo y caída. Colisionador de jugador cilíndrico vertical aproximado: radio 0,25 m, altura 1,65 m; no es una cápsula ni colisión por triángulos.
- Subida automática de escalones hasta 0,205 m, subpasos de movimiento y deslizamiento por ejes. No se atraviesa el costado de un escalón alto.
- Salto con Espacio (impulso 4,4 m/s), sin doble salto, colisiones de cabeza contra obstáculos elevados y techo. Solo en interiores; el exterior continúa a altura fija.
- Sala 3 con ocho escalones de 0,20 m y altillo de 1,60 m. Geometría y colisiones provienen de la misma lista de sólidos. Las tres salas tienen techo a 4,20 m. Los muebles de sala 3 se desplazan al lado derecho para dejar libre la escalera.
- Salida E permitida junto a la puerta a nivel de suelo, no desde el altillo. Las transiciones reinician altura/velocidad para evitar arrastrar una caída entre escenas.
- Guardado DXSAVE2 con altura y velocidad vertical. El lector admite DXSAVE1 (altura/velocidad cero), siempre que la posición siga siendo válida en la geometría actual. Si un cambio geométrico la bloquea, se rechaza con aviso; no se sobrescribe automáticamente el archivo anterior.
- Diagnóstico F4 con pico de memoria residente del proceso (KiB), además de la RAM del sistema. No confundir pico residente con memoria exclusivamente del motor ni con consumo del Atom: requiere medir allí.
- Contador de bytes de las tres salas corregido para sumar sus geometrías distintas.

### Validación de la ronda 6

Las seis suites pasan en x86-64 e i686 con `-mfpmath=387`: RNG, plan, mundo, recursos/transiciones, guardado y física. Nuevas pruebas de escalera completa, descenso, bloqueo lateral, caída desde borde, aterrizaje, salto, doble salto, cabeza/techo y escalera con pasos de simulación de 15/30/60 Hz y 0,1 s. Sanitizadores x86-64 en física y guardado sin incidencias.

Prueba gráfica completa i686 de 90 fotogramas: subir al altillo, comprobar altura 1,60 m, guardar y cargar mediante eventos SDL, comprobar altura otra vez. Segunda ejecución de proceso carga la partida y conserva 1,60 m. Regresión de 35 fotogramas con HUD/ayuda/resolución/entrada/salida/guardado/carga correcta. Mesa por software exponiendo OpenGL 1.4 en Debian; **no validación del Atom, Void ni su controlador real**.

```sh
./delta-xplorer --sala 3 --diagnostico
# Esta prueba sobrescribe la ranura de guardado: usar carpeta temporal.
XDG_DATA_HOME=/tmp/dx-alturas ./delta-xplorer --prueba-alturas --diagnostico
```

`--prueba-alturas` controla el movimiento automáticamente y termina en 90 fotogramas. No usar como partida normal. La sala/altillo son banco de pruebas, no un metro portado. No se añaden texturas ni dependencias; el renderizador sigue siendo OpenGL 1.4 de funciones fijas.

Límites: el apoyo y los muebles usan cajas/cilindro aproximados; no hay pendientes continuas, superficies móviles, agacharse, salud/daño por caída, relieve ni metro. La simulación vertical solo opera en interiores. El soporte puede abarcar el radio del jugador en el borde de un peldaño, como simplificación deliberada.

---

## Base acumulada (rondas anteriores)

## Funciones de la ronda 5

- HUD dentro de la ventana, con español acentuado, avisos, ayuda y pausa. Fuente rasterizada DejaVu con licencia incluida. Atlas de 128×256 generado en memoria, sin SDL_ttf.
- Métricas opcionales de FPS aproximados, triángulos 3D enviados y lotes. El contador no incluye los triángulos del HUD/minimapa; no mide el uso total de RAM.
- Diagnóstico local exportable: SDL, arquitectura, memoria del sistema, CPU lógicas, proveedor/dispositivo/API OpenGL, profundidad, máximo de textura y resumen de ciudad. No transmite nada por red.
- Guardado y carga manual: semilla, posición, orientación, interior/variante, retorno exterior, calidad y minimapa. Valida tamaño, formato, rangos, UTF-8 y posiciones contra colisiones. Escribe un temporal y reemplaza el archivo al completarse; no garantiza persistencia ante cortes de corriente ni utiliza fsync. Una sola ranura, sin migración de versiones futuras.
- Tres distribuciones sencillas de sala con colisiones de mobiliario correspondientes. No son tres tipologías completas ni interiores arquitectónicamente fieles; comparten la misma sala y los mismos modelos de mesa y silla.
- Resoluciones 640×480, 800×600 y 1024×600; cambio en ventana mediante F6. En pantalla completa F6 no cambia el modo del monitor.
- Compilación y ejecución gráfica completa i686 logradas en Debian multilib con Mesa por software/OpenGL 1.4. **No equivale todavía a validación en Void ni en la EM250.**

## Compilar en Void Linux de 32 bits

En la instalación i686, comprobar e instalar desde sus repositorios:

```sh
sudo xbps-install -S base-devel pkg-config SDL2-devel MesaLib-devel
make
make test
./delta-xplorer --diagnostico
```

Los nombres de paquetes deben confirmarse en el repositorio configurado. En Void i686, `make` usa el compilador/bibliotecas nativos y produce un ejecutable de 32 bits; comprobar con `file delta-xplorer`.

Existe `make i686`, que añade `-m32 -march=i686 -mfpmath=387` y crea `delta-xplorer-i686`. En un sistema de 64 bits requiere compilador multilib y cabeceras/bibliotecas SDL2/OpenGL i386. No cambia automáticamente repositorios ni instala dependencias. No usa `-march=native`.

Se entregan fuentes/recursos y, en los hitos solicitados, paquetes binarios Debian claramente etiquetados por arquitectura. El ELF32 i686 0.19 no se presenta como paquete certificado de Void. Para jugar, mantener la carpeta `assets/` junto al ejecutable. Sus rutas se resuelven desde allí; `--recursos RUTA` permite cambiarlas.

## Controles

| Tecla | Acción |
|---|---|
| WASD / Shift | Mover / correr |
| Ratón relativo / Flechas | Mirar (activo al iniciar) / mirar de forma discreta |
| M | Liberar/capturar ratón |
| [ / ] | Reducir/aumentar sensibilidad (0,02°/píxel) |
| E | Entrar/salir; en andén, embarcar hacia el destino seleccionado |
| J | Seleccionar destino de metro |
| Espacio | Saltar dentro de interiores |
| P | Pausa; también se pausa al perder foco |
| H | Ayuda dentro de la ventana |
| Tab | Mostrar/ocultar minimapa exterior |
| F1 / F2 | Calidad baja / media (alcance base 65 / 100 m, modificado por clima) |
| F3 | Métricas |
| F4 | Guardar diagnóstico local |
| F10 | Guardar ajustes globales (desde fuentes 0.20) |
| F5 / F9 | Guardar / cargar partida |
| F6 | Alternar resolución en ventana |
| F11 | Pantalla completa |
| R | Reconstruir ciudad actual y volver al origen |
| T / C | Cambiar hora / activar reloj |
| V / B | Cambiar clima / automatismo meteorológico |
| N / F7 / F8 | Silencio / bajar volumen / subir volumen |
| Esc | Salir |

La pausa ya tiene un menú compacto clicable; aún no hay pantalla inicial ni menús completos de opciones. El HUD recorta líneas al ancho disponible; no escala tipografía automáticamente. Ayuda y avisos en español, sin selector de idioma.

## Archivos de usuario

SDL_GetPrefPath selecciona la carpeta. Normalmente:

`~/.local/share/DeltaXplorer/Linux/`

Contiene `partida.dxsave` y, tras pulsar F4, `diagnostico.txt`. `XDG_DATA_HOME` permite cambiar la ubicación. Si SDL no obtiene una carpeta, se usa el directorio actual. La ruta del diagnóstico se imprime en la terminal. `ajustes.cfg` DXCFG2 guarda resolución predefinida, calidad, volumen, silencio, minimapa y sensibilidad del ratón. No se guardan pantalla completa, captura del ratón, ayuda ni pausa; `--sin-ajustes` evita leer/escribir el perfil, no la partida. En el binario 0.19 esos ajustes aún son de sesión.

Para las pruebas de hardware, compartir el diagnóstico solo si se desea: contiene semilla y coordenadas, además de datos técnicos. No contiene deliberadamente identificadores personales ni credenciales.

## Opciones y pruebas gráficas

```sh
./delta-xplorer --semilla España --calidad baja --resolucion 640x480
./delta-xplorer --cargar --diagnostico
./delta-xplorer --sala 2 --fotogramas 30 --diagnostico
./delta-xplorer --prueba-recorrido --diagnostico
./delta-xplorer --prueba-interfaz --diagnostico
```

`--sala 1|2|3|4|5` abre directamente una variante; `--interior` abre la primera. Son opciones de prueba. `--fotogramas N` limita la ejecución (1–1000000). `--prueba-interfaz` envía eventos al bucle SDL: ayuda, métricas, exportación, cambios de resolución, entrada, guardado, salida y carga; termina a los 35 fotogramas. **Sobrescribe la única partida y el diagnóstico de la carpeta de pruebas**: ejecutarla con un `XDG_DATA_HOME` temporal si se desea conservar una partida real.

El límite del bucle es aproximadamente 30 FPS (10 Hz en pausa), no una garantía de rendimiento.

## Qué está portado y qué no

- FNV-1a/Mulberry32 compatible con JS, incluidas semillas UTF-8 transformadas conceptualmente en unidades UTF-16.
- Medidas urbanas originales: manzana 44 m, calle 16 m, acera 4 m y paso 60 m. Ciudad inicial de 6×6 manzanas.
- Hash espacial, zonas radiales, subdivisión de parcelas, distritos y flujos RNG por capa. Zonas/subdivisión comparadas con el JS real. Sin equivalencia de ciudad completa: faltan excepciones de metro, torres, diagonales, obras, monumentos, puntos de interés, río y relieve.
- Edificios simplificados, alturas/colores de flujo nativo y accesos exteriores auditados de 1,70 m. Candidatos sin camino libre se descartan.
- Colisiones circulares horizontales, subpasos y deslizamiento. Exterior aún sin alturas/relieve; interiores con gravedad, escalera y colisiones verticales desde la ronda 6. Aceras a ras de suelo visual.
- Entrada por portales explícitos, no puertas continuas. Las variantes se asignan por índice de edificio; no constituyen interiores individuales persistentes.
- Mesa y silla originales Quaternius CC0, 804 y 1298 triángulos, archivos DXM1 con validación. Sombreado estático, sin PBR ni texturas. Sus originales/conversores siguen en el proyecto web hermano. No se recrean ni se simplifican sus triángulos.
- Audio procedural y clima adaptado implementados; metro inicial con viajes temporizados. Faltan escucha/hardware real, trenes/túneles, paridad de ciudad/contenido y buena parte de la exploración/interiores originales.

## Validación actual

Fuentes 0.35: módulo independiente de relieve/cauce/malla contrastado con JS, más fuentes 0.33/0.34; sin activación de terreno o ejecución gráfica nueva. Últimos binarios 0.32: 30 suites completas x64/i686/sanitizadores, 18 escenarios gráficos y 10 de perfil por arquitectura; ver rondas 33/32. Binario i686 0.19: 18 suites i686 y 13 escenarios gráficos. El hito anterior 0.17 también validó 17 suites y 12 escenarios en x86-64; no implica ejecución x86-64 de las funciones nuevas de 0.18/0.19. Mesa software y audio dummy no sustituyen GPU, audio y sistema Void del EM250. No se han medido FPS del Atom ni RAM total en ese equipo.

## Desarrollo

`tools/reference.cjs` regenera referencias desde el JavaScript del proyecto hermano; Node solo es necesario para esa tarea. `tools/export_assets.py` genera DXM1 desde geometría integrada. `tools/font.py` rasteriza la fuente usando Pillow y DejaVu, solo durante desarrollo. El juego no necesita Python, Pillow ni Node.

El presupuesto de 3 MB del XDC web no se confunde con RAM o tamaño máximo del ejecutable nativo. Cada versión nativa necesita sus propias mediciones. El paquete de fuentes crece por código/pruebas, no por incluir bibliotecas del sistema.
