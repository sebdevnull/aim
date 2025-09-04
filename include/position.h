/**
 * @file position.h
 * @brief Chess position representation
 *
 * @license GPLv3 (see LICENSE file)
 */

#pragma once

#include <string>

#include "bitboard.h"
#include "types.h"

namespace aim::position {

class Position {
    bitboards::Bitboard byTypeBB[types::PIECE_TYPE_NUM];
    bitboards::Bitboard byColorBB[types::COLOR_NUM];
    types::Piece pieces[types::SQUARE_NUM]; // more mem but easier to find what piece is in given sq

public:
    Position();

    void set(const std::string& fen);

    void print(); // for debugging purposes

    //		PieceType getPieceAtIndex(int idx);

    bitboards::Bitboard get_all_pieces() {
        return byColorBB[types::WHITE] | byColorBB[types::BLACK];
    }
    bitboards::Bitboard get_color_set(types::Color c) {
        return byColorBB[types::WHITE];
    } // TODO: boundaries
    bitboards::Bitboard get_piece_set(types::PieceType pt) {
        return byTypeBB[pt];
    } // TODO: boundaries
    bitboards::Bitboard get_piece_set(types::Piece p) {
        return byColorBB[p / 6] & byTypeBB[p % 6];
    } // TODO: boundaries
    types::Piece get_piece_at(types::Square sq) { return pieces[sq]; } // TODO: boundaries

    //		Bitboard getPieceSet(PieceType pt) { return pieceBB[pieceCode(pt)] &
    // pieceBB[colorCode(pt)]; } 		Bitboard getWhitePawns() { return pieceBB[nPawn] &
    // pieceBB[nWhite]; } 		Bitboard getPawns(ColorType ct) { return pieceBB[nPawn] &
    // pieceBB[ct]; }

private:
    void reset();
    //   	enumPiece pieceCode(PieceType);
    //   	enumPiece colorCode(PieceType);
    //   	Bitboard flip(Bitboard b);
    //   	void init();
    //   	Bitboard indexToBitboard(int idx);
};

} // namespace aim::position
