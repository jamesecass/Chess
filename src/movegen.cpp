#include <vector>
#include "board.h"
#include "move.h"
#include "bitboard.h"
#include "movegen.h"
#include "attacks.h"

bool pseudoLegalKnightMove(int from,int to,Bitboard friendlyPieces) {
    return getBit(Attacks::knight[from],to) && !getBit(friendlyPieces,to);
}

std::vector<Move> generateKnightMoves(const Board& board, char colour) {
    Bitboard knights = (colour == 'w') ? board.WN : board.BN;
    Bitboard friendly = (colour == 'w') ? board.WHITE_PIECES : board.BLACK_PIECES;
    Bitboard enemy = (colour == 'w') ? board.BLACK_PIECES : board.WHITE_PIECES;

    std::vector<Move> moves;

    while (knights) {
        int from = popLSB(knights);
        Bitboard targets = Attacks::knight[from] & ~friendly;
        while (targets) {
            int to = popLSB(targets);
            Move move;
            move.from = from;
            move.to = to;
            move.isCapture = getBit(enemy, to);
            moves.push_back(move);
        }
    }
    return moves;
}

std::vector<Move> generateKingMoves(const Board& board, char colour) {
    Bitboard king = (colour == 'w') ? board.WK : board.BK;
    Bitboard friendly = (colour == 'w') ? board.WHITE_PIECES : board.BLACK_PIECES;
    Bitboard enemy = (colour == 'w') ? board.BLACK_PIECES : board.WHITE_PIECES;

    std::vector<Move> moves;

    int from = popLSB(king);
    Bitboard targets = Attacks::king[from] & ~friendly;
    while (targets) {
        auto to = popLSB(targets);
        Move move;
        move.from = from;
        move.to = to;
        move.isCapture = getBit(enemy,to);
        moves.push_back(move);
    }
    return moves;
}

std::vector<Move> generateBishopMoves(const Board& board, char colour) {
    Bitboard bishops = (colour == 'w') ? board.WB : board.BB;
    Bitboard friendly = (colour == 'w') ? board.WHITE_PIECES : board.BLACK_PIECES;
    Bitboard enemy = (colour == 'w') ? board.BLACK_PIECES : board.WHITE_PIECES;

    std::vector<Move> moves;

    while (bishops) {
        auto from = popLSB(bishops);
        Bitboard targets = Attacks::generateBishopAttacks(from,board.ALL_PIECES) & ~friendly;
        while (targets) {
            auto to = popLSB(targets);
            Move move;
            move.from = from;
            move.to = to;
            move.isCapture = getBit(enemy,to);
            moves.push_back(move);
        }
    }

    return moves;
}

std::vector<Move> generateRookMoves(const Board& board, char colour) {
    Bitboard rooks = (colour == 'w') ? board.WR : board.BR;
    Bitboard friendly = (colour == 'w') ? board.WHITE_PIECES : board.BLACK_PIECES;
    Bitboard enemy = (colour == 'w') ? board.BLACK_PIECES : board.WHITE_PIECES;

    std::vector<Move> moves;

    while (rooks) {
        auto from = popLSB(rooks);
        Bitboard targets = Attacks::generateRookAttacks(from,board.ALL_PIECES) & ~friendly;
        while (targets) {
            auto to = popLSB(targets);
            Move move;
            move.from = from;
            move.to = to;
            move.isCapture = getBit(enemy,to);
            moves.push_back(move);
        }
    }
    return moves;
}

std::vector<Move> generateQueenMoves(const Board& board, char colour) {
    Bitboard queens = (colour == 'w') ? board.WQ : board.BQ;
    Bitboard friendly = (colour == 'w') ? board.WHITE_PIECES : board.BLACK_PIECES;
    Bitboard enemy = (colour == 'w') ? board.BLACK_PIECES : board.WHITE_PIECES;

    std::vector<Move> moves;

    while (queens) {
        auto from = popLSB(queens);
        Bitboard targets = Attacks::generateQueenAttacks(from,board.ALL_PIECES) & ~friendly;
        while (targets) {
            auto to = popLSB(targets);
            Move move;
            move.from = from;
            move.to = to;
            move.isCapture = getBit(enemy,to);
            moves.push_back(move);
        }
    }
    return moves;
}

std::vector<Move> generatePawnMoves(const Board& board, char colour) {
    Bitboard pawns = (colour == 'w') ? board.WP : board.BP;

    Bitboard enemy = (colour == 'w') ? board.BLACK_PIECES : board.WHITE_PIECES;

    int direction = (colour == 'w') ? 8 : -8;
    int startingRow = (colour == 'w') ? 1 : 6;

    std::vector<Move> moves;

    while (pawns) {
        int from = popLSB(pawns);
        int row = from / 8;
        
        int to = from + direction;
        if (to >= 0 && to < 64 && !getBit(board.ALL_PIECES, to)) {
            Move move;
            move.from = from;
            move.to = to;

            if (to / 8 == 7 && colour == 'w') {move.promotion = 'q'; }
            if (to / 8 == 0 && colour == 'b') {move.promotion = 'q'; }

            moves.push_back(move);

            if (row == startingRow) {
            int doubleTo = from + direction * 2;

            if (!getBit(board.ALL_PIECES, doubleTo)) {
                Move move;
                move.from = from;
                move.to = doubleTo;
                move.isDoublePush = true;

                moves.push_back(move);
                }
            }
        }
        Bitboard attacks = (colour == 'w') 
        ? Attacks::whitePawn[from]
        : Attacks::blackPawn[from];

        Bitboard targets = attacks & enemy;
        
        if (board.enPassantTarget != -1 && getBit(attacks,board.enPassantTarget)) {
            targets |= 1ULL << board.enPassantTarget;
        }

        while (targets) {
            int to = popLSB(targets);

            Move move;
            move.from = from;
            move.to = to;
            move.isCapture = true;
            move.isEnPassant = (to == board.enPassantTarget);
            moves.push_back(move);
        }
    }
    return moves;
}

std::vector<Move> generateCastlingMoves(const Board& board, char colour) {
    std::vector<Move> moves;

    bool white = colour == 'w';
    int start = white ? 4 : 60;
    char enemy = white ? 'b' : 'w';

    Bitboard king = white ? board.WK : board.BK;
    Bitboard rooks = white ? board.WR : board.BR;

    // King must be present and not in check
    if (!getBit(king, start) ||
        Attacks::isSquareBeingAttacked(start, enemy, board)) {
        return moves;
    }

    for (int step : {1, -1}) {
        bool kingside = step == 1;

        bool allowed = kingside
            ? (white ? board.whiteKingside : board.blackKingside)
            : (white ? board.whiteQueenside : board.blackQueenside);

        int corner = start + (kingside ? 3 : -4);
        int via = start + step;
        int end = start + 2 * step;

        // Check castling rights and rook presence
        if (!allowed || !getBit(rooks, corner)) continue;

        // Check empty squares
        if (getBit(board.ALL_PIECES, via) ||
            getBit(board.ALL_PIECES, end)) continue;

        // Additional empty square for queenside
        if (!kingside && getBit(board.ALL_PIECES, start - 3)) continue;

        // Check king safety
        if (Attacks::isSquareBeingAttacked(via, enemy, board) ||
            Attacks::isSquareBeingAttacked(end, enemy, board)) continue;

        Move move{start, end};
        move.isCastling = true;

        moves.push_back(move);
    }

    return moves;
}

std::vector<Move> generatePseudoLegalMoves(const Board& board, char colour) {
    std::vector<Move> moves;

    auto pawnMoves = generatePawnMoves(board,colour);
    auto knightMoves = generateKnightMoves(board,colour);
    auto kingMoves = generateKingMoves(board,colour);
    auto bishopMoves = generateBishopMoves(board,colour);
    auto rookMoves = generateRookMoves(board,colour);
    auto queenMoves = generateQueenMoves(board,colour);
    auto castlingMoves = generateCastlingMoves(board,colour);

    moves.insert(moves.end(),pawnMoves.begin(),pawnMoves.end());
    moves.insert(moves.end(),knightMoves.begin(),knightMoves.end());
    moves.insert(moves.end(),kingMoves.begin(),kingMoves.end());
    moves.insert(moves.end(),bishopMoves.begin(),bishopMoves.end());
    moves.insert(moves.end(),rookMoves.begin(),rookMoves.end());
    moves.insert(moves.end(),queenMoves.begin(),queenMoves.end());
    moves.insert(moves.end(),castlingMoves.begin(),castlingMoves.end());

    return moves;
}

bool isValidMove(Board& board,int from,int to) {
    std::string piece  = board.pieceAt(from);
    std::string target = board.pieceAt(to);

    if (piece[0] == 'b' || piece[0] == 'w') {
        std::vector<Move> moves;

        if (piece[1] == 'p') { moves = generatePawnMoves(board,piece[0]);  }
        if (piece[1] == 'b') { moves = generateBishopMoves(board,piece[0]);}
        if (piece[1] == 'k') { moves = generateKingMoves(board,piece[0]);  }
        if (piece[1] == 'r') { moves = generateRookMoves(board,piece[0]);  }
        if (piece[1] == 'q') { moves = generateQueenMoves(board,piece[0]); }
        if (piece[1] == 'n') { moves = generateKnightMoves(board,piece[0]);}

        for (const auto& move : moves) {
            if (move.from == from && move.to == to) {
                return true;
            }
        } return false;
    }
    return false;
}

std::vector<Move> generateLegalMoves(const Board& board,char colour) {
    std::vector<Move> moves;
    std::vector<Move> legalMoves;
    moves = generatePseudoLegalMoves(board,colour);
    for (const auto& move : moves) {
        Board temp = board;
        UndoState undo;
        temp.makeMove(move, undo);
        if (!isInCheck(colour,temp)){
            legalMoves.push_back(move);
        }
    }
    return legalMoves;
}
std::vector<Move> getPieceLegalMoves(const Board& board, int square) {
    std::vector<Move> pieceMoves;

    std::string piece = board.pieceAt(square);

    if (piece == " ") {
        return pieceMoves;
    }

    auto moves = generateLegalMoves(board,piece[0]);

    for (const auto& move : moves) {
        if (move.from == square) {
            pieceMoves.push_back(move);
        }
    }
    return pieceMoves;
}
