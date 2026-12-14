#pragma once

#include <array>
#include <optional>
#include <string>
#include <vector>
#include <utility>

class Board {
public:
    std::array<std::array<std::string, 8>, 8> board;

    bool white_king_moved = false;
    bool black_king_moved = false;
    bool white_rook_a_moved = false;
    bool white_rook_h_moved = false ;
    bool black_rook_a_moved = false ;
    bool black_rook_h_moved = false ;

    std::optional<std::pair<int, int>> en_passant_target = std::nullopt;

    Board();
};

void execute_move(
    std::pair<int, int>& start,
    std::pair<int, int>& end,
    Board& board
);

std::vector<std::pair<int, int>> get_legal_moves(
    std::pair<int, int> start,
    std::string piece,
    Board& board
);

bool is_in_check(char colour, Board& board);

bool has_any_legal_moves(char colour, Board& board);

bool is_insufficient_material(const Board& board);
