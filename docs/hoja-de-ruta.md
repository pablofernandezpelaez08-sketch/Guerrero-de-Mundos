# Hoja de ruta

Objetivo: una **vertical slice** — un solo duelo perfecto contra el Reflejo en el puerto gris — antes de pensar en el juego completo. El error a evitar: empezar por los gráficos bonitos y descubrir a los seis meses que el combate no divierte.

## Fase 0 — Prototipo de diseño (en curso)

Prototipo web jugable para validar el pulso del combate: ráfagas, parry perfecto, aguante, 10 PA, Barra Primigenia, «Nunca existió», Eclipse que quita el color.

## Fase 1 — Combate en gris en Unreal Engine 5

Arena vacía, dos muñecos sin texturas y todo el sistema funcionando en C++ (núcleo) + Blueprints (presentación):

- Máquina de estados de turnos y ráfagas enemigas con patrones de ritmo.
- Parry perfecto / bueno / esquiva / fallo con ventanas configurables.
- Aguante, PA (máx. 10), Barra Primigenia, Fractura, Eclipse.
- Contraataque, Contraataque Primigenio y ejecución «Nunca existió».
- Cámara de combate, hit-stop, sacudida, UI sobria.

Si con muñecos grises ya es intenso, el juego existe.

## Fase 2 — Paul y el Reflejo en 3D

- Modelo 3D de Paul desde las hojas de personaje (Blender, encargo a un artista o base generada con IA 3D y retocada).
- Rigging y animaciones (Mixamo como punto de partida; animaciones propias para parry, contraataque y Primigenios).
- Física de capa, estelas de espada por forma, ojos que arden en forma roja.
- El Reflejo como variante de ceniza del mismo modelo.

## Fase 3 — El puerto gris

- Escenario con Quixel Megascans: piedra, madera, barcos, niebla volumétrica, eclipse en el cielo.
- Postproceso de desaturación del Eclipse.
- Niagara: ceniza, tinta, chispas, seis alas, deshilado de la ejecución.
- Sonido y música: melodía interrumpida, parrys, silencio.

## Fase 4 — Pulido y prueba

- Equilibrio: ventanas de parry justas, daño serio pero legible, primer ataque Primigenio enemigo hacia su tercer turno.
- Prueba con jugadores: ¿la ventana del parry perfecto se siente justa o cruel? Ahí vive el juego.
- Build jugable para compartir.

## Después

Si el duelo funciona: más enemigos y jefes (Germain, la Estrella Oscura), exploración entre mundos por el Pasillo de las Puertas, y la historia de la novela adaptada por capítulos.
