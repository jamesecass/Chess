#include <vector>
#include "board.h"
#include "attacks.h"
#include "move.h"

bool pseudoLegalKnightMove(int from,int to,Bitboard friendlyPieces) {
    return getBit(Attacks::knight[from],to) && !getBit(friendlyPieces,to);
}

std::vector<Move> generateKnightMoves(const Board& board, char colour) {
    Bitboard knights = (colour == 'w') ? board.WN : board.BN;
    Bitboard friendly = (colour == 'w') ? board.WHITE_PIECES : board.BLACK_PIECES;
    Bitboard enemy = (colour == 'w') ? board.BLACK_PIECES : board.WHITE_PIECES;

    std::vector<Move> moves;

    while (knights) {
        int from = popLSB(knights);
        Bitboard targets = Attacks::knight[from] & ~friendly;
        while (targets) {
            int to = popLSB(targets);
            Move move;
            move.from = from;
            move.to = to;
            move.isCapture = getBit(enemy, to);
            moves.push_back(move);
        }
    }
    return moves;
}

std::vector<Move> generateKingMoves(const Board& board, char colour) {
    Bitboard king = (colour == 'w') ? board.WK : board.BK;
    Bitboard friendly = (colour == 'w') ? board.WHITE_PIECES : board.BLACK_PIECES;
    Bitboard enemy = (colour == 'w') ? board.BLACK_PIECES : board.WHITE_PIECES;

    std::vector<Move> moves;

    int from = popLSB(king);
    Bitboard targets = Attacks::king[from] & ~friendly;
    while (targets) {
        auto to = popLSB(targets);
        Move move;
        move.from = from;
        move.to = to;
        move.isCapture = getBit(enemy,to);
        moves.push_back(move);
    }
    return moves;
}

std::vector<Move> generateBishopMoves(const Board& board, char colour) {
    Bitboard bishops = (colour == 'w') ? board.WB : board.BB;
    Bitboard friendly = (colour == 'w') ? board.WHITE_PIECES : board.BLACK_PIECES;
    Bitboard enemy = (colour == 'w') ? board.BLACK_PIECES : board.WHITE_PIECES;

    std::vector<Move> moves;

    while (bishops) {
        auto from = popLSB(bishops);
        Bitboard targets = Attacks::generateBishopAttacks(from,board.ALL_PIECES) & ~friendly;
        while (targets) {
            auto to = popLSB(targets);
            Move move;
            move.from = from;
            move.to = to;
            move.isCapture = getBit(enemy,to);
            moves.push_back(move);
        }
    }

    return moves;
}

std::vector<Move> generateRookMoves(const Board& board, char colour) {
    Bitboard rooks = (colour == 'w') ? board.WR : board.BR;
    Bitboard friendly = (colour == 'w') ? board.WHITE_PIECES : board.BLACK_PIECES;
    Bitboard enemy = (colour == 'w') ? board.BLACK_PIECES : board.WHITE_PIECES;

    std::vector<Move> moves;

    while (rooks) {
        auto from = popLSB(rooks);
        Bitboard targets = Attacks::generateRookAttacks(from,board.ALL_PIECES) & ~friendly;
        while (targets) {
            auto to = popLSB(targets);
            Move move;
            move.from = from;
            move.to = to;
            move.isCapture = getBit(enemy,to);
            moves.push_back(move);
        }
    }
    return moves;
}

std::vector<Move> generateQueenMoves(const Board& board, char colour) {
    Bitboard queens = (colour == 'w') ? board.WQ : board.BQ;
    Bitboard friendly = (colour == 'w') ? board.WHITE_PIECES : board.BLACK_PIECES;
    Bitboard enemy = (colour == 'w') ? board.BLACK_PIECES : board.WHITE_PIECES;

    std::vector<Move> moves;

    while (queens) {
        auto from = popLSB(queens);
        Bitboard targets = Attacks::generateQueenAttacks(from,board.ALL_PIECES) & ~friendly;
        while (targets) {
            auto to = popLSB(targets);
            Move move;
            move.from = from;
            move.to = to;
            move.isCapture = getBit(enemy,to);
            moves.push_back(move);
        }
    }
    return moves;
}

std::vector<Move> generatePawnMoves(const Board& board, char colour) {
    Bitboard pawns = (colour == 'w') ? board.WP : board.BP;

    Bitboard enemy = (colour == 'w') ? board.BLACK_PIECES : board.WHITE_PIECES;

    int direction = (colour == 'w') ? 8 : -8;
    int startingRow = (colour == 'w') ? 1 : 6;

    std::vector<Move> moves;

    while (pawns) {
        int from = popLSB(pawns);
        int row = from / 8;
        
        int to = from + direction;
        if (to >= 0 && to < 64 && !getBit(board.ALL_PIECES, to)) {
            Move move;
            move.from = from;
            move.to = to;

            moves.push_back(move);

            if (row == startingRow) {
            int doubleTo = from + direction * 2;

            if (!getBit(board.ALL_PIECES, doubleTo)) {
                Move move;
                move.from = from;
                move.to = doubleTo;
                move.isDoublePush = true;

                moves.push_back(move);
                }
            }
        }
        Bitboard targets = (colour == 'w') 
        ? Attacks::whitePawn[from]
        : Attacks::blackPawn[from];

        targets &= enemy;

        while (targets) {
            int to = popLSB(targets);

            Move move;
            move.from = from;
            move.to = to;
            move.isCapture = true;

            moves.push_back(move);
        }

    }
    return moves;
}

