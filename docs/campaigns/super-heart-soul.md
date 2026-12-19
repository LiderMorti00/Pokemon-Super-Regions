# Super Heart & Soul — diseño original inicial

**Estado:** propuesta de diseño y grafo de progresión comprobado; todavía no hay una aventura jugable implementada. No sustituir los eventos actuales de otras campañas.

## Identidad y premisa

Una expedición por una comarca original de costa, humedales, praderas y montañas investiga la interrupción de una red de estaciones que registran los desplazamientos de criaturas. Las estaciones no controlan a las criaturas: recopilan observaciones. El conflicto enfrenta dos prioridades legítimas, la rapidez de la reapertura del territorio y la conservación de sus hábitats. El jugador reúne evidencia y resuelve el problema mediante exploración, combates y cooperación, sin repetir una trama existente.

Protagonista configurable, responsable de sus propias decisiones. Personajes originales propuestos: **Iria**, coordinadora de la expedición; **Darío**, técnico de comunicaciones; **Lúa**, naturalista y rival amistosa; **Mara**, portavoz de las comunidades. Los nombres, ubicaciones y textos son provisionales y propios de esta campaña.

## Estructura jugable

- **Puerto Bruma:** registro, tutorial de campo y elección de compañero entre los disponibles autorizados del motor.
- **Primer bloque:** diagnosticar la red e investigar cuatro estaciones en orden parcialmente libre: humedal, orientación en altura, archivo de observaciones y pradera.
- **Segundo bloque:** contrastar los cuatro datos y abrir la zona exterior. Cuatro nuevos desafíos en orden flexible: observatorio nocturno, paso de las aguas, cooperación y resistencia.
- **Resolución:** presentar evidencia, restaurar la red y superar la evaluación de expedición. La victoria no depende de una misión secundaria ni de una transacción de pago.
- **Posjuego:** expediciones de seguimiento y desafíos repetibles con recompensas limitadas y estado independiente.

Los retos combinan exploración, decisiones y combates. Las pruebas deben tener alternativas para el inventario lleno, derrota y abandono. Cada una reserva la recompensa antes de marcar su finalización, y las entradas se pueden volver a visitar. Se mantendrán las preferencias de juego del propietario: especies canónicas disponibles en el motor, Surf clásico, sin aleatorización y sin nuevas criaturas inventadas.

## Implementación por hitos

1. **Arquitectura:** definir modo de campaña y ficha de configuración sin reutilizar IDs de otros modos. Diseñar política de asignación de guardado y pruebas de compatibilidad. Separar el inicio y las transiciones de la información específica de otras campañas.
2. **Tramo vertical:** crear un área inicial de diseño original con recursos propios/autorizados; inicializar partida nueva, entrada/salida, registro, selección de compañero y guardado. Validar en GBA.
3. **Primer bloque:** implementar las cuatro pruebas de forma independiente, con estado persistente, reinicio y verificación de cada requisito.
4. **Segundo bloque:** añadir nuevas zonas de diseño original, pruebas y mecanismos de acceso; verificar que el jugador puede volver y completar lo pendiente sin bloqueos.
5. **Final y posjuego:** integrar la revisión de evidencias, resolución final, evaluación y actividades opcionales; probar la ruta íntegra con distintas secuencias válidas.
6. **Publicación:** auditoría global, compatibilidad de guardados, memoria, ajustes de dificultad, pruebas de regresión y recursos autorizados.

## Contrato de progresión

El manifiesto `tools/regions/design/heart_soul.json` contiene estados lógicos, no números de flags ni scripts del motor. El validador comprueba requisitos existentes, escritores únicos, ciclos, alcance, obligatoriedad y que los eventos opcionales no bloqueen la historia. Ejecución:

```sh
python3 tools/regions/validate_campaign.py tools/regions/design/heart_soul.json
python3 -m unittest discover -s tools/regions/tests -v
```

Antes de convertir los estados en lógica del motor, enlazar cada evento con su implementación y prueba de regresión. El éxito del grafo no prueba jugabilidad, disponibilidad de recursos, seguridad de memoria ni compatibilidad de guardados. Las decisiones de historia y dirección visual se presentarán al propietario antes de consolidarlas.

## Presupuesto de memoria antes del tramo vertical

La compilación de Super Fire Red del 19/12/2026 ocupa 33.482.764 B de los 33.554.432 B de ROM: solo quedan 71.668 B. No intentar añadir una campaña a la imagen monolítica. Crear primero un plan de inclusión por edición:

- Inventariar referencias directas y dinámicas a mapas, layouts, gráficos, audio, scripts y tablas del propio proyecto.
- Marcar los recursos del tramo original y cerrar sus dependencias; los destinos dinámicos desconocidos deben conservarse o resolverse explícitamente.
- Generar tablas y listas de inclusión específicas de edición durante el build, sin eliminar los datos de las demás ramas.
- Medir el ahorro y ejecutar las auditorías de referencias y guardado antes de ampliar el tramo.
- Usar `tools/regions/memory_budget.py` para comprobar los logs del linker; mantener inicialmente un mínimo de 256 KiB libres como umbral de advertencia. La ampliación sustancial se decidirá cuando la campaña tenga un presupuesto reproducible.

No reducir la memoria de ejecución ni cambiar estructuras de guardado para ganar espacio de ROM sin medición y pruebas separadas.
