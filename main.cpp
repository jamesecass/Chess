#include <iostream>
#include "raylib.h"
#include <array>
#include <optional>
#include <utility>
#include <vector>
#include <algorithm>
#include <unordered_map>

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

    Board() : board{{
        {"br", "bn", "bb", "bq", "bk", "bb", "bn", "br"},
        {"bp", "bp", "bp", "bp", "bp", "bp", "bp", "bp"},
        {" ",  " ",  " ",  " ",  " ",  " ",  " ",  " " },
        {" ",  " ",  " ",  " ",  " ",  " ",  " ",  " " },
        {" ",  " ",  " ",  " ",  " ",  " ",  " ",  " " },
        {" ",  " ",  " ",  " ",  " ",  " ",  " ",  " " },
        {"wp", "wp", "wp", "wp", "wp", "wp", "wp", "wp"},
        {"wr", "wn", "wb", "wq", "wk", "wb", "wn", "wr"}
    }} {}
};

bool is_in_check(char colour, Board& board);

bool is_square_attacked_by_color(
    std::pair<int, int> square,
    char attacker_colour,
    Board& board
);

void add_sliding_moves(const Board& board,int startRow,int startCol,int dirx,int diry,
    std::vector<std::pair<int, int>>& moves
){
    char myColor = board.board[startRow][startCol][0]; // Players Colour
    int r = startRow + dirx; // incremented row
    int c = startCol + diry; // incremented col

    while(r >= 0 && r <= 7 && c >= 0 && c <= 7){
        const std::string& target = board.board[r][c];
        if(target == " "){
            moves.push_back({r,c}); // Adding possible moves
        }else{
            if(target[0] != myColor){
                moves.push_back({r,c});
            }
            break;
        }
        r += dirx; // incrementing row in the direction 
        c += diry; // incrementing col in the direction 
    }
}

void execute_move(std::pair<int, int>& start,std::pair<int, int>& end,Board& board){
    std::string moving_piece = board.board[start.first][start.second];
    
    if(moving_piece[1] == 'p' && start.second != end.second && board.board[end.first][end.second] == " "){
        board.board[start.first][end.second] = " ";
    }
    if(moving_piece == "wk" && std::abs(start.second - end.second) == 2){
        if(end.second == 6){ 
            board.board[7][5] = "wr"; board.board[7][7] = " ";
        }else if (end.second == 2){
            board.board[7][3] = "wr"; board.board[7][0] = " ";
        }
    };
    if(moving_piece == "bk" and std::abs(start.second - end.second) == 2){
        if(end.second == 6){
            board.board[0][5] = "br"; board.board[0][7] = " ";
        }else if(end.second == 2){ 
            board.board[0][3] = "br"; board.board[0][0] = " ";
        }
    }

    if(moving_piece[1] == 'p' and std::abs(start.first - end.first) == 2){
        board.en_passant_target = {end.first, end.second};
    }else{
        board.en_passant_target = std::nullopt;
    }

    if (moving_piece == "wk"){ board.white_king_moved = true; }
    if (moving_piece == "bk"){ board.black_king_moved = true; }
    if (start == std::pair{7,0} || end == std::pair{7,0}){ board.white_rook_a_moved = true; } // Check for player moving the castle
    if (start == std::pair{7,7} || end == std::pair{7,7}){ board.white_rook_h_moved = true; } // preventing future castling
    if (start == std::pair{0,0} || end == std::pair{0,0}){ board.black_rook_a_moved = true; }
    if (start == std::pair{0,7} || end == std::pair{0,7}){ board.black_rook_h_moved = true; }

    if (end.first == 0 && moving_piece == "wp"){ moving_piece = "wq"; } // pawn promotion
    if (end.first == 7 && moving_piece == "bp"){ moving_piece = "bq"; }

    board.board[end.first][end.second] = moving_piece; // executing the move
    board.board[start.first][start.second] = " ";
}

std::vector<std::pair<int,int>> valid_moves(std::pair<int,int> start,std::string piece,Board& board){
    std::vector<std::pair<int, int>> moves;
    moves.reserve(8);

    if(piece == "bn" || piece == "wn"){
        std::array<std::pair<int, int>, 8> offsets = {{
            {2, 1}, {2, -1}, {-2, 1}, {-2, -1},
            {1, 2}, {-1, 2}, {1, -2}, {-1, -2}
        }};
        for(const auto& [dr,dc] : offsets){
            int r = start.first + dr;
            int c = start.second + dc;
            if(0 <= r && r <= 7 && 0 <= c && c <= 7){
                const std::string target_piece = board.board[r][c];
                if(target_piece == " " || piece[0] != target_piece[0]){
                    moves.push_back({r,c});
                }

            }
        }
    return moves;
    }else if(piece == "bp"){
        if(start.first < 7){
            if (board.board[start.first + 1][start.second] == " ") {
                moves.push_back({start.first + 1, start.second});
                if (start.first == 1 && board.board[3][start.second] == " ") {
                    moves.push_back({3, start.second});
                }
            }
            if(start.second > 0 && (board.board[start.first + 1][start.second - 1])[0] == 'w'){
                moves.push_back({start.first + 1,start.second - 1});
            }
            if(start.second < 7 && (board.board[start.first + 1][start.second + 1])[0] == 'w'){
                moves.push_back({start.first + 1,start.second + 1});
            }
        }
        if(start.first == 4 && board.en_passant_target){
            if(start.second > 0 && board.en_passant_target->first == 4 && board.en_passant_target->second == start.second - 1){
                moves.push_back({5,start.second - 1});
            }
            if(start.second < 7 && board.en_passant_target->first == 4 && board.en_passant_target->second == start.second + 1){
                moves.push_back({5,start.second + 1});
            }
        }
        return moves;
    }else if(piece == "wp"){
        if(start.first > 0){
            if (board.board[start.first - 1][start.second] == " ") {
                moves.push_back({start.first - 1, start.second});
                if (start.first == 6 && board.board[4][start.second] == " ") {
                    moves.push_back({4, start.second});
                }
            }
            if(start.second > 0 && (board.board[start.first - 1][start.second - 1])[0] == 'b'){
                moves.push_back({start.first - 1,start.second - 1});
            }
            if(start.second < 7 && (board.board[start.first - 1][start.second + 1])[0] == 'b'){
                moves.push_back({start.first - 1,start.second + 1});
            }
        }
        if(start.first == 3 && board.en_passant_target){
            if(start.second > 0 && board.en_passant_target->first == 3 && board.en_passant_target->second == start.second - 1){
                moves.push_back({2,start.second - 1});
            }
            if(start.second < 7 && board.en_passant_target->first == 3 && board.en_passant_target->second == start.second + 1){
                moves.push_back({2,start.second + 1});
            }
        }
        return moves;
    }else if(piece == "br" || piece == "wr"){
        static constexpr std::array<std::pair<int,int>,4> directions = {{{0,1},{1,0},{0,-1},{-1,0}}};
        for(const auto& [dx,dy] : directions){
            add_sliding_moves(board,start.first,start.second,dx,dy,moves);
        }
    return moves;
    }else if(piece == "bb" || piece == "wb"){
        static constexpr std::array<std::pair<int,int>,4> directions = {{{1,1},{-1,-1},{1,-1},{-1,1}}};
        for(const auto& [dx,dy] : directions){
            add_sliding_moves(board,start.first,start.second,dx,dy,moves);
        }
    return moves;
    }else if(piece == "bq" || piece == "wq"){
        static constexpr std::array<std::pair<int,int>,8> directions = {{{1,1},{-1,-1},{1,-1},{-1,1},{0,1},{1,0},{0,-1},{-1,0}}};
        for(const auto& [dx,dy] : directions){
            add_sliding_moves(board,start.first,start.second,dx,dy,moves);
        }
    return moves;
    }else if(piece == "bk" || piece == "wk"){
        static constexpr std::array<std::pair<int,int>,8> directions = {{{1,1},{-1,-1},{1,-1},{-1,1},{0,1},{1,0},{0,-1},{-1,0}}};
        for(const auto& [dx,dy] : directions){
            int r = start.first + dx;
            int c = start.second + dy;
            if(0 <= r && r <= 7 && 0 <= c && c <= 7){
                std::string target_piece = board.board[r][c];
                if(target_piece[0] != piece[0]){moves.push_back({r,c});}
            }
        }
        if(piece == "wk" && !board.white_king_moved && !is_in_check('w',board)){
            if(!board.white_rook_h_moved && board.board[7][5] == " " && board.board[7][6] == " "){
                if(!is_square_attacked_by_color({7,5}, 'b',board) && !is_square_attacked_by_color({7,6}, 'b',board)){moves.push_back({7,6});}
            }
            if(!board.white_rook_a_moved && board.board[7][1] == " " && board.board[7][2] == " " && board.board[7][3] == " "){
                if(!is_square_attacked_by_color({7,2}, 'b',board) && !is_square_attacked_by_color({7,3}, 'b',board)){moves.push_back({7,2});}
            }
        }else if(piece == "bk" && !board.black_king_moved && !is_in_check('b',board)){
            if(!board.black_rook_h_moved && board.board[0][5] == " " && board.board[0][6] == " "){
                if(!is_square_attacked_by_color({0,5}, 'w',board) && !is_square_attacked_by_color({0,6}, 'w',board)){moves.push_back({0,6});}
            }
            if(!board.black_rook_a_moved && board.board[0][1] == " " && board.board[0][2] == " " && board.board[0][3] == " "){
                if(!is_square_attacked_by_color({0,2}, 'w',board) && !is_square_attacked_by_color({0,3}, 'w',board)){moves.push_back({0,2});}
            }
        }
        return moves;
    }
    return moves;
}

std::pair<int, int> find_king(char colour,const Board& board,
    std::optional<std::array<std::array<std::string, 8>, 8>> custom_board = std::nullopt
){
    const auto& target_board = custom_board.has_value() ? *custom_board : board.board; 
    // Choosing the custom board if one is given, otherwise using the game board

    for(int r=0;r<8;++r){
        for(int c=0;c<8;++c){
            if((target_board[r][c])[0] == colour && (target_board[r][c])[1] == 'k'){return {r,c};}
        }
    }
    return {-1, -1};
}

bool is_in_check(char colour,Board& board){
    char enemy_colour = (colour == 'w') ? 'b' : 'w';

    std::pair<int,int> king_pos = find_king(colour,board);
    if(king_pos.first == -1 || king_pos.second == -1){
        return false;
    }
    return is_square_attacked_by_color(king_pos,enemy_colour,board);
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

bool has_any_legal_moves(char colour,Board& board){
    for(int r=0; r < 8;++r){
        for(int c=0; c < 8;++c){
            const std::string& piece = board.board[r][c];
            if(piece != " " && piece[0] == colour && !get_legal_moves({r,c},piece,board).empty()){
                return true;
            }
        }
    }return false;
}

bool is_square_attacked_by_color(std::pair<int,int> square,char attacker_colour,Board& board){
    for(int r = 0; r < 8; ++r){
        for(int c = 0; c < 8; ++c){
            const std::string& piece = board.board[r][c];

            if(piece == " " || piece[0] != attacker_colour){continue;}

            int dr = square.first - r;
            int dc = square.second - c;

            if(piece[1] == 'p'){
                int direction = (attacker_colour == 'w') ? -1: 1;
                if(dr == direction && std::abs(dc) == 1){return true;}
            }

            else if(piece[1] == 'k'){
                if(std::abs(dr) <= 1 && std::abs(dc) <= 1 && (dr != 0 || dc != 0)){return true;}
            }

            else{
                Board sim_board = board;
                sim_board.board[square.first][square.second] = " ";

                auto moves = valid_moves({r,c}, piece, sim_board);

                if(std::find(moves.begin(), moves.end(), square)
                   != moves.end()){
                    return true;
                }
            }
        }
    }
    return false;
}

bool is_insufficient_material(const Board& board){
    struct PieceInfo{
        std::string type;
        int row;
        int col;
    };

    std::vector<PieceInfo> all_pieces;
    all_pieces.reserve(32);

    for(int r=0; r < 8;++r){
        for(int c=0; c < 8;++c){
            const std::string& piece = board.board[r][c];
            if(piece != " "){all_pieces.push_back({piece,r,c});}
        }
    }
    if(all_pieces.size() == 2){return true;}
    if(all_pieces.size() == 3){
        std::string minor_piece;
        for(const auto& p : all_pieces){if (p.type[1] != 'k') {minor_piece = p.type;break;}}
        if(minor_piece[1] == 'b' || minor_piece[1] == 'n'){return true;}
    }
    if(all_pieces.size() == 4){
        int white_count = 0;
        int black_count = 0;
        std::optional<PieceInfo> w_bishop = std::nullopt;
        std::optional<PieceInfo> b_bishop = std::nullopt;

        for (const auto& p : all_pieces) {
            if (p.type[0] == 'w') {
                ++white_count;
                if (p.type[1] == 'b') w_bishop = p;
            } else if (p.type[0] == 'b') {
                ++black_count;
                if (p.type[1] == 'b') b_bishop = p;
            }
        }

        if (white_count == 2 && black_count == 2 && w_bishop && b_bishop) {
            int w_bishop_color = (w_bishop->row + w_bishop->col) % 2;
            int b_bishop_color = (b_bishop->row + b_bishop->col) % 2;

            if (w_bishop_color == b_bishop_color) {
                return true;
            }
        }
    }
    return false;
}

int main(){
    const int width = 800;
    const int height = 800;
    const int FPS = 60;

    Board board;

    InitWindow(width,height,"Chess Engine"); // Initialising the window
    SetTargetFPS(FPS);

    Color WHITE_SQ   = {240, 217, 181, 255}; // Warm maple
    Color BLACK_SQ   = {181, 136, 99,  255};

    Color H_WHITE = {205, 210, 106, 255};
    Color H_BLACK = {170, 162, 58,  255};

    int sqSize = 100; 
    char current_turn = 'w';
    bool running = true;

    std::string FOLDER_NAME = "Images";

    std::unordered_map<std::string, Texture2D> IMAGES;

    std::vector<std::string> pieces = {
        "br", "bn", "bb", "bq", "bk", "bp",
        "wr", "wn", "wb", "wq", "wk", "wp"
    };

    for(const auto& piece : pieces) {
        std::string path = FOLDER_NAME + "/" + piece + ".png";

        if (FileExists(path.c_str())) {
            Image img = LoadImage(path.c_str());
            ImageResize(&img, 100, 100);

            IMAGES[piece] = LoadTextureFromImage(img);

            UnloadImage(img);
        } else {
            std::cout << "Warning: Missing image file at "
                    << path << "\n";
        }
    }

    std::optional<std::pair<int, int>> selected_square = std::nullopt;

    while(!WindowShouldClose() && running){
        if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
            Vector2 pos = GetMousePosition();

            int row = static_cast<int>(pos.y) / 100;
            int col = static_cast<int>(pos.x) / 100;
            
            std::pair<int, int> clicked_square = {row, col};

            if(!selected_square){
                const std::string& clicked_piece = board.board[row][col];
                if(clicked_piece != " " && clicked_piece[0] == current_turn){
                    selected_square = clicked_square;
                }
            }else if(selected_square == clicked_square){
                selected_square = std::nullopt;

            }else{
                auto [selRow, selCol] = *selected_square;
                auto moves = get_legal_moves(*selected_square,board.board[selRow][selCol],board);
                if(moves.empty()){
                    selected_square = std::nullopt;
                }
                if (std::find(moves.begin(), moves.end(), clicked_square) != moves.end()){
                    execute_move(*selected_square,clicked_square,board);
                    selected_square = std::nullopt;
                    current_turn = (current_turn == 'w') ? 'b' : 'w';

                    if(is_in_check(current_turn,board)){
                        if(!has_any_legal_moves(current_turn,board)){
                            std::cout << "Checkmate" << "\n";
                            running = false;
                            current_turn = (current_turn == 'w') ? 'b' : 'w';
                            std::cout << current_turn << " team Won" << "\n";
                        }else{
                            std::cout << "Check" << "\n";
                        }
                    }else{
                        if(!has_any_legal_moves(current_turn,board)){
                            std::cout << "Stalemate" << "\n";
                            running = false;
                            std::cout << "Draw" << "\n";
                        }
                        if(is_insufficient_material(board)){
                            std::cout << "Draw" << "\n";
                            running = false;
                        }
                        
                    }
                }
            }
        }
        BeginDrawing();
        ClearBackground(RAYWHITE);
        for(int row = 0; row < 8; ++row){
            for(int col = 0; col < 8; ++col){
                Color sqColor = ((row + col) % 2 == 0) ? WHITE_SQ : BLACK_SQ;
                
                if(selected_square == std::pair{row, col}){sqColor = ((row + col) % 2 == 0)? H_WHITE : H_BLACK;}
                DrawRectangle(col * sqSize, row * sqSize,sqSize, sqSize, sqColor);
                const std::string& piece = board.board[row][col];
                if (IMAGES.count(piece)) {DrawTexture(IMAGES.at(piece),col * sqSize,row * sqSize,WHITE);
                }
            }
        }
        EndDrawing();
    }
    for (auto& [piece, texture] : IMAGES) {UnloadTexture(texture);}
    CloseWindow();
    return 0;
}
