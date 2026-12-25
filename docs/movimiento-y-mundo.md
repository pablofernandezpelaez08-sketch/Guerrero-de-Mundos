# Movimiento y mundo

Cómo pasa Paul de diseño a personaje que se mueve, y cómo se construye el mundo en Unreal Engine 5.

## 1. Darle movimiento a Paul

Un personaje 3D se mueve en tres capas:

1. **Modelo** — la malla de Paul (armadura, capa, espada) creada desde las hojas de personaje.
2. **Esqueleto (rig)** — huesos dentro del modelo: cadera, columna, brazos, cabeza, dedos y huesos extra para la capa. Sin esqueleto no hay animación.
3. **Animaciones** — clips que mueven los huesos. Se mezclan en una máquina de estados (Animation Blueprint): reposo → caminar → correr → esquivar, con montajes (Animation Montages) para acciones de combate que interrumpen lo demás: atacar, parry, contraataque, Primigenios, recibir daño, morir.

### Animaciones mínimas de la vertical slice

Exploración: reposo (respiración, capa al viento), caminar, correr, girar, parar.
Combate: desenvainar, combo básico de 3 cortes, parry perfecto, parry bueno, esquiva, recibir golpe, quebrado, contraataque *Donde cortar*, cambio de forma, Nombrar, los tres Primigenios, *Nunca existió*, victoria, muerte.
Enemigo: las mismas reutilizadas para el Reflejo (es la misma silueta) con ritmos propios por técnica, más la división en dos y el deshilado de la ejecución.

### De dónde salen las animaciones

- **Mixamo** (gratis): caminar, correr, esquivar, golpes de espada genéricos para empezar. Se retargetean al esqueleto de Paul.
- **Animación a mano en Blender/Unreal**: los momentos firma (parry perfecto, contraataque, Primigenios) merecen animación propia.
- **Captura de movimiento** (más adelante): con el móvil y herramientas de IA de mocap se puede grabar a una persona con una espada de juguete y convertirlo en animación. Expedition 33 usó mocap con actores; nosotros podemos empezar humildes.

### Movimiento de combate

- **Root motion**: los ataques desplazan al personaje desde la propia animación (la embestida del contraataque, el paso atrás de la esquiva). Da peso soulslike.
- **Ventanas de impacto**: cada golpe enemigo tiene un instante exacto de impacto marcado en la animación (Anim Notify). El parry se juzga contra ese instante: perfecto / bueno / fallo. Así el ritmo que diseñamos en el prototipo se traslada tal cual.
- **Cámara**: en exploración, tercera persona tras Paul. En combate, cámara cinematográfica que se recoloca por turno: tras Paul al atacar, frontal en la ráfaga enemiga para leer los golpes, zoom en el parry perfecto y en los Primigenios.
- **Capa y espada**: física de tela para la capa; estela de color según la forma; la espada larguísima exige cuidar que no atraviese el suelo ni la cámara.

## 2. Crear el mundo

El mundo no se hace entero: se hace **una zona perfecta** y se crece desde ahí.

### La vertical slice: el puerto gris

Una arena explorable pequeña (el muelle del prólogo) que sirve de exploración y de combate:

- **Greybox primero**: cajas grises con las medidas reales — muelle, barcos, faroles, la silla vacía — para probar cámara, movimiento y distancias del duelo sin arte.
- **Kit modular**: piezas reutilizables (suelo de piedra, muros, arcos, farolas, cajas, barriles) con materiales de Quixel Megascans, gratis con Unreal.
- **Iluminación**: cielo con eclipse, niebla volumétrica, faroles apagados, un solo punto cálido (la taza de té). Lumen para luz global en tiempo real.
- **Postproceso del Eclipse**: desaturación progresiva controlada por el sistema de combate; el color vuelve en ondas desde los parrys perfectos.
- **Ambiente vivo**: ceniza cayendo (Niagara), agua quieta como plomo, velas azules sin viento, sonido de puerto detenido.

### El mundo completo, por zonas de la novela

Cada zona es un nivel conectado por el **Pasillo de las Puertas**, que funciona como hub: un corredor de ventanas-estrella donde cada puerta lleva a un mundo. Eso nos permite crecer zona a zona sin un mapa abierto gigante:

1. El puerto gris (prólogo) — tutorial y primer duelo.
2. La ciudad que olvidó el cielo — exploración y archivo de Elara.
3. El Pasillo de las Puertas — hub entre mundos.
4. Mewni y el mar de los mundos — zonas posteriores.
5. El fin del cielo — duelo final contra Germain / la Estrella Oscura.

## 3. Orden de trabajo

1. Instalar Unreal Engine 5 y crear el proyecto C++ dentro del repositorio.
2. Greybox del puerto + muñeco que camina, corre y esquiva (Mixamo).
3. Sistema de combate en C++ con muñecos: ráfagas, parry, aguante, PA, Primigenios.
4. Modelo de Paul + rig + animaciones firma.
5. Arte del puerto, iluminación, Eclipse, sonido.
6. Prueba con jugadores y equilibrio.

Cada paso se sube al repositorio para trabajar en equipo: código y documentos por un lado, proyecto de Unreal por otro.
