#include "board.h"
#include <string>
#include <vector>
#include "movegen.h"
#include "search.h"

const int pawnValue = 100;
const int knightValue = 300;
const int bishopValue = 300;
const int rookValue = 500;
const int queenValue = 900;

int Evaluate (Board& board,char colour) {
    int whiteEval = countPieces(board,'w');
    int blackEval = countPieces(board,'b');

    int evaluation = whiteEval - blackEval;

    int perspective = (colour == 'w') ? 1 : -1  ;
    return evaluation * perspective;
}

int pieceValue (std::string piece) {
    if (piece == " ") {
        return 0;
    } else {
        if (piece[1] == 'p') { return pawnValue; } 
        if (piece[1] == 'n') { return knightValue; } 
        if (piece[1] == 'b') { return bishopValue; } 
        if (piece[1] == 'r') { return rookValue; } 
        if (piece[1] == 'q') { return queenValue; } 
    }
    return 0;
}


int countPieces (Board& board, char colour) {
    int material = 0;
    for (int i = 0; i < 64; ++i) {
        std::string temp = board.pieceAt(i);
        if (temp[0] == colour) {
            material += pieceValue(temp);
        }
    }
    return material;
}

int Search (Board& board,char colour,int depth,int alpha,int beta,Move* bestMove) {
    std::vector moves = generateLegalMoves(board,colour);

    if (moves.empty()) {
        if (isInCheck(colour,board)) {
            return -100000 - depth;
        }else{
            return 0;
        }
    }

    if (depth <= 0) {
        return Evaluate(board, colour);
    }

    char enemy = (colour == 'w') ? 'b' : 'w';

    for (const auto& move : moves) {
        UndoState undo;
        board.makeMove(move,undo);
        int evaluation = -Search(board,enemy,depth - 1,-beta,-alpha);
        board.unmakeMove(move,undo);
        if (evaluation > alpha) {
            alpha = evaluation;
            if (bestMove != nullptr) {
                *bestMove = move;
            }
        }
        if (alpha >= beta) {
            break;
        }
    }
    return alpha;  
}

void orderMoves (Board& board,char colour,std::vector<Move> moves) {
    for (const auto& move : moves) {
        int moveScoreGuess = 0;
        int movePieceValue = pieceValue(board.pieceAt(move.from));
        int capturePieceValue = pieceValue(board.pieceAt(move.to));

        if (capturePieceValue != 0) {
            moveScoreGuess = 10 * capturePieceValue - movePieceValue;
        }
        if (move.promotion != ' ') {
            moveScoreGuess = pieceValue(std::string(1, colour) + move.promotion);
        }
    }
}   
