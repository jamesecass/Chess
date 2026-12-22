#include <iostream>
#include <array>
#include <optional>
#include <utility>
#include <vector>
#include <algorithm>
#include <unordered_map>
#include "board.h"
#include <algorithm>
#include <cmath>
#include <bit>
#include <bitset>
#include "attacks.h"
#include "move.h"

int findKing(char colour,const Board& board){
    return std::countr_zero(
        colour == 'w' ? board.WK : board.BK
    );
}

bool isInCheck(char colour, const Board& board) {
    int kingSquare = findKing(colour,board);
    char enemy = (colour == 'w') ? 'b' : 'w';

    return Attacks::isSquareBeingAttacked(kingSquare,enemy,board);
}

void Board::updateOccupancy () {
    WHITE_PIECES = WP | WN | WB | WR | WQ | WK;
    BLACK_PIECES = BP | BN | BB | BR | BQ | BK;
    ALL_PIECES   = WHITE_PIECES | BLACK_PIECES;
}

std::string Board::pieceAt(int square) const {
    if(square < 0 || square >= 64 || !getBit(ALL_PIECES,square)) {
        return " ";
    }
    if (getBit(WHITE_PIECES,square)){
        if (getBit(WP, square)) return "wp";
        if (getBit(WN, square)) return "wn";
        if (getBit(WB, square)) return "wb";
        if (getBit(WR, square)) return "wr";
        if (getBit(WQ, square)) return "wq";
        if (getBit(WK, square)) return "wk";
    } else {
        if (getBit(BP, square)) return "bp";
        if (getBit(BN, square)) return "bn";
        if (getBit(BB, square)) return "bb";
        if (getBit(BR, square)) return "br";
        if (getBit(BQ, square)) return "bq";
        if (getBit(BK, square)) return "bk";
    }
    return " ";
}

Bitboard& getPieceBitboard(Board& board,const std::string piece) {
    if (piece == "wp") {return board.WP; }
    else if (piece == "wn") {return board.WN ; }
    else if (piece == "wk") {return board.WK ; }
    else if (piece == "wr") {return board.WR ; }
    else if (piece == "wb") {return board.WB ; }
    else if (piece == "wq") {return board.WQ ; }
    else if (piece == "bp") {return board.BP ; }
    else if (piece == "bn") {return board.BN ; }
    else if (piece == "bk") {return board.BK ; }
    else if (piece == "br") {return board.BR ; }
    else if (piece == "bb") {return board.BB ; }
    else if (piece == "bq") {return board.BQ ; }
    else{
        throw std::invalid_argument("Invalid piece identifier");
    }
}

void Board::makeMove(const Move& move, UndoState& undo) {
    int from = move.from;
    int to = move.to;

    std::string piece = pieceAt(from);
    bool white = piece[0] == 'w';

    // Save previous board state
    undo.previousEnPassantTarget = enPassantTarget;

    undo.whiteKingside = whiteKingside;
    undo.whiteQueenside = whiteQueenside;
    undo.blackKingside = blackKingside;
    undo.blackQueenside = blackQueenside;

    // Determine captured piece location
    int captureSquare = to;

    if (move.isEnPassant) {
        captureSquare = white ? to - 8 : to + 8;
    }

    undo.capturedPiece = pieceAt(captureSquare);

    // Remove captured piece
    if (undo.capturedPiece != " ") {
        auto& capturedBoard = getPieceBitboard(*this, undo.capturedPiece);
        clearBit(capturedBoard, captureSquare);
    }

    // Update en passant target
    if (move.isDoublePush) {
        enPassantTarget = (from + to) / 2;
    } else {
        enPassantTarget = -1;
    }

    // Update castling rights
    if (piece == "wk") {
        whiteKingside = false;
        whiteQueenside = false;
    }

    if (piece == "bk") {
        blackKingside = false;
        blackQueenside = false;
    }

    if (from == 0 || to == 0)   whiteQueenside = false;
    if (from == 7 || to == 7)   whiteKingside = false;
    if (from == 56 || to == 56) blackQueenside = false;
    if (from == 63 || to == 63) blackKingside = false;

    // Move rook during castling
    if (move.isCastling) {
        if (to == 6) {
            clearBit(WR, 7);
            setBit(WR, 5);
        }
        if (to == 2) {
            clearBit(WR, 0);
            setBit(WR, 3);
        }
        if (to == 62) {
            clearBit(BR, 63);
            setBit(BR, 61);
        }
        if (to == 58) {
            clearBit(BR, 56);
            setBit(BR, 59);
        }
    }

    // Remove moving piece from starting square
    auto& pieceBoard = getPieceBitboard(*this, piece);
    clearBit(pieceBoard, from);

    // Handle promotion
    if (move.promotion != ' ') {
        std::string promotedPiece = piece;
        promotedPiece[1] = move.promotion;

        auto& promotionBoard = getPieceBitboard(*this, promotedPiece);
        setBit(promotionBoard, to);
    } else {
        setBit(pieceBoard, to);
    }

    // Recalculate occupancy
    updateOccupancy();
}

void Board::unmakeMove(const Move& move, const UndoState& undo) {
    std::string piece = pieceAt(move.to);
    bool white = piece[0] == 'w';

    // Remove moved piece
    clearBit(getPieceBitboard(*this, piece), move.to);

    // Reverse promotion
    if (move.promotion != ' ') {
        piece[1] = 'p';
    }

    // Restore moving piece
    setBit(getPieceBitboard(*this, piece), move.from);

    // Reverse castling
    if (move.isCastling) {
        auto& rooks = white ? WR : BR;

        clearBit(rooks, (move.from + move.to) / 2);
        setBit(rooks, move.from + (move.to > move.from ? 3 : -4));
    }

    // Restore captured piece
    if (undo.capturedPiece != " ") {
        int captureSquare = move.to;

        if (move.isEnPassant) {
            captureSquare += white ? -8 : 8;
        }

        setBit(getPieceBitboard(*this, undo.capturedPiece),
               captureSquare);
    }

    // Restore previous state
    enPassantTarget = undo.previousEnPassantTarget;

    whiteKingside = undo.whiteKingside;
    whiteQueenside = undo.whiteQueenside;
    blackKingside = undo.blackKingside;
    blackQueenside = undo.blackQueenside;

    updateOccupancy();
}
