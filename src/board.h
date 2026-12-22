#pragma once

#include "bitboard.h"
#include "move.h"

using Bitboard = std::uint64_t;

class Board {
public:
    // White Pieces
    Bitboard WP = 0x000000000000FF00ULL;
    Bitboard WN = 0x0000000000000042ULL;
    Bitboard WB = 0x0000000000000024ULL;
    Bitboard WR = 0x0000000000000081ULL;
    Bitboard WQ = 0x0000000000000008ULL;
    Bitboard WK = 0x0000000000000010ULL;

    // Black Pieces
    Bitboard BP = 0x00FF000000000000ULL;
    Bitboard BN = 0x4200000000000000ULL;
    Bitboard BB = 0x2400000000000000ULL;
    Bitboard BR = 0x8100000000000000ULL;
    Bitboard BQ = 0x0800000000000000ULL;
    Bitboard BK = 0x1000000000000000ULL;

    Bitboard WHITE_PIECES = WP | WN | WB | WR | WQ | WK;
    Bitboard BLACK_PIECES = BP | BN | BB | BR | BQ | BK;
    Bitboard ALL_PIECES   = WHITE_PIECES | BLACK_PIECES;

    int enPassantTarget = -1;

    bool whiteKingside = true;
    bool whiteQueenside = true;
    bool blackKingside = true;
    bool blackQueenside = true;

    void updateOccupancy();   
    void makeMove(const Move& move, UndoState& undo);
    void unmakeMove(const Move& move, const UndoState& undo);
    std::string pieceAt(int square) const;         
};

bool isInCheck(char colour, const Board& board);

Bitboard& getPieceBitboard(Board& board,const std::string piece);
