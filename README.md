# PokemonGame

This is a text-based Pokemon strategy game developed in C for the Computer Programming III final project.

## Game Rules

- Two players compete on a 10 x 10 board.
- Each player has six randomly selected Pokemon.
- Each Pokemon has four randomly selected moves.
- Players can attack, change Pokemon, or move.
- Attacks depend on distance, type effects, and Pokemon statistics.
- The game ends when one player has no remaining Pokemon.
- The winner and battle history are displayed.

## Project Files

- main.c: Initialization and memory management.
- battle.c: Battle mechanics and game management.
- pokemon.h: Structures, enumeration, and function prototypes.
- types.txt: Type effects.
- moves.txt: Move information.
- pokemon.txt: Pokemon statistics.

## Compilation and Running

### Windows (PowerShell)

    gcc -Wall -Werror -Wextra *.c -o project.exe
    .\project.exe

## Developer

Rumeysa Kandemir

Software Engineering

Computer Programming III – Final Project
