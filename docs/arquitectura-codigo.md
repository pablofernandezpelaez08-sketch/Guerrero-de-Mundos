# Arquitectura del código

Núcleo en C++ (lógica, testeable y editable fuera del editor) y
presentación en Blueprints (animaciones, cámara, sonido, VFX, UI).
Los Blueprints son binarios: por eso todo lo que importa vive en `Source/`.

## Mapa de clases

```
Source/GuerreroDeMundos/
  GuerreroDeMundos.Build.cs        Dependencias del módulo (EnhancedInput incluido)
  Combat/
    GDMCombatTypes.h               Enums y structs de datos del combate
    GDMCombatantComponent.h/.cpp   Recursos de un combatiente + delegados UI
    GDMBattleManager.h/.cpp        Orquesta el duelo (estados y reglas)
  Characters/
    GDMCharacter.h/.cpp            Paul: tercera persona + defensa delegada
    GDMEnemyCharacter.h/.cpp       El Reflejo: técnicas configurables
  Game/
    GDMGameMode.h/.cpp             GameMode por defecto (Pawn = GDMCharacter)
```

### GDMCombatTypes

- `EGDMForm`: Dorada / Roja / Plateada.
- `EGDMBattlePhase`: Apertura, TurnoJugador, RafagaEnemiga, Contraataque,
  ResolviendoAccion, Victoria, Derrota.
- `EGDMParryGrade`: Perfecto, Bueno, Esquiva, Fallo, ContraataquePrimigenio.
- `FGDMFlurryHit`: un golpe de ráfaga con `ImpactTime` exacto, daño y tipo
  (Normal, Pesado, Finta, Primigenio).
- `FGDMEnemyTechnique`: nombre, etiqueta de ritmo y lista de golpes.
- `FGDMAbilityDef`: habilidad del jugador con coste en PA/Primigenios,
  daño, Fractura y forma requerida. Pensada para DataTables/Blueprint.

### GDMCombatantComponent

Salud, aguante, PA (máx. 10, inicio 4), Barra Primigenia que otorga
Puntos Primigenios (máx. 3), Fractura (quebrado al 100, +50% daño
recibido), Recuerdos (curaciones limitadas) y forma actual.
Métodos de gastar/ganar con validación y delegados
`OnHealthChanged`, `OnStaminaChanged`, `OnActionPointsChanged`,
`OnPrimordialPointsChanged`, `OnBroken`, `OnDeath` para la UI.

### GDMBattleManager

El árbitro del duelo. No sabe de animaciones: emite eventos
BlueprintImplementable (`OnPlayerActionAnim`, `OnEnemyHitAnim`,
`OnPerfectParryFX`, `OnPrimordialWarning`, `OnExecutionFX`,
`OnEnemySplitRequested`, `OnVictoryFX`, `OnDefeatFX`) y delegados
(`OnPhaseChanged`, `OnEclipseChanged`, `OnParryResolved`,
`OnTechniqueAnnounced`) para que Blueprint ponga la presentación.

Equilibrio expuesto como propiedades editables: ventanas de parry,
costes de aguante, carga Primigenia, umbral del contraataque,
turno de la primera «Luz negativa».

### GDMCharacter / GDMEnemyCharacter

Paul: cápsula, spring arm + cámara, caminar/correr, Enhanced Input
(acciones asignables en Blueprint) y `Parry()` / `Dodge()` /
`PrimordialCounter()` que delegan en el BattleManager.
El Reflejo: componente de combate con más salud y técnicas editables;
si no define patrones, el manager usa los suyos por defecto.

## Cómo fluye un turno

1. **Apertura.** `StartBattle()` reinicia recursos y lanza la primera
   ráfaga antes de tu turno: intensidad desde el primer momento.
2. **Ráfaga enemiga.** El manager elige técnica (patrones del enemigo o
   por defecto), la anuncia con `OnTechniqueAnnounced` (nombre + ritmo)
   y programa los golpes por `ImpactTime`. En cada Tick avisa a
   Blueprint 0,45 s antes de cada impacto para lanzar la animación.
3. **Defensa.** Tu input llega a `TryParry()` / `TryDodge()` /
   `TryPrimordialCounter()`. Se busca el golpe sin resolver más cercano
   a su impacto y se califica por ventana (perfecta/buena, acortadas
   por el Eclipse). Machacar el botón gasta aguante y bloquea el input.
   «Luz negativa» (golpe Primigenio) ignora el parry normal: solo el
   Contraataque Primigenio, gastando 1 punto, lo resuelve bien.
4. **Resolución de cada golpe.** Perfecto: +1 PA, aguante devuelto,
   carga Primigenia creciente con la cadena, Fractura al atacante y el
   Eclipse baja (vuelve el color). Bueno: daño reducido. Esquiva:
   +1 PA pero el Eclipse sube. Fallo: daño completo y cadena rota.
   Si nadie actúa, el golpe entra al pasar su ventana.
5. **Contraataque.** Si la cadena de perfectos de la ráfaga alcanza el
   umbral, «Donde cortar» golpea con daño y Fractura proporcionales.
6. **Turno del jugador.** Acciones con coste validado:
   `UseBasicAttack` (0 PA, gana PA), `ChangeSwordForm` (1 PA, no termina
   el turno), `UseAbility` (habilidades por forma), `UsePrimordialAttack`
   (1 punto, efecto según forma), `UseNuncaExistio` (10 PA + 1 punto:
   ejecuta al ≤30% o hace ~40% de la salud total) y `UseNamingHeal`
   (4 PA + 1 Recuerdo).
7. **Eclipse y fases.** Cada acción sube el Eclipse; `OnEclipseChanged`
   alimenta el postproceso de desaturación. Al bajar el Reflejo del 50%
   se pide su división (`OnEnemySplitRequested`): Blueprint spawnea el
   segundo y lo registra con `RegisterAdditionalEnemy` para el 1 vs 2.
   Un enemigo con Fractura al 100 queda quebrado y pierde su turno.
8. **Fin.** Victoria: el Eclipse cae a cero y el color vuelve.
   Derrota: «EL COLOR SE APAGA» con frase críptica y reintento inmediato
   (volver a llamar a `StartBattle()`).

## Decisiones y límites de este esqueleto

- Sin assets binarios: montajes, Input Actions, materiales y mapas se
  crean en el editor y se asignan en Blueprints hijos
  (ver `docs/INSTALACION.md` y `Content/README.md`).
- La cámara de combate cinematográfica y la UI son presentación:
  se construyen en Blueprint respondiendo a los eventos del manager.
- Los tiempos de impacto viven en los datos de técnica; al animar,
  deben coincidir con los Anim Notify de cada golpe.
- Equilibrio inicial orientativo, pensado para ajustarse jugando:
  la pregunta clave sigue siendo si la ventana del parry perfecto
  se siente justa o cruel.
