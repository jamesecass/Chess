# Chess Engine
A chess engine built from scratch in C++20, featuring a graphical interface using Raylib, bitboard-based move generation and an AI opponent powered by Negamax search with alpha-beta pruning.
This project was developed to explore chess programming, artificial intelligence, recursive search algorithms and efficient data representation using bitwise operations.

<img width="400" height="400" alt="image" src="https://github.com/user-attachments/assets/3cf6a9a4-2a4b-49c6-938b-687296fc6a3d" />


Features:
  Chess Engine
  - 64-bit bitboard representation
  - Precomputed attack tables for knights, kings and pawns
  - Dynamic sliding piece attack generation
  - Pseudo-legal and legal move generation
  - Check detection
  - Castling
  - En passant
  - Automatic queen promotion on forward pawn moves
  - Make and unmake move functionality
  
  Engine
  - Negamax search algorithm
  - Alpha-beta pruning
  - Material-based position evaluation
  - Configurable search depth in source code
  - Recursive move exploration
  
  Graphical Interface
  - Interactive chessboard using Raylib
  - Drag-and-drop piece movement
  - Legal move highlighting
  - Previous move highlighting
  - Human vs Engine


Project Layout:
```text
ChessEngine/
├── Images/
│   └── chess-pieces.png
├── src/
│   ├── main.cpp
│   ├── bitboard.h
│   ├── board.h
│   ├── board.cpp
│   ├── attacks.h
│   ├── attacks.cpp
│   ├── move.h
│   ├── movegen.h
│   ├── movegen.cpp
│   ├── search.h
│   └── search.cpp
└── README.md
```
