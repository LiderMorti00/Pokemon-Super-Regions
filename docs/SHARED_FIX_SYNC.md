# Sincronización de correcciones comunes

## Origen y destinos
- Origen: `LiderMorti00/SuperEmerald:master`.
- Base compartida: `LiderMorti00/Pokemon-Super-Regions:master`.
- Destinos: `desarrollo/super-fire-red` y las ramas de desarrollo de las demás campañas cuando existan. Descubrir las ramas reales en GitHub; no crear ni adivinar ramas de campañas.
- Punto de partida común verificado: `6bb4eb1191738d70917bbe1f9fcfca6f0b169ea3` (18/12/2026). Es una referencia histórica, no una confirmación de que todos los cambios posteriores estén integrados.

## Procedimiento
1. Consultar el HEAD del origen y el de cada destino. Comparar por ascendencia y, cuando haya cherry-picks, por equivalencia de parche y registro del SHA de origen. Si no se puede determinar la ascendencia, detenerse y reportarlo.
2. Clasificar cambios por archivo y por finalidad: motor propio común, específico de campaña o mixto. Revisar las dependencias de cada cambio, no solo el nombre del archivo.
3. Proponer únicamente correcciones técnicas originales y compartidas (estabilidad, gestión de memoria, errores de interfaz, persistencia, utilidades y pruebas). No copiar mapas, recursos gráficos o sonoros, textos, personajes, misiones, eventos, encuentros ni otros contenidos de campañas. Los cambios mixtos requieren revisión manual y aislamiento del arreglo técnico.
4. Crear una rama temporal desde cada destino afectado y aplicar los parches aprobados sin sobrescribir modificaciones propias. Registrar el SHA de origen en el mensaje de commit (trailer `Source-Commit: <sha>` o `git cherry-pick -x` para commits íntegramente elegibles). No hacer merges globales del origen, force-push ni actualizaciones directas de ramas de desarrollo.
5. Ejecutar las comprobaciones y compilaciones disponibles para el destino. Revisar el diff final, los conflictos, las dependencias y la compatibilidad con partidas guardadas. Si no hay entorno de pruebas, dejarlo expresamente como no verificado.
6. Abrir una pull request en borrador por destino con los SHAs de origen, los cambios incluidos, los excluidos y el resultado de las pruebas. No fusionarla automáticamente. Evitar PR duplicadas: comprobar antes los commits, parches equivalentes y PR abiertas.
7. Actualizar el registro de sincronización de cada destino únicamente tras la integración efectiva. Los cambios específicos descartados no deben confundirse con cambios aplicados.

## Primer lote pendiente detectado
| Commit | Revisión necesaria |
|---|---|
| 241174b0 | Separar lógica de persistencia y eventos específicos. |
| f2638a8f | Comprobar si existen cambios de datos comunes independientes. |
| 69f1518c | Aislar el arreglo de persistencia; excluir contenido regional. |
| d14cbd7f | Específico de mapa: no transferir por defecto. |
| 8ce36f38 | Específico de región: no transferir por defecto. |
| 31379fda | Revisar cambios de mapas; no transferir por defecto. |
| 99662603 | Revisar lógica común de conservación de objetos y salida segura. |
| 99458a7c | Revisar correcciones independientes de memoria, DMA y acompañantes; excluir eventos particulares. |

La sincronización es un proceso de selección y revisión, no una replicación de repositorios. El historial común no garantiza que una corrección siga funcionando en una campaña divergente.
