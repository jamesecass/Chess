#pragma once

#include <string>

struct Move {
    int from;
    int to;

    char promotion = ' ';

    bool isCapture = false;
    bool isCastling = false;
    bool isEnPassant = false;
    bool isDoublePush = false;
};

struct UndoState {
    std::string capturedPiece = " ";

    int previousEnPassantTarget;

    bool whiteKingside;
    bool whiteQueenside;
    bool blackKingside;
    bool blackQueenside;
};
