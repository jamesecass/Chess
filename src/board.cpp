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
/*
bool is_in_check(char colour,Board& board){
    char enemy_colour = (colour == 'w') ? 'b' : 'w';

    int king_pos = findKing(colour,board);
}

std::vector<std::pair<int,int>> get_legal_moves(std::pair<int,int> start,std::string piece,Board& board){
    std::vector<std::pair<int,int>> pseudo_moves = valid_moves(start,piece,board);
    std::vector<std::pair<int,int>> legal_moves;
    for(const auto& move: pseudo_moves){
        Board sim_board = board;
        sim_board.board[move.first][move.second] = sim_board.board[start.first][start.second];
        sim_board.board[start.first][start.second] = " ";

        if ((piece == "wp" || piece == "bp") && start.second != move.second && board.board[move.first][move.second] == " ") {
            sim_board.board[start.first][move.second] = " ";
        }
        if(!is_in_check(piece[0],sim_board)){
            legal_moves.push_back(move);
        }
    }
    return legal_moves;
}
*/
