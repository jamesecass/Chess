#include <iostream>
#include "raylib.h"
#include <array>
#include <optional>
#include <utility>
#include <vector>
#include <algorithm>
#include <unordered_map>
#include "board.h"
#include "attacks.h"

// Window settings / config
const int height = 800;
const int width = 800;
const int fps = 60;
const int sqSize = 100; // Square Size

// Regualar Board                             
const Color WHITE_SQ  = {240, 217, 181, 255}; 
const Color BLACK_SQ  = {181, 136, 99,  255}; 
// Highlighted piece                          
const Color H_WHITE = {205, 210, 106, 255};   
const Color H_BLACK = {170, 162, 58,  255};   
// Valid piece moves                         
const Color BLUE_WHITE = {135, 206, 250, 255};
const Color BLUE_BLACK = {70, 130, 180, 255}; 

struct GameState {
    std::optional<std::pair<int, int>> last_start;
    std::optional<std::pair<int, int>> last_end;
    std::optional<std::pair<int, int>> selected_square;
    std::vector<std::pair<int, int>> valid_moves;

    bool dragging = false;
    char current_turn = 'w';
    bool game_over = false;
};

/*
void HandleInput (Board& board,GameState& state) {
    // Valid piece moves     
    bool pressed = IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
    bool released = IsMouseButtonReleased(MOUSE_BUTTON_LEFT);

    if(pressed || (released && state.dragging)) {
        state.dragging = false;
        Vector2 pos = GetMousePosition();

        int row = static_cast<int>(pos.y) / sqSize;
        int col = static_cast<int>(pos.x) / sqSize;

        if(pos.x >= 0 && pos.x < 8 * sqSize && pos.y >= 0 && pos.y < 8 * sqSize){
            std::pair<int, int> clicked_square = {row, col};
            if(!state.selected_square){
                    const std::string& clicked_piece = board.board[row][col];
                    if(clicked_piece != " " && clicked_piece[0] == state.current_turn){
                        state.selected_square = clicked_square;
                        state.valid_moves = get_legal_moves(clicked_square, board.board[row][col], board);
                        state.dragging = pressed;
                    }
                }else if(board.board[row][col][0] == state.current_turn){
                    state.selected_square = clicked_square;
                    state.valid_moves = get_legal_moves(clicked_square, board.board[row][col], board);
                    state.dragging = pressed;
                }else if(state.selected_square == clicked_square){
                    state.selected_square = std::nullopt; 
                    state.valid_moves.clear();
                }else{
                    auto [selRow, selCol] = *state.selected_square;
                    auto moves = get_legal_moves(*state.selected_square,board.board[selRow][selCol],board);
                    if(moves.empty()){
                        state.selected_square = std::nullopt;
                        state.valid_moves.clear();
                    }
                    if (std::find(moves.begin(), moves.end(), clicked_square) != moves.end()){
                        state.last_start = *state.selected_square;
                        state.last_end = clicked_square;            
                        execute_move(*state.selected_square,clicked_square,board);
                        state.selected_square = std::nullopt;
                        state.current_turn = (state.current_turn == 'w') ? 'b' : 'w';
                        state.valid_moves.clear();

                        if(is_in_check(state.current_turn,board)){
                            if(!has_any_legal_moves(state.current_turn,board)){
                                std::cout << "Checkmate" << "\n";
                                exit;
                                state.current_turn = (state.current_turn == 'w') ? 'b' : 'w';
                                std::cout << state.current_turn << " team Won" << "\n";
                            }else{
                                std::cout << "Check" << "\n";
                            }
                        }else{
                            if(!has_any_legal_moves(state.current_turn,board)){
                                std::cout << "Stalemate" << "\n";
                                exit;
                                std::cout << "Draw" << "\n";
                            }
                            if(is_insufficient_material(board)){
                                std::cout << "Draw" << "\n";
                                exit;
                        }
                    }
                }
            }
        }
    }
}
*/

std::unordered_map<std::string, Texture2D> LoadPieceTextures () {
    std::unordered_map<std::string, Texture2D> IMAGES; // Holds the piece images
    const std::string Path = "Images/chess-pieces.png"; // Image path

    if(FileExists(Path.c_str())){
        Image sheet = LoadImage(Path.c_str()); // Sheet of the images
        float cellW = sheet.width / 6.0f; // width of each piece on the sheet
        float cellH = sheet.height / 2.0f; // height of each piece on the sheet

        // Matches the 6x2 layout in your sprite sheet (King, Queen, Bishop, Knight, Rook, Pawn)
        std::vector<std::string> whitePieces = {"wk", "wq", "wb", "wn", "wr", "wp"};
        std::vector<std::string> blackPieces = {"bk", "bq", "bb", "bn", "br", "bp"};

        for (int col = 0; col < 6; ++col) {
            // Row 0: White pieces
            Image wCrop = ImageFromImage(sheet, {col * cellW, 0.0f, cellW, cellH});
            ImageResize(&wCrop, sqSize, sqSize);
            IMAGES[whitePieces[col]] = LoadTextureFromImage(wCrop);
            UnloadImage(wCrop);

            // Row 1: Black pieces
            Image bCrop = ImageFromImage(sheet, {col * cellW, cellH, cellW, cellH});
            ImageResize(&bCrop, sqSize, sqSize);
            IMAGES[blackPieces[col]] = LoadTextureFromImage(bCrop);
            UnloadImage(bCrop);
        }
        UnloadImage(sheet);
    } else {
        std::cout << "Warning: Missing sprite sheet at " << Path << "\n";
    }
    return IMAGES;
}   

void DrawBoard(
    const std::unordered_map<std::string, Texture2D> IMAGES,
    const GameState& state,
    const Board& board) {

    for(int row = 0; row < 8; ++row){
        for(int col = 0; col < 8; ++col){
            // desciding the alternating chess board pattern
            Color sqColor = ((row + col) % 2 == 0) ? WHITE_SQ : BLACK_SQ;
            // Highlighting the previous move
            if(state.last_start == std::pair{row, col} ||
                state.last_end == std::pair{row, col}){
                sqColor = ((row + col) % 2 == 0) ? H_WHITE : H_BLACK;
            }
            // Highlighting the selected piece
            if(state.selected_square == std::pair{row, col}){
                sqColor = ((row + col) % 2 == 0) ? H_WHITE : H_BLACK;
            }
            // Highlighting the possible moves
            if(std::find(state.valid_moves.begin(), state.valid_moves.end(),
                        std::pair{row, col}) != state.valid_moves.end()){
                sqColor = ((row + col) % 2 == 0) ? BLUE_WHITE : BLUE_BLACK;
            }
            // Drawing the squares
            DrawRectangle(col * sqSize, row * sqSize, sqSize, sqSize, sqColor);
            int square = toSquare(row,col);
            std::string piece = board.pieceAt(square);
            // Drawing the pieces
            if(IMAGES.count(piece) &&
            !(state.dragging && state.selected_square == std::pair{row, col})){
                DrawTexture(IMAGES.at(piece),col * sqSize,row * sqSize,WHITE);
            }
        }
        }
        if(state.dragging && state.selected_square){
            auto [row, col] = *state.selected_square;

            int square = toSquare(row,col);
            std::string piece = board.pieceAt(square);
            
            // Drawing the piece which is being dragged
            if(IMAGES.count(piece)){
                DrawTexture(IMAGES.at(piece),GetMouseX() - sqSize / 2,GetMouseY() - sqSize / 2,WHITE);
            }
    }
}

int main () {     
    Board board;  
    GameState state;          

    // Initialising the Window                
    InitWindow(width,height,"Chess Engine");      
    SetTargetFPS(fps);    
    
    auto IMAGES = LoadPieceTextures();

    Attacks::initialise();

    print_bitboard(Attacks::knight[27]);

    while(!WindowShouldClose()) {
        /*
        if(!state.game_over){
            HandleInput(board,state);
        }*/

        BeginDrawing();
        DrawBoard(IMAGES,state,board);
        EndDrawing();

    }

    for (const auto& [name, texture] : IMAGES) {
        UnloadTexture(texture);
    }
    
    CloseWindow();
}
