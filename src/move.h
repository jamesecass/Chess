#pragma once
#include "attacks.h"

struct Move {
    int from;
    int to;

    char promotion = ' ';

    bool isCapture = false;
    bool isCastling = false;
    bool isEnPassant = false;
    bool isDoublePush = false;
};
