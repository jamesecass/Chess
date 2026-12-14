#include <cstdint>
#include "bitboard.h"
#include <iostream>

Bitboard BitBoardPosition::white_pieces() const {
    return wp | wn | wr | wk | wq | wb;
}
Bitboard BitBoardPosition::black_pieces() const {
    return bp | bn | br | bk | bq | bb;
}
Bitboard BitBoardPosition::occupied() const {
    return black_pieces() | white_pieces() ;
}
void BitBoardPosition::make_move(int start_index,int end_index){
    std::uint64_t* pieces[] = {
        &wp, &wn, &wb, &wr, &wq, &wk,
        &bp, &bn, &bb, &br, &bq, &bk
    };
    for(const auto& piece : pieces){
        if(*piece & (1ULL << start_index)){
            for(const auto& target : pieces){
                *target &= ~(1ULL << end_index);
            }
            *piece &= ~(1ULL << start_index);
            *piece |= (1ULL << end_index);
            return;
        }
    }
}   
Piece BitBoardPosition::piece_at(int index) const {
    const Bitboard* pieces[] = {
        &wp, &wn, &wb, &wr, &wq, &wk,
        &bp, &bn, &bb, &br, &bq, &bk
    };
    for(int i=0;i < 12;++i){
        if(*pieces[i] & (1ULL << index)){
            return static_cast<Piece>(i);
        }
    }
    return static_cast<Piece>(12);
}

void BitBoardPosition::initialise_position(){
    wp = 0x000000000000FF00ULL;
    wn = 0x0000000000000042ULL;
    wb = 0x0000000000000024ULL;
    wr = 0x0000000000000081ULL;
    wq = 0x0000000000000008ULL;
    wk = 0x0000000000000010ULL;

    bp = 0x00FF000000000000ULL;
    bn = 0x4200000000000000ULL;
    bb = 0x2400000000000000ULL;
    br = 0x8100000000000000ULL;
    bq = 0x0800000000000000ULL;
    bk = 0x1000000000000000ULL;

    white_to_move = true;

    white_castle_kingside = true;
    white_castle_queenside = true;
    black_castle_kingside = true;
    black_castle_queenside = true;

    en_passant = -1;
}

void print_bitboard(Bitboard piece) {
    for (int row = 7; row >= 0; --row) {
        for (int col = 0; col < 8; ++col) {
            int index = row * 8 + col;

            std::cout << ((piece >> index) & 1ULL) << " ";
        }
        std::cout << "\n";
    }
}
