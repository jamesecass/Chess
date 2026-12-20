#pragma once

#include <cstdint>
#include <array>
#include "board.h"

using Bitboard = uint64_t;

namespace Attacks {

    extern std::array<Bitboard,64> knight;
    extern std::array<Bitboard,64> king;
    extern std::array<Bitboard,64> whitePawn;
    extern std::array<Bitboard,64> blackPawn;

    Bitboard generateRookAttacks(int square, Bitboard occupancy);
    Bitboard generateBishopAttacks(int square, Bitboard occupancy);
    Bitboard generateQueenAttacks(int square, Bitboard occupancy);

    bool isSquareBeingAttacked(int square, char attackerColour, const Board& board);

    void initialise();
}
