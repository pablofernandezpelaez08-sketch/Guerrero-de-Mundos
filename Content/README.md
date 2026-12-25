# Content — assets binarios

Aquí van los assets de Unreal (`.uasset`, `.umap`): Blueprints, mapas,
mallas, materiales, animaciones, sonido. Son binarios: **Git LFS es
obligatorio** (ya está configurado en `.gitattributes`). Antes del primer
commit con assets, instala Git LFS y ejecuta `git lfs install`.

Este README existe para que la carpeta viaje en el repositorio aunque
todavía no haya assets. No lo borres hasta que haya contenido real.

## Carpetas sugeridas

```
Content/
  Maps/            L_PuertoGris (greybox -> arena final), L_PasilloDeLasPuertas
  Blueprints/
    Personajes/    BP_Paul (hijo de GDMCharacter), BP_Reflejo (hijo de GDMEnemyCharacter)
    Combate/       BP_BattleManager (hijo de GDMBattleManager)
    UI/            WBP_HUDCombate, WBP_MenuAcciones
  Input/           IA_Move, IA_Look, IA_Run, IA_Parry, IA_Dodge,
                   IA_PrimordialCounter, IMC_Default
  Personajes/
    Paul/          Malla, esqueleto, Animation Blueprint, montajes
    Reflejo/       Variante ceniza del mismo modelo
  Animaciones/     Clips de Mixamo retargeteados + animaciones firma
  Entorno/
    PuertoGris/    Kit modular del muelle, barcos, faroles, silla y taza
  Materiales/      Eclipse (postproceso de desaturación), estelas de espada
  Efectos/         Niagara: ceniza, tinta, chispas, seis alas, deshilado
  Audio/           Melodía interrumpida, parrys, silencio del Eclipse
```

## Reglas

- Nada de assets gigantes sin LFS: un `.uasset` sin LFS arruina el historial.
- Los Blueprints hijos guardan la presentación (montajes, materiales,
  cámara, sonido). La lógica vive en C++ (`Source/GuerreroDeMundos/`).
- Nombres con prefijo: `BP_`, `WBP_`, `IA_`, `IMC_`, `L_`, `M_`, `SM_`, `SK_`, `AM_` (montajes).
