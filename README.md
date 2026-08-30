# SFML Hangman

A graphical Hangman game written in C++ using SFML 3.

## Features

- Randomly selects a word from a list
- Accepts keyboard input for letter guesses
- Tracks correct and incorrect guesses
- Displays available letters
- Draws the Hangman figure as incorrect guesses are made
- Detects wins and losses
- Allows the player to restart with a new word

## Requirements

To build the project from source, you will need:

- A C++17-compatible compiler
- SFML 3
- The included Roboto font file

I developed the project on Windows using g++ with MSYS2 UCRT64.

## Building

The project can be compiled with:

g++ main.cpp -o hangman.exe -std=c++17 -lsfml-graphics -lsfml-window -lsfml-system

Your compiler must be configured so that it can find the SFML headers and libraries.

## How to Play

Run the compiled program and type lowercase letters on your keyboard to guess the word.

Each incorrect guess adds another part to the Hangman figure.

After winning or losing, press `r` to start another game.

## About

I built this project while learning C++ and SFML. It gave me practice with:

- Functions and references
- Arrays and vectors
- Random number generation
- Event handling
- Game loops
- Rendering with SFML
- Managing game state