# Instalación y primera prueba

Guía paso a paso para abrir el proyecto en tu PC con Windows y ver a Paul
moverse por el puerto gris. Sin prisa: la primera compilación tarda.

## Requisitos orientativos de PC

- Windows 10/11 de 64 bits.
- CPU de 4 núcleos o más (recomendado 8).
- 16 GB de RAM mínimo; **32 GB recomendados** para Unreal 5 con Lumen.
- Tarjeta gráfica dedicada con 8 GB de VRAM o más (RTX 3060 o similar en adelante).
- SSD con **100 GB libres** (motor + proyecto + caché de shaders).
- Conexión para descargar el motor (varias decenas de GB).

Si tu PC va justo, baja la calidad de escalabilidad del editor a Media/Baja
y desactiva Lumen en los ajustes del proyecto mientras prototipas.

## 1. Instalar las herramientas

1. **Epic Games Launcher**: descárgalo de unrealengine.com e instálalo.
   Dentro, pestaña *Unreal Engine → Library*, instala **Unreal Engine 5.9**
   (el proyecto declara 5.9, la versión instalada en el PC de Pablo).
2. **Visual Studio** (Community, gratis): para UE 5.9 se recomienda
   **Visual Studio 2026**; también sirve Visual Studio 2022 17.14 o
   posterior. En el instalador marca la carga de trabajo
   **«Desarrollo de juegos con C++»** (*Game development with C++*).
   Incluye el compilador y el SDK de Windows que Unreal necesita.
3. **Git** y **Git LFS**: instala Git, luego Git LFS desde git-lfs.com y
   ejecuta una vez en una terminal: `git lfs install`.

## 2. Clonar el repositorio

```powershell
git clone https://github.com/pablofernandezpelaez08-sketch/Guerrero-de-Mundos.git
cd Guerrero-de-Mundos
```

## 3. Generar archivos de proyecto y compilar

1. Clic derecho en `GuerreroDeMundos.uproject` →
   **Generate Visual Studio project files**.
   (Si no aparece la opción, abre el `.uproject` y acepta compilar los
   módulos que faltan; Unreal lo hará por ti la primera vez.)
2. Abre `GuerreroDeMundos.sln` en Visual Studio, configuración
   **Development Editor**, plataforma **Win64**, y compila (Ctrl+Shift+B).
3. Abre `GuerreroDeMundos.uproject`. La primera vez compila shaders:
   puede tardar un buen rato. Café y paciencia.

## 4. Crear el mapa greybox del puerto

1. *File → New Level → Empty Level*. Guárdalo como
   `Content/Maps/L_PuertoGris`.
2. Coloca un suelo grande (cubo escalado), cajas que hagan de muelle,
   barcos y faroles, una luz direccional baja, niebla exponencial y un
   *Player Start*.
3. En *World Settings*, pon **GameMode Override** = `GDMGameMode`
   (o un Blueprint hijo cuando exista).
4. Descomenta las dos líneas de mapa en `Config/DefaultEngine.ini`
   para que el proyecto arranque en este nivel.

## 5. Crear los Blueprints hijos

En `Content/Blueprints/` crea Blueprints con estas clases padre:

| Blueprint | Clase padre C++ | Qué asignar |
|---|---|---|
| `BP_Paul` | `GDMCharacter` | Malla/esqueleto, Animation Blueprint, montajes, Input Actions |
| `BP_Reflejo` | `GDMEnemyCharacter` | Malla ceniza, montajes, técnicas si quieres patrones propios |
| `BP_BattleManager` | `GDMBattleManager` | Eventos de presentación: cámara, sonido, VFX, UI |

Coloca en el nivel un `BP_Reflejo` y un `BP_BattleManager`. Al empezar
el duelo (desde Blueprint o UI) hay que llamar a
`RegisterCombatants(Combat de Paul, [BP_Reflejo])` y luego `StartBattle()`.

## 6. Input (Enhanced Input)

En `Content/Input/` crea los Input Actions y el Mapping Context:

- `IA_Move` (Axis2D), `IA_Look` (Axis2D), `IA_Run` (bool),
  `IA_Parry` (bool), `IA_Dodge` (bool), `IA_PrimordialCounter` (bool).
- `IMC_Default` con teclas: WASD mover, ratón mirar, Shift correr,
  **clic derecho o F = parry**, **Espacio = esquiva**,
  **Q = Contraataque Primigenio** (ajustable a tu gusto).
- Asigna el contexto y las acciones en `BP_Paul` (categoría Input).

## 7. Maniquí de Mixamo (movimiento provisional)

1. En mixamo.com elige un personaje y animaciones: *Idle*, *Walking*,
   *Running*, *Dodging* y un golpe de espada.
2. Descarga en formato FBX para Unreal (sin piel para animaciones extra).
3. Importa a `Content/Animaciones/` y retargetea al esqueleto que uses
   en `BP_Paul`. Crea un Animation Blueprint con una máquina de estados
   reposo → caminar → correr según la velocidad.
4. Asigna montajes provisionales en `BP_Paul` y `BP_Reflejo`
   (parry, esquiva, ataque). Sin montajes el combate funciona igual:
   solo faltará la presentación.

## 8. Probar

Pulsa **Play**. Deberías poder caminar/correr por el greybox y, al
iniciar el duelo, recibir la ráfaga de apertura: parry con tu tecla
cuando el golpe esté a punto de impactar. Si encadenas parrys perfectos
verás subir los PA y la Barra Primigenia en cuanto conectes la UI
(los delegados de `GDMCombatantComponent` y `GDMBattleManager` están
pensados para eso; ver `docs/arquitectura-codigo.md`).

## Problemas comunes

- **«Missing modules» al abrir el .uproject**: compila desde Visual
  Studio (paso 3) o acepta que Unreal compile al abrir.
- **No aparece «Generate Visual Studio project files»**: reinstala el
  Launcher o asocia la extensión `.uproject` a Unreal; también puedes
  generar desde el editor (*Tools → Generate Visual Studio project*).
- **Error de compilación por SDK/compilador**: revisa que Visual Studio
  2022 tenga la carga «Desarrollo de juegos con C++» completa.
- **Git avisa de archivos grandes**: falta Git LFS; ejecuta
  `git lfs install` y vuelve a clonar si ya bajaste assets.
- **El editor va lento**: baja *Engine Scalability* a Media, cierra
  programas y deja que termine de compilar shaders la primera vez.
- **Paul no se mueve**: faltan los Input Actions asignados en `BP_Paul`
  o el Mapping Context (paso 6).
- **El duelo no empieza**: falta llamar a `RegisterCombatants` y
  `StartBattle` en el BattleManager colocado en el nivel.
