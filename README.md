# PingPong Pro 🏓

**Championship Ping Pong Simulator** built with Unreal Engine 5.7

## Features

- **Realistic Physics** - Ball and paddle physics with spin, speed and trajectory simulation
- **AI Opponent** - Configurable difficulty levels for single player
- **Championship Arena** - Professionally designed ping pong arena with lighting and atmosphere
- **Audio System** - Ball hits, crowd reactions, and ambient sounds
- **HUD & Scoreboard** - Real-time score tracking, rally counter, and match stats
- **Online Spectator System** - Watch live matches with chat functionality
- **Stats & Logging** - Match statistics with Obsidian-compatible markdown logs
- **Main Menu** - Full menu system with settings and game mode selection

## Project Structure

```
Source/PingPongPro/
├── PingPongGameMode        - Core game logic and match rules
├── PingPongBall            - Ball physics and collision
├── PingPongPaddle          - Player/AI paddle control
├── PingPongArena           - Arena environment setup
├── PingPongHUD             - In-game UI and scoreboard
├── PingPongMainMenu        - Menu system
├── PingPongAudioManager    - Sound effects and music
├── PingPongStats           - Match statistics tracking
├── PingPongLevelManager    - Level/scene management
├── PingPongObsidianLogger  - Markdown game logs
├── PingPongOnlineManager   - Online spectator streaming
├── PingPongSpectatorPawn   - Spectator camera and controls
└── SpectatorChatManager    - Live chat for spectators
```

## Requirements

- **Unreal Engine 5.7**
- **Windows 10/11** (64-bit)
- **Visual Studio 2022** (for C++ compilation)

## Build

```bash
# From project root
COMPILE.bat
```

Or open `PingPongPro.uproject` in Unreal Engine 5.7 Editor.

## How to Play

1. Open `PingPongPro.uproject` in UE5.7
2. Click **Play** in the editor
3. Use **mouse** to control your paddle
4. Score 11 points to win a set

## Controls

| Input | Action |
|-------|--------|
| Mouse Movement | Move paddle |
| Left Click | Serve / Hit |
| Middle Mouse | Rotate camera |
| Scroll Wheel | Zoom in/out |
| ESC | Pause / Menu |

## Author

**Isrrael101** - [GitHub](https://github.com/Isrrael101)

## License

MIT License - See [LICENSE](LICENSE) for details.
