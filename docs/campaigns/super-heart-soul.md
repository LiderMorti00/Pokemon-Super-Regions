# Super Heart & Soul — dirección de campaña actualizada

**Estado:** requisitos de diseño confirmados por el propietario; aventura original aún sin implementación jugable. La propuesta anterior de Puerto Bruma queda descartada y se conserva únicamente en el historial Git.

## Dirección confirmada

- La campaña principal transcurre en Johto y Kanto.
- Mantener la base gráfica y los mapas propios/autorizados ya disponibles en Super Emerald. No rediseñar su estilo visual ni sustituir mapas completos por otros de referencias externas. No reproducir niveles, recursos o historias de juegos comerciales.
- Conservar el motor compartido, las mejoras técnicas y las preferencias de juego existentes: GBA, Surf clásico, especies canónicas autorizadas, sin aleatorización.
- Heart & Soul es una referencia técnica de sistemas y convenciones; los eventos narrativos específicos de esta campaña se diseñarán de forma original.
- Después de la aventura principal habrá opciones para viajar a Islas Sevii, Hoenn y Sinnoh. Los tres destinos serán contenido opcional, con progreso independiente. La historia de esos destinos y sus requisitos concretos aún deben definirse; no se copiará una campaña completa de otro juego.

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
