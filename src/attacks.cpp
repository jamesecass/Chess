#include <cstdint>
#include <array>
#include "attacks.h"
#include "board.h"

using Bitboard = uint64_t;

namespace Attacks {

    std::array<Bitboard, 64> knight{};
    std::array<Bitboard, 64> king{};
    std::array<Bitboard, 64> whitePawn{};
    std::array<Bitboard, 64> blackPawn{};

    Bitboard generateKnightAttacks (int square) {
        int row = square / 8;
        int col = square % 8;

        Bitboard attacks = 0ULL;

        // Up 2
        if (row < 6 && col < 7) {  attacks |= 1ULL << (square + 17); }
        if (row < 6 && col > 0) {  attacks |= 1ULL << (square + 15); }
        
        // Up 1
        if (row < 7 && col < 6) { attacks |= 1ULL << (square + 10); }
        if (row < 7 && col > 1) { attacks |= 1ULL << (square + 6); }
        
        // Down 1
        if (row > 0 && col < 6) { attacks |= 1ULL << (square - 6); }
        if (row > 0 && col > 1) { attacks |= 1ULL << (square - 10); }
        
        // Down 2
        if (row > 1 && col < 7) { attacks |= 1ULL << (square - 15); }
        if (row > 1 && col > 0) { attacks |= 1ULL << (square - 17); }
        
        return attacks;
    }

    Bitboard generateKingAttacks (int square) {
        int row = square / 8;
        int col = square % 8;
        Bitboard attacks = 0ULL;

        // 3 squares below the king
        if (row > 0) { attacks |= 1ULL << (square - 8); }
        if (row > 0 && col > 0) { attacks |= 1ULL << (square - 9); }
        if (row > 0 && col < 7) { attacks |= 1ULL << (square - 7); }

        // 3 squares above the king 
        if (row < 7) { attacks |= 1ULL << (square + 8); }
        if (row < 7 && col > 0) { attacks |= 1ULL << (square + 7); }
        if (row < 7 && col < 7) { attacks |= 1ULL << (square + 9); }

        // squares to the left and right of king
        if (col > 0) { attacks |= 1ULL << (square - 1); }
        if (col < 7) { attacks |= 1ULL << (square + 1); }

        return attacks;
    }

    Bitboard generatePawnAttacks (int square,char colour) {
        int row = square / 8;
        int col = square % 8;

        Bitboard attacks = 0ULL;

        if (row < 7 && colour == 'w') {
            if (col > 0) { attacks |= 1ULL << (square + 7); }
            if (col < 7) { attacks |= 1ULL << (square + 9); }
        }else if (row > 0 && colour == 'b') {
            if (col > 0) { attacks |= 1ULL << (square - 9); }
            if (col < 7) { attacks |= 1ULL << (square - 7); }
        }

        return attacks;
    }
    
    Bitboard generateRookAttacks (int square, Bitboard occupancy) {
        int row = square / 8;
        int col = square % 8;

        Bitboard attacks = 0ULL;

        for (int i = 1; i <= col; ++i) {
            attacks |= 1ULL << (square - i);
            if (occupancy & 1ULL << (square - i)) { break; }
        }
        for (int i = 1; i <= (7 - col); ++i) {
            attacks |= 1ULL << (square + i);
            if (occupancy & 1ULL << (square + i)) { break; }
        }
        for (int i = 1; i <= row; ++i) {
            attacks |= 1ULL << (square - i * 8);
            if (occupancy & 1ULL << (square - i * 8)) { break; }
        }
        for (int i = 1; i <= (7 - row); ++i) {
            attacks |= 1ULL << (square + i * 8);
            if (occupancy & 1ULL << (square + i * 8)) { break; }
        }
        return attacks;
    }

    Bitboard generateBishopAttacks (int square, Bitboard occupancy) {
        int row = square / 8;
        int col = square % 8;

        Bitboard attacks = 0ULL;

        // Up Left
        for (int i = 1; i <= 7 - row && i <= col; ++i) {
            attacks |= 1ULL << (square + i * 7);
            if (occupancy & 1ULL << (square + i * 7)) { break; }
        }
        // Up right 
        for (int i = 1; i <= 7 - row && i <= 7 - col; ++i) {
            attacks |= 1ULL << (square + i * 9);
            if (occupancy & 1ULL << (square + i * 9)) { break; }
        }
        // Down Left
        for (int i = 1; i <= row && i <= col; ++i) {
            attacks |= 1ULL << (square - i * 9);
            if (occupancy & 1ULL << (square - i * 9)) { break; }
        }
        // Down right
        for (int i = 1; i <= row && i <= 7 - col; ++i) {
            attacks |= 1ULL << (square - i * 7);
            if (occupancy & 1ULL << (square - i * 7)) { break; }
        }
        return attacks;
    }

    Bitboard generateQueenAttacks(int square, Bitboard occupancy) {
        return generateRookAttacks(square, occupancy) | generateBishopAttacks(square, occupancy);
    }

    bool isSquareBeingAttacked(int square,char attackerColour,const Board& board) {
        if (attackerColour == 'w') {

            if (knight[square] & board.WN) { return true;}
            if (king[square] & board.WK) { return true;}
            if (blackPawn[square] & board.WP) { return true;}

            if (generateRookAttacks(square,board.ALL_PIECES) & (board.WR | board.WQ)) { return true; }
            if (generateBishopAttacks(square,board.ALL_PIECES) & (board.WB | board.WQ)) { return true; } 
        }else if (attackerColour == 'b') {

            if (knight[square] & board.BN) { return true;}
            if (king[square] & board.BK) { return true;}
            if (whitePawn[square] & board.BP) { return true;}

            if (generateRookAttacks(square,board.ALL_PIECES) & (board.BR | board.BQ)) { return true; }
            if (generateBishopAttacks(square,board.ALL_PIECES) & (board.BB | board.BQ)) { return true; }  
        }
        return false;
    }

    void initialise () {
        for (int square=0; square < 64; ++square){
            knight[square] = generateKnightAttacks(square);
            king[square] = generateKingAttacks(square);
            whitePawn[square] = generatePawnAttacks(square,'w');
            blackPawn[square] = generatePawnAttacks(square,'b');
        }
    }

}
