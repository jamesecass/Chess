#pragma once
#include <cstdint>

using Bitboard = std::uint64_t;

enum Piece {
    WP, WN, WB, WR, WQ, WK,
    BP, BN, BB, BR, BQ, BK,
    EMPTY
};

class BitBoardPosition {
public:
    Bitboard wp = 0;
    Bitboard wn = 0;
    Bitboard wb = 0;
    Bitboard wr = 0;
    Bitboard wq = 0;
    Bitboard wk = 0;

    Bitboard bp = 0;
    Bitboard bn = 0;
    Bitboard bb = 0;
    Bitboard br = 0;
    Bitboard bq = 0;
    Bitboard bk = 0;

    bool white_to_move = true;

    bool white_castle_kingside = true;
    bool white_castle_queenside = true;
    bool black_castle_kingside = true;
    bool black_castle_queenside = true;

    int en_passant = -1;

    Bitboard white_pieces() const;
    Bitboard black_pieces() const;
    Bitboard occupied() const;

    void make_move(int start_index, int end_index);
    Piece piece_at(int index) const;
    void initialise_position();
};
