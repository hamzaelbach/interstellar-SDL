# 🚀 Interstellar SDL Game

![Game Logo](assets/logo.png) <!-- Assuming there's a logo, or replace -->

An epic 2D platformer game built with SDL2, featuring interstellar adventures, challenging levels, and immersive gameplay. Explore alien planets, battle enemies, collect treasures, and solve puzzles in this space-themed adventure!

## 🌟 Features

- **Two Distinct Levels**: Platforming action and intense combat
- **Rich Graphics**: Sprite sheets, animations, and stunning backgrounds
- **Audio Experience**: Background music and sound effects
- **Puzzle Integration**: Integrated puzzle mini-game via submodule
- **Minimap System**: Navigate large worlds with ease
- **Physics Engine**: Gravity, jumping, and collision detection

## 🎮 Gameplay

### Level 1: Platformer Paradise 🌍
- Classic Mario-style platforming
- Collect coins and hearts for bonuses
- Jump on enemies to defeat them
- Navigate through platforms and obstacles
- Encounter the mysterious black hole

### Level 2: Combat Arena ⚔️
- Face off against 3 powerful enemies
- Shoot bullets and dodge attacks
- Mobile obstacles add challenge
- Strategic combat mechanics

### Puzzle Mini-Game 🧩
- Integrated puzzle solving
- Unique mechanics and challenges
- Seamless integration with main game

## 🏗️ Project Structure

```
interstellar-SDL/
├── 📁 assets/                 # Game assets (images, sounds, fonts)
│   ├── 🎨 images/             # Sprite sheets and textures
│   ├── 🎵 sounds/             # Audio files
│   └── 🎭 fonts/              # Font files
├── 📁 background_project/     # Background rendering module
├── 📁 PuzzleSDL/              # Puzzle mini-game submodule
│   ├── 🧩 main.c              # Puzzle game logic
│   ├── 🎨 assets/             # Puzzle assets
│   └── 📄 makefile            # Build script
├── 🔧 Makefile                # Main build script
├── 🎯 main.c                  # Game entry point
├── 🎮 header.h                # Main header with constants
├── 👤 joueur.c                # Player mechanics
├── 👹 ennemi.c                # Enemy AI and behavior
├── 🌌 background.c            # Background scrolling
├── 🗺️ minimap.c               # Minimap rendering
├── 🧩 puzzle.c                # Puzzle integration
└── 📖 README.md               # This file
```

## 🛠️ Build & Run

### Prerequisites
- SDL2
- SDL2_image
- SDL2_mixer
- SDL2_ttf
- GCC compiler

### Installation
```bash
# Clone the repository
git clone https://github.com/hamzaelbach/interstellar-SDL.git
cd interstellar-SDL

# Initialize submodules
git submodule update --init --recursive

# Build the game
make

# Run
./jeu
```

### Submodule Setup
The puzzle mini-game is included as a Git submodule. To properly set it up:
```bash
git submodule init
git submodule update
```

## 🎨 Game Architecture

### Core Components

#### Game State Management
```mermaid
graph TD
    A[Game Loop] --> B{Level Check}
    B -->|Level 1| C[Platformer Mode]
    B -->|Level 2| D[Combat Mode]
    C --> E[Physics Update]
    D --> E
    E --> F[Render]
    F --> A
```

#### Entity System
- **Player**: Movement, jumping, shooting
- **Enemies**: AI patterns, animations
- **Collectibles**: Coins, hearts, power-ups
- **Obstacles**: Platforms, moving objects
- **Black Hole**: Special interactive element

### Physics System
- Gravity simulation
- Collision detection
- Jump mechanics
- Bullet trajectory

### Audio System
- Background music per level
- Sound effects for actions
- Victory/defeat themes

## 🎯 Controls

| Action | Key |
|--------|-----|
| Move Left | ← |
| Move Right | → |
| Jump | Space |
| Shoot | Z |
| Pause | P |

## 🧩 Puzzle Integration

The game features a sophisticated puzzle mini-game that challenges players with:
- Pattern matching
- Logic puzzles
- Interactive elements
- Progressive difficulty

## 📊 Technical Details

- **Language**: C
- **Graphics**: SDL2 with hardware acceleration
- **Audio**: SDL2_mixer for multi-channel sound
- **Fonts**: SDL2_ttf for text rendering
- **Build System**: Makefile
- **Version Control**: Git with submodules

## 🤝 Contributing

1. Fork the repository
2. Create a feature branch
3. Commit your changes
4. Push to the branch
5. Open a Pull Request

## 📄 License

This project is licensed under the MIT License - see the LICENSE file for details.

## 🙏 Acknowledgments

- SDL2 team for the amazing multimedia library
- Open-source community for inspiration
- Game development tutorials and resources

---

**Made with ❤️ by Hamza El Bach**

*Embark on your interstellar journey today!* 🌌
