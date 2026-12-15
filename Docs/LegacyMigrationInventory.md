# DamageBehaviorsSystem v2 — инвентарь legacy-идентификации (этап 1.2)

Снимок состояния проекта на 2026-11-30 для ручной миграции «имя → gameplay tag». Собран чтением открытого редактора через MCP; **ни один ассет проекта намеренно не изменялся**.

## Что делать — сводка

| # | Что | Сколько | Раздел |
| --- | --- | --- | --- |
| 1 | Notify `ANS_InvokeDamageBehavior` / `ANS_GodreaperInvokeDamageBehavior` с заполненным `Name` и **пустым `Tag`** | **262** notify в 194 ассетах | [A](#a-notify-без-tag) |
| 2 | Behaviors в Blueprint defaults с **пустым `Tags`** (без повторов по наследованию) | **179** behaviors в 57 ассетах | [B](#b-behaviors-без-tags) |
| 3 | Узлы Blueprint, вызывающие строковые `InvokeDamageBehavior` / `GetDamageBehavior` | **80** узлов в 41 ассетах | [C](#c-blueprint-вызовы-строковых-функций) |
| 4 | Выбор капсул по имени (`HitRegistratorsNames`) вместо тегов | у **всех** behaviors (250 уникальных пар «ассет / source / имя капсулы») | [D](#d-капсулы-выбираются-по-имени) |

> **Это рабочий список, а не доказательство полноты.** Что именно не проверено — в разделе [«Что НЕ покрыто»](#что-не-покрыто).

## A. Notify без Tag

Всего объектов notify в проекте: **507** (в 322 ассетах). Из них:

- **262** — `Tag` пуст, `Name` заполнен → **нужно проставить Tag** (список ниже);
- **66** — `Tag` уже выставлен, а старый `Name` остался → переведены, делать ничего не нужно (можно очистить `Name` позже);
- **73** — `Name = DmgBehDefault`, `Tag` выставлен. ⚠ Скорее всего это **авто-миграция при загрузке** (`ApplyLegacyMigration` → `DamageBehaviors.Default`): в памяти редактора тег есть, а на диске может быть только старое имя. Чтобы тег закрепился, такие ассеты нужно открыть и пересохранить.

Ниже — по legacy-имени. Рядом с ассетом `×N` — сколько таких notify в нём. Какой тег поставить, решает владелец контента: имя автоматически в тег не переводится.

### `DmgBeh_Destruct` — 85 notify в 82 ассетах

- [AS_Sword_Jump_Fall_Loop](../../../Content/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Interactions/Props/Stalactite/AS_Sword_Jump_Fall_Loop.uasset) — `/Game/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Interactions/Props/Stalactite/AS_Sword_Jump_Fall_Loop`
- [AS_Sword_Jump_Land_High](../../../Content/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Interactions/Props/Stalactite/AS_Sword_Jump_Land_High.uasset) — `/Game/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Interactions/Props/Stalactite/AS_Sword_Jump_Land_High`
- [AM_GR_Dodge_Jog_BL](../../../Content/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Traversal/Dodge/AM_GR_Dodge_Jog_BL.uasset) — `/Game/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Traversal/Dodge/AM_GR_Dodge_Jog_BL`
- [AM_GR_Dodge_Jog_BR](../../../Content/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Traversal/Dodge/AM_GR_Dodge_Jog_BR.uasset) — `/Game/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Traversal/Dodge/AM_GR_Dodge_Jog_BR`
- [AM_GR_Dodge_Jog_B_L](../../../Content/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Traversal/Dodge/AM_GR_Dodge_Jog_B_L.uasset) — `/Game/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Traversal/Dodge/AM_GR_Dodge_Jog_B_L`
- [AM_GR_Dodge_Jog_B_R](../../../Content/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Traversal/Dodge/AM_GR_Dodge_Jog_B_R.uasset) — `/Game/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Traversal/Dodge/AM_GR_Dodge_Jog_B_R`
- [AM_GR_Dodge_Jog_FL_L](../../../Content/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Traversal/Dodge/AM_GR_Dodge_Jog_FL_L.uasset) — `/Game/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Traversal/Dodge/AM_GR_Dodge_Jog_FL_L`
- [AM_GR_Dodge_Jog_FL_R](../../../Content/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Traversal/Dodge/AM_GR_Dodge_Jog_FL_R.uasset) — `/Game/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Traversal/Dodge/AM_GR_Dodge_Jog_FL_R`
- [AM_GR_Dodge_Jog_FR_L](../../../Content/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Traversal/Dodge/AM_GR_Dodge_Jog_FR_L.uasset) — `/Game/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Traversal/Dodge/AM_GR_Dodge_Jog_FR_L`
- [AM_GR_Dodge_Jog_FR_R](../../../Content/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Traversal/Dodge/AM_GR_Dodge_Jog_FR_R.uasset) — `/Game/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Traversal/Dodge/AM_GR_Dodge_Jog_FR_R`
- [AM_GR_Dodge_Jog_F_L](../../../Content/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Traversal/Dodge/AM_GR_Dodge_Jog_F_L.uasset) — `/Game/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Traversal/Dodge/AM_GR_Dodge_Jog_F_L`
- [AM_GR_Dodge_Jog_F_R](../../../Content/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Traversal/Dodge/AM_GR_Dodge_Jog_F_R.uasset) — `/Game/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Traversal/Dodge/AM_GR_Dodge_Jog_F_R`
- [AM_GR_Dodge_Jog_L](../../../Content/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Traversal/Dodge/AM_GR_Dodge_Jog_L.uasset) — `/Game/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Traversal/Dodge/AM_GR_Dodge_Jog_L`
- [AM_GR_Dodge_Jog_R](../../../Content/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Traversal/Dodge/AM_GR_Dodge_Jog_R.uasset) — `/Game/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Traversal/Dodge/AM_GR_Dodge_Jog_R`
- [AM_GR_Dodge_Jog_BL_L](../../../Content/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Traversal/DodgeNew/AM_GR_Dodge_Jog_BL_L.uasset) — `/Game/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Traversal/DodgeNew/AM_GR_Dodge_Jog_BL_L`
- [AM_GR_Dodge_Jog_BL_R](../../../Content/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Traversal/DodgeNew/AM_GR_Dodge_Jog_BL_R.uasset) — `/Game/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Traversal/DodgeNew/AM_GR_Dodge_Jog_BL_R`
- [AM_GR_Dodge_Jog_BR_L](../../../Content/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Traversal/DodgeNew/AM_GR_Dodge_Jog_BR_L.uasset) — `/Game/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Traversal/DodgeNew/AM_GR_Dodge_Jog_BR_L`
- [AM_GR_Dodge_Jog_BR_R](../../../Content/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Traversal/DodgeNew/AM_GR_Dodge_Jog_BR_R.uasset) — `/Game/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Traversal/DodgeNew/AM_GR_Dodge_Jog_BR_R`
- [AM_GR_Dodge_Jog_B_L](../../../Content/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Traversal/DodgeNew/AM_GR_Dodge_Jog_B_L.uasset) — `/Game/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Traversal/DodgeNew/AM_GR_Dodge_Jog_B_L`
- [AM_GR_Dodge_Jog_B_R](../../../Content/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Traversal/DodgeNew/AM_GR_Dodge_Jog_B_R.uasset) — `/Game/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Traversal/DodgeNew/AM_GR_Dodge_Jog_B_R`
- [AM_GR_Dodge_Jog_FL_L](../../../Content/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Traversal/DodgeNew/AM_GR_Dodge_Jog_FL_L.uasset) — `/Game/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Traversal/DodgeNew/AM_GR_Dodge_Jog_FL_L`
- [AM_GR_Dodge_Jog_FL_R](../../../Content/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Traversal/DodgeNew/AM_GR_Dodge_Jog_FL_R.uasset) — `/Game/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Traversal/DodgeNew/AM_GR_Dodge_Jog_FL_R`
- [AM_GR_Dodge_Jog_FR_L](../../../Content/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Traversal/DodgeNew/AM_GR_Dodge_Jog_FR_L.uasset) — `/Game/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Traversal/DodgeNew/AM_GR_Dodge_Jog_FR_L`
- [AM_GR_Dodge_Jog_FR_R](../../../Content/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Traversal/DodgeNew/AM_GR_Dodge_Jog_FR_R.uasset) — `/Game/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Traversal/DodgeNew/AM_GR_Dodge_Jog_FR_R`
- [AM_GR_Dodge_Jog_F_L](../../../Content/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Traversal/DodgeNew/AM_GR_Dodge_Jog_F_L.uasset) — `/Game/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Traversal/DodgeNew/AM_GR_Dodge_Jog_F_L`
- [AM_GR_Dodge_Jog_F_R](../../../Content/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Traversal/DodgeNew/AM_GR_Dodge_Jog_F_R.uasset) — `/Game/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Traversal/DodgeNew/AM_GR_Dodge_Jog_F_R`
- [AM_GR_Dodge_Jog_L](../../../Content/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Traversal/DodgeNew/AM_GR_Dodge_Jog_L.uasset) — `/Game/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Traversal/DodgeNew/AM_GR_Dodge_Jog_L`
- [AM_GR_Dodge_Jog_R](../../../Content/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Traversal/DodgeNew/AM_GR_Dodge_Jog_R.uasset) — `/Game/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Traversal/DodgeNew/AM_GR_Dodge_Jog_R`
- [AM_GR_DashRoll_B](../../../Content/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Traversal/Roll/AM_GR_DashRoll_B.uasset) — `/Game/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Traversal/Roll/AM_GR_DashRoll_B`
- [AM_GR_DashRoll_BL](../../../Content/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Traversal/Roll/AM_GR_DashRoll_BL.uasset) — `/Game/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Traversal/Roll/AM_GR_DashRoll_BL`
- [AM_GR_DashRoll_BR](../../../Content/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Traversal/Roll/AM_GR_DashRoll_BR.uasset) — `/Game/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Traversal/Roll/AM_GR_DashRoll_BR`
- [AM_GR_DashRoll_F](../../../Content/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Traversal/Roll/AM_GR_DashRoll_F.uasset) — `/Game/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Traversal/Roll/AM_GR_DashRoll_F`
- [AM_GR_DashRoll_FL](../../../Content/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Traversal/Roll/AM_GR_DashRoll_FL.uasset) — `/Game/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Traversal/Roll/AM_GR_DashRoll_FL`
- [AM_GR_DashRoll_FR](../../../Content/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Traversal/Roll/AM_GR_DashRoll_FR.uasset) — `/Game/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Traversal/Roll/AM_GR_DashRoll_FR`
- [AM_GR_DashRoll_L](../../../Content/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Traversal/Roll/AM_GR_DashRoll_L.uasset) — `/Game/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Traversal/Roll/AM_GR_DashRoll_L`
- [AM_GR_DashRoll_R](../../../Content/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Traversal/Roll/AM_GR_DashRoll_R.uasset) — `/Game/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Traversal/Roll/AM_GR_DashRoll_R`
- [AM_GR_DashRoll_B](../../../Content/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Traversal/RollNew/AM_GR_DashRoll_B.uasset) — `/Game/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Traversal/RollNew/AM_GR_DashRoll_B`
- [AM_GR_DashRoll_BL_R](../../../Content/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Traversal/RollNew/AM_GR_DashRoll_BL_R.uasset) — `/Game/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Traversal/RollNew/AM_GR_DashRoll_BL_R`
- [AM_GR_DashRoll_BR_R](../../../Content/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Traversal/RollNew/AM_GR_DashRoll_BR_R.uasset) — `/Game/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Traversal/RollNew/AM_GR_DashRoll_BR_R`
- [AM_GR_DashRoll_F](../../../Content/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Traversal/RollNew/AM_GR_DashRoll_F.uasset) — `/Game/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Traversal/RollNew/AM_GR_DashRoll_F`
- [AM_GR_DashRoll_FL_L](../../../Content/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Traversal/RollNew/AM_GR_DashRoll_FL_L.uasset) — `/Game/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Traversal/RollNew/AM_GR_DashRoll_FL_L`
- [AM_GR_DashRoll_FR_L](../../../Content/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Traversal/RollNew/AM_GR_DashRoll_FR_L.uasset) — `/Game/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Traversal/RollNew/AM_GR_DashRoll_FR_L`
- [AM_GR_DashRoll_L](../../../Content/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Traversal/RollNew/AM_GR_DashRoll_L.uasset) — `/Game/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Traversal/RollNew/AM_GR_DashRoll_L`
- [AM_GR_DashRoll_R](../../../Content/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Traversal/RollNew/AM_GR_DashRoll_R.uasset) — `/Game/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Traversal/RollNew/AM_GR_DashRoll_R`
- [AM_Shakal_TW_Attack_Dodge_L](../../../Content/Bogatyr/Characters/Shakal/AnimSystem/Animations/Attacks/Shakal_TW/AM_Shakal_TW_Attack_Dodge_L.uasset) ×2 — `/Game/Bogatyr/Characters/Shakal/AnimSystem/Animations/Attacks/Shakal_TW/AM_Shakal_TW_Attack_Dodge_L`
- [AM_Shakal_TW_Attack_Dodge_R](../../../Content/Bogatyr/Characters/Shakal/AnimSystem/Animations/Attacks/Shakal_TW/AM_Shakal_TW_Attack_Dodge_R.uasset) ×2 — `/Game/Bogatyr/Characters/Shakal/AnimSystem/Animations/Attacks/Shakal_TW/AM_Shakal_TW_Attack_Dodge_R`
- [AM_Shakal_Dodge_01_B](../../../Content/Bogatyr/Characters/Shakal/AnimSystem/Animations/Dodges/AM_Shakal_Dodge_01_B.uasset) ×2 — `/Game/Bogatyr/Characters/Shakal/AnimSystem/Animations/Dodges/AM_Shakal_Dodge_01_B`
- [AM_Shakal_Dodge_01_FL](../../../Content/Bogatyr/Characters/Shakal/AnimSystem/Animations/Dodges/AM_Shakal_Dodge_01_FL.uasset) — `/Game/Bogatyr/Characters/Shakal/AnimSystem/Animations/Dodges/AM_Shakal_Dodge_01_FL`
- [AM_Shakal_Dodge_01_FR](../../../Content/Bogatyr/Characters/Shakal/AnimSystem/Animations/Dodges/AM_Shakal_Dodge_01_FR.uasset) — `/Game/Bogatyr/Characters/Shakal/AnimSystem/Animations/Dodges/AM_Shakal_Dodge_01_FR`
- [AM_Vampire_Quadruped_Dodge_B](../../../Content/Bogatyr/Characters/Vampire/AnimSystem/Animations/Dodges/AM_Vampire_Quadruped_Dodge_B.uasset) — `/Game/Bogatyr/Characters/Vampire/AnimSystem/Animations/Dodges/AM_Vampire_Quadruped_Dodge_B`
- [AM_Vampire_Quadruped_Dodge_L](../../../Content/Bogatyr/Characters/Vampire/AnimSystem/Animations/Dodges/AM_Vampire_Quadruped_Dodge_L.uasset) — `/Game/Bogatyr/Characters/Vampire/AnimSystem/Animations/Dodges/AM_Vampire_Quadruped_Dodge_L`
- [AM_Vampire_Quadruped_Dodge_R](../../../Content/Bogatyr/Characters/Vampire/AnimSystem/Animations/Dodges/AM_Vampire_Quadruped_Dodge_R.uasset) — `/Game/Bogatyr/Characters/Vampire/AnimSystem/Animations/Dodges/AM_Vampire_Quadruped_Dodge_R`
- [AS_Sword_Jump_Fall_Loop](../../../Content/_DEPRECATED/GodReaper/AnimSystem/Animations/Interactions/Props/Stalactite/AS_Sword_Jump_Fall_Loop.uasset) — `/Game/_DEPRECATED/GodReaper/AnimSystem/Animations/Interactions/Props/Stalactite/AS_Sword_Jump_Fall_Loop`
- [AS_Sword_Jump_Land_High](../../../Content/_DEPRECATED/GodReaper/AnimSystem/Animations/Interactions/Props/Stalactite/AS_Sword_Jump_Land_High.uasset) — `/Game/_DEPRECATED/GodReaper/AnimSystem/Animations/Interactions/Props/Stalactite/AS_Sword_Jump_Land_High`
- [AM_GR_Dodge_Jog_BL](../../../Content/_DEPRECATED/GodReaper/AnimSystem/Animations/Traversal/Dodge/AM_GR_Dodge_Jog_BL.uasset) — `/Game/_DEPRECATED/GodReaper/AnimSystem/Animations/Traversal/Dodge/AM_GR_Dodge_Jog_BL`
- [AM_GR_Dodge_Jog_BR](../../../Content/_DEPRECATED/GodReaper/AnimSystem/Animations/Traversal/Dodge/AM_GR_Dodge_Jog_BR.uasset) — `/Game/_DEPRECATED/GodReaper/AnimSystem/Animations/Traversal/Dodge/AM_GR_Dodge_Jog_BR`
- [AM_GR_Dodge_Jog_B_L](../../../Content/_DEPRECATED/GodReaper/AnimSystem/Animations/Traversal/Dodge/AM_GR_Dodge_Jog_B_L.uasset) — `/Game/_DEPRECATED/GodReaper/AnimSystem/Animations/Traversal/Dodge/AM_GR_Dodge_Jog_B_L`
- [AM_GR_Dodge_Jog_B_R](../../../Content/_DEPRECATED/GodReaper/AnimSystem/Animations/Traversal/Dodge/AM_GR_Dodge_Jog_B_R.uasset) — `/Game/_DEPRECATED/GodReaper/AnimSystem/Animations/Traversal/Dodge/AM_GR_Dodge_Jog_B_R`
- [AM_GR_Dodge_Jog_FL_L](../../../Content/_DEPRECATED/GodReaper/AnimSystem/Animations/Traversal/Dodge/AM_GR_Dodge_Jog_FL_L.uasset) — `/Game/_DEPRECATED/GodReaper/AnimSystem/Animations/Traversal/Dodge/AM_GR_Dodge_Jog_FL_L`
- [AM_GR_Dodge_Jog_FL_R](../../../Content/_DEPRECATED/GodReaper/AnimSystem/Animations/Traversal/Dodge/AM_GR_Dodge_Jog_FL_R.uasset) — `/Game/_DEPRECATED/GodReaper/AnimSystem/Animations/Traversal/Dodge/AM_GR_Dodge_Jog_FL_R`
- [AM_GR_Dodge_Jog_FR_L](../../../Content/_DEPRECATED/GodReaper/AnimSystem/Animations/Traversal/Dodge/AM_GR_Dodge_Jog_FR_L.uasset) — `/Game/_DEPRECATED/GodReaper/AnimSystem/Animations/Traversal/Dodge/AM_GR_Dodge_Jog_FR_L`
- [AM_GR_Dodge_Jog_FR_R](../../../Content/_DEPRECATED/GodReaper/AnimSystem/Animations/Traversal/Dodge/AM_GR_Dodge_Jog_FR_R.uasset) — `/Game/_DEPRECATED/GodReaper/AnimSystem/Animations/Traversal/Dodge/AM_GR_Dodge_Jog_FR_R`
- [AM_GR_Dodge_Jog_F_L](../../../Content/_DEPRECATED/GodReaper/AnimSystem/Animations/Traversal/Dodge/AM_GR_Dodge_Jog_F_L.uasset) — `/Game/_DEPRECATED/GodReaper/AnimSystem/Animations/Traversal/Dodge/AM_GR_Dodge_Jog_F_L`
- [AM_GR_Dodge_Jog_F_R](../../../Content/_DEPRECATED/GodReaper/AnimSystem/Animations/Traversal/Dodge/AM_GR_Dodge_Jog_F_R.uasset) — `/Game/_DEPRECATED/GodReaper/AnimSystem/Animations/Traversal/Dodge/AM_GR_Dodge_Jog_F_R`
- [AM_GR_Dodge_Jog_L](../../../Content/_DEPRECATED/GodReaper/AnimSystem/Animations/Traversal/Dodge/AM_GR_Dodge_Jog_L.uasset) — `/Game/_DEPRECATED/GodReaper/AnimSystem/Animations/Traversal/Dodge/AM_GR_Dodge_Jog_L`
- [AM_GR_Dodge_Jog_R](../../../Content/_DEPRECATED/GodReaper/AnimSystem/Animations/Traversal/Dodge/AM_GR_Dodge_Jog_R.uasset) — `/Game/_DEPRECATED/GodReaper/AnimSystem/Animations/Traversal/Dodge/AM_GR_Dodge_Jog_R`
- [AM_GR_DashRoll_B](../../../Content/_DEPRECATED/GodReaper/AnimSystem/Animations/Traversal/Roll/AM_GR_DashRoll_B.uasset) — `/Game/_DEPRECATED/GodReaper/AnimSystem/Animations/Traversal/Roll/AM_GR_DashRoll_B`
- [AM_GR_DashRoll_BL](../../../Content/_DEPRECATED/GodReaper/AnimSystem/Animations/Traversal/Roll/AM_GR_DashRoll_BL.uasset) — `/Game/_DEPRECATED/GodReaper/AnimSystem/Animations/Traversal/Roll/AM_GR_DashRoll_BL`
- [AM_GR_DashRoll_BR](../../../Content/_DEPRECATED/GodReaper/AnimSystem/Animations/Traversal/Roll/AM_GR_DashRoll_BR.uasset) — `/Game/_DEPRECATED/GodReaper/AnimSystem/Animations/Traversal/Roll/AM_GR_DashRoll_BR`
- [AM_GR_DashRoll_F](../../../Content/_DEPRECATED/GodReaper/AnimSystem/Animations/Traversal/Roll/AM_GR_DashRoll_F.uasset) — `/Game/_DEPRECATED/GodReaper/AnimSystem/Animations/Traversal/Roll/AM_GR_DashRoll_F`
- [AM_GR_DashRoll_FL](../../../Content/_DEPRECATED/GodReaper/AnimSystem/Animations/Traversal/Roll/AM_GR_DashRoll_FL.uasset) — `/Game/_DEPRECATED/GodReaper/AnimSystem/Animations/Traversal/Roll/AM_GR_DashRoll_FL`
- [AM_GR_DashRoll_FR](../../../Content/_DEPRECATED/GodReaper/AnimSystem/Animations/Traversal/Roll/AM_GR_DashRoll_FR.uasset) — `/Game/_DEPRECATED/GodReaper/AnimSystem/Animations/Traversal/Roll/AM_GR_DashRoll_FR`
- [AM_GR_DashRoll_L](../../../Content/_DEPRECATED/GodReaper/AnimSystem/Animations/Traversal/Roll/AM_GR_DashRoll_L.uasset) — `/Game/_DEPRECATED/GodReaper/AnimSystem/Animations/Traversal/Roll/AM_GR_DashRoll_L`
- [AM_GR_DashRoll_R](../../../Content/_DEPRECATED/GodReaper/AnimSystem/Animations/Traversal/Roll/AM_GR_DashRoll_R.uasset) — `/Game/_DEPRECATED/GodReaper/AnimSystem/Animations/Traversal/Roll/AM_GR_DashRoll_R`
- [AM_GD_Sword_nCombatDash_BL](../../../Content/_DEPRECATED/MotionMatching/Player/Dashes_Items/Combat/AM_GD_Sword_nCombatDash_BL.uasset) — `/Game/_DEPRECATED/MotionMatching/Player/Dashes_Items/Combat/AM_GD_Sword_nCombatDash_BL`
- [AM_GD_Sword_nCombatDash_BR](../../../Content/_DEPRECATED/MotionMatching/Player/Dashes_Items/Combat/AM_GD_Sword_nCombatDash_BR.uasset) — `/Game/_DEPRECATED/MotionMatching/Player/Dashes_Items/Combat/AM_GD_Sword_nCombatDash_BR`
- [AM_GD_Sword_nCombatDash_FL](../../../Content/_DEPRECATED/MotionMatching/Player/Dashes_Items/Combat/AM_GD_Sword_nCombatDash_FL.uasset) — `/Game/_DEPRECATED/MotionMatching/Player/Dashes_Items/Combat/AM_GD_Sword_nCombatDash_FL`
- [AM_GD_Sword_nCombatDash_FR](../../../Content/_DEPRECATED/MotionMatching/Player/Dashes_Items/Combat/AM_GD_Sword_nCombatDash_FR.uasset) — `/Game/_DEPRECATED/MotionMatching/Player/Dashes_Items/Combat/AM_GD_Sword_nCombatDash_FR`
- [AM_GR_Combat_sword_Dash_B](../../../Content/_DEPRECATED/MotionMatching/Player/Dashes_Items/Combat/AM_GR_Combat_sword_Dash_B.uasset) — `/Game/_DEPRECATED/MotionMatching/Player/Dashes_Items/Combat/AM_GR_Combat_sword_Dash_B`
- [AM_GR_Combat_sword_Dash_F](../../../Content/_DEPRECATED/MotionMatching/Player/Dashes_Items/Combat/AM_GR_Combat_sword_Dash_F.uasset) — `/Game/_DEPRECATED/MotionMatching/Player/Dashes_Items/Combat/AM_GR_Combat_sword_Dash_F`
- [AM_GR_Combat_sword_Dash_L](../../../Content/_DEPRECATED/MotionMatching/Player/Dashes_Items/Combat/AM_GR_Combat_sword_Dash_L.uasset) — `/Game/_DEPRECATED/MotionMatching/Player/Dashes_Items/Combat/AM_GR_Combat_sword_Dash_L`
- [AM_GR_Combat_sword_Dash_R](../../../Content/_DEPRECATED/MotionMatching/Player/Dashes_Items/Combat/AM_GR_Combat_sword_Dash_R.uasset) — `/Game/_DEPRECATED/MotionMatching/Player/Dashes_Items/Combat/AM_GR_Combat_sword_Dash_R`

### `Attack_` — 19 notify в 13 ассетах

- [AM_ForestKeeper_Attack_01](../../../Content/Bogatyr/Characters/ForestKeeper/AnimSystem/Animations/Attacks/AM_ForestKeeper_Attack_01.uasset) — `/Game/Bogatyr/Characters/ForestKeeper/AnimSystem/Animations/Attacks/AM_ForestKeeper_Attack_01`
- [AM_swampMan_attack1](../../../Content/Bogatyr/Characters/Swampman/AnimSystem/Animations/attacks/AM_swampMan_attack1.uasset) ×3 — `/Game/Bogatyr/Characters/Swampman/AnimSystem/Animations/attacks/AM_swampMan_attack1`
- [AM_swampMan_attack2](../../../Content/Bogatyr/Characters/Swampman/AnimSystem/Animations/attacks/AM_swampMan_attack2.uasset) ×2 — `/Game/Bogatyr/Characters/Swampman/AnimSystem/Animations/attacks/AM_swampMan_attack2`
- [AM_swampMan_attack3](../../../Content/Bogatyr/Characters/Swampman/AnimSystem/Animations/attacks/AM_swampMan_attack3.uasset) — `/Game/Bogatyr/Characters/Swampman/AnimSystem/Animations/attacks/AM_swampMan_attack3`
- [AM_swampMan_attack4](../../../Content/Bogatyr/Characters/Swampman/AnimSystem/Animations/attacks/AM_swampMan_attack4.uasset) — `/Game/Bogatyr/Characters/Swampman/AnimSystem/Animations/attacks/AM_swampMan_attack4`
- [AM_swampMan_attack5](../../../Content/Bogatyr/Characters/Swampman/AnimSystem/Animations/attacks/AM_swampMan_attack5.uasset) — `/Game/Bogatyr/Characters/Swampman/AnimSystem/Animations/attacks/AM_swampMan_attack5`
- [AM_swampMan_cast1](../../../Content/Bogatyr/Characters/Swampman/AnimSystem/Animations/attacks/AM_swampMan_cast1.uasset) — `/Game/Bogatyr/Characters/Swampman/AnimSystem/Animations/attacks/AM_swampMan_cast1`
- [AM_swampMan_attack1](../../../Content/Bogatyr/Characters/Swampman/animation/attacks/AM_swampMan_attack1.uasset) ×3 — `/Game/Bogatyr/Characters/Swampman/animation/attacks/AM_swampMan_attack1`
- [AM_swampMan_attack2](../../../Content/Bogatyr/Characters/Swampman/animation/attacks/AM_swampMan_attack2.uasset) ×2 — `/Game/Bogatyr/Characters/Swampman/animation/attacks/AM_swampMan_attack2`
- [AM_swampMan_attack3](../../../Content/Bogatyr/Characters/Swampman/animation/attacks/AM_swampMan_attack3.uasset) — `/Game/Bogatyr/Characters/Swampman/animation/attacks/AM_swampMan_attack3`
- [AM_swampMan_attack4](../../../Content/Bogatyr/Characters/Swampman/animation/attacks/AM_swampMan_attack4.uasset) — `/Game/Bogatyr/Characters/Swampman/animation/attacks/AM_swampMan_attack4`
- [AM_swampMan_cast1](../../../Content/Bogatyr/Characters/Swampman/animation/attacks/AM_swampMan_cast1.uasset) — `/Game/Bogatyr/Characters/Swampman/animation/attacks/AM_swampMan_cast1`
- [LOC_DS_Epitaph2](../../../Content/Bogatyr/Localization/Dialogs/LOC_DS_Epitaph2.uasset) — `/Game/Bogatyr/Localization/Dialogs/LOC_DS_Epitaph2`

### `DmgBehStrongAttack` — 10 notify в 10 ассетах

- [AС_GR_Klinobor_Combo_Heavy_A](../../../Content/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Battle/Klinobor/HeavyCombo/AС_GR_Klinobor_Combo_Heavy_A.uasset) — `/Game/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Battle/Klinobor/HeavyCombo/AС_GR_Klinobor_Combo_Heavy_A` ⚠ кириллица в пути
- [AС_GR_Klinobor_Combo_Heavy_B](../../../Content/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Battle/Klinobor/HeavyCombo/AС_GR_Klinobor_Combo_Heavy_B.uasset) — `/Game/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Battle/Klinobor/HeavyCombo/AС_GR_Klinobor_Combo_Heavy_B` ⚠ кириллица в пути
- [AС_GR_Klinobor_Combo_Heavy_C](../../../Content/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Battle/Klinobor/HeavyCombo/AС_GR_Klinobor_Combo_Heavy_C.uasset) — `/Game/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Battle/Klinobor/HeavyCombo/AС_GR_Klinobor_Combo_Heavy_C` ⚠ кириллица в пути
- [AС_GR_Klinobor_Combo_Heavy_Transition_B](../../../Content/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Battle/Klinobor/Transitions/AС_GR_Klinobor_Combo_Heavy_Transition_B.uasset) — `/Game/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Battle/Klinobor/Transitions/AС_GR_Klinobor_Combo_Heavy_Transition_B` ⚠ кириллица в пути
- [AС_GR_Klinobor_Combo_Heavy_Transition_C](../../../Content/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Battle/Klinobor/Transitions/AС_GR_Klinobor_Combo_Heavy_Transition_C.uasset) — `/Game/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Battle/Klinobor/Transitions/AС_GR_Klinobor_Combo_Heavy_Transition_C` ⚠ кириллица в пути
- [AС_GR_Klinobor_Combo_Heavy_A](../../../Content/_DEPRECATED/GodReaper/AnimSystem/Animations/Battle/Klinobor/HeavyCombo/AС_GR_Klinobor_Combo_Heavy_A.uasset) — `/Game/_DEPRECATED/GodReaper/AnimSystem/Animations/Battle/Klinobor/HeavyCombo/AС_GR_Klinobor_Combo_Heavy_A` ⚠ кириллица в пути
- [AС_GR_Klinobor_Combo_Heavy_B](../../../Content/_DEPRECATED/GodReaper/AnimSystem/Animations/Battle/Klinobor/HeavyCombo/AС_GR_Klinobor_Combo_Heavy_B.uasset) — `/Game/_DEPRECATED/GodReaper/AnimSystem/Animations/Battle/Klinobor/HeavyCombo/AС_GR_Klinobor_Combo_Heavy_B` ⚠ кириллица в пути
- [AС_GR_Klinobor_Combo_Heavy_C](../../../Content/_DEPRECATED/GodReaper/AnimSystem/Animations/Battle/Klinobor/HeavyCombo/AС_GR_Klinobor_Combo_Heavy_C.uasset) — `/Game/_DEPRECATED/GodReaper/AnimSystem/Animations/Battle/Klinobor/HeavyCombo/AС_GR_Klinobor_Combo_Heavy_C` ⚠ кириллица в пути
- [AС_GR_Klinobor_Combo_Heavy_Transition_B](../../../Content/_DEPRECATED/GodReaper/AnimSystem/Animations/Battle/Klinobor/Transitions/AС_GR_Klinobor_Combo_Heavy_Transition_B.uasset) — `/Game/_DEPRECATED/GodReaper/AnimSystem/Animations/Battle/Klinobor/Transitions/AС_GR_Klinobor_Combo_Heavy_Transition_B` ⚠ кириллица в пути
- [AС_GR_Klinobor_Combo_Heavy_Transition_C](../../../Content/_DEPRECATED/GodReaper/AnimSystem/Animations/Battle/Klinobor/Transitions/AС_GR_Klinobor_Combo_Heavy_Transition_C.uasset) — `/Game/_DEPRECATED/GodReaper/AnimSystem/Animations/Battle/Klinobor/Transitions/AС_GR_Klinobor_Combo_Heavy_Transition_C` ⚠ кириллица в пути

### `DmgBeh_SecondForm` — 10 notify в 8 ассетах

- [AM_GR_Heavy_Combo_Sword_A](../../../Content/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Battle/Sword/Heavy_Combo/AM_GR_Heavy_Combo_Sword_A.uasset) — `/Game/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Battle/Sword/Heavy_Combo/AM_GR_Heavy_Combo_Sword_A`
- [AM_GR_Heavy_Combo_Sword_B](../../../Content/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Battle/Sword/Heavy_Combo/AM_GR_Heavy_Combo_Sword_B.uasset) — `/Game/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Battle/Sword/Heavy_Combo/AM_GR_Heavy_Combo_Sword_B`
- [AM_GR_Heavy_Combo_Sword_C](../../../Content/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Battle/Sword/Heavy_Combo/AM_GR_Heavy_Combo_Sword_C.uasset) — `/Game/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Battle/Sword/Heavy_Combo/AM_GR_Heavy_Combo_Sword_C`
- [AM_GR_HeavySword_StrongAttack](../../../Content/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Battle/Sword/Heavy_Combo/New/AM_GR_HeavySword_StrongAttack.uasset) ×2 — `/Game/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Battle/Sword/Heavy_Combo/New/AM_GR_HeavySword_StrongAttack`
- [AM_GR_HeavySword_WeakAttack](../../../Content/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Battle/Sword/Heavy_Combo/New/AM_GR_HeavySword_WeakAttack.uasset) ×2 — `/Game/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Battle/Sword/Heavy_Combo/New/AM_GR_HeavySword_WeakAttack`
- [AM_GR_Heavy_Combo_Sword_A](../../../Content/_DEPRECATED/GodReaper/AnimSystem/Animations/Battle/Sword/Heavy_Combo/AM_GR_Heavy_Combo_Sword_A.uasset) — `/Game/_DEPRECATED/GodReaper/AnimSystem/Animations/Battle/Sword/Heavy_Combo/AM_GR_Heavy_Combo_Sword_A`
- [AM_GR_Heavy_Combo_Sword_B](../../../Content/_DEPRECATED/GodReaper/AnimSystem/Animations/Battle/Sword/Heavy_Combo/AM_GR_Heavy_Combo_Sword_B.uasset) — `/Game/_DEPRECATED/GodReaper/AnimSystem/Animations/Battle/Sword/Heavy_Combo/AM_GR_Heavy_Combo_Sword_B`
- [AM_GR_Heavy_Combo_Sword_C](../../../Content/_DEPRECATED/GodReaper/AnimSystem/Animations/Battle/Sword/Heavy_Combo/AM_GR_Heavy_Combo_Sword_C.uasset) — `/Game/_DEPRECATED/GodReaper/AnimSystem/Animations/Battle/Sword/Heavy_Combo/AM_GR_Heavy_Combo_Sword_C`

### `Attack_Jump` — 10 notify в 4 ассетах

- [AM_Spark_Attack_Jump](../../../Content/Bogatyr/Characters/Spark/Animations/Attack/AM_Spark_Attack_Jump.uasset) — `/Game/Bogatyr/Characters/Spark/Animations/Attack/AM_Spark_Attack_Jump`
- [AM_Spark_Attack_Jump_2](../../../Content/Bogatyr/Characters/Spark/Animations/Attack/AM_Spark_Attack_Jump_2.uasset) ×2 — `/Game/Bogatyr/Characters/Spark/Animations/Attack/AM_Spark_Attack_Jump_2`
- [AM_Spark_Attack_Jump_3](../../../Content/Bogatyr/Characters/Spark/Animations/Attack/AM_Spark_Attack_Jump_3.uasset) ×3 — `/Game/Bogatyr/Characters/Spark/Animations/Attack/AM_Spark_Attack_Jump_3`
- [AM_Spark_Attack_Jump_4](../../../Content/Bogatyr/Characters/Spark/Animations/Attack/AM_Spark_Attack_Jump_4.uasset) ×4 — `/Game/Bogatyr/Characters/Spark/Animations/Attack/AM_Spark_Attack_Jump_4`

### `Attack_Light_01` — 8 notify в 7 ассетах

- [AM_Dummy_TestAttack](../../../Content/Bogatyr/Characters/Dummy/Animation/AM_Dummy_TestAttack.uasset) — `/Game/Bogatyr/Characters/Dummy/Animation/AM_Dummy_TestAttack`
- [AM_GribWarrior_InitialPose_HitWoodRoots](../../../Content/Bogatyr/Characters/GribWarrior/AnimSystem/Animations/GribWarrior/initialPoses/AM_GribWarrior_InitialPose_HitWoodRoots.uasset) — `/Game/Bogatyr/Characters/GribWarrior/AnimSystem/Animations/GribWarrior/initialPoses/AM_GribWarrior_InitialPose_HitWoodRoots`
- [AM_InvaderWarrior_Attack_ForwardSlash01](../../../Content/Bogatyr/Characters/InvaderWarrior/Animations/Attacks/Light/AM_InvaderWarrior_Attack_ForwardSlash01.uasset) — `/Game/Bogatyr/Characters/InvaderWarrior/Animations/Attacks/Light/AM_InvaderWarrior_Attack_ForwardSlash01`
- [AM_InvaderWarrior_Attack_Light_01](../../../Content/Bogatyr/Characters/InvaderWarrior/Animations/Attacks/Light/AM_InvaderWarrior_Attack_Light_01.uasset) — `/Game/Bogatyr/Characters/InvaderWarrior/Animations/Attacks/Light/AM_InvaderWarrior_Attack_Light_01`
- [AS_InvaderWarrior_Attack_Light_Combo](../../../Content/Bogatyr/Characters/InvaderWarrior/Animations/Attacks/Light/AS_InvaderWarrior_Attack_Light_Combo.uasset) ×2 — `/Game/Bogatyr/Characters/InvaderWarrior/Animations/Attacks/Light/AS_InvaderWarrior_Attack_Light_Combo`
- [AM_InvaderWarrior_Attack_Special_Stab](../../../Content/Bogatyr/Characters/InvaderWarrior/Animations/Attacks/Special/AM_InvaderWarrior_Attack_Special_Stab.uasset) — `/Game/Bogatyr/Characters/InvaderWarrior/Animations/Attacks/Special/AM_InvaderWarrior_Attack_Special_Stab`
- [AM_WaterSpirit_Attack_Light_01](../../../Content/Bogatyr/Characters/WaterSpirit/Animation/Attacks/Light/AM_WaterSpirit_Attack_Light_01.uasset) — `/Game/Bogatyr/Characters/WaterSpirit/Animation/Attacks/Light/AM_WaterSpirit_Attack_Light_01`

### `Attack_01` — 8 notify в 4 ассетах

- [AM_GribWarrior_Staff_attack_03](../../../Content/Bogatyr/Characters/GribWarrior/AnimSystem/Animations/UnusedAnims_DELETE/Attacks/Staff/AM_GribWarrior_Staff_attack_03.uasset) — `/Game/Bogatyr/Characters/GribWarrior/AnimSystem/Animations/UnusedAnims_DELETE/Attacks/Staff/AM_GribWarrior_Staff_attack_03`
- [AM_Troll_Attack_01](../../../Content/Bogatyr/Characters/Troll/AnimSystem/Animations/Attacks/AM_Troll_Attack_01.uasset) — `/Game/Bogatyr/Characters/Troll/AnimSystem/Animations/Attacks/AM_Troll_Attack_01`
- [AM_IceTroll_Attack_01](../../../Content/Bogatyr/Characters/Troll_Ice_Boss/AnimSystem/Animations/_Deprecated/AM_IceTroll_Attack_01.uasset) — `/Game/Bogatyr/Characters/Troll_Ice_Boss/AnimSystem/Animations/_Deprecated/AM_IceTroll_Attack_01`
- [AM_Dagger_Attack_01](../../../Content/Bogatyr/Characters/Weapons/Dagger/AnimationSystem/Animations/AM_Dagger_Attack_01.uasset) ×5 — `/Game/Bogatyr/Characters/Weapons/Dagger/AnimationSystem/Animations/AM_Dagger_Attack_01`

### `Attack_03_Base` — 8 notify в 1 ассетах

- [AM_Dagger_Attack_03_Tornado](../../../Content/Bogatyr/Characters/Weapons/Dagger/AnimationSystem/Animations/AM_Dagger_Attack_03_Tornado.uasset) ×8 — `/Game/Bogatyr/Characters/Weapons/Dagger/AnimationSystem/Animations/AM_Dagger_Attack_03_Tornado`

### `Shield_Attack` — 8 notify в 1 ассетах

- [AM_SwampCreature_Attack_Belly](../../../Content/Bogatyr/Characters/SwampCreature/AnimSystem/Animations/Attack/AM_SwampCreature_Attack_Belly.uasset) ×8 — `/Game/Bogatyr/Characters/SwampCreature/AnimSystem/Animations/Attack/AM_SwampCreature_Attack_Belly`

### `Attack_10_GuardUp` — 4 notify в 4 ассетах

- [AM_InvaderBrute_Guard_In_Turn_180_L](../../../Content/Bogatyr/Characters/InvaderBrute/AnimSystem/Animations/Combat/Guard/AM_InvaderBrute_Guard_In_Turn_180_L.uasset) — `/Game/Bogatyr/Characters/InvaderBrute/AnimSystem/Animations/Combat/Guard/AM_InvaderBrute_Guard_In_Turn_180_L`
- [AM_InvaderBrute_Guard_In_Turn_90_L](../../../Content/Bogatyr/Characters/InvaderBrute/AnimSystem/Animations/Combat/Guard/AM_InvaderBrute_Guard_In_Turn_90_L.uasset) — `/Game/Bogatyr/Characters/InvaderBrute/AnimSystem/Animations/Combat/Guard/AM_InvaderBrute_Guard_In_Turn_90_L`
- [AM_InvaderBrute_Guard_In_Turn_90_R](../../../Content/Bogatyr/Characters/InvaderBrute/AnimSystem/Animations/Combat/Guard/AM_InvaderBrute_Guard_In_Turn_90_R.uasset) — `/Game/Bogatyr/Characters/InvaderBrute/AnimSystem/Animations/Combat/Guard/AM_InvaderBrute_Guard_In_Turn_90_R`
- [AM_InvaderBrute_guard_In](../../../Content/Bogatyr/Characters/InvaderBrute/AnimSystem/Animations/Combat/Guard/AM_InvaderBrute_guard_In.uasset) — `/Game/Bogatyr/Characters/InvaderBrute/AnimSystem/Animations/Combat/Guard/AM_InvaderBrute_guard_In`

### `Attack_04` — 4 notify в 4 ассетах

- [AM_Troll_Attack_05_Ice](../../../Content/Bogatyr/Characters/Troll/AnimSystem/Animations/Attacks/AM_Troll_Attack_05_Ice.uasset) — `/Game/Bogatyr/Characters/Troll/AnimSystem/Animations/Attacks/AM_Troll_Attack_05_Ice`
- [AM_Troll_Attack_05_Stone](../../../Content/Bogatyr/Characters/Troll/AnimSystem/Animations/Attacks/AM_Troll_Attack_05_Stone.uasset) — `/Game/Bogatyr/Characters/Troll/AnimSystem/Animations/Attacks/AM_Troll_Attack_05_Stone`
- [AM_IceTroll_Attack_05_Ice](../../../Content/Bogatyr/Characters/Troll_Ice_Boss/AnimSystem/Animations/_Deprecated/AM_IceTroll_Attack_05_Ice.uasset) — `/Game/Bogatyr/Characters/Troll_Ice_Boss/AnimSystem/Animations/_Deprecated/AM_IceTroll_Attack_05_Ice`
- [AM_IceTroll_Attack_05_Stone](../../../Content/Bogatyr/Characters/Troll_Ice_Boss/AnimSystem/Animations/_Deprecated/AM_IceTroll_Attack_05_Stone.uasset) — `/Game/Bogatyr/Characters/Troll_Ice_Boss/AnimSystem/Animations/_Deprecated/AM_IceTroll_Attack_05_Stone`

### `DmgBehStrongAttack_Last` — 4 notify в 4 ассетах

- [AС_GR_Klinobor_Combo_Heavy_D](../../../Content/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Battle/Klinobor/HeavyCombo/AС_GR_Klinobor_Combo_Heavy_D.uasset) — `/Game/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Battle/Klinobor/HeavyCombo/AС_GR_Klinobor_Combo_Heavy_D` ⚠ кириллица в пути
- [AС_GR_Klinobor_Combo_Heavy_Transition_D](../../../Content/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Battle/Klinobor/Transitions/AС_GR_Klinobor_Combo_Heavy_Transition_D.uasset) — `/Game/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Battle/Klinobor/Transitions/AС_GR_Klinobor_Combo_Heavy_Transition_D` ⚠ кириллица в пути
- [AС_GR_Klinobor_Combo_Heavy_D](../../../Content/_DEPRECATED/GodReaper/AnimSystem/Animations/Battle/Klinobor/HeavyCombo/AС_GR_Klinobor_Combo_Heavy_D.uasset) — `/Game/_DEPRECATED/GodReaper/AnimSystem/Animations/Battle/Klinobor/HeavyCombo/AС_GR_Klinobor_Combo_Heavy_D` ⚠ кириллица в пути
- [AС_GR_Klinobor_Combo_Heavy_Transition_D](../../../Content/_DEPRECATED/GodReaper/AnimSystem/Animations/Battle/Klinobor/Transitions/AС_GR_Klinobor_Combo_Heavy_Transition_D.uasset) — `/Game/_DEPRECATED/GodReaper/AnimSystem/Animations/Battle/Klinobor/Transitions/AС_GR_Klinobor_Combo_Heavy_Transition_D` ⚠ кириллица в пути

### `Attack_CrossWise` — 4 notify в 1 ассетах

- [AM_Liho_FirstPhase_Attack_CrossWise](../../../Content/Bogatyr/Characters/Liho/Animations/FirstPhase/Attack/AM_Liho_FirstPhase_Attack_CrossWise.uasset) ×4 — `/Game/Bogatyr/Characters/Liho/Animations/FirstPhase/Attack/AM_Liho_FirstPhase_Attack_CrossWise`

### `Attack_02_Tornado` — 3 notify в 1 ассетах

- [AM_InvaderBrute_attack_02_BlackFlame](../../../Content/Bogatyr/Characters/InvaderBrute/AnimSystem/Animations/Combat/Attacks/AM_InvaderBrute_attack_02_BlackFlame.uasset) ×3 — `/Game/Bogatyr/Characters/InvaderBrute/AnimSystem/Animations/Combat/Attacks/AM_InvaderBrute_attack_02_BlackFlame`

### `Unarmed_Attack_RightHand` — 3 notify в 3 ассетах

- [AM_Leshii_Attack_02](../../../Content/Bogatyr/Characters/Leshii/AnimSystem/Animations/attacks/AM_Leshii_Attack_02.uasset) — `/Game/Bogatyr/Characters/Leshii/AnimSystem/Animations/attacks/AM_Leshii_Attack_02`
- [AM_SwampCreature_Attack_Arm](../../../Content/Bogatyr/Characters/SwampCreature/AnimSystem/Animations/Attack/AM_SwampCreature_Attack_Arm.uasset) — `/Game/Bogatyr/Characters/SwampCreature/AnimSystem/Animations/Attack/AM_SwampCreature_Attack_Arm`
- [AM_Worm_Attack_02](../../../Content/Bogatyr/Characters/Worm/animation/attacks/AM_Worm_Attack_02.uasset) — `/Game/Bogatyr/Characters/Worm/animation/attacks/AM_Worm_Attack_02`

### `Attack_Kick` — 3 notify в 3 ассетах

- [AM_Shakal_Attack_Leg](../../../Content/Bogatyr/Characters/Shakal/AnimSystem/Animations/Attacks/AM_Shakal_Attack_Leg.uasset) — `/Game/Bogatyr/Characters/Shakal/AnimSystem/Animations/Attacks/AM_Shakal_Attack_Leg`
- [AM_Troll_1H_Attack_Combo](../../../Content/Bogatyr/Characters/Troll/AnimSystem/Animations/Attacks/AM_Troll_1H_Attack_Combo.uasset) — `/Game/Bogatyr/Characters/Troll/AnimSystem/Animations/Attacks/AM_Troll_1H_Attack_Combo`
- [AM_IceTroll_1H_Attack_Combo](../../../Content/Bogatyr/Characters/Troll_Ice_Boss/AnimSystem/Animations/_Deprecated/AM_IceTroll_1H_Attack_Combo.uasset) — `/Game/Bogatyr/Characters/Troll_Ice_Boss/AnimSystem/Animations/_Deprecated/AM_IceTroll_1H_Attack_Combo`

### `Attack_02` — 3 notify в 3 ассетах

- [AM_Troll_1H_Attack_Combo](../../../Content/Bogatyr/Characters/Troll/AnimSystem/Animations/Attacks/AM_Troll_1H_Attack_Combo.uasset) — `/Game/Bogatyr/Characters/Troll/AnimSystem/Animations/Attacks/AM_Troll_1H_Attack_Combo`
- [AM_IceTroll_1H_Attack_Combo](../../../Content/Bogatyr/Characters/Troll_Ice_Boss/AnimSystem/Animations/_Deprecated/AM_IceTroll_1H_Attack_Combo.uasset) — `/Game/Bogatyr/Characters/Troll_Ice_Boss/AnimSystem/Animations/_Deprecated/AM_IceTroll_1H_Attack_Combo`
- [AM_Dagger_Attack_02_Thrust](../../../Content/Bogatyr/Characters/Weapons/Dagger/AnimationSystem/Animations/AM_Dagger_Attack_02_Thrust.uasset) — `/Game/Bogatyr/Characters/Weapons/Dagger/AnimationSystem/Animations/AM_Dagger_Attack_02_Thrust`

### `Attack_Light` — 3 notify в 2 ассетах

- [AM_GribWarrior_2H_attack1_v5](../../../Content/Bogatyr/Characters/GribWarrior/AnimSystem/Animations/UnusedAnims_DELETE/Attacks/2H/AM_GribWarrior_2H_attack1_v5.uasset) ×2 — `/Game/Bogatyr/Characters/GribWarrior/AnimSystem/Animations/UnusedAnims_DELETE/Attacks/2H/AM_GribWarrior_2H_attack1_v5`
- [AM_GribWarrior_2H_attack2_v5](../../../Content/Bogatyr/Characters/GribWarrior/AnimSystem/Animations/UnusedAnims_DELETE/Attacks/2H/AM_GribWarrior_2H_attack2_v5.uasset) — `/Game/Bogatyr/Characters/GribWarrior/AnimSystem/Animations/UnusedAnims_DELETE/Attacks/2H/AM_GribWarrior_2H_attack2_v5`

### `Unarmed_Attack_Strong_Right` — 3 notify в 1 ассетах

- [AM_Smallone_Unarmed_Attack_03_v2](../../../Content/Bogatyr/Characters/Smallone/AnimSystem/Animations/_DELETE/Attacks/Unarmed/AM_Smallone_Unarmed_Attack_03_v2.uasset) ×3 — `/Game/Bogatyr/Characters/Smallone/AnimSystem/Animations/_DELETE/Attacks/Unarmed/AM_Smallone_Unarmed_Attack_03_v2`

### `DmgBeh_Kick` — 2 notify в 2 ассетах

- [AM_Common_Kick](../../../Content/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Battle/Kick/AM_Common_Kick.uasset) — `/Game/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Battle/Kick/AM_Common_Kick`
- [AM_Common_Kick](../../../Content/_DEPRECATED/GodReaper/AnimSystem/Animations/Battle/Kick/AM_Common_Kick.uasset) — `/Game/_DEPRECATED/GodReaper/AnimSystem/Animations/Battle/Kick/AM_Common_Kick`

### `ShieldPush` — 2 notify в 2 ассетах

- [AM_GR_HeavyShield_SpecialAttack_01](../../../Content/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Staggers/HeavyShield_SpecialAttack/AM_GR_HeavyShield_SpecialAttack_01.uasset) — `/Game/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Staggers/HeavyShield_SpecialAttack/AM_GR_HeavyShield_SpecialAttack_01`
- [AM_GR_HeavyShield_SpecialAttack_01](../../../Content/_DEPRECATED/GodReaper/AnimSystem/Animations/Staggers/HeavyShield_SpecialAttack/AM_GR_HeavyShield_SpecialAttack_01.uasset) — `/Game/_DEPRECATED/GodReaper/AnimSystem/Animations/Staggers/HeavyShield_SpecialAttack/AM_GR_HeavyShield_SpecialAttack_01`

### `DmgBeh_Stomp` — 2 notify в 2 ассетах

- [AM_GR_PropsInteraction_CrushCristal_Combat](../../../Content/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Interactions/Props/ConsumableFragment/AM_GR_PropsInteraction_CrushCristal_Combat.uasset) — `/Game/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Interactions/Props/ConsumableFragment/AM_GR_PropsInteraction_CrushCristal_Combat`
- [AM_GR_PropsInteraction_CrushCristal_NonCombat](../../../Content/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Interactions/Props/ConsumableFragment/AM_GR_PropsInteraction_CrushCristal_NonCombat.uasset) — `/Game/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Interactions/Props/ConsumableFragment/AM_GR_PropsInteraction_CrushCristal_NonCombat`

### `Attack_GroundHit_Impact` — 2 notify в 2 ассетах

- [AM_swampMan_attack3](../../../Content/Bogatyr/Characters/Swampman/AnimSystem/Animations/attacks/AM_swampMan_attack3.uasset) — `/Game/Bogatyr/Characters/Swampman/AnimSystem/Animations/attacks/AM_swampMan_attack3`
- [AM_swampMan_attack5](../../../Content/Bogatyr/Characters/Swampman/AnimSystem/Animations/attacks/AM_swampMan_attack5.uasset) — `/Game/Bogatyr/Characters/Swampman/AnimSystem/Animations/attacks/AM_swampMan_attack5`

### `Attack_03` — 2 notify в 2 ассетах

- [AM_Troll_Attack_04](../../../Content/Bogatyr/Characters/Troll/AnimSystem/Animations/Attacks/AM_Troll_Attack_04.uasset) — `/Game/Bogatyr/Characters/Troll/AnimSystem/Animations/Attacks/AM_Troll_Attack_04`
- [AM_IceTroll_Attack_04](../../../Content/Bogatyr/Characters/Troll_Ice_Boss/AnimSystem/Animations/_Deprecated/AM_IceTroll_Attack_04.uasset) — `/Game/Bogatyr/Characters/Troll_Ice_Boss/AnimSystem/Animations/_Deprecated/AM_IceTroll_Attack_04`

### `Attack_Hight_KnockDown` — 2 notify в 2 ассетах

- [AM_GribWarrior_2H_attack1_v5](../../../Content/Bogatyr/Characters/GribWarrior/AnimSystem/Animations/UnusedAnims_DELETE/Attacks/2H/AM_GribWarrior_2H_attack1_v5.uasset) — `/Game/Bogatyr/Characters/GribWarrior/AnimSystem/Animations/UnusedAnims_DELETE/Attacks/2H/AM_GribWarrior_2H_attack1_v5`
- [AM_GribWarrior_2H_attack3_v5](../../../Content/Bogatyr/Characters/GribWarrior/AnimSystem/Animations/UnusedAnims_DELETE/Attacks/2H/AM_GribWarrior_2H_attack3_v5.uasset) — `/Game/Bogatyr/Characters/GribWarrior/AnimSystem/Animations/UnusedAnims_DELETE/Attacks/2H/AM_GribWarrior_2H_attack3_v5`

### `Attack_DashOfClaws` — 2 notify в 1 ассетах

- [AM_Liho_FirstPhase_Attack_DashOfClaws](../../../Content/Bogatyr/Characters/Liho/Animations/FirstPhase/Attack/AM_Liho_FirstPhase_Attack_DashOfClaws.uasset) ×2 — `/Game/Bogatyr/Characters/Liho/Animations/FirstPhase/Attack/AM_Liho_FirstPhase_Attack_DashOfClaws`

### `Attack_SoulClaws` — 2 notify в 1 ассетах

- [AM_Liho_FirstPhase_Attack_SoulClaws](../../../Content/Bogatyr/Characters/Liho/Animations/FirstPhase/Attack/AM_Liho_FirstPhase_Attack_SoulClaws.uasset) ×2 — `/Game/Bogatyr/Characters/Liho/Animations/FirstPhase/Attack/AM_Liho_FirstPhase_Attack_SoulClaws`

### `Unarmed_Attack_Strong_Left` — 2 notify в 1 ассетах

- [AM_Smallone_Unarmed_Attack_03_v2](../../../Content/Bogatyr/Characters/Smallone/AnimSystem/Animations/_DELETE/Attacks/Unarmed/AM_Smallone_Unarmed_Attack_03_v2.uasset) ×2 — `/Game/Bogatyr/Characters/Smallone/AnimSystem/Animations/_DELETE/Attacks/Unarmed/AM_Smallone_Unarmed_Attack_03_v2`

### `Attack_01_Bite` — 1 notify в 1 ассетах

- [AM_Dragon_Attack_01_Bite](../../../Content/Bogatyr/Characters/Dragon/Animations/DEPRECATED/Animations/Attacks/AM_Dragon_Attack_01_Bite.uasset) — `/Game/Bogatyr/Characters/Dragon/Animations/DEPRECATED/Animations/Attacks/AM_Dragon_Attack_01_Bite`

### `Attack_02_Stomp_LeftHand_Forward_StandBack_RightHand` — 1 notify в 1 ассетах

- [AM_Dragon_Attack_02_Stomp_LeftHand_Forward](../../../Content/Bogatyr/Characters/Dragon/Animations/DEPRECATED/Animations/Attacks/AM_Dragon_Attack_02_Stomp_LeftHand_Forward.uasset) — `/Game/Bogatyr/Characters/Dragon/Animations/DEPRECATED/Animations/Attacks/AM_Dragon_Attack_02_Stomp_LeftHand_Forward`

### `Attack_02_Stomp_LeftHand_Forward` — 1 notify в 1 ассетах

- [AM_Dragon_Attack_02_Stomp_LeftHand_Forward](../../../Content/Bogatyr/Characters/Dragon/Animations/DEPRECATED/Animations/Attacks/AM_Dragon_Attack_02_Stomp_LeftHand_Forward.uasset) — `/Game/Bogatyr/Characters/Dragon/Animations/DEPRECATED/Animations/Attacks/AM_Dragon_Attack_02_Stomp_LeftHand_Forward`

### `Attack_02_Stomp_LeftHand_Forward_StandBack` — 1 notify в 1 ассетах

- [AM_Dragon_Attack_02_Stomp_LeftHand_Forward](../../../Content/Bogatyr/Characters/Dragon/Animations/DEPRECATED/Animations/Attacks/AM_Dragon_Attack_02_Stomp_LeftHand_Forward.uasset) — `/Game/Bogatyr/Characters/Dragon/Animations/DEPRECATED/Animations/Attacks/AM_Dragon_Attack_02_Stomp_LeftHand_Forward`

### `Attack_04_LeftHand_Small` — 1 notify в 1 ассетах

- [AM_Dragon_Attack_04_Stomp_LeftHand](../../../Content/Bogatyr/Characters/Dragon/Animations/DEPRECATED/Animations/Attacks/AM_Dragon_Attack_04_Stomp_LeftHand.uasset) — `/Game/Bogatyr/Characters/Dragon/Animations/DEPRECATED/Animations/Attacks/AM_Dragon_Attack_04_Stomp_LeftHand`

### `Attack_04_LeftHand_Big` — 1 notify в 1 ассетах

- [AM_Dragon_Attack_04_Stomp_LeftHand](../../../Content/Bogatyr/Characters/Dragon/Animations/DEPRECATED/Animations/Attacks/AM_Dragon_Attack_04_Stomp_LeftHand.uasset) — `/Game/Bogatyr/Characters/Dragon/Animations/DEPRECATED/Animations/Attacks/AM_Dragon_Attack_04_Stomp_LeftHand`

### `Attack_05_RightHand_Small` — 1 notify в 1 ассетах

- [AM_Dragon_Attack_05_Stomp_RightHand](../../../Content/Bogatyr/Characters/Dragon/Animations/DEPRECATED/Animations/Attacks/AM_Dragon_Attack_05_Stomp_RightHand.uasset) — `/Game/Bogatyr/Characters/Dragon/Animations/DEPRECATED/Animations/Attacks/AM_Dragon_Attack_05_Stomp_RightHand`

### `Attack_05_RightHand_Big` — 1 notify в 1 ассетах

- [AM_Dragon_Attack_05_Stomp_RightHand](../../../Content/Bogatyr/Characters/Dragon/Animations/DEPRECATED/Animations/Attacks/AM_Dragon_Attack_05_Stomp_RightHand.uasset) — `/Game/Bogatyr/Characters/Dragon/Animations/DEPRECATED/Animations/Attacks/AM_Dragon_Attack_05_Stomp_RightHand`

### `Attack_03_BiteWithDashForward` — 1 notify в 1 ассетах

- [AM_Dragon_Attack_03_BiteWithDashForward](../../../Content/Bogatyr/Characters/Dragon/Animations/DEPRECATED/Animations/Attacks/AM_Dragon_Attack_03_BiteWithDashForward.uasset) — `/Game/Bogatyr/Characters/Dragon/Animations/DEPRECATED/Animations/Attacks/AM_Dragon_Attack_03_BiteWithDashForward`

### `Attack_03_BiteWithDashForward_LeftWing` — 1 notify в 1 ассетах

- [AM_Dragon_Attack_03_BiteWithDashForward](../../../Content/Bogatyr/Characters/Dragon/Animations/DEPRECATED/Animations/Attacks/AM_Dragon_Attack_03_BiteWithDashForward.uasset) — `/Game/Bogatyr/Characters/Dragon/Animations/DEPRECATED/Animations/Attacks/AM_Dragon_Attack_03_BiteWithDashForward`

### `Attack_03_BiteWithDashForward_RightWing` — 1 notify в 1 ассетах

- [AM_Dragon_Attack_03_BiteWithDashForward](../../../Content/Bogatyr/Characters/Dragon/Animations/DEPRECATED/Animations/Attacks/AM_Dragon_Attack_03_BiteWithDashForward.uasset) — `/Game/Bogatyr/Characters/Dragon/Animations/DEPRECATED/Animations/Attacks/AM_Dragon_Attack_03_BiteWithDashForward`

### `Attack_Shield_Spinned` — 1 notify в 1 ассетах

- [AM_InvaderWarrior_Shield_Attack_ForwardSpinSwing](../../../Content/Bogatyr/Characters/InvaderWarrior/Animations/Attacks/Shield/AM_InvaderWarrior_Shield_Attack_ForwardSpinSwing.uasset) — `/Game/Bogatyr/Characters/InvaderWarrior/Animations/Attacks/Shield/AM_InvaderWarrior_Shield_Attack_ForwardSpinSwing`

### `Attack_Strong_01` — 1 notify в 1 ассетах

- [AM_InvaderWarrior_Attack_Strong_03](../../../Content/Bogatyr/Characters/InvaderWarrior/Animations/Attacks/Strong/AM_InvaderWarrior_Attack_Strong_03.uasset) — `/Game/Bogatyr/Characters/InvaderWarrior/Animations/Attacks/Strong/AM_InvaderWarrior_Attack_Strong_03`

### `Unarmed_Attack_LeftHand` — 1 notify в 1 ассетах

- [AM_Leshii_Attack_01](../../../Content/Bogatyr/Characters/Leshii/AnimSystem/Animations/attacks/AM_Leshii_Attack_01.uasset) — `/Game/Bogatyr/Characters/Leshii/AnimSystem/Animations/attacks/AM_Leshii_Attack_01`

### `Attack_Combo_01_LeftHand` — 1 notify в 1 ассетах

- [AM_WaterSpirit_Attack_Combo_01](../../../Content/Bogatyr/Characters/WaterSpirit/Animation/Attacks/Combo/AM_WaterSpirit_Attack_Combo_01.uasset) — `/Game/Bogatyr/Characters/WaterSpirit/Animation/Attacks/Combo/AM_WaterSpirit_Attack_Combo_01`

### `Attack_Combo_01_RightHand` — 1 notify в 1 ассетах

- [AM_WaterSpirit_Attack_Combo_01](../../../Content/Bogatyr/Characters/WaterSpirit/Animation/Attacks/Combo/AM_WaterSpirit_Attack_Combo_01.uasset) — `/Game/Bogatyr/Characters/WaterSpirit/Animation/Attacks/Combo/AM_WaterSpirit_Attack_Combo_01`

### `Attack_Special_01_Jump` — 1 notify в 1 ассетах

- [AM_WaterSpirit_Attack_Special_01](../../../Content/Bogatyr/Characters/WaterSpirit/Animation/Attacks/Special/AM_WaterSpirit_Attack_Special_01.uasset) — `/Game/Bogatyr/Characters/WaterSpirit/Animation/Attacks/Special/AM_WaterSpirit_Attack_Special_01`

### `Attack_03_Final` — 1 notify в 1 ассетах

- [AM_Dagger_Attack_03_Tornado](../../../Content/Bogatyr/Characters/Weapons/Dagger/AnimationSystem/Animations/AM_Dagger_Attack_03_Tornado.uasset) — `/Game/Bogatyr/Characters/Weapons/Dagger/AnimationSystem/Animations/AM_Dagger_Attack_03_Tornado`

### `HeavyAttack_Charged` — 1 notify в 1 ассетах

- [AM_GR_HeavySword_01](../../../Content/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Battle/Sword/Heavy_Combo/New/AM_GR_HeavySword_01.uasset) — `/Game/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Battle/Sword/Heavy_Combo/New/AM_GR_HeavySword_01`

### `HeavyAttack_Weak` — 1 notify в 1 ассетах

- [AM_GR_HeavySword_01](../../../Content/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Battle/Sword/Heavy_Combo/New/AM_GR_HeavySword_01.uasset) — `/Game/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Battle/Sword/Heavy_Combo/New/AM_GR_HeavySword_01`

### `DmgBeh_3rd_Attack` — 1 notify в 1 ассетах

- [AM_GR_Sword_LightCombo_C](../../../Content/Bogatyr/Characters/GodReaper/AnimSystem/Animations/_Raw/LightSwordCombo/newVersion/AM_GR_Sword_LightCombo_C.uasset) — `/Game/Bogatyr/Characters/GodReaper/AnimSystem/Animations/_Raw/LightSwordCombo/newVersion/AM_GR_Sword_LightCombo_C`

### `HeavyAttack_Charged2` — 1 notify в 1 ассетах

- [AM_GR_HeavySword_02](../../../Content/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Battle/Sword/Heavy_Combo/New/AM_GR_HeavySword_02.uasset) — `/Game/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Battle/Sword/Heavy_Combo/New/AM_GR_HeavySword_02`

### `HeavyAttack_Weak2` — 1 notify в 1 ассетах

- [AM_GR_HeavySword_02](../../../Content/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Battle/Sword/Heavy_Combo/New/AM_GR_HeavySword_02.uasset) — `/Game/Bogatyr/Characters/GodReaper/AnimSystem/Animations/Battle/Sword/Heavy_Combo/New/AM_GR_HeavySword_02`

### `Attack_RightHand` — 1 notify в 1 ассетах

- [AM_Bolotnik_Attack_Combo_TwoHandHit_Forward](../../../Content/Bogatyr/Characters/Bolotnik/Animations/Attacks/Combo_TwoHandHit/AM_Bolotnik_Attack_Combo_TwoHandHit_Forward.uasset) — `/Game/Bogatyr/Characters/Bolotnik/Animations/Attacks/Combo_TwoHandHit/AM_Bolotnik_Attack_Combo_TwoHandHit_Forward`

### `Attack_LeftHand` — 1 notify в 1 ассетах

- [AM_Bolotnik_Attack_Combo_TwoHandHit_Forward](../../../Content/Bogatyr/Characters/Bolotnik/Animations/Attacks/Combo_TwoHandHit/AM_Bolotnik_Attack_Combo_TwoHandHit_Forward.uasset) — `/Game/Bogatyr/Characters/Bolotnik/Animations/Attacks/Combo_TwoHandHit/AM_Bolotnik_Attack_Combo_TwoHandHit_Forward`

### `Attack_LeftHand_Smash` — 1 notify в 1 ассетах

- [AM_Bolotnik_Attack_Smash_LeftHand](../../../Content/Bogatyr/Characters/Bolotnik/Animations/Attacks/Smash_LeftHand/AM_Bolotnik_Attack_Smash_LeftHand.uasset) — `/Game/Bogatyr/Characters/Bolotnik/Animations/Attacks/Smash_LeftHand/AM_Bolotnik_Attack_Smash_LeftHand`

### `Attack_RightHand_Smash` — 1 notify в 1 ассетах

- [AM_Bolotnik_Attack_Smash_RightHand](../../../Content/Bogatyr/Characters/Bolotnik/Animations/Attacks/Smash_RightHand/AM_Bolotnik_Attack_Smash_RightHand.uasset) — `/Game/Bogatyr/Characters/Bolotnik/Animations/Attacks/Smash_RightHand/AM_Bolotnik_Attack_Smash_RightHand`

### `Attack_Ground_Long` — 1 notify в 1 ассетах

- [AM_Bolotnik_Attack_Smash_TwoHands](../../../Content/Bogatyr/Characters/Bolotnik/Animations/Attacks/Smash_TwoHands/AM_Bolotnik_Attack_Smash_TwoHands.uasset) — `/Game/Bogatyr/Characters/Bolotnik/Animations/Attacks/Smash_TwoHands/AM_Bolotnik_Attack_Smash_TwoHands`

### `Attack_LeftFootStomp` — 1 notify в 1 ассетах

- [AM_Bolotnik_Attack_Stomp_LeftFoot](../../../Content/Bogatyr/Characters/Bolotnik/Animations/Attacks/Stomp_LeftFoot/AM_Bolotnik_Attack_Stomp_LeftFoot.uasset) — `/Game/Bogatyr/Characters/Bolotnik/Animations/Attacks/Stomp_LeftFoot/AM_Bolotnik_Attack_Stomp_LeftFoot`

### `Attack_TurnLeft90FootStomp` — 1 notify в 1 ассетах

- [AM_Bolotnik_Attack_Stomp_LeftFoot_With_Turn90](../../../Content/Bogatyr/Characters/Bolotnik/Animations/Attacks/Stomp_LeftFoot_With_Turn90/AM_Bolotnik_Attack_Stomp_LeftFoot_With_Turn90.uasset) — `/Game/Bogatyr/Characters/Bolotnik/Animations/Attacks/Stomp_LeftFoot_With_Turn90/AM_Bolotnik_Attack_Stomp_LeftFoot_With_Turn90`

### `Attack_RightFootStomp` — 1 notify в 1 ассетах

- [AM_Bolotnik_Attack_Stomp_F_RightFoot](../../../Content/Bogatyr/Characters/Bolotnik/Animations/Attacks/Stomp_RightFoot/AM_Bolotnik_Attack_Stomp_F_RightFoot.uasset) — `/Game/Bogatyr/Characters/Bolotnik/Animations/Attacks/Stomp_RightFoot/AM_Bolotnik_Attack_Stomp_F_RightFoot`

### `Attack_TurnRight90FootStomp` — 1 notify в 1 ассетах

- [AM_Bolotnik_Attack_Stomp_RightFoot_With_Turn90](../../../Content/Bogatyr/Characters/Bolotnik/Animations/Attacks/Stomp_RightFoot_With_Turn90/AM_Bolotnik_Attack_Stomp_RightFoot_With_Turn90.uasset) — `/Game/Bogatyr/Characters/Bolotnik/Animations/Attacks/Stomp_RightFoot_With_Turn90/AM_Bolotnik_Attack_Stomp_RightFoot_With_Turn90`

### `Attack_Middle` — 1 notify в 1 ассетах

- [AM_GribWarrior_2H_attack1_v5](../../../Content/Bogatyr/Characters/GribWarrior/AnimSystem/Animations/UnusedAnims_DELETE/Attacks/2H/AM_GribWarrior_2H_attack1_v5.uasset) — `/Game/Bogatyr/Characters/GribWarrior/AnimSystem/Animations/UnusedAnims_DELETE/Attacks/2H/AM_GribWarrior_2H_attack1_v5`

### `Attack_Uprooting` — 1 notify в 1 ассетах

- [AM_GribWarrior_2H_attack3_v5](../../../Content/Bogatyr/Characters/GribWarrior/AnimSystem/Animations/UnusedAnims_DELETE/Attacks/2H/AM_GribWarrior_2H_attack3_v5.uasset) — `/Game/Bogatyr/Characters/GribWarrior/AnimSystem/Animations/UnusedAnims_DELETE/Attacks/2H/AM_GribWarrior_2H_attack3_v5`

### `Attack_Combo_3Hit` — 1 notify в 1 ассетах

- [AM_InvaderWarrior_Attack_3HitCombo01](../../../Content/Bogatyr/Characters/InvaderWarrior/Animations/Attacks/Combo/AM_InvaderWarrior_Attack_3HitCombo01.uasset) — `/Game/Bogatyr/Characters/InvaderWarrior/Animations/Attacks/Combo/AM_InvaderWarrior_Attack_3HitCombo01`

### `Attack_Light_02` — 1 notify в 1 ассетах

- [AM_InvaderWarrior_Attack_ForwardSlash02](../../../Content/Bogatyr/Characters/InvaderWarrior/Animations/Attacks/Light/AM_InvaderWarrior_Attack_ForwardSlash02.uasset) — `/Game/Bogatyr/Characters/InvaderWarrior/Animations/Attacks/Light/AM_InvaderWarrior_Attack_ForwardSlash02`

### `Attack_Special_Stab` — 1 notify в 1 ассетах

- [AM_InvaderWarrior_Attack_ForwardStab](../../../Content/Bogatyr/Characters/InvaderWarrior/Animations/Attacks/Special/AM_InvaderWarrior_Attack_ForwardStab.uasset) — `/Game/Bogatyr/Characters/InvaderWarrior/Animations/Attacks/Special/AM_InvaderWarrior_Attack_ForwardStab`

### `Attack_Special_StabInJump` — 1 notify в 1 ассетах

- [AM_InvaderWarrior_Attack_ForwardStabInJump](../../../Content/Bogatyr/Characters/InvaderWarrior/Animations/Attacks/Special/AM_InvaderWarrior_Attack_ForwardStabInJump.uasset) — `/Game/Bogatyr/Characters/InvaderWarrior/Animations/Attacks/Special/AM_InvaderWarrior_Attack_ForwardStabInJump`

### `Attack_Strong_02` — 1 notify в 1 ассетах

- [AM_InvaderWarrior_Attack_Strong_04](../../../Content/Bogatyr/Characters/InvaderWarrior/Animations/Attacks/Strong/AM_InvaderWarrior_Attack_Strong_04.uasset) — `/Game/Bogatyr/Characters/InvaderWarrior/Animations/Attacks/Strong/AM_InvaderWarrior_Attack_Strong_04`

### `Attack_SoulClaws_Slap` — 1 notify в 1 ассетах

- [AM_Liho_FirstPhase_Attack_SoulClaws](../../../Content/Bogatyr/Characters/Liho/Animations/FirstPhase/Attack/AM_Liho_FirstPhase_Attack_SoulClaws.uasset) — `/Game/Bogatyr/Characters/Liho/Animations/FirstPhase/Attack/AM_Liho_FirstPhase_Attack_SoulClaws`

### `Unarmed_Attack_Light_RightHand` — 1 notify в 1 ассетах

- [AM_Smallone_Unarmed_Attack_01_v2](../../../Content/Bogatyr/Characters/Smallone/AnimSystem/Animations/_DELETE/Attacks/Unarmed/AM_Smallone_Unarmed_Attack_01_v2.uasset) — `/Game/Bogatyr/Characters/Smallone/AnimSystem/Animations/_DELETE/Attacks/Unarmed/AM_Smallone_Unarmed_Attack_01_v2`

### `Unarmed_Attack_Light_LeftHand` — 1 notify в 1 ассетах

- [AM_Smallone_Unarmed_Attack_01_v2](../../../Content/Bogatyr/Characters/Smallone/AnimSystem/Animations/_DELETE/Attacks/Unarmed/AM_Smallone_Unarmed_Attack_01_v2.uasset) — `/Game/Bogatyr/Characters/Smallone/AnimSystem/Animations/_DELETE/Attacks/Unarmed/AM_Smallone_Unarmed_Attack_01_v2`

### `Unarmed_Attack_Jump` — 1 notify в 1 ассетах

- [AM_Smallone_Unarmed_Attack_02_v2](../../../Content/Bogatyr/Characters/Smallone/AnimSystem/Animations/_DELETE/Attacks/Unarmed/AM_Smallone_Unarmed_Attack_02_v2.uasset) — `/Game/Bogatyr/Characters/Smallone/AnimSystem/Animations/_DELETE/Attacks/Unarmed/AM_Smallone_Unarmed_Attack_02_v2`

### `Attack_Hit` — 1 notify в 1 ассетах

- [AM_Spark_Attack_Hit](../../../Content/Bogatyr/Characters/Spark/Animations/Attack/AM_Spark_Attack_Hit.uasset) — `/Game/Bogatyr/Characters/Spark/Animations/Attack/AM_Spark_Attack_Hit`

## B. Behaviors без Tags

Прочитано defaults у **263** Blueprint-кандидатов: 191 содержат `DamageBehaviorsComponent`, в них 651 behaviors. После исключения 294 повторов, унаследованных от родительского Blueprint, остаётся 357 собственных; из них **179 без `Tags`**. Для таких behavior идентификатором служит `Description` — он указан ниже и подсказывает, какой тег нужен.

Ограничение дедупликации: родитель найден не для всех ассетов; если родитель вне проверенного набора, унаследованная строка может остаться в списке как «собственная».

| Ассет | Behavior (объект) | `Description` (legacy-ID) | Класс |
| --- | --- | --- | --- |
| [WP_Bes_Dagger](../../../Content/Bogatyr/Characters/Bes/Weapons/Dagger/WP_Bes_Dagger.uasset) | `WeaponDamageBehavior_3` | `DmgBeh_Big` | `WeaponDamageBehavior` |
| [WP_Bes_Shield](../../../Content/Bogatyr/Characters/Bes/Weapons/Shield/WP_Bes_Shield.uasset) | `WeaponDamageBehavior_1` | `DmgBeh_Big` | `WeaponDamageBehavior` |
| [AI_Bolotnik](../../../Content/Bogatyr/Characters/Bolotnik/AI_Bolotnik.uasset) | `Attack_LeftHand` | `Attack_LeftHand` | `GodreaperDamageBehavior` |
| [AI_Bolotnik](../../../Content/Bogatyr/Characters/Bolotnik/AI_Bolotnik.uasset) | `Attack_RightHand` | `Attack_RightHand` | `GodreaperDamageBehavior` |
| [AI_Bolotnik](../../../Content/Bogatyr/Characters/Bolotnik/AI_Bolotnik.uasset) | `Attack_LeftHand_Smash` | `Attack_LeftHand_Smash` | `GodreaperDamageBehavior` |
| [AI_Bolotnik](../../../Content/Bogatyr/Characters/Bolotnik/AI_Bolotnik.uasset) | `Attack_RightHand_Smash` | `Attack_RightHand_Smash` | `GodreaperDamageBehavior` |
| [AI_Bolotnik](../../../Content/Bogatyr/Characters/Bolotnik/AI_Bolotnik.uasset) | `Attack_LeftFootStomp` | `Attack_LeftFootStomp` | `GodreaperDamageBehavior` |
| [AI_Bolotnik](../../../Content/Bogatyr/Characters/Bolotnik/AI_Bolotnik.uasset) | `Attack_RightFootStomp` | `Attack_RightFootStomp` | `GodreaperDamageBehavior` |
| [AI_Bolotnik](../../../Content/Bogatyr/Characters/Bolotnik/AI_Bolotnik.uasset) | `Attack_Ground_Long` | `Attack_Ground_Long` | `GodreaperDamageBehavior` |
| [AI_Bolotnik](../../../Content/Bogatyr/Characters/Bolotnik/AI_Bolotnik.uasset) | `Attack_TurnLeft90FootStomp` | `Attack_TurnLeft90FootStomp` | `GodreaperDamageBehavior` |
| [AI_Bolotnik](../../../Content/Bogatyr/Characters/Bolotnik/AI_Bolotnik.uasset) | `Attack_Turn90LeftHand` | `Attack_Turn90LeftHand` | `GodreaperDamageBehavior` |
| [AI_Bolotnik](../../../Content/Bogatyr/Characters/Bolotnik/AI_Bolotnik.uasset) | `Attack_TurnRight90FootStomp` | `Attack_TurnRight90FootStomp` | `GodreaperDamageBehavior` |
| [AI_Bolotnik](../../../Content/Bogatyr/Characters/Bolotnik/AI_Bolotnik.uasset) | `Attack_Turn90RightHand` | `Attack_Turn90RightHand` | `GodreaperDamageBehavior` |
| [AI_Bolotnik_Junior](../../../Content/Bogatyr/Characters/Bolotnik_Junior/AI_Bolotnik_Junior.uasset) | `Attack_03_Rolling_End` | `Attack_03_Rolling_End` | `GodreaperDamageBehavior` |
| [AI_Bolotnik_Junior_PR](../../../Content/Bogatyr/Characters/Bolotnik_Junior/AI_Bolotnik_Junior_PR.uasset) | `Attack_RightHand` | `Attack_RightHand` | `GodreaperDamageBehavior` |
| [AI_Bolotnik_Junior_PR](../../../Content/Bogatyr/Characters/Bolotnik_Junior/AI_Bolotnik_Junior_PR.uasset) | `Attack_LeftHand` | `Attack_LeftHand` | `GodreaperDamageBehavior` |
| [AI_Bolotnik_Junior_PR](../../../Content/Bogatyr/Characters/Bolotnik_Junior/AI_Bolotnik_Junior_PR.uasset) | `Attack_Charge` | `Attack_Charge` | `GodreaperDamageBehavior` |
| [AI_Bolotnik_Junior_PR](../../../Content/Bogatyr/Characters/Bolotnik_Junior/AI_Bolotnik_Junior_PR.uasset) | `Attack_Charge_Final` | `Attack_Charge_Final` | `GodreaperDamageBehavior` |
| [AI_Bolotnik_Junior_PR](../../../Content/Bogatyr/Characters/Bolotnik_Junior/AI_Bolotnik_Junior_PR.uasset) | `Attack_03_Rolling` | `Attack_03_Rolling` | `GodreaperDamageBehavior` |
| [AI_Bolotnik_Junior_PR](../../../Content/Bogatyr/Characters/Bolotnik_Junior/AI_Bolotnik_Junior_PR.uasset) | `Attack_03_Rolling_End` | `Attack_03_Rolling_End` | `GodreaperDamageBehavior` |
| [AI_Bolotnik_Junior_PR](../../../Content/Bogatyr/Characters/Bolotnik_Junior/AI_Bolotnik_Junior_PR.uasset) | `Attack_03_Rolling_Defensive` | `Attack_03_Rolling_Defensive` | `GodreaperDamageBehavior` |
| [AI_Dragon](../../../Content/Bogatyr/Characters/Dragon/AI_Dragon.uasset) | `Attack_01_Bite` | `Attack_01_Bite` | `GodreaperDamageBehavior` |
| [AI_Dragon](../../../Content/Bogatyr/Characters/Dragon/AI_Dragon.uasset) | `Attack_05_RightHand_Small` | `Attack_05_RightHand_Small` | `GodreaperDamageBehavior` |
| [AI_Dragon](../../../Content/Bogatyr/Characters/Dragon/AI_Dragon.uasset) | `Attack_05_RightHand_Big` | `Attack_05_RightHand_Big` | `GodreaperDamageBehavior` |
| [AI_Dragon](../../../Content/Bogatyr/Characters/Dragon/AI_Dragon.uasset) | `Attack_04_LeftHand_Small` | `Attack_04_LeftHand_Small` | `GodreaperDamageBehavior` |
| [AI_Dragon](../../../Content/Bogatyr/Characters/Dragon/AI_Dragon.uasset) | `Attack_04_LeftHand_Big` | `Attack_04_LeftHand_Big` | `GodreaperDamageBehavior` |
| [AI_Dragon](../../../Content/Bogatyr/Characters/Dragon/AI_Dragon.uasset) | `Attack_03_BiteWithDashForward` | `Attack_03_BiteWithDashForward` | `GodreaperDamageBehavior` |
| [AI_Dragon](../../../Content/Bogatyr/Characters/Dragon/AI_Dragon.uasset) | `Attack_03_BiteWithDashForward_LeftWing` | `Attack_03_BiteWithDashForward_LeftWing` | `GodreaperDamageBehavior` |
| [AI_Dragon](../../../Content/Bogatyr/Characters/Dragon/AI_Dragon.uasset) | `Attack_03_BiteWithDashForward_RightWing` | `Attack_03_BiteWithDashForward_RightWing` | `GodreaperDamageBehavior` |
| [AI_Dragon](../../../Content/Bogatyr/Characters/Dragon/AI_Dragon.uasset) | `Attack_02_Stomp_LeftHand_Forward` | `Attack_02_Stomp_LeftHand_Forward` | `GodreaperDamageBehavior` |
| [AI_Dragon](../../../Content/Bogatyr/Characters/Dragon/AI_Dragon.uasset) | `Attack_02_Stomp_LeftHand_Forward_StandBack_RightHand` | `Attack_02_Stomp_LeftHand_Forward_StandBack_RightHand` | `GodreaperDamageBehavior` |
| [AI_Dragon](../../../Content/Bogatyr/Characters/Dragon/AI_Dragon.uasset) | `Attack_02_Stomp_LeftHand_Forward_StandBack` | `Attack_02_Stomp_LeftHand_Forward_StandBack` | `GodreaperDamageBehavior` |
| [AI_Druzhinnik](../../../Content/Bogatyr/Characters/Druzhinnik/AI_Druzhinnik.uasset) | `Attack_Light_01` | `Attack_Light_01` | `GodreaperDamageBehavior` |
| [AI_Druzhinnik](../../../Content/Bogatyr/Characters/Druzhinnik/AI_Druzhinnik.uasset) | `Attack_Combo_3Hit_Light_01` | `Attack_Combo_3Hit_Light_01` | `GodreaperDamageBehavior` |
| [AI_Druzhinnik](../../../Content/Bogatyr/Characters/Druzhinnik/AI_Druzhinnik.uasset) | `Attack_Combo_3Hit_Heavy` | `Attack_Combo_3Hit_Heavy` | `GodreaperDamageBehavior` |
| [AI_Druzhinnik](../../../Content/Bogatyr/Characters/Druzhinnik/AI_Druzhinnik.uasset) | `Attack_Kick` | `Attack_Kick` | `GodreaperDamageBehavior` |
| [AI_Druzhinnik](../../../Content/Bogatyr/Characters/Druzhinnik/AI_Druzhinnik.uasset) | `Attack_Special_Spinned` | `Attack_Special_Spinned` | `GodreaperDamageBehavior` |
| [AI_Druzhinnik_PR](../../../Content/Bogatyr/Characters/Druzhinnik/AI_Druzhinnik_PR.uasset) | `Attack_Light_01` | `Attack_Light_01` | `GodreaperDamageBehavior` |
| [AI_Druzhinnik_PR](../../../Content/Bogatyr/Characters/Druzhinnik/AI_Druzhinnik_PR.uasset) | `Attack_Combo_3Hit_Light_01` | `Attack_Combo_3Hit_Light_01` | `GodreaperDamageBehavior` |
| [AI_Druzhinnik_PR](../../../Content/Bogatyr/Characters/Druzhinnik/AI_Druzhinnik_PR.uasset) | `Attack_Combo_3Hit_Heavy` | `Attack_Combo_3Hit_Heavy` | `GodreaperDamageBehavior` |
| [AI_Druzhinnik_PR](../../../Content/Bogatyr/Characters/Druzhinnik/AI_Druzhinnik_PR.uasset) | `Attack_Kick` | `Attack_Kick` | `GodreaperDamageBehavior` |
| [AI_Druzhinnik_PR](../../../Content/Bogatyr/Characters/Druzhinnik/AI_Druzhinnik_PR.uasset) | `Attack_Special_Spinned` | `Attack_Special_Spinned` | `GodreaperDamageBehavior` |
| [AI_ForestKeeper](../../../Content/Bogatyr/Characters/ForestKeeper/AI_ForestKeeper.uasset) | `Attack_` | `Attack_` | `GodreaperDamageBehavior` |
| [BP_GodReaper](../../../Content/Bogatyr/Characters/GodReaper/BP_GodReaper.uasset) | `KnockDown` | `KnockDown` | `GodreaperDamageBehavior` |
| [BP_GodReaper](../../../Content/Bogatyr/Characters/GodReaper/BP_GodReaper.uasset) | `DmgBeh_Destruct` | `DmgBeh_Destruct` | `GodreaperDamageBehavior` |
| [BP_GodReaper](../../../Content/Bogatyr/Characters/GodReaper/BP_GodReaper.uasset) | `DmgBeh_Kick` | `DmgBeh_Kick` | `GodreaperDamageBehavior` |
| [BP_GodReaper](../../../Content/Bogatyr/Characters/GodReaper/BP_GodReaper.uasset) | `DmgBeh_Execution` | `DmgBeh_Execution` | `GodreaperDamageBehavior` |
| [BP_GodReaper](../../../Content/Bogatyr/Characters/GodReaper/BP_GodReaper.uasset) | `DmgBeh_Execution_Shield` | `DmgBeh_Execution_Shield` | `GodreaperDamageBehavior` |
| [BP_GodReaper](../../../Content/Bogatyr/Characters/GodReaper/BP_GodReaper.uasset) | `GodreaperDamageBehavior_0` | `DmgBeh_Stomp` | `GodreaperDamageBehavior` |
| [AI_GribWarrior_Shield_MA](../../../Content/Bogatyr/Characters/GribWarrior/AI_GribWarrior_Shield_MA.uasset) | `GodreaperDamageBehavior_0` | `—` | `GodreaperDamageBehavior` |
| [AI_GribWarrior_Shield_NA](../../../Content/Bogatyr/Characters/GribWarrior/AI_GribWarrior_Shield_NA.uasset) | `GodreaperDamageBehavior_0` | `—` | `GodreaperDamageBehavior` |
| [AI_GribWarrior_Shield_SA](../../../Content/Bogatyr/Characters/GribWarrior/AI_GribWarrior_Shield_SA.uasset) | `GodreaperDamageBehavior_0` | `—` | `GodreaperDamageBehavior` |
| [AI_GribWarrior_Mutable](../../../Content/Bogatyr/Characters/GribWarrior/Mutable/AI_GribWarrior_Mutable.uasset) | `Attack_Light_01` | `Attack_Light_01` | `GodreaperDamageBehavior` |
| [AI_GribWarrior_Mutable](../../../Content/Bogatyr/Characters/GribWarrior/Mutable/AI_GribWarrior_Mutable.uasset) | `Attack_Combo_3Hit_Light_01` | `Attack_Combo_3Hit_Light_01` | `GodreaperDamageBehavior` |
| [AI_GribWarrior_Mutable](../../../Content/Bogatyr/Characters/GribWarrior/Mutable/AI_GribWarrior_Mutable.uasset) | `Attack_Kick` | `Attack_Kick` | `GodreaperDamageBehavior` |
| [AI_GribWarrior_Mutable](../../../Content/Bogatyr/Characters/GribWarrior/Mutable/AI_GribWarrior_Mutable.uasset) | `Attack_Special_Spinned` | `Attack_Special_Spinned` | `GodreaperDamageBehavior` |
| [WP_M_GribWarrior_Mace_2H](../../../Content/Bogatyr/Characters/GribWarrior/Weapons/Mace_2H/WP_M_GribWarrior_Mace_2H.uasset) | `GodreaperDamageBehavior_0` | `DmgBeh_Big` | `GodreaperDamageBehavior` |
| [WP_M_GribWarrior_Mace_2H](../../../Content/Bogatyr/Characters/GribWarrior/Weapons/Mace_2H/WP_M_GribWarrior_Mace_2H.uasset) | `DmgBeh_Big` | `DmgBeh_Splash` | `GodreaperDamageBehavior` |
| [WP_GribWarrior_Shield](../../../Content/Bogatyr/Characters/GribWarrior/Weapons/Shield/WP_GribWarrior_Shield.uasset) | `WeaponDamageBehavior_1` | `DmgBeh_Big` | `WeaponDamageBehavior` |
| [AI_InvaderBrute](../../../Content/Bogatyr/Characters/InvaderBrute/AI_InvaderBrute.uasset) | `Attack_10_GuardUp` | `Attack_10_GuardUp` | `GodreaperDamageBehavior` |
| [AI_InvaderBrute_PR](../../../Content/Bogatyr/Characters/InvaderBrute/AI_InvaderBrute_PR.uasset) | `Attack_10_GuardUp` | `Attack_10_GuardUp` | `GodreaperDamageBehavior` |
| [AI_InvaderWarrior](../../../Content/Bogatyr/Characters/InvaderWarrior/AI_InvaderWarrior.uasset) | `Attack_Light_01` | `Attack_Light_01` | `GodreaperDamageBehavior` |
| [AI_InvaderWarrior](../../../Content/Bogatyr/Characters/InvaderWarrior/AI_InvaderWarrior.uasset) | `Attack_Light_02` | `Attack_Light_02` | `GodreaperDamageBehavior` |
| [AI_InvaderWarrior](../../../Content/Bogatyr/Characters/InvaderWarrior/AI_InvaderWarrior.uasset) | `Attack_Strong_01` | `Attack_Strong_01` | `GodreaperDamageBehavior` |
| [AI_InvaderWarrior](../../../Content/Bogatyr/Characters/InvaderWarrior/AI_InvaderWarrior.uasset) | `Attack_Strong_02` | `Attack_Strong_02` | `GodreaperDamageBehavior` |
| [AI_InvaderWarrior](../../../Content/Bogatyr/Characters/InvaderWarrior/AI_InvaderWarrior.uasset) | `Attack_Shield_Spinned` | `Attack_Shield_Spinned` | `GodreaperDamageBehavior` |
| [AI_InvaderWarrior](../../../Content/Bogatyr/Characters/InvaderWarrior/AI_InvaderWarrior.uasset) | `Attack_Combo_3Hit` | `Attack_Combo_3Hit` | `GodreaperDamageBehavior` |
| [AI_InvaderWarrior](../../../Content/Bogatyr/Characters/InvaderWarrior/AI_InvaderWarrior.uasset) | `Attack_Special_Stab` | `Attack_Special_Stab` | `GodreaperDamageBehavior` |
| [AI_InvaderWarrior](../../../Content/Bogatyr/Characters/InvaderWarrior/AI_InvaderWarrior.uasset) | `Attack_Special_StabInJump` | `Attack_Special_StabInJump` | `GodreaperDamageBehavior` |
| [AI_InvaderWarrior_NPC](../../../Content/Bogatyr/Characters/InvaderWarrior/AI_InvaderWarrior_NPC.uasset) | `Attack_Light_01` | `Attack_Light_01` | `GodreaperDamageBehavior` |
| [AI_InvaderWarrior_NPC](../../../Content/Bogatyr/Characters/InvaderWarrior/AI_InvaderWarrior_NPC.uasset) | `Attack_Light_02` | `Attack_Light_02` | `GodreaperDamageBehavior` |
| [AI_InvaderWarrior_NPC](../../../Content/Bogatyr/Characters/InvaderWarrior/AI_InvaderWarrior_NPC.uasset) | `Attack_Strong_01` | `Attack_Strong_01` | `GodreaperDamageBehavior` |
| [AI_InvaderWarrior_NPC](../../../Content/Bogatyr/Characters/InvaderWarrior/AI_InvaderWarrior_NPC.uasset) | `Attack_Strong_02` | `Attack_Strong_02` | `GodreaperDamageBehavior` |
| [AI_InvaderWarrior_NPC](../../../Content/Bogatyr/Characters/InvaderWarrior/AI_InvaderWarrior_NPC.uasset) | `Attack_Shield_Spinned` | `Attack_Shield_Spinned` | `GodreaperDamageBehavior` |
| [AI_InvaderWarrior_NPC](../../../Content/Bogatyr/Characters/InvaderWarrior/AI_InvaderWarrior_NPC.uasset) | `Attack_Combo_3Hit` | `Attack_Combo_3Hit` | `GodreaperDamageBehavior` |
| [AI_InvaderWarrior_NPC](../../../Content/Bogatyr/Characters/InvaderWarrior/AI_InvaderWarrior_NPC.uasset) | `Attack_Special_Stab` | `Attack_Special_Stab` | `GodreaperDamageBehavior` |
| [AI_InvaderWarrior_NPC](../../../Content/Bogatyr/Characters/InvaderWarrior/AI_InvaderWarrior_NPC.uasset) | `Attack_Special_StabInJump` | `Attack_Special_StabInJump` | `GodreaperDamageBehavior` |
| [AI_Leshii](../../../Content/Bogatyr/Characters/Leshii/AI_Leshii.uasset) | `Unarmed_Attack_RightHand` | `Unarmed_Attack_RightHand` | `GodreaperDamageBehavior` |
| [AI_Leshii](../../../Content/Bogatyr/Characters/Leshii/AI_Leshii.uasset) | `Unarmed_Attack_LeftHand` | `Unarmed_Attack_LeftHand` | `GodreaperDamageBehavior` |
| [AI_Liho](../../../Content/Bogatyr/Characters/Liho/AI_Liho.uasset) | `Attack_CrossWise` | `Attack_CrossWise` | `GodreaperDamageBehavior` |
| [AI_Liho](../../../Content/Bogatyr/Characters/Liho/AI_Liho.uasset) | `Attack_DashOfClaws` | `Attack_DashOfClaws` | `GodreaperDamageBehavior` |
| [AI_Liho](../../../Content/Bogatyr/Characters/Liho/AI_Liho.uasset) | `Attack_SoulClaws` | `Attack_SoulClaws` | `GodreaperDamageBehavior` |
| [AI_Liho](../../../Content/Bogatyr/Characters/Liho/AI_Liho.uasset) | `Attack_SoulClaws_Slap` | `Attack_SoulClaws_Slap` | `GodreaperDamageBehavior` |
| [AI_Mushroom](../../../Content/Bogatyr/Characters/Mushroom/AI_Mushroom.uasset) | `GodreaperDamageBehavior_0` | `Attack_01` | `GodreaperDamageBehavior` |
| [AI_Mushroom](../../../Content/Bogatyr/Characters/Mushroom/AI_Mushroom.uasset) | `GodreaperDamageBehavior_1` | `Explosion` | `GodreaperDamageBehavior` |
| [BP_DMGA_Mushroom_Explosion](../../../Content/Bogatyr/Characters/Mushroom/DamagingActors/BP_DMGA_Mushroom_Explosion.uasset) | `BP_Mushroom_DamageBehavior_C_0` | `Explosion` | `BP_Mushroom_DamageBehavior_C` |
| [BP_DMGA_Mushroom_PoisonCloud](../../../Content/Bogatyr/Characters/Mushroom/DamagingActors/BP_DMGA_Mushroom_PoisonCloud.uasset) | `DamageActorDamageBehavior_0` | `Poisioning` | `DamageActorDamageBehavior` |
| [AI_Satyr](../../../Content/Bogatyr/Characters/Satyr/AI_Satyr.uasset) | `Unarmed_Attack_Light_RightHand` | `Unarmed_Attack_Light_RightHand` | `GodreaperDamageBehavior` |
| [AI_Satyr](../../../Content/Bogatyr/Characters/Satyr/AI_Satyr.uasset) | `Unarmed_Attack_Light_LeftHand` | `Unarmed_Attack_Light_LeftHand` | `GodreaperDamageBehavior` |
| [AI_Shakal](../../../Content/Bogatyr/Characters/Shakal/AI_Shakal.uasset) | `Attack_Kick` | `Attack_Kick` | `GodreaperDamageBehavior` |
| [AI_Shakal](../../../Content/Bogatyr/Characters/Shakal/AI_Shakal.uasset) | `BodyPartDamageBehavior_0` | `DmgBeh_Destruct` | `BodyPartDamageBehavior` |
| [AI_Shakal_Crowd](../../../Content/Bogatyr/Characters/Shakal/AI_Shakal_Crowd.uasset) | `Attack_Kick` | `Attack_Kick` | `GodreaperDamageBehavior` |
| [AI_Shakal_Crowd](../../../Content/Bogatyr/Characters/Shakal/AI_Shakal_Crowd.uasset) | `BodyPartDamageBehavior_0` | `DmgBeh_Destruct` | `BodyPartDamageBehavior` |
| [AI_Spark](../../../Content/Bogatyr/Characters/Spark/AI_Spark.uasset) | `Attack_Jump` | `Attack_Jump` | `GodreaperDamageBehavior` |
| [AI_Spark](../../../Content/Bogatyr/Characters/Spark/AI_Spark.uasset) | `Attack_Hit` | `Attack_Hit` | `GodreaperDamageBehavior` |
| [AI_SwampCreature](../../../Content/Bogatyr/Characters/SwampCreature/AI_SwampCreature.uasset) | `Attack_01_Slash` | `Attack_01_Slash` | `GodreaperDamageBehavior` |
| [AI_SwampCreature](../../../Content/Bogatyr/Characters/SwampCreature/AI_SwampCreature.uasset) | `Attack_01_VerticalSlash` | `Attack_01_VerticalSlash` | `GodreaperDamageBehavior` |
| [AI_SwampCreature](../../../Content/Bogatyr/Characters/SwampCreature/AI_SwampCreature.uasset) | `Attack_02_Tornado` | `Attack_02_Tornado` | `GodreaperDamageBehavior` |
| [AI_SwampCreature](../../../Content/Bogatyr/Characters/SwampCreature/AI_SwampCreature.uasset) | `Attack_03_HeavySlash` | `Attack_03_HeavySlash` | `GodreaperDamageBehavior` |
| [AI_SwampCreature](../../../Content/Bogatyr/Characters/SwampCreature/AI_SwampCreature.uasset) | `Attack_04_Charge_Small` | `Attack_04_Charge_Small` | `GodreaperDamageBehavior` |
| [AI_SwampCreature](../../../Content/Bogatyr/Characters/SwampCreature/AI_SwampCreature.uasset) | `Attack_04_Charge_Finish` | `Attack_04_Charge_Finish` | `GodreaperDamageBehavior` |
| [AI_SwampCreature](../../../Content/Bogatyr/Characters/SwampCreature/AI_SwampCreature.uasset) | `Attack_10_GuardUp` | `Attack_10_GuardUp` | `GodreaperDamageBehavior` |
| [AI_SwampCreature](../../../Content/Bogatyr/Characters/SwampCreature/AI_SwampCreature.uasset) | `BodyPartDamageBehavior_0` | `Destruct` | `BodyPartDamageBehavior` |
| [AI_SwampCreature_Crowd](../../../Content/Bogatyr/Characters/SwampCreature/AI_SwampCreature_Crowd.uasset) | `Attack_01_Slash` | `Attack_01_Slash` | `GodreaperDamageBehavior` |
| [AI_SwampCreature_Crowd](../../../Content/Bogatyr/Characters/SwampCreature/AI_SwampCreature_Crowd.uasset) | `Attack_01_VerticalSlash` | `Attack_01_VerticalSlash` | `GodreaperDamageBehavior` |
| [AI_SwampCreature_Crowd](../../../Content/Bogatyr/Characters/SwampCreature/AI_SwampCreature_Crowd.uasset) | `Attack_02_Tornado` | `Attack_02_Tornado` | `GodreaperDamageBehavior` |
| [AI_SwampCreature_Crowd](../../../Content/Bogatyr/Characters/SwampCreature/AI_SwampCreature_Crowd.uasset) | `Attack_03_HeavySlash` | `Attack_03_HeavySlash` | `GodreaperDamageBehavior` |
| [AI_SwampCreature_Crowd](../../../Content/Bogatyr/Characters/SwampCreature/AI_SwampCreature_Crowd.uasset) | `Attack_04_Charge_Small` | `Attack_04_Charge_Small` | `GodreaperDamageBehavior` |
| [AI_SwampCreature_Crowd](../../../Content/Bogatyr/Characters/SwampCreature/AI_SwampCreature_Crowd.uasset) | `Attack_04_Charge_Finish` | `Attack_04_Charge_Finish` | `GodreaperDamageBehavior` |
| [AI_SwampCreature_Crowd](../../../Content/Bogatyr/Characters/SwampCreature/AI_SwampCreature_Crowd.uasset) | `Attack_10_GuardUp` | `Attack_10_GuardUp` | `GodreaperDamageBehavior` |
| [AI_SwampCreature_Crowd](../../../Content/Bogatyr/Characters/SwampCreature/AI_SwampCreature_Crowd.uasset) | `BodyPartDamageBehavior_0` | `Destruct` | `BodyPartDamageBehavior` |
| [AI_Swampman](../../../Content/Bogatyr/Characters/Swampman/AI_Swampman.uasset) | `Attack_` | `Attack_` | `GodreaperDamageBehavior` |
| [AI_Swampman_Old](../../../Content/Bogatyr/Characters/Swampman/AI_Swampman_Old.uasset) | `GodreaperDamageBehavior_0` | `Attack_GroundHit_Impact` | `GodreaperDamageBehavior` |
| [WP_M_Swampman](../../../Content/Bogatyr/Characters/Swampman/Weapons/WP_M_Swampman.uasset) | `GodreaperDamageBehavior_0` | `DmgBeh_Big` | `GodreaperDamageBehavior` |
| [WP_M_Swampman](../../../Content/Bogatyr/Characters/Swampman/Weapons/WP_M_Swampman.uasset) | `DmgBeh_Big` | `DmgBeh_Splash` | `GodreaperDamageBehavior` |
| [AI_Troll](../../../Content/Bogatyr/Characters/Troll/AI_Troll.uasset) | `Attack_01` | `Attack_01` | `GodreaperDamageBehavior` |
| [AI_Troll](../../../Content/Bogatyr/Characters/Troll/AI_Troll.uasset) | `Attack_02` | `Attack_02` | `GodreaperDamageBehavior` |
| [AI_Troll](../../../Content/Bogatyr/Characters/Troll/AI_Troll.uasset) | `Attack_Kick` | `Attack_Kick` | `GodreaperDamageBehavior` |
| [AI_Troll](../../../Content/Bogatyr/Characters/Troll/AI_Troll.uasset) | `Attack_03` | `Attack_03` | `GodreaperDamageBehavior` |
| [AI_Troll](../../../Content/Bogatyr/Characters/Troll/AI_Troll.uasset) | `Attack_04` | `Attack_04` | `GodreaperDamageBehavior` |
| [AI_IceTrollOld](../../../Content/Bogatyr/Characters/Troll_Ice_Boss/AI_IceTrollOld.uasset) | `Attack_01` | `Attack_01` | `GodreaperDamageBehavior` |
| [AI_IceTrollOld](../../../Content/Bogatyr/Characters/Troll_Ice_Boss/AI_IceTrollOld.uasset) | `Attack_02` | `Attack_02` | `GodreaperDamageBehavior` |
| [AI_IceTrollOld](../../../Content/Bogatyr/Characters/Troll_Ice_Boss/AI_IceTrollOld.uasset) | `Attack_Kick` | `Attack_Kick` | `GodreaperDamageBehavior` |
| [AI_IceTrollOld](../../../Content/Bogatyr/Characters/Troll_Ice_Boss/AI_IceTrollOld.uasset) | `Attack_03` | `Attack_03` | `GodreaperDamageBehavior` |
| [AI_IceTrollOld](../../../Content/Bogatyr/Characters/Troll_Ice_Boss/AI_IceTrollOld.uasset) | `Attack_04` | `Attack_04` | `GodreaperDamageBehavior` |
| [AI_IceTrollOld](../../../Content/Bogatyr/Characters/Troll_Ice_Boss/AI_IceTrollOld.uasset) | `Attack_01_Stomp_Swing` | `Attack_01_Stomp_Swing` | `GodreaperDamageBehavior` |
| [AI_IceTrollOld](../../../Content/Bogatyr/Characters/Troll_Ice_Boss/AI_IceTrollOld.uasset) | `Attack_01_Stomp_Impact` | `Attack_01_Stomp_Impact` | `GodreaperDamageBehavior` |
| [AI_IceTrollOld](../../../Content/Bogatyr/Characters/Troll_Ice_Boss/AI_IceTrollOld.uasset) | `Attack_02_TurnAndSmash_Swing` | `Attack_02_TurnAndSmash_Swing` | `GodreaperDamageBehavior` |
| [AI_IceTrollOld](../../../Content/Bogatyr/Characters/Troll_Ice_Boss/AI_IceTrollOld.uasset) | `Attack_02_TurnAndSmash_Impact` | `Attack_02_TurnAndSmash_Impact` | `GodreaperDamageBehavior` |
| [AI_IceTrollOld](../../../Content/Bogatyr/Characters/Troll_Ice_Boss/AI_IceTrollOld.uasset) | `Attack_03_SmashDown_Swing` | `Attack_03_SmashDown_Swing` | `GodreaperDamageBehavior` |
| [AI_IceTrollOld](../../../Content/Bogatyr/Characters/Troll_Ice_Boss/AI_IceTrollOld.uasset) | `Attack_03_SmashDown_Impact` | `Attack_03_SmashDown_Impact` | `GodreaperDamageBehavior` |
| [AI_IceTrollOld](../../../Content/Bogatyr/Characters/Troll_Ice_Boss/AI_IceTrollOld.uasset) | `Attack_04_PathClearingSwingCombo_Swing` | `Attack_04_PathClearingSwingCombo_Swing` | `GodreaperDamageBehavior` |
| [AI_IceTrollOld](../../../Content/Bogatyr/Characters/Troll_Ice_Boss/AI_IceTrollOld.uasset) | `Attack_04_PathClearingSwingCombo_SpinningStrike` | `Attack_04_PathClearingSwingCombo_SpinningStrike` | `GodreaperDamageBehavior` |
| [AI_IceTrollOld](../../../Content/Bogatyr/Characters/Troll_Ice_Boss/AI_IceTrollOld.uasset) | `Attack_05_Charge` | `Attack_05_Charge` | `GodreaperDamageBehavior` |
| [AI_WaterSpirit](../../../Content/Bogatyr/Characters/WaterSpirit/AI_WaterSpirit.uasset) | `Attack_Light_01` | `Attack_Light_01` | `GodreaperDamageBehavior` |
| [AI_WaterSpirit](../../../Content/Bogatyr/Characters/WaterSpirit/AI_WaterSpirit.uasset) | `Attack_Combo_01_LeftHand` | `Attack_Combo_01_LeftHand` | `GodreaperDamageBehavior` |
| [AI_WaterSpirit](../../../Content/Bogatyr/Characters/WaterSpirit/AI_WaterSpirit.uasset) | `Attack_Combo_01_RightHand` | `Attack_Combo_01_RightHand` | `GodreaperDamageBehavior` |
| [AI_WaterSpirit](../../../Content/Bogatyr/Characters/WaterSpirit/AI_WaterSpirit.uasset) | `Attack_Special_01_Jump` | `Attack_Special_01_Jump` | `GodreaperDamageBehavior` |
| [AI_Daggerr](../../../Content/Bogatyr/Characters/Weapons/Dagger/AI_Daggerr.uasset) | `GodreaperDamageBehavior_5` | `Attack_01` | `GodreaperDamageBehavior` |
| [AI_Daggerr](../../../Content/Bogatyr/Characters/Weapons/Dagger/AI_Daggerr.uasset) | `GodreaperDamageBehavior_0` | `Attack_02` | `GodreaperDamageBehavior` |
| [AI_Daggerr](../../../Content/Bogatyr/Characters/Weapons/Dagger/AI_Daggerr.uasset) | `GodreaperDamageBehavior_1` | `Attack_03_Base` | `GodreaperDamageBehavior` |
| [AI_Daggerr](../../../Content/Bogatyr/Characters/Weapons/Dagger/AI_Daggerr.uasset) | `GodreaperDamageBehavior_2` | `Attack_03_Final` | `GodreaperDamageBehavior` |
| [AI_HummerFake](../../../Content/Bogatyr/Characters/Weapons/Dagger/AI_HummerFake.uasset) | `GodreaperDamageBehavior_0` | `Attack_02` | `GodreaperDamageBehavior` |
| [AI_HummerFake](../../../Content/Bogatyr/Characters/Weapons/Dagger/AI_HummerFake.uasset) | `GodreaperDamageBehavior_1` | `Attack_03_Base` | `GodreaperDamageBehavior` |
| [AI_HummerFake](../../../Content/Bogatyr/Characters/Weapons/Dagger/AI_HummerFake.uasset) | `GodreaperDamageBehavior_2` | `Attack_03_Final` | `GodreaperDamageBehavior` |
| [AI_ScytheFake](../../../Content/Bogatyr/Characters/Weapons/Dagger/AI_ScytheFake.uasset) | `GodreaperDamageBehavior_0` | `Attack_02` | `GodreaperDamageBehavior` |
| [AI_ScytheFake](../../../Content/Bogatyr/Characters/Weapons/Dagger/AI_ScytheFake.uasset) | `GodreaperDamageBehavior_1` | `Attack_03_Base` | `GodreaperDamageBehavior` |
| [AI_ScytheFake](../../../Content/Bogatyr/Characters/Weapons/Dagger/AI_ScytheFake.uasset) | `GodreaperDamageBehavior_2` | `Attack_03_Final` | `GodreaperDamageBehavior` |
| [WP_Base_Melee](../../../Content/Bogatyr/Core/Weapons/WP_Base_Melee.uasset) | `DmgBeh_Big` | `DmgBeh_Big` | `GodreaperDamageBehavior` |
| [BP_Shadow](../../../Content/Bogatyr/Inventory/Items/MirrorOfSoul/ActorShadow/BP_Shadow.uasset) | `DmgBeh_Kick` | `DmgBeh_Kick` | `GodreaperDamageBehavior` |
| [DMGA_PureBlock](../../../Content/Bogatyr/Placeables/DamageActor/DMGA_PureBlock.uasset) | `DamagingActor` | `DamagingActor` | `GodreaperDamageBehavior` |
| [BP_AirPush](../../../Content/Bogatyr/Placeables/LocationFeatures/AirPush/BP_AirPush.uasset) | `MakeDamage` | `MakeDamage` | `GodreaperDamageBehavior` |
| [PROJ_Druzhina](../../../Content/Bogatyr/Placeables/LocationFeatures/Druzhina/PROJ_Druzhina.uasset) | `DmgBeh_Projectile_Big` | `DmgBeh_Projectile_Big` | `GodreaperDamageBehavior` |
| [PROJ_LightningStrike](../../../Content/Bogatyr/Placeables/LocationFeatures/LigthningStrikeField/PROJ_LightningStrike.uasset) | `DmgBeh_Projectile_Big` | `DmgBeh_Projectile_Big` | `GodreaperDamageBehavior` |
| [PROJ_Sword](../../../Content/Bogatyr/Placeables/LocationFeatures/LigthningStrikeField/PROJ_Sword.uasset) | `MakeDamage` | `MakeDamage` | `GodreaperDamageBehavior` |
| [PROJ_Meteorit](../../../Content/Bogatyr/Placeables/LocationFeatures/MetoritsField/PROJ_Meteorit.uasset) | `DmgBeh_Projectile_Big` | `DmgBeh_Projectile_Big` | `GodreaperDamageBehavior` |
| [PROJ_Pyramid_SpawnEnemy](../../../Content/Bogatyr/Placeables/LocationFeatures/Pyramid/PROJ_Pyramid_SpawnEnemy.uasset) | `DmgBeh_Projectile_Big` | `DmgBeh_Projectile_Big` | `GodreaperDamageBehavior` |
| [AI_Swarm_Horseflies](../../../Content/Bogatyr/Placeables/LocationFeatures/Swarm/Horseflies/AI_Swarm_Horseflies.uasset) | `MakeDamage` | `MakeDamage` | `GodreaperDamageBehavior` |
| [WP_M_Troll_StoneAxe](../../../Content/Bogatyr/Weapons/Troll/WP_M_Troll_StoneAxe.uasset) | `GodreaperDamageBehavior_0` | `DmgBeh_Splash` | `GodreaperDamageBehavior` |
| [WP_M_Klinobor](../../../Content/Bogatyr/Weapons/WP_M_Klinobor/WP_M_Klinobor.uasset) | `GodreaperDamageBehavior_0` | `DmgBeh_Big` | `GodreaperDamageBehavior` |
| [WP_M_Klinobor](../../../Content/Bogatyr/Weapons/WP_M_Klinobor/WP_M_Klinobor.uasset) | `GodreaperDamageBehavior_1` | `DmgBehStrongAttack` | `GodreaperDamageBehavior` |
| [WP_M_Klinobor](../../../Content/Bogatyr/Weapons/WP_M_Klinobor/WP_M_Klinobor.uasset) | `DmgBeh_Big` | `DmgBehStrongAttack_Last` | `GodreaperDamageBehavior` |
| [WP_M_Klinobor_Backup](../../../Content/Bogatyr/Weapons/WP_M_Klinobor/WP_M_Klinobor_Backup.uasset) | `GodreaperDamageBehavior_0` | `DmgBeh_Big` | `GodreaperDamageBehavior` |
| [WP_M_Klinobor_Backup](../../../Content/Bogatyr/Weapons/WP_M_Klinobor/WP_M_Klinobor_Backup.uasset) | `GodreaperDamageBehavior_1` | `DmgBehStrongAttack` | `GodreaperDamageBehavior` |
| [WP_M_Klinobor_Backup](../../../Content/Bogatyr/Weapons/WP_M_Klinobor/WP_M_Klinobor_Backup.uasset) | `DmgBeh_Big` | `DmgBehStrongAttack_Last` | `GodreaperDamageBehavior` |
| [WP_M_Sword](../../../Content/Bogatyr/Weapons/WP_M_Sword/WP_M_Sword.uasset) | `WeaponDamageBehavior_7` | `HeavyAttack_Weak` | `WeaponDamageBehavior` |
| [WP_M_Sword](../../../Content/Bogatyr/Weapons/WP_M_Sword/WP_M_Sword.uasset) | `WeaponDamageBehavior_3` | `HeavyAttack_Charged` | `WeaponDamageBehavior` |
| [WP_M_Sword](../../../Content/Bogatyr/Weapons/WP_M_Sword/WP_M_Sword.uasset) | `WeaponDamageBehavior_8` | `DmgBeh_3rd_Attack` | `WeaponDamageBehavior` |
| [WP_M_Sword](../../../Content/Bogatyr/Weapons/WP_M_Sword/WP_M_Sword.uasset) | `WeaponDamageBehavior_1` | `DmgBeh_SecondForm` | `WeaponDamageBehavior` |
| [WP_M_Sword](../../../Content/Bogatyr/Weapons/WP_M_Sword/WP_M_Sword.uasset) | `WeaponDamageBehavior_4` | `StrongAttack_01` | `WeaponDamageBehavior` |
| [WP_M_Sword](../../../Content/Bogatyr/Weapons/WP_M_Sword/WP_M_Sword.uasset) | `WeaponDamageBehavior_5` | `HeavyAttack_Charged2` | `WeaponDamageBehavior` |
| [WP_M_Sword](../../../Content/Bogatyr/Weapons/WP_M_Sword/WP_M_Sword.uasset) | `WeaponDamageBehavior_6` | `HeavyAttack_Weak2` | `WeaponDamageBehavior` |
| [WP_M_Sword_NewCombo](../../../Content/Bogatyr/Weapons/WP_M_Sword/WP_M_Sword_NewCombo.uasset) | `GodreaperDamageBehavior_0` | `DmgBeh_SecondForm` | `GodreaperDamageBehavior` |
| [WP_S_BigShield](../../../Content/Bogatyr/Weapons/WP_S_BigShield/WP_S_BigShield.uasset) | `GodreaperDamageBehavior_0` | `ShieldPush` | `GodreaperDamageBehavior` |
| [BP_GodReaper_MH_Game](../../../Content/_DEPRECATED/GodReaper_MH/BP_GodReaper_MH_Game.uasset) | `KnockDown` | `KnockDown` | `GodreaperDamageBehavior` |
| [BP_GodReaper_MH_Game](../../../Content/_DEPRECATED/GodReaper_MH/BP_GodReaper_MH_Game.uasset) | `DmgBeh_Destruct` | `DmgBeh_Destruct` | `GodreaperDamageBehavior` |
| [BP_GodReaper_MH_Game](../../../Content/_DEPRECATED/GodReaper_MH/BP_GodReaper_MH_Game.uasset) | `DmgBeh_Kick` | `DmgBeh_Kick` | `GodreaperDamageBehavior` |
| [BP_GodReaper_MH_Game](../../../Content/_DEPRECATED/GodReaper_MH/BP_GodReaper_MH_Game.uasset) | `DmgBeh_Execution` | `DmgBeh_Execution` | `GodreaperDamageBehavior` |
| [BP_GodReaper_MH_Game](../../../Content/_DEPRECATED/GodReaper_MH/BP_GodReaper_MH_Game.uasset) | `DmgBeh_Execution_Shield` | `DmgBeh_Execution_Shield` | `GodreaperDamageBehavior` |

**Blueprint-классы самих behavior** (не компоненты актора; тоже читались отдельно):

- [DB_Plunge](../../../Content/Bogatyr/Characters/GodReaper/AnimSystem/Animations/SwordPlung/DB_Plunge.uasset) — тегов нет и `Description` пуст; регистраторы по имени: нет
- [BP_Mushroom_DamageBehavior](../../../Content/Bogatyr/Characters/Mushroom/DamageBehavior/BP_Mushroom_DamageBehavior.uasset) — тегов нет и `Description` пуст; регистраторы по имени: нет
- [DB_LocationWeapon_Mace](../../../Content/Bogatyr/Placeables/LocationWeapons/Mace/DB_LocationWeapon_Mace.uasset) — `Description`=`Mace`, теги: DamageBehaviors.LocationWeapon.Mace; регистраторы по имени: CapsuleHitRegistrar
- [DB_Spear](../../../Content/Bogatyr/Placeables/LocationWeapons/Spear/DB_Spear.uasset) — `Description`=`Spear`, теги: DamageBehaviors.LocationWeapon.Spear; регистраторы по имени: CapsuleHitRegistrar

## C. Blueprint-вызовы строковых функций

80 узлов `K2Node_CallFunction`, у которых **цель подтверждена** как `DamageBehaviorsComponent::InvokeDamageBehavior` (70) или `GetDamageBehavior` (10). Замена — на `...ByTag` с тем же набором source и payload. В 32 узлах имя приходит из графа (переменная/пин), значение там заранее неизвестно — проверять вручную. GUID узла помогает найти его в графе.

| Ассет | Граф | Узел (GUID) | Функция | Значение имени |
| --- | --- | --- | --- | --- |
| [PROJ_Dragon_Breath_Down_FireSpread](../../../Content/Bogatyr/Characters/Dragon/Projectiles/PROJ_Dragon_Breath_Down_FireSpread.uasset) | EventGraph | `8910126F45A9AC87D73077AF69A4B19C` | `InvokeDamageBehavior` | DamageBehaviorName=DmgBehDefault |
| [PROJ_Dragon_Breath_Down_FireSpread](../../../Content/Bogatyr/Characters/Dragon/Projectiles/PROJ_Dragon_Breath_Down_FireSpread.uasset) | EventGraph | `B56A495D45858C7AF91642ABAD86CD99` | `InvokeDamageBehavior` | DamageBehaviorName=DmgBehDefault |
| [BP_Thorn](../../../Content/Bogatyr/Characters/Dreven/ChildrenActors/BP_Thorn.uasset) | EventGraph | `51818A4748009590D898E8890AD52F13` | `InvokeDamageBehavior` | DamageBehaviorName=DmgBehDefault |
| [PROJ_Buff_Deprecated](../../../Content/Bogatyr/Characters/GribWarrior/Projectiles/PROJ_Buff_Deprecated.uasset) | EventGraph | `649E443C43D12564F4A61A88DEA040A3` | `InvokeDamageBehavior` | DamageBehaviorName=DmgBehDefault |
| [PROJ_Fireball_Deprecated](../../../Content/Bogatyr/Characters/GribWarrior/Projectiles/PROJ_Fireball_Deprecated.uasset) | EventGraph | `E973701748F0185EEF3C9BBA80E23623` | `InvokeDamageBehavior` | DamageBehaviorName=DmgBehDefault |
| [BP_FirePool](../../../Content/Bogatyr/Characters/GribWarrior/Weapons/SerpentStaff/BP_FirePool.uasset) | EventGraph | `0428EA2A4F136C00E5E8A68F3162BBA2` | `InvokeDamageBehavior` | DamageBehaviorName=DmgBehDefault |
| [BP_Spark_Attack_LightningSphere](../../../Content/Bogatyr/Characters/Spark/Abilities/Attack_LightningSphere/BP_Spark_Attack_LightningSphere.uasset) | EventGraph | `2CB636D44819E6FBA4F862B52E621B2D` | `InvokeDamageBehavior` | DamageBehaviorName=Attack_LightningSphere |
| [BP_Spark_Attack_LightningSphere](../../../Content/Bogatyr/Characters/Spark/Abilities/Attack_LightningSphere/BP_Spark_Attack_LightningSphere.uasset) | EventGraph | `7F43BF914CFC0203BA84339EDF90C686` | `InvokeDamageBehavior` | DamageBehaviorName=Attack_LightningSphere |
| [GA_Kick](../../../Content/Bogatyr/Core/AbilitySystem/Abilities/Combat/GA_Kick.uasset) | EventGraph | `D9BBE54B482BA3E2387A86904F542314` | `GetDamageBehavior` | Name=DmgBeh_Kick |
| [GA_ShieldPush](../../../Content/Bogatyr/Core/AbilitySystem/Abilities/Combat/GA_ShieldPush.uasset) | EventGraph | `37763C9B4E1F5DC783EBEDB3E64FF398` | `GetDamageBehavior` | Name=ShieldPush |
| [GA_FallingDamage](../../../Content/Bogatyr/Core/AbilitySystem/Abilities/CoreActors/GA_FallingDamage.uasset) | EventGraph | `413D45CF4CB3A52E42D869BF5D46AAFA` | `InvokeDamageBehavior` | DamageBehaviorName=DmgBeh_Destruct |
| [GA_FallingDamage](../../../Content/Bogatyr/Core/AbilitySystem/Abilities/CoreActors/GA_FallingDamage.uasset) | EventGraph | `5129195A470B300304534884A71B9531` | `InvokeDamageBehavior` | DamageBehaviorName=DmgBeh_Destruct |
| [GA_ExplodeNatureArmor](../../../Content/Bogatyr/Core/AbilitySystem/Abilities/Elemental/GA_ExplodeNatureArmor.uasset) | EventGraph | `E2C1094A4B790F92A7877DA8418011D4` | `GetDamageBehavior` | Name=‹из графа› |
| [GA_Jump](../../../Content/Bogatyr/Core/AbilitySystem/Abilities/Movement/GA_Jump.uasset) | EventGraph | `5778955444E094E3D0E74EBFF545968D` | `InvokeDamageBehavior` | DamageBehaviorName=DmgBeh_Destruct |
| [GA_Jump](../../../Content/Bogatyr/Core/AbilitySystem/Abilities/Movement/GA_Jump.uasset) | EventGraph | `80C816E2443DF175E1762BB91A857C6D` | `InvokeDamageBehavior` | DamageBehaviorName=DmgBeh_Destruct |
| [BP_DamagingActor](../../../Content/Bogatyr/Placeables/DamageActor/BP_DamagingActor.uasset) | EventGraph | `9B9DAB2A43AA7E2C58E5DCB6929FA998` | `InvokeDamageBehavior` | DamageBehaviorName=‹из графа› |
| [BP_DamagingActor](../../../Content/Bogatyr/Placeables/DamageActor/BP_DamagingActor.uasset) | EventGraph | `B6E0D571433EE1CC8E68749502E64C85` | `InvokeDamageBehavior` | DamageBehaviorName=‹из графа› |
| [BP_DamagingActor1](../../../Content/Bogatyr/Placeables/DamageActor/BP_DamagingActor1.uasset) | EventGraph | `4801208A4F3BDBCD20ED149597A90E6E` | `InvokeDamageBehavior` | DamageBehaviorName=‹из графа› |
| [BP_DamagingActor1](../../../Content/Bogatyr/Placeables/DamageActor/BP_DamagingActor1.uasset) | EventGraph | `937A2E5B4D9AD9BA5CD2F4A46BE50C79` | `InvokeDamageBehavior` | DamageBehaviorName=‹из графа› |
| [BP_DamagingActor_Heat_LightingsStrike](../../../Content/Bogatyr/Placeables/DamageActor/BP_DamagingActor_Heat_LightingsStrike.uasset) | EventGraph | `AC87FBA74D8CD9955C42F0AEC000B075` | `GetDamageBehavior` | Name=DamagingActor |
| [BP_DamagingActor_Timer](../../../Content/Bogatyr/Placeables/DamageActor/BP_DamagingActor_Timer.uasset) | EventGraph | `5F3C1E01458450AA8029DD9064E7B407` | `InvokeDamageBehavior` | DamageBehaviorName=‹из графа› |
| [BP_DamagingActor_Timer](../../../Content/Bogatyr/Placeables/DamageActor/BP_DamagingActor_Timer.uasset) | EventGraph | `742A121646EECC1F90D3F1A63E900433` | `InvokeDamageBehavior` | DamageBehaviorName=‹из графа› |
| [BP_DamagingActor_Fire](../../../Content/Bogatyr/Placeables/HeatEffect/BP_DamagingActor_Fire.uasset) | EventGraph | `090CC4094EFD70190CB4D0B8CBCE9B95` | `GetDamageBehavior` | Name=‹из графа› |
| [PROJ_HeatEffect_Freeze](../../../Content/Bogatyr/Placeables/HeatEffect/PROJ_HeatEffect_Freeze.uasset) | EventGraph | `554C6DAE42F17AE81C912095B282B14F` | `InvokeDamageBehavior` | DamageBehaviorName=‹из графа› |
| [PROJ_HeatEffect_Freeze](../../../Content/Bogatyr/Placeables/HeatEffect/PROJ_HeatEffect_Freeze.uasset) | EventGraph | `5BE359544D3284111711D19E869799FD` | `InvokeDamageBehavior` | DamageBehaviorName=‹из графа› |
| [PROJ_HeatEffect_Freeze](../../../Content/Bogatyr/Placeables/HeatEffect/PROJ_HeatEffect_Freeze.uasset) | EventGraph | `8E74999F46060DFFA6388F9D49006773` | `GetDamageBehavior` | Name=‹из графа› |
| [PROJ_LightningWave_HeatEffect_Klinobor](../../../Content/Bogatyr/Placeables/HeatEffect/PROJ_LightningWave_HeatEffect_Klinobor.uasset) | EventGraph | `87E239C8441B5AEF230999A5771C65E9` | `InvokeDamageBehavior` | DamageBehaviorName=‹из графа› |
| [PROJ_LightningWave_HeatEffect_Klinobor](../../../Content/Bogatyr/Placeables/HeatEffect/PROJ_LightningWave_HeatEffect_Klinobor.uasset) | EventGraph | `9BBFCCBE4A974DCBF11BB882849BC8BC` | `GetDamageBehavior` | Name=‹из графа› |
| [PROJ_LightningWave_HeatEffect_Klinobor](../../../Content/Bogatyr/Placeables/HeatEffect/PROJ_LightningWave_HeatEffect_Klinobor.uasset) | EventGraph | `ED6C6BF741D93247C00CE5B2C32D4D17` | `InvokeDamageBehavior` | DamageBehaviorName=‹из графа› |
| [BP_AirPush](../../../Content/Bogatyr/Placeables/LocationFeatures/AirPush/BP_AirPush.uasset) | EventGraph | `41F9917C4C7DF0503527BF9E4DA27DC5` | `InvokeDamageBehavior` | DamageBehaviorName=MakeDamage |
| [BP_AirPush](../../../Content/Bogatyr/Placeables/LocationFeatures/AirPush/BP_AirPush.uasset) | EventGraph | `76F8016B4FBD70F3609B859426E56E39` | `InvokeDamageBehavior` | DamageBehaviorName=MakeDamage |
| [BP_Bolder](../../../Content/Bogatyr/Placeables/LocationFeatures/Boulder/BP_Bolder.uasset) | EventGraph | `353B1D8A4FD34F54962111967DED9B20` | `InvokeDamageBehavior` | DamageBehaviorName=Damage |
| [BP_Bolder](../../../Content/Bogatyr/Placeables/LocationFeatures/Boulder/BP_Bolder.uasset) | EventGraph | `D0211C6448CE68BFABC18E82D2C24587` | `InvokeDamageBehavior` | DamageBehaviorName=Kill |
| [BP_CrystalGeyser_Stone](../../../Content/Bogatyr/Placeables/LocationFeatures/CrystalGeyser/BP_CrystalGeyser_Stone.uasset) | EventGraph | `9988AB8B49B590A002083E9C0E5B7BCF` | `InvokeDamageBehavior` | DamageBehaviorName=Stones |
| [BP_CrystalGeyser_Stone](../../../Content/Bogatyr/Placeables/LocationFeatures/CrystalGeyser/BP_CrystalGeyser_Stone.uasset) | EventGraph | `D6795D8D4D3C8AA2D6ED8EAB82553267` | `InvokeDamageBehavior` | DamageBehaviorName=Stones |
| [PROJ_CrystalTurret](../../../Content/Bogatyr/Placeables/LocationFeatures/CrystalTurret/PROJ_CrystalTurret.uasset) | EventGraph | `3F3F574347FDF8935BCA71974B7CD316` | `InvokeDamageBehavior` | DamageBehaviorName=‹из графа› |
| [PROJ_CrystalTurret_error](../../../Content/Bogatyr/Placeables/LocationFeatures/CrystalTurret/PROJ_CrystalTurret_error.uasset) | EventGraph | `D44C37A34D627FC14BDB2AB7E24404A2` | `InvokeDamageBehavior` | DamageBehaviorName=‹из графа› |
| [PROJ_DangerousRain](../../../Content/Bogatyr/Placeables/LocationFeatures/DangerousRain/PROJ_DangerousRain.uasset) | EventGraph | `4F2E2C2B4AC76091DD955CBF4E10BD6A` | `InvokeDamageBehavior` | DamageBehaviorName=DmgBeh_Projectile |
| [PROJ_Druzhina](../../../Content/Bogatyr/Placeables/LocationFeatures/Druzhina/PROJ_Druzhina.uasset) | EventGraph | `29E660434CC251C467187A96AB8E0B07` | `InvokeDamageBehavior` | DamageBehaviorName=‹из графа› |
| [PROJ_Druzhina](../../../Content/Bogatyr/Placeables/LocationFeatures/Druzhina/PROJ_Druzhina.uasset) | EventGraph | `36E9D95449F312787E702B9C0568FF07` | `InvokeDamageBehavior` | DamageBehaviorName=‹из графа› |
| [PROJ_Druzhina](../../../Content/Bogatyr/Placeables/LocationFeatures/Druzhina/PROJ_Druzhina.uasset) | EventGraph | `6A6281774A5EC5ECE85B64B218056B38` | `InvokeDamageBehavior` | DamageBehaviorName=‹из графа› |
| [BP_EnemyFallFromSky](../../../Content/Bogatyr/Placeables/LocationFeatures/EnemyFallFromSky/BP_EnemyFallFromSky.uasset) | EventGraph | `B5C5C70448C555737144B29F85B6EAB5` | `InvokeDamageBehavior` | DamageBehaviorName=MakeDamage |
| [BP_EnemyFallFromSky](../../../Content/Bogatyr/Placeables/LocationFeatures/EnemyFallFromSky/BP_EnemyFallFromSky.uasset) | EventGraph | `C8ADEB2F4BDA525ECA811FA6EF87B1E4` | `InvokeDamageBehavior` | DamageBehaviorName=MakeDamage |
| [BP_IncineratingBeam](../../../Content/Bogatyr/Placeables/LocationFeatures/IncineratingBeam/BP_IncineratingBeam.uasset) | EventGraph | `3A0E887145F6182CCAE73EAC7413F20F` | `InvokeDamageBehavior` | DamageBehaviorName=MakeDamage |
| [BP_IncineratingBeam](../../../Content/Bogatyr/Placeables/LocationFeatures/IncineratingBeam/BP_IncineratingBeam.uasset) | EventGraph | `810D25E5469DBA5157B410A020FACA50` | `InvokeDamageBehavior` | DamageBehaviorName=MakeDamage |
| [PROJ_LightningStrike](../../../Content/Bogatyr/Placeables/LocationFeatures/LigthningStrikeField/PROJ_LightningStrike.uasset) | EventGraph | `668AF7BA4E23DC947935AC939CFC27A0` | `InvokeDamageBehavior` | DamageBehaviorName=‹из графа› |
| [PROJ_LightningStrike](../../../Content/Bogatyr/Placeables/LocationFeatures/LigthningStrikeField/PROJ_LightningStrike.uasset) | EventGraph | `B55BD6F3421F5E206571A4A03C96DFD7` | `InvokeDamageBehavior` | DamageBehaviorName=‹из графа› |
| [PROJ_Sword](../../../Content/Bogatyr/Placeables/LocationFeatures/LigthningStrikeField/PROJ_Sword.uasset) | EventGraph | `65B3499B4A6E0D0FA0B90B999D8FD8C2` | `InvokeDamageBehavior` | DamageBehaviorName=‹из графа› |
| [PROJ_Sword](../../../Content/Bogatyr/Placeables/LocationFeatures/LigthningStrikeField/PROJ_Sword.uasset) | EventGraph | `6D779AAD48A51EF957F2B7B15FAB5370` | `InvokeDamageBehavior` | DamageBehaviorName=‹из графа› |
| [PROJ_Meteorit](../../../Content/Bogatyr/Placeables/LocationFeatures/MetoritsField/PROJ_Meteorit.uasset) | EventGraph | `4C4D869A415F304D44362DB855F6B23E` | `InvokeDamageBehavior` | DamageBehaviorName=‹из графа› |
| [PROJ_Meteorit](../../../Content/Bogatyr/Placeables/LocationFeatures/MetoritsField/PROJ_Meteorit.uasset) | EventGraph | `6473F4864032384EB594B48ECD27AA83` | `InvokeDamageBehavior` | DamageBehaviorName=‹из графа› |
| [PROJ_Pyramid_SpawnEnemy](../../../Content/Bogatyr/Placeables/LocationFeatures/Pyramid/PROJ_Pyramid_SpawnEnemy.uasset) | EventGraph | `04109A8B47D0F5A0E3D9ABBC6C15DCDB` | `InvokeDamageBehavior` | DamageBehaviorName=‹из графа› |
| [PROJ_Pyramid_SpawnEnemy](../../../Content/Bogatyr/Placeables/LocationFeatures/Pyramid/PROJ_Pyramid_SpawnEnemy.uasset) | EventGraph | `83C029CE470B89A06DC962B03186BE95` | `InvokeDamageBehavior` | DamageBehaviorName=‹из графа› |
| [PROJ_Pyramid_SpawnEnemy](../../../Content/Bogatyr/Placeables/LocationFeatures/Pyramid/PROJ_Pyramid_SpawnEnemy.uasset) | EventGraph | `9B50A93D4616413E7CD033B5E1824140` | `InvokeDamageBehavior` | DamageBehaviorName=‹из графа› |
| [BP_SplittingAnomaly](../../../Content/Bogatyr/Placeables/LocationFeatures/SplittingAnomaly/BP_SplittingAnomaly.uasset) | EventGraph | `6757F70446EE4144EE332AA30D24D4DE` | `GetDamageBehavior` | Name=MakeDamage |
| [BP_SplittingAnomaly](../../../Content/Bogatyr/Placeables/LocationFeatures/SplittingAnomaly/BP_SplittingAnomaly.uasset) | EventGraph | `B53173A243104BFBA903AEBC38EAD4B6` | `InvokeDamageBehavior` | DamageBehaviorName=MakeDamage |
| [BP_SplittingAnomaly](../../../Content/Bogatyr/Placeables/LocationFeatures/SplittingAnomaly/BP_SplittingAnomaly.uasset) | EventGraph | `F9534B1D4BE873A4595F14ABA98C6EBD` | `InvokeDamageBehavior` | DamageBehaviorName=MakeDamage |
| [BP_Swarm_DarkSpirits](../../../Content/Bogatyr/Placeables/LocationFeatures/Swarm/DarkSpirits/BP_Swarm_DarkSpirits.uasset) | EventGraph | `20B33D58456FDD1BAA9D1CAF7D36E2A9` | `InvokeDamageBehavior` | DamageBehaviorName=MakeDamage |
| [BP_Swarm_DarkSpirits](../../../Content/Bogatyr/Placeables/LocationFeatures/Swarm/DarkSpirits/BP_Swarm_DarkSpirits.uasset) | EventGraph | `5C17AAF746167C9B4F17F8BE7B5B9C20` | `GetDamageBehavior` | Name=MakeDamage |
| [BP_Swarm_DarkSpirits](../../../Content/Bogatyr/Placeables/LocationFeatures/Swarm/DarkSpirits/BP_Swarm_DarkSpirits.uasset) | EventGraph | `9B374AB54D583430E5085C94188A6902` | `InvokeDamageBehavior` | DamageBehaviorName=MakeDamage |
| [BP_Swarm_DarkSpirits](../../../Content/Bogatyr/Placeables/LocationFeatures/Swarm/DarkSpirits/BP_Swarm_DarkSpirits.uasset) | EventGraph | `A2BD185144BF0E8A4941F5AE481CFC42` | `InvokeDamageBehavior` | DamageBehaviorName=MakeDamage |
| [BP_Swarm_DarkSpirits](../../../Content/Bogatyr/Placeables/LocationFeatures/Swarm/DarkSpirits/BP_Swarm_DarkSpirits.uasset) | EventGraph | `D638962049FBA80D2536B790C2F4AB75` | `InvokeDamageBehavior` | DamageBehaviorName=MakeDamage |
| [BP_Swarm_Firebugs](../../../Content/Bogatyr/Placeables/LocationFeatures/Swarm/Firebugs/BP_Swarm_Firebugs.uasset) | EventGraph | `42377BF74B5519CFB8734299464A3593` | `InvokeDamageBehavior` | DamageBehaviorName=MakeDamage |
| [BP_Swarm_Firebugs](../../../Content/Bogatyr/Placeables/LocationFeatures/Swarm/Firebugs/BP_Swarm_Firebugs.uasset) | EventGraph | `7225743147BD209C9C2C209D19FBE047` | `InvokeDamageBehavior` | DamageBehaviorName=MakeDamage |
| [BP_Swarm_Firebugs](../../../Content/Bogatyr/Placeables/LocationFeatures/Swarm/Firebugs/BP_Swarm_Firebugs.uasset) | EventGraph | `A729F4B3486E4D70499A5C87EF9B94C3` | `InvokeDamageBehavior` | DamageBehaviorName=MakeDamage |
| [AI_Swarm_Horseflies](../../../Content/Bogatyr/Placeables/LocationFeatures/Swarm/Horseflies/AI_Swarm_Horseflies.uasset) | EventGraph | `135D4EE049F1BC57AC0D3FBB1E8A5518` | `GetDamageBehavior` | Name=MakeDamage |
| [AI_Swarm_Horseflies](../../../Content/Bogatyr/Placeables/LocationFeatures/Swarm/Horseflies/AI_Swarm_Horseflies.uasset) | EventGraph | `25DE71E04D8F3D08D803928A0AFF6C15` | `InvokeDamageBehavior` | DamageBehaviorName=MakeDamage |
| [AI_Swarm_Horseflies](../../../Content/Bogatyr/Placeables/LocationFeatures/Swarm/Horseflies/AI_Swarm_Horseflies.uasset) | EventGraph | `B839771D4F93B92E4FD981BFBAC6C755` | `InvokeDamageBehavior` | DamageBehaviorName=MakeDamage |
| [BP_SwordFormSky](../../../Content/Bogatyr/Placeables/LocationFeatures/SwordFromSky/BP_SwordFormSky.uasset) | EventGraph | `2C8A522F48BB7ECBD12274860CD4B733` | `InvokeDamageBehavior` | DamageBehaviorName=MakeDamage |
| [BP_SwordFormSky](../../../Content/Bogatyr/Placeables/LocationFeatures/SwordFromSky/BP_SwordFormSky.uasset) | EventGraph | `38EB657647AA56CD62F68A8F3881176E` | `InvokeDamageBehavior` | DamageBehaviorName=MakeDamage |
| [BP_Tornado](../../../Content/Bogatyr/Placeables/LocationFeatures/Tornado/BP_Tornado.uasset) | EventGraph | `54AFDEA741EA8F141A6599809F4B2002` | `InvokeDamageBehavior` | DamageBehaviorName=MakeDamage |
| [BP_Tornado](../../../Content/Bogatyr/Placeables/LocationFeatures/Tornado/BP_Tornado.uasset) | EventGraph | `C2B8F4344607076904B7CEB4D145A05E` | `InvokeDamageBehavior` | DamageBehaviorName=MakeDamage |
| [PROJ_BigShield](../../../Content/Bogatyr/Projectiles/PROJ_BigShield.uasset) | EventGraph | `0D8AD18448A13EEB525E489E8E3B4C1A` | `InvokeDamageBehavior` | DamageBehaviorName=‹из графа› |
| [PROJ_BigShield](../../../Content/Bogatyr/Projectiles/PROJ_BigShield.uasset) | EventGraph | `23B6C3654BF487123A79468D1488B97D` | `InvokeDamageBehavior` | DamageBehaviorName=‹из графа› |
| [BP_DamageBox](../../../Content/Bogatyr/Utils/DamageBox/BP_DamageBox.uasset) | EventGraph | `2ECF3C1F4791C1A732048097ECF12B61` | `InvokeDamageBehavior` | DamageBehaviorName=‹из графа› |
| [BP_DamageBox](../../../Content/Bogatyr/Utils/DamageBox/BP_DamageBox.uasset) | EventGraph | `4C860A3A41135927283B99A5F8D55ABB` | `InvokeDamageBehavior` | DamageBehaviorName=‹из графа› |
| [WP_LM_Hummer](../../../Content/Bogatyr/Weapons/WP_LM_Hummer/WP_LM_Hummer.uasset) | EventGraph | `6EBDF53741A84DE9A5EF31B9F437EF22` | `InvokeDamageBehavior` | DamageBehaviorName=Attack |
| [WP_LM_Hummer](../../../Content/Bogatyr/Weapons/WP_LM_Hummer/WP_LM_Hummer.uasset) | EventGraph | `84D80E224822A8A4F29725B53232D691` | `InvokeDamageBehavior` | DamageBehaviorName=Attack |
| [WP_LM_Scythe](../../../Content/Bogatyr/Weapons/WP_LM_Scythe/WP_LM_Scythe.uasset) | EventGraph | `96C25FB84F615BCF1814DC9F4ABD2531` | `InvokeDamageBehavior` | DamageBehaviorName=Attack |
| [WP_LM_Scythe](../../../Content/Bogatyr/Weapons/WP_LM_Scythe/WP_LM_Scythe.uasset) | EventGraph | `9E6D7A684D8A005CCD65FA93E96DF3BC` | `InvokeDamageBehavior` | DamageBehaviorName=Attack |

Отдельно: 16 событий `On Hit Anything (DamageBehaviorsComponent)` — подпись делегата содержит строковое имя behavior. Само событие не доказывает, что имя используется, — проверить соединения пинов:

- [GA_BolotnikJunior_Rolling](../../../Content/Bogatyr/Characters/Bolotnik_Junior/Abilities/GA_BolotnikJunior_Rolling.uasset) — граф `EventGraph`, узел `96D551C44F53B43965AC9FBC55023B52`
- [PROJ_Buff_Deprecated](../../../Content/Bogatyr/Characters/GribWarrior/Projectiles/PROJ_Buff_Deprecated.uasset) — граф `EventGraph`, узел `370B410F4E6C04C260DA6F890B2F380E`
- [GA_InvaderBrute_BlackFlame](../../../Content/Bogatyr/Characters/InvaderBrute/Abilities/GA_InvaderBrute_BlackFlame.uasset) — граф `EventGraph`, узел `611C82B248AFAFE1EAD087AA348EC932`
- [GA_InvaderBrute_BlackFlame](../../../Content/Bogatyr/Characters/InvaderBrute/Abilities/GA_InvaderBrute_BlackFlame.uasset) — граф `EventGraph`, узел `7791BF4C4E282345CFA572B4A447211E`
- [PROJ_Troll_Column](../../../Content/Bogatyr/Characters/Troll_Ice_Boss/Projectiles/PROJ_Troll_Column.uasset) — граф `EventGraph`, узел `9D8DE8654EB0292CA2D27198DE59E0C7`
- [GA_LevitationWeapon_RestoreStamina](../../../Content/Bogatyr/Core/AbilitySystem/Abilities/LevitationWeapon/GA_LevitationWeapon_RestoreStamina.uasset) — граф `EventGraph`, узел `9408EFC743CE59CA610DDAA8C2BE75F6`
- [GA_LevitationWeapon_RestoreStamina](../../../Content/Bogatyr/Core/AbilitySystem/Abilities/LevitationWeapon/GA_LevitationWeapon_RestoreStamina.uasset) — граф `EventGraph`, узел `9E18B8824611DB390947D2969EE5B46A`
- [WP_Base_Melee](../../../Content/Bogatyr/Core/Weapons/WP_Base_Melee.uasset) — граф `EventGraph`, узел `C4AF241B419434F68B3F45BC4741A3B0`
- [PROJ_DangerousRain](../../../Content/Bogatyr/Placeables/LocationFeatures/DangerousRain/PROJ_DangerousRain.uasset) — граф `EventGraph`, узел `6447097D4E60983C101FC2A110F071B2`
- [PROJ_Druzhina](../../../Content/Bogatyr/Placeables/LocationFeatures/Druzhina/PROJ_Druzhina.uasset) — граф `EventGraph`, узел `8B5460A9411496E0915970BE66ABEA96`
- [PROJ_EnemyFallFromSky](../../../Content/Bogatyr/Placeables/LocationFeatures/EnemyFallFromSky/PROJ_EnemyFallFromSky.uasset) — граф `EventGraph`, узел `DF41151849070911B02ABC8025B559B7`
- [PROJ_LightningStrike](../../../Content/Bogatyr/Placeables/LocationFeatures/LigthningStrikeField/PROJ_LightningStrike.uasset) — граф `EventGraph`, узел `095C831D46F064760F128DBCD03FEE51`
- [PROJ_Sword](../../../Content/Bogatyr/Placeables/LocationFeatures/LigthningStrikeField/PROJ_Sword.uasset) — граф `EventGraph`, узел `6C02C24F409C8446C8F909B0F586E7FD`
- [PROJ_Meteorit](../../../Content/Bogatyr/Placeables/LocationFeatures/MetoritsField/PROJ_Meteorit.uasset) — граф `EventGraph`, узел `BBBB742044EBDB317C8FA2880B1AEB0A`
- [PROJ_Pyramid_SpawnEnemy](../../../Content/Bogatyr/Placeables/LocationFeatures/Pyramid/PROJ_Pyramid_SpawnEnemy.uasset) — граф `EventGraph`, узел `0799A40E4CF3BADF537551B21B193406`
- [PROJ_BigShield](../../../Content/Bogatyr/Projectiles/PROJ_BigShield.uasset) — граф `EventGraph`, узел `BE8CE43649496DF55347ECA4B9424C91`

## D. Капсулы выбираются по имени

Поле `HitRegistratorTags` в настройках behavior появилось в этом же обновлении плагина, поэтому **у всех существующих behaviors оно пусто, а капсулы выбираются по имени** (`HitRegistratorsNames`). Это не список «недоделанного», а следующий этап: сначала нужно проставить теги самим капсулам (`UCapsuleHitRegistrator::Tags`, `DamageBehaviors.HitBox.*`) в Blueprint, и только потом выбирать их по тегу в behavior.

Важно: если у source задан непустой `HitRegistratorTags`, имена на этом source **игнорируются** — не заполнять теги у behavior раньше, чем они проставлены на капсулах, иначе hit-окно молча перестанет срабатывать.

Пары «ассет / source / имя капсулы» для этого этапа (250) можно получить из defaults повторным запуском скана; здесь они не раскрыты, чтобы не раздувать файл.

## Что НЕ покрыто

Чтобы не принять «в списке нет» за «в проекте нет»:

- **Уровни (карты) не сканировались.** Экземпляры Blueprint на уровнях могут переопределять defaults; здесь прочитаны только defaults самих Blueprint.
- **Blueprint-графы читались только у 263 кандидатов** (прямая ссылка на модуль плагина или наследование от таких). Из 3763 Blueprint проекта остальные не открывались. Логика: чтобы вызвать функцию плагина, Blueprint ссылается на модуль — но это вывод, а не проверка.
- **Defaults** прочитаны для 263 кандидатов; у 23 из них CDO не Actor (Gameplay Ability, компоненты, evaluators и т.п.) — у них читались только классы самих behavior. Внутри Gameplay Ability **defaults не анализировались**, только графы.
- **Anim Blueprint, Level Sequence, Data Asset и т.п.** на предмет ссылок на notify/behavior не проверялись.
- **12 AnimSequence не удалось прочитать** («Invalid USkeleton»): в них могут быть notify, которых нет в списке выше:
  - `/Game/Bogatyr/Characters/DeadlySiren/Asset/Animations/Original/AS_DeadlySirenPairedGrabAnkleIntoWaterVictim`
  - `/Game/Bogatyr/Characters/DeadlySiren/Asset/Animations/Original/AS_DeadlySirenPairedHugBiteIntoWaterVictim`
  - `/Game/Bogatyr/Characters/TheEye/AnimSystem/OldAnimations/Anim_attack1`
  - `/Game/Bogatyr/Characters/TheEye/AnimSystem/OldAnimations/Anim_attack2_l`
  - `/Game/Bogatyr/Characters/TheEye/AnimSystem/OldAnimations/Anim_attack2_r`
  - `/Game/Bogatyr/Characters/TheEye/AnimSystem/OldAnimations/Anim_death1`
  - `/Game/Bogatyr/Characters/TheEye/AnimSystem/OldAnimations/Anim_death2`
  - `/Game/Bogatyr/Characters/TheEye/AnimSystem/OldAnimations/Anim_idle1`
  - `/Game/Bogatyr/Characters/TheEye/AnimSystem/OldAnimations/Anim_idle2`
  - `/Game/Bogatyr/Characters/TheEye/AnimSystem/OldAnimations/Anim_run`
  - `/Game/Bogatyr/Characters/TheEye/AnimSystem/OldAnimations/Anim_walk`
  - `/Game/Bogatyr/PR/BlackWukong/Animation/AS_Bes_Unarmed_Stagger_F`
- **Состояние — после загрузки в редактор** (`PostLoad`), а не побайтовое содержимое файла. Это важно для notify с `DmgBehDefault` (раздел A).
- Старые поля `Description` / `Name` в редакторе теперь серые (нередактируемые), но значения читаются; Blueprint-сеттеры для `Description` продолжают работать.

### Аномалии, на которые стоит обратить внимание

- ⚠ **`AM_swampMan_attack5` лежит внутри пакета `LOC_DS_Epitaph2`** (рядом со StringTable) — путь `/Game/Bogatyr/Localization/Dialogs/LOC_DS_Epitaph2.AM_swampMan_attack5`. Искать его по имени пакета `AM_...` бесполезно; в списке A он учтён.
- ⚠ **Кириллическая «С» (U+0421) вместо латинской «C»** в именах `AС_GR_Klinobor_*` (14 пакетов). Поиск по `AC_GR_Klinobor` их не найдёт. Помечены ⚠ в разделе A.
- Ещё 6 ассетов, где имя ассета отличается от имени пакета (в основном регистром, `AS_Dagger_Jog_F` / `AS_Dagger_jog_F`); на списки не влияют.

## Как собиралось (для воспроизведения)

Unreal Editor 5.8 + MCP (`execute_python_code`, везде `auto_save=false`; в этой сессии каждый вызов вернул `saved_packages: []`). Asset Registry → загрузка → чтение свойств объектов (`ObjectIterator`, CDO) и `AnimMontageService` / `AnimSequenceService` / `BlueprintService`. Просмотрено: 1238 AnimMontage, 7521 AnimSequence+AnimComposite (AnimComposite `list_notifies` не поддерживает — прочитаны прямой загрузкой всех 30), 263 Blueprint-кандидата.

> Раскрытие: в более ранней сессии один вызов агента запустил pre-save sweep (`auto_save=true`); список сохранённых им пакетов подтвердить не удалось. Перед коммитом контента стоит посмотреть `p4 opened` на неожиданные изменения.
