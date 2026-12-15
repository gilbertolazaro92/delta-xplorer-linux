# Estado — ronda 47, prototipo 0.47 (solo fuentes)

## Implementación

ElevatedScene ensambla terreno/terrazas/laterales, parques/senderos, caminos/marcadores de acceso, fachadas/puertas/luces, orillas/puentes y marcadores de estación elevados. Agua en capa/buffer aparte de color plano opaco, sin reflejos/transparencia. Terreno/equipamiento por celdas60m, edificios por sector; rangos y AABB calculados tras traslado, incluyendo luces. Parques: anillo de acera44/36m y césped interior sin tapa coplanar debajo; senderos+.006m. Sin fondos invisibles en cajas auxiliares.

FacadeMesh compartida por main plano y ensamblador elevado; conserva fórmulas del emisor anterior. Main fuente refactorizado sin activar relieve. ElevatedRuntime.sceneMesh construye escena bajo demanda desde el mismo mundo; no por frame ni subida GPU ni caché automática. Buffers temporales de construcción, coste real pendiente.

No pintura vial conformada aún, ni generación de interiores/cielo/clima aquí. No paridad completa. El render plano no pierde esas funciones. Falta conectar escena elevada al bucle/UI/audio/render y validar gráfico/transitabilidad/rendimiento. DXSAVE4/DXCFG1 jugables actuales intactos.

## Validación

facade_mesh/elevated_scene/elevated_runtime x64/i686-x87/ASan+UBSan aprobadas. Fachada contra emisor congelado previo:60 casos/113.436 vértices x64,115.044 i686, equivalencia por arquitectura. Diferencias de conteos entre arquitecturas por x87 esperadas, no igualdad byte a byte.

Escena: nueve ciudades2/6/12,2.892 edificios/107 parques. Rangos cubren una vez todos los vértices, AABB contienen mallas/luces, cotas y equivalencia de fachadas, áreas de acera/césped sin tapa superpuesta.747.252 triángulos x64/753.918 i686. Habana519 sectores/47.372tri/3.410.784bytes x64;47.434tri/3.415.248bytes i686. Incluye agua/luces, no RAM máxima ni FPS. Runtime conserva2.871 ticks/tres visitas/tres viajes, más ensamblado desde sesión.

Regresión x64 facade_windows, surfaces32.640 muestras, entrance_facade2.890 puertas y octagon7.400 muestras aprobada. Main sintaxis x64/i686 verificada sin enlace.47 suites registradas; solo las indicadas ejecutadas esta ronda. Sin prueba gráfica/GPU/FPS nueva. Últimos binarios0.32 excluyen33–47.

## Pendiente

Pintura vial sobre relieve y conexión de escena/sesión elevada a main/UI/bucle/audio/guía. Revisar gráfico de fachadas/cámara/senderos/uniones, transitabilidad y rendimiento Atom/EM250 antes de activar. Cielo/clima/interiores existentes deben conectarse a la sesión, no eliminarlos. Metro sigue traslado temporizado/sala compartida sin tren/túneles nuevos. Mantener fuentes sin recompilar por versión. Paridad aproximada45–50%, pendiente50–55%; sin aumento por preparación aislada ni fecha prometida. XDC/Drive intactos.
