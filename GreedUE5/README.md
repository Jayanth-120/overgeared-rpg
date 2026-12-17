# GreedUE5

UE 5.5 C++ foundation for an original, manhwa-era Satisfy-inspired RPG prototype.

## Included foundation

- `AGreedPlayerState`: replicated XP/levels, ten spendable normal-class stat points per level, randomly assigned starter job with a hidden rare Legendary roll, job-compatible skills/cooldowns, mana, gold, and hidden Insight kept off the spendable-stat list.
- `AGreedPlayerCharacter`, `UGreedCombatComponent`, and `AGreedEnemyCharacter`: third-person blockout camera/movement, server-authoritative melee and active-skill calls, enemy health, XP/gold/material and occasional graded-gear drops.
- `UGreedInventoryComponent`: replicated equipment/inventory, graded gear and +0 to +10 enhancement with rating-sensitive success chance and failure loss.
- `UGreedQuestSubsystem` and `AGreedPlayerController`: original starter quest, accept/progress/claim lifecycle, server-validated requests, XP and gold rewards.
- `UGreedWorldDirectorSubsystem`: rules-based Morpheus event scheduling every 15 seconds, world pressure metrics, community event contributions/outcomes, NPC-turn advancement.
- `AGreedNpcCharacter`: replicated autonomous goals (rest, travel, gather, train, trade, quest, socialize) and optional AI-controller travel.
- `AGreedGameState`/`AGreedHUD`: replicated world/quest snapshots and a minimal text status overlay.
- `AGreedGameMode`: creates an engine-mesh blockout arena, training enemy, two NPCs, a starter position, and directional light for a quick prototype run.

## Open it

1. Install Unreal Engine 5.5 and the C++ workload/toolchain for your platform.
2. Open `GreedUE5.uproject` and allow Unreal to generate project files/build the C++ module.
3. The configured Entry map bootstraps a basic engine-mesh arena, one training enemy, and two NPCs. Use WASD, mouse, Space, and left-click to move/jump/attack. Create Blueprint subclasses and replace the placeholder cubes as art becomes available.
4. Bind quest accept/claim and world-event contribution buttons to `AGreedPlayerController`; bind inventory widgets to `UGreedInventoryComponent` and subscribe to the quest/event delegates.

The current environment has no Unreal Editor or UnrealBuildTool available, so this scaffold has **not** been compiled or launched here. Source-level checks only; first open/build it in the installed UE 5.5 editor and resolve any engine-version-specific issues. It is still a prototype foundation: no final art/audio, menus, full item/class/quest catalogs, durable save system, market/auction house, guild implementation, mature behavior trees, or production AI service is included. Replication foundations exist, but a production MMO needs dedicated servers, authentication, persistence, anti-cheat, and load testing. Morpheus and NPC autonomy here are rule-driven, not a live language-model AI.

This is a fan-made systems-inspired project, not an exact reproduction of the manhwa's art, dialogue, or full quest text.
