#include <cstdint> 
#include <string>
#include <iostream>

using Bitboard = std::uint64_t;

inline int squareToBit (const std::string& square) {
    int fileIndex = square[0] - 'a'; // subtracts the ASCII value for a
    int rankIndex = square[1] - '1';

    return rankIndex * 8 + fileIndex;
}

inline void setBit (Bitboard& bb, int square) {
    bb |= (1ULL << square);
}

inline void clearBit (Bitboard& bb, int square) { 
    bb &= ~(1ULL << square);
}

inline bool getBit (Bitboard bb, int square) {
    return (bb & (1ULL << square)) != 0;
}

inline int popLSB (Bitboard& bb) {
    int square = std::countr_zero(bb);
    bb &= bb - 1;
    return square;
}

inline void print_bitboard(Bitboard& bb) {
    for (int row = 7; row >= 0; --row) {
        for (int col = 0; col < 8; ++col) {
            int index = row * 8 + col;

            std::cout << ((bb >> index) & 1ULL) << " ";
        }
        std::cout << "\n";
    }
}

inline int toSquare(int row, int col) {
    return (7 - row) * 8 + col;
}

inline int getRow(int square) {
    return 7 - square / 8;
}

inline int getCol(int square) {
    return square % 8;
}
