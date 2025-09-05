/**
 * @file position.h
 * @brief Chess position representation
 *
 * @license GPLv3 (see LICENSE file)
 */

#pragma once

#include <array>
#include <cstddef>
#include <string>

#include "bitboard.h"
#include "types.h"

namespace aim::position {

class Position {
public:
    Position() { reset(); }
    
    void set(const std::string& fen);

    void print(); // for debugging purposes

    //		PieceType getPieceAtIndex(int idx);

    // TODO: boundaries
    bitboards::Bitboard get_all_pieces() {
        return byColorBB.at(static_cast<size_t>(types::Color::WHITE)) |
               byColorBB.at(static_cast<size_t>(types::Color::BLACK));
    }
    bitboards::Bitboard get_color_set(types::Color c) {
        return byColorBB.at(static_cast<size_t>(c));
    }
    bitboards::Bitboard get_piece_set(types::PieceType pt) {
        return byTypeBB.at(static_cast<size_t>(pt));
    }
    bitboards::Bitboard get_piece_set(types::Piece p) {
        return byColorBB.at(static_cast<size_t>(p / 6)) & byTypeBB.at(static_cast<size_t>(p) % 6);
    }
    types::Piece get_piece_at(types::Square sq) { return pieces.at(static_cast<size_t>(sq)); }

    //		Bitboard getPieceSet(PieceType pt) { return pieceBB[pieceCode(pt)] &
    // pieceBB[colorCode(pt)]; } 		Bitboard getWhitePawns() { return pieceBB[nPawn] &
    // pieceBB[nWhite]; } 		Bitboard getPawns(ColorType ct) { return pieceBB[nPawn] &
    // pieceBB[ct]; }

private:
    std::array<bitboards::Bitboard, types::kPieceTypeCount> byTypeBB{};
    std::array<bitboards::Bitboard, types::kColorCount> byColorBB{};
    std::array<types::Piece, types::kSquareCount>
        pieces{}; // more mem but easier to find what piece is in given sq

    void reset();
    //   	enumPiece pieceCode(PieceType);
    //   	enumPiece colorCode(PieceType);
    //   	Bitboard flip(Bitboard b);
    //   	void init();
    //   	Bitboard indexToBitboard(int idx);
};

} // namespace aim::position
