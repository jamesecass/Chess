#include <iostream>
#include "raylib.h"
#include <array>
#include <optional>
#include <utility>
#include <vector>
#include <algorithm>
#include <unordered_map>
#include "board.h"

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
