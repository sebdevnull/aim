/**
 * @file utils.cpp
 * @brief Utility functions
 *
 * @license GPLv3 (see LICENSE file)
 */

#include "utils.h"

#include <iostream>

namespace aim::utils {

using namespace types;
using namespace bitboards;

// According to SEN notation
Piece char_to_piece(char p) {
    switch (p) {
    case 'P':
        return Piece::W_PAWN;
    case 'N':
        return Piece::W_KNIGHT;
    case 'B':
        return Piece::W_BISHOP;
    case 'R':
        return Piece::W_ROOK;
    case 'Q':
        return Piece::W_QUEEN;
    case 'K':
        return Piece::W_KING;
    case 'p':
        return Piece::B_PAWN;
    case 'n':
        return Piece::B_KNIGHT;
    case 'b':
        return Piece::B_BISHOP;
    case 'r':
        return Piece::B_ROOK;
    case 'q':
        return Piece::B_QUEEN;
    case 'k':
        return Piece::B_KING;
    default:
        return Piece::NO_PIECE;
    }
}

void print_bb(Bitboard b) {
    int sq = 0;
    Bitboard base = 1;

    for (int rank = 8 - 1; rank >= 0; rank--) {
        for (int file = 0; file < 8; file++) {

            sq = ((base << (file + rank * 8)) & b) > 0 ? 1 : 0;

            std::cout << sq << " ";
        }

        std::cout << "\n";
    }
    std::cout << "\n";
}
} // namespace aim::utils