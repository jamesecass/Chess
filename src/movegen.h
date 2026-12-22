#pragma once

#include "board.h"
#include "move.h"
#include <vector>

std::vector<Move> generateKnightMoves(const Board& board,char colour);

std::vector<Move> generateKingMoves(const Board& board, char colour);

std::vector<Move> generateBishopMoves(const Board& board, char colour);

std::vector<Move> generateRookMoves(const Board& board, char colour);

std::vector<Move> generateQueenMoves(const Board& board, char colour);

std::vector<Move> generatePawnMoves(const Board& board, char colour);

std::vector<Move> generateLegalMoves(const Board& board,char colour);

std::vector<Move> getPieceLegalMoves(const Board& board, int square);
