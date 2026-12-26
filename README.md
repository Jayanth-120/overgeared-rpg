# Dungeon Frontier — Unity RPG Prototype

A small, original 3D action-RPG prototype inspired by progression-heavy fantasy RPGs. It uses original placeholder geometry and does not include Genshin Impact or Overgeared maps, characters, art, or other protected assets.

## Open and play

1. Open Unity Hub and choose **Add → Add project from disk**.
2. Select this repository folder (the folder containing `Assets`, `Packages`, and `ProjectSettings`). Use Unity **6000.7.1f1** or a compatible Unity 6 release.
3. Let Unity resolve packages and finish importing.
4. In the Editor choose **Overgeared Prototype → Create Playable Demo Scene**.
5. Open `Assets/Scenes/PlayableDemo.unity` if it is not already open, then press Play.

Controls: **WASD/arrows** move; **Space or left click** attack; **E** saves a logout point; **R** returns to it; **H** attempts enhancement. The HUD also lets you choose a logout-point or city-safe-point respawn after defeat. Boss defeat grants XP, gold, an enhancement stone, and a randomized-rarity weapon pickup.

## What is implemented

- Runtime-generated city/dungeon/boss-arena graybox, player, camera, guardian, and companion.
- Melee combat and a boss that pursues and attacks the player.
- Rarity-based weapon drops, pickup, XP/level progression, gold, enhancement stones, enhancement attempts.
- Companion follow and automatic healing.
- JSON save data in `Application.persistentDataPath`; logout location is saved on `E`, pause, and application quit.
- XP death penalty and selectable respawn point.
- Editor menu command to create the demo scene and add it to Build Settings.
- Uses Unity built-in systems only; no third-party packages are required for the demo.

## Not implemented yet

This is **not** a finished AAA game or online MMO. Multiplayer, authoritative servers, matchmaking, account/cloud saves, polished UI, animation, sound, production art, and a full quest/skill-tree system still need implementation. The current demo is a local single-player vertical slice.

## GitHub

Remote: `https://github.com/Jayanth-120/overgeared-rpg.git`

Push commits with `git push origin main` after confirming the changes you want are staged. Unity's generated `Library/` and build outputs are ignored.
