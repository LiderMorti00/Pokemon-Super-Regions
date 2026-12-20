# Super Heart & Soul — dirección de campaña actualizada

**Estado:** primer prototipo de arranque compilado localmente; integración completa aún no publicada ni certificada como campaña jugable completa. La propuesta anterior de Puerto Bruma queda descartada y se conserva únicamente en el historial Git.

## Dirección confirmada

- La campaña principal transcurre en Johto y Kanto.
- Mantener la base gráfica y los mapas propios/autorizados ya disponibles en Super Emerald. No rediseñar su estilo visual ni sustituir mapas completos por otros de referencias externas. No reproducir niveles, recursos o historias de juegos comerciales.
- Conservar el motor compartido, las mejoras técnicas y las preferencias de juego existentes: GBA, Surf clásico, especies canónicas autorizadas, sin aleatorización.
- Heart & Soul es una referencia técnica de sistemas y convenciones; los eventos narrativos específicos de esta campaña se diseñarán de forma original.
- Después de la aventura principal habrá opciones para viajar a Islas Sevii, Hoenn y Sinnoh. Los tres destinos serán contenido opcional, con progreso independiente. Sinnoh e Islas Sete mantienen el estado de visita de Super Emerald; Hoenn se adaptará a esta cronología (May hija de Norman, Brendan hijo de Abedul, referencia de Norman a su etapa en Johto).

## Progresión de alto nivel

1. Inicio en Johto y presentación de los objetivos propios de la campaña.
2. Desarrollo y resolución del capítulo principal de Johto.
3. Acceso a Kanto y desarrollo de su capítulo propio.
4. Resolución de la aventura principal.
5. Posjuego: habilitar las tres opciones de viaje por separado, con ida y vuelta seguras.

El orden anterior es un diseño preliminar. Se propone que al terminar la campaña principal las tres opciones estén disponibles sin obligar a completar una de ellas antes que las otras. Los requisitos narrativos detallados, puntos de salida y destino, y actividades de cada región se decidirán cuando se implemente cada episodio. Los viajes deberán respetar la progresión, el guardado y la compatibilidad con el motor, sin depender de flags de la aventura original de Super Emerald.

## Reutilización y organización

Super Emerald será el inventario de referencia de mapas y gráficos propios/autorizados, y de correcciones comunes. Priorizar reutilización de las implementaciones técnicas ya existentes (viajes, PokéNav, menús y guardados) si son compatibles. No fusionar historias ni copiar recursos comerciales. Los estados de campaña y de cada región opcional deben estar separados de los de otras ediciones, con identificadores libres y pruebas de regresión.

## Contrato de progresión

El manifiesto `tools/regions/design/heart_soul.json` describe únicamente hitos abstractos; no son scripts del juego ni recrean eventos externos. Las opciones de Sevii, Hoenn y Sinnoh se modelan como ramas opcionales independientes posteriores a la resolución principal. Los identificadores lógicos no son aún flags de guardado.

```sh
python3 tools/regions/validate_campaign.py tools/regions/design/heart_soul.json
python3 -m unittest discover -s tools/regions/tests -v
```

Antes de convertir los estados en lógica del motor, enlazar cada evento con su implementación y prueba de regresión. El éxito del grafo no prueba jugabilidad, disponibilidad de recursos, seguridad de memoria ni compatibilidad de guardados.

## Presupuesto y próximos hitos

La compilación de Super Fire Red del 19/12/2026 ocupa 33.482.764 B de los 33.554.432 B de ROM: solo quedan 71.668 B. La base sincronizada deja 89.292 B. Debido a la intención de mantener las cinco regiones accesibles, no eliminar mapas arbitrariamente: inventariar las dependencias y optimizar datos compartidos, duplicados y recursos no usados por esta edición, preservando los destinos opcionales y todas las referencias dinámicas. Conservar los datos de las demás ramas. Medir el ahorro y verificar enlaces, guardados y viajes en emulador. Usar `tools/regions/memory_budget.py` para comprobar los logs del linker; mantener inicialmente 256 KiB libres como umbral de advertencia.

Primero estabilizar el modo de campaña compartido, después definir e implementar el inicio original de Johto; desarrollar el capítulo de Kanto y, tras validar la aventura principal, las tres extensiones opcionales. No declarar ninguna fase terminada sin compilación y prueba de juego.

## Decisiones confirmadas para esta edición

- Johto y luego Kanto; Isla Canela reconstruida. Lance presenta la Megaevolución en Pueblo Caoba antes de la Liga.
- Teracristalización en la Zona Safari de Johto, movimientos Z en Islas Sete, Dinamax en el Área de Lucha: compartir reglas, pruebas y recompensas con Super Emerald.
- Sinnoh de visita mantiene a León como protagonista de los hechos anteriores y Maya como ayudante de Serbal.
- Sin modificaciones a los mapas, layouts, gráficos o música de la base existente.

## Implementación inicial (20/12/2026)

En la integración local se compila con `make REGIONS_EDITION=super-heart-soul -j7 -O all`. La ROM local de desarrollo usa un nombre y cabecera propios (BHSE) y objetos independientes; no se distribuye. El modo por defecto sigue siendo Super Emerald.

- La nueva partida comienza en el laboratorio de Pueblo Primavera; se evita el callback de la mudanza en camión.
- Un evento obligatorio introduce una investigación original, permite elegir y confirmar Cyndaquil, Totodile o Chikorita al nivel 5, activa Pokédex, Pokémon y carrera, y entrega cinco Poké Balls y tres pociones. El estado guardado `VAR_REGIONS_HS_INTRO` distingue inicio pendiente y completo. El resultado de la entrega se verifica antes de marcar completado. No se toca el layout.
- Se adapta el diálogo inicial de tres NPCs y se oculta el rival de posjuego de Pueblo Primavera en esta campaña.
- Generación separada de balance de encuentros terrestres en rutas 29–31, Ciudad Cerezo, Ciudad Malva y Torre Bellsprout, y equipos de doce entrenadores iniciales y el primer líder. Mismos IDs de entrenador, especies y tasas de encuentro salvaje del mapa, sin editar fuentes de datos compartidas.
- Se reutiliza temporalmente la inicialización de estado de visita de Johto para mantener los NPCs existentes; **no** es todavía el estado de campaña definitivo. La lógica de posjuego del resto de Johto, los diálogos de la introducción general, niveles en zonas posteriores, acceso a las distintas regiones y el evento de Lance siguen pendientes. No se garantiza aún la progresión hasta la primera medalla ni la compatibilidad con partidas de otras ediciones.

Compilación local correcta: ROM 33.466.132 B de 33.554.432 B (88.300 B libres), EWRAM 22.516 B libres, IWRAM 4.496 B libres. 27 pruebas estáticas de región y diseño, 6 de IDs y auditoría `make check-se` (0 problemas). El arranque, las tres elecciones, guardado/recarga, combates y primera medalla requieren pruebas reales de emulador; no declararlos certificados por la compilación.

Próximo bloque: probar la primera sesión completa en mGBA, completar estados originales de Johto y progresión de rutas, adaptar el evento del primer gimnasio, comprobar la entrega de movimientos de campo y continuar hacia el segundo gimnasio.

**Publicación:** este commit contiene únicamente los módulos originales de evento y balance y las pruebas independientes de balance. Las modificaciones de integración del prototipo local no están incluidas en la rama remota; no se puede compilar la edición desde este commit hasta completar una integración revisada de los módulos originales. Las pruebas estáticas de arranque descritas arriba corresponden al árbol de trabajo local.

## Segundo bloque (20/12/2026)

Se ha ampliado el prototipo local con una presentación original centrada en
Johto y un encargo opcional tras la primera medalla: registrar tres especies
en la Pokédex y presentar el informe al guía del gimnasio. El premio de tres
Great Balls se entrega una sola vez; una mochila llena no consume el premio
y no hay obligación de completarlo para seguir avanzando.

El balance específico ahora cubre 15 mapas terrestres (8 adicionales) y 36
entrenadores (23 adicionales), incluidos los del camino hacia Azalea y su
líder. Los mapas, sprites, layouts y gráficos existentes permanecen intactos.
El modo nacional de la Pokédex se activa para que los iniciales y capturas de
Johto se contabilicen; la recarga migra únicamente las partidas de este
prototipo que ya completaron su arranque.

Pruebas reales locales en mGBA (core libretro, mediante entradas de mando):

- Nueva partida llega al laboratorio; confirmación de los tres iniciales al nivel 5.
- Cancelar la primera selección vuelve al menú sin entregar Pokémon.
- Salida normal del laboratorio y transición a Pueblo Primavera.
- Ruta 29: encuentro con Hoothoot de nivel 3, combate y captura confirmados.
- Guardado de batería desde el menú, recarga en la ROM nueva con el inicial
  conservado y mostrado como 1/1 en el catálogo nacional, sin repetir el evento.

Compilación final correcta: 33.466.932 B utilizados, 87.500 B libres.
31 pruebas regionales locales, 6 de IDs y auditoría estática sin problemas.
El encargo, los combates de los gimnasios y el capítulo completo hasta Azalea
todavía requieren una partida de prueba. La pantalla de título conserva
provisionalmente la de la base; no se han generado gráficos nuevos.

**Ámbito publicado**: actualización de módulos originales de evento y balance,
texto original de presentación y prueba estática independiente del encargo.
La integración de motor, flags y mapas permanece local y no forma parte del
commit remoto. En el prototipo local se reserva `VAR_REGIONS_HS_FIELD_REPORT`
(0x5072; 0 pendiente, 1 premio entregado). No se declara compilable la rama
remota ni se publica la ROM, guardados o capturas de los recursos del juego.

### Capítulo 3 — Azalea, bosque y Trigal

El prototipo local amplía el balance original a 17 mapas con encuentros
terrestres y 51 equipos de entrenadores, incluyendo los tres líderes.
El tipo Hada de Whitney es coherente con la base del proyecto; su nivel
máximo es 22. Se preservan especies y tasas de encuentros salvajes.

- Encargo de campo opcional en Azalea: hablar con el vecino, visitar la
  primera caverna del pozo y volver para recibir dos superpociones. El
  estado persistente 0x5073 registra la visita y la entrega sin repetirla.
- La MO Corte se ofrece tanto en el gimnasio como en la entrada del
  bosque tras la segunda medalla. Una comprobación compartida evita
  duplicarla. En esta edición, Corte requiere la segunda medalla de
  Johto, no una medalla de Hoenn.
- Aplicadas localmente las siete correcciones de Super Emerald del
  commit 2e45cc5; no se modificaron mapas gráficos ni paletas.

Compilación local correcta: 33.467.844 B de ROM utilizados, 86.588 B libres.
34 pruebas regionales, auditoría de IDs sin colisiones y check-se sin
problemas. El guardado anterior carga en el mapa inicial con mGBA.
Las nuevas escenas, entrega de MO y paso por el bosque todavía necesitan
pruebas interactivas. La escasa memoria exige estudiar la optimización
antes de incorporar todos los capítulos restantes. Solo se publican los
módulos originales y sus pruebas independientes; el cableado local del
motor y los mapas no se incluye en el commit remoto.
