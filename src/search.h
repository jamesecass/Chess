#pragma once

#include "board.h"

int Evaluate (Board& board, char colour);
int countPieces (Board& board, char colour);
int Search(Board& board, char colour, int depth,int alpha, int beta,Move* bestMove = nullptr);
