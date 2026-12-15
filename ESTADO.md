# Estado — ronda 52, prototipo 0.52 (solo fuentes; binarios/release bloqueados por dependencias ausentes)

## Implementación

ElevatedScene ensambla terreno/terrazas/laterales, parques/senderos, caminos/marcadores de acceso, fachadas/puertas/luces, orillas/puentes y marcadores de estación elevados. Agua en capa/buffer aparte de color plano opaco, sin reflejos/transparencia. Pintura vial elevada integrada a la escena, con altura muestreada del mismo CityHeight por vértice (+.006m); no queda plana a y=-.014. Terreno/equipamiento por celdas60m, edificios por sector; rangos y AABB calculados tras traslado, incluyendo luces. Parques: anillo de acera44/36m y césped interior sin tapa coplanar debajo; senderos+.006m. Sin fondos invisibles en cajas auxiliares.

FacadeMesh compartida por main plano y ensamblador elevado; conserva fórmulas del emisor anterior. Main fuente refactorizado sin activar relieve. ElevatedRuntime.scene() construye una vez bajo demanda y entrega una referencia const cacheada; copias de ElevatedRuntime/escena comparten datos inmutables; inicialización lazy protegida por std::call_once permite solicitudes concurrentes seguras, y load intercambia el caché junto con su mundo. sceneMesh() conserva API de copia. elevatedVisibleRanges valida capa, límites triangulares, rangos de luces y AABB finitas/ordenadas antes de exponer rangos de dibujo filtrados por frustum; luces opcionales sin duplicar lógica de visibilidad. Aún sin subida GPU/caché automática fuera de la vida de la sesión. Buffers temporales de construcción y coste real pendientes.

No generación de interiores/cielo/clima en ElevatedScene; No paridad completa. El render plano no pierde esas funciones. Falta conectar escena elevada al bucle/UI/audio/render y validar gráfico/transitabilidad/rendimiento. DXSAVE4/DXCFG1 jugables actuales intactos.

## Validación

make test completa (47 suites) aprobada x64; casos nuevos de rangos corruptos/cotas NaN rechazados; ocho lectores concurrentes comparten la escena inicializada una sola vez. Compilación solicitada del juego no completó: faltan pkg-config/SDL2 headers en x64 y multilib C++ i686; elevated_scene/runtime y fachada también x64/i686-x87/ASan+UBSan aprobadas en rondas previas; esta ronda añade identidad/reutilización del caché y recarga de mundo. Fachada contra emisor congelado previo:60 casos/113.436 vértices x64,115.044 i686, equivalencia por arquitectura. Diferencias de conteos entre arquitecturas por x87 esperadas, no igualdad byte a byte.

Escena: nueve ciudades2/6/12,2.892 edificios/107 parques. Rangos cubren una vez todos los vértices, AABB contienen mallas/luces, cotas/equivalencia de fachadas, pintura coincide con CityHeight en cada vértice, rangos de dibujo/frustum válidos con luces día/noche, áreas de acera/césped sin tapa superpuesta.794.820 triángulos x64. Habana519 sectores/50.516tri/3.637.152bytes x64. Pintura en relieve verificada en nueve ciudades; no se probó render gráfico. Incluye agua/luces, no RAM máxima ni FPS. Runtime conserva2.871 ticks/tres visitas/tres viajes, más ensamblado desde sesión.

Regresión x64 facade_windows, surfaces32.640 muestras, entrance_facade2.890 puertas y octagon7.400 muestras aprobada. Main sintaxis x64/i686 verificada sin enlace.47 suites registradas; solo las indicadas ejecutadas esta ronda. Sin prueba gráfica/GPU/FPS nueva; costo de construcción una sola vez, huella por sesiones concurrentes y lectura desde varios hilos aún sin medir/probar. No se generaron ELF ni se publicó release: herramientas y headers de desarrollo requeridos ausentes; no se adjuntan binarios falsos. Últimos binarios0.32 excluyen33–47.

## Pendiente

Conexión de escena/sesión elevada a main/UI/bucle/audio/guía; Revisar gráfico de fachadas/cámara/senderos/uniones, transitabilidad y rendimiento Atom/EM250 antes de activar. Cielo/clima/interiores existentes deben conectarse a la sesión, no eliminarlos. Metro sigue traslado temporizado/sala compartida sin tren/túneles nuevos. Mantener fuentes sin recompilar por versión. Paridad aproximada45–50%, pendiente50–55%; sin aumento por preparación aislada ni fecha prometida. XDC/Drive intactos.
