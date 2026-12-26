# Demo: Paul contra la Estrella Oscura

Decisión de Pablo (2026-12-26): enfocarse solo en el combate contra la
Estrella Oscura, como una demo intensa de un único jefe. Sin exploración,
sin mundo abierto, sin zonas: una arena, un jefe, todo el sistema de
combate exprimido.

## La demo en una frase

Paul, solo, frente a la Estrella Oscura manifestada en el fin del cielo.
Ella no quiere matarlo: quiere borrarlo. Cada golpe que le acierta le quita
color, recuerdos y nombres. Cada parry perfecto los devuelve.

## Estructura del combate (propuesta)

### Fase 1 — El Eclipse te mira
- La Estrella Oscura es una presencia enorme: un disco negro con corona,
  del que salen brazos de ceniza y luz negativa que golpean en ráfagas
  de 5 a 9 golpes, con fintas y golpes retrasados.
- Objetivo de la fase: aprender el ritmo. Parrys perfectos encadenados
  ganan PA, cargan la Barra Primigenia y devuelven color a la arena.
- La arena empieza casi en blanco y negro; el único color cálido es la
  silla vacía con la taza de té.

### Fase 2 — Las voces robadas
- Al 66% de salud, la Estrella Oscura usa los recuerdos robados: invoca
  copias (el Reflejo de Paul y siluetas de los caídos) que alternan
  golpes con ella. 1 contra varios, como pidió Pablo.
- Las copias hablan con voces conocidas entre ráfaga y ráfaga.
- Nombrar a los caídos (curación) aquí tiene peso narrativo: cada nombre
  devuelve color y rompe una copia.

### Fase 3 — Luz negativa
- Al 33%, la Estrella Oscura se concentra: el cielo se apaga del todo,
  las ventanas de parry se acortan y usa su Ataque Primigenio,
  **Luz negativa**, que no se puede parar con parry normal: exige
  Contraataque Primigenio gastando 1 Punto Primigenio.
- Decisión central de la demo: gastar los Puntos Primigenios en atacar
  o guardar uno para sobrevivir a la Luz negativa.
- El final natural: **«Nunca existió»** (10 PA + 1 Punto Primigenio)
  ejecutando a la Estrella Oscura cuando está bajo el 30%: no muere,
  deja de haber existido. El color vuelve de golpe.

## Qué se construye y qué no

Se construye:
- Una arena (fin del cielo / puerto gris desaturado), greybox primero.
- Paul jugable en combate: parry, esquiva, contraataque, tres formas,
  PA (máx. 10), Barra y Puntos Primigenios, aguante, Nombrar.
- La Estrella Oscura como jefe con tres fases y patrones aprendibles.
- UI mínima soulslike, muerte «EL COLOR SE APAGA» y reintento instantáneo.
- Sonido: la melodía interrumpida como tema del jefe; cada parry perfecto
  añade una nota.

No se construye (por ahora):
- Exploración, mapa, Pasillo de las Puertas, ciudades, NPC, inventario.
- Otros enemigos o jefes. Las copias de la fase 2 son parte de este jefe.

## Orden de trabajo

1. Primera compilación del proyecto en Unreal (pendiente en el PC de Pablo).
2. Arena greybox + Paul y un muñeco-jefe con el BattleManager actual:
   ráfagas, parry, PA y Primigenios funcionando con cajas.
3. Fases del jefe en código (patrones por fase, copias, Luz negativa).
4. Modelo, rig y animaciones de Paul; manifestación de la Estrella Oscura.
5. Arte, Eclipse/desaturación, cámara cinematográfica, sonido.
6. Pruebas de intensidad: ventana de parry justa pero cruel, reintento
   instantáneo, que la demo se sienta como un jefe final desde el minuto uno.
