# Endless Runner Game - C++

A console-based endless runner game built entirely in C++ without any external UI libraries.

## Features
- 2D character-based map with track boundaries
- Player controls: A/D (left/right), W/S (limited forward/backward)
- Random obstacle generation
- Coin collection system with scoring
- 3 lives system
- Progressive difficulty with speed increases at 1000m, 2000m milestones
- Enemy AI that chases player after 2000m
- High score persistence with player name storage

## How to Play
1. Compile: `g++ EndlessRunner.cpp -o EndlessRunner`
2. Run: `./EndlessRunner`
3. Avoid obstacles (#), collect coins ($), survive as long as possible!

## Controls
- **A/D** - Move left/right
- **W** - Move forward (limited)
- **S** - Move backward (limited)
- **ESC** - Quit game

## Game Rules
- Start with 3 lives
- Lose a life when hitting obstacles or enemy
- Game ends when all lives are lost
- Speed increases every 1000m
- Enemy appears and chases you after 2000m

## Course Project
Programming Fundamentals - FAST NUCES

## Author
Muneeb Arif
