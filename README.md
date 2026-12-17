# Overgeared-Style RPG Prototype (Unity)

A multiplayer action RPG prototype with:
- **Overgeared-inspired loot system** - weapons, enhancement stones, rarity drops (Common to Mythic)
- **Online multiplayer** - Unity Netcode for GameObjects (host/client)
- **Dungeons, cities, boss arenas** - ProBuilder blockout
- **Support AI** - Morphius-style companion (heal + buff)
- **Progression** - XP, level-up, stat scaling, skill points, skill tree with tooltips
- **Death system** - 10% XP penalty, respawn at logout point or safe point
- **Save/load** - JSON file-based session persistence
- **Scene transitions** - fade + loading bar between menu and game

## Requirements
- Unity 2022.3 LTS or later
- Packages: Netcode for GameObjects, ProBuilder, TextMeshPro

## Setup
1. Open Unity Hub, create new 3D (URP) project
2. Copy `Assets/` folder into your project
3. Install packages via Package Manager (Unity Registry):
   - Netcode for GameObjects
   - ProBuilder
   - TextMeshPro
4. Open `Assets/Scenes/MainMenu.txt` and `Assets/Scenes/GameScene.txt` for setup instructions
5. Build settings: add both scenes
6. Press Play

## Git
This folder is a local git repo. To push to GitHub:

```bash
git remote add origin https://github.com/YOUR_USERNAME/YOUR_REPO.git
git branch -M main
git push -u origin main
```

## Scripts
- `Assets/Scripts/Core/` - networking, scene loading, fade, loading bar, main menu
- `Assets/Scripts/Combat/` - player attack, boss combat, balance, damage popup, audio
- `Assets/Scripts/Loot/` - loot system, inventory UI, loot pickup
- `Assets/Scripts/Progression/` - player session, save/load, death, respawn, XP bar, level up, stats, skill points
- `Assets/Scripts/Skills/` - skill nodes, skill tree UI, tooltips, line connectors
- `Assets/Scripts/AI/` - Morphius-style support AI
