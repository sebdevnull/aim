/**
 * @file test_position.cpp
 * @brief Unit tests for Position class
 *
 * @license GPLv3 (see LICENSE file)
 */

#include <gtest/gtest.h>

#include "bitboard.h"
#include "position.h"
#include "types.h"
#include "uci.h"

using namespace aim::position;
using namespace aim::bitboards;
using namespace aim::types;

TEST(PositionTest, InitializeEmptyPosition) { //NOLINT(readability-function-cognitive-complexity)
    Position p;

    EXPECT_EQ(p.get_all_pieces(), 0);
    EXPECT_EQ(p.get_piece_set(PieceType::PAWN), 0);
    EXPECT_EQ(p.get_piece_set(PieceType::KNIGHT), 0);
    EXPECT_EQ(p.get_piece_set(PieceType::BISHOP), 0);
    EXPECT_EQ(p.get_piece_set(PieceType::ROOK), 0);
    EXPECT_EQ(p.get_piece_set(PieceType::QUEEN), 0);
    EXPECT_EQ(p.get_piece_set(PieceType::KING), 0);

    for (Square sq = Square::A1; sq <= Square::H8; sq++) {
        EXPECT_EQ(p.get_piece_at(sq), Piece::NO_PIECE) << "Square: " << static_cast<int>(sq);
    }
}

TEST(PositionTest, SetWithFEN) { // NOLINT(readability-function-cognitive-complexity)
    Position p;

    p.set(aim::uci::kStartingFEN);

    Bitboard all = 0xFFFF00000000FFFF;
    Bitboard pawn = 0xFF00000000FF00;
    Bitboard knight = 0x4200000000000042;
    Bitboard bishop = 0x2400000000000024;
    Bitboard rook = 0x8100000000000081;
    Bitboard queen = 0x0800000000000008;
    Bitboard king = 0x1000000000000010;

    EXPECT_EQ(p.get_all_pieces(), all);
    EXPECT_EQ(p.get_piece_set(PieceType::PAWN), pawn);
    EXPECT_EQ(p.get_piece_set(PieceType::KNIGHT), knight);
    EXPECT_EQ(p.get_piece_set(PieceType::BISHOP), bishop);
    EXPECT_EQ(p.get_piece_set(PieceType::ROOK), rook);
    EXPECT_EQ(p.get_piece_set(PieceType::QUEEN), queen);
    EXPECT_EQ(p.get_piece_set(PieceType::KING), king);

    // Assert each square
    for (Square sq = Square::A1; sq <= Square::H8; sq++) {
        switch (sq) {
        case Square::A1:
        case Square::H1:
            EXPECT_EQ(p.get_piece_at(sq), Piece::W_ROOK);
            break;
        case Square::B1:
        case Square::G1:
            EXPECT_EQ(p.get_piece_at(sq), Piece::W_KNIGHT);
            break;
        case Square::C1:
        case Square::F1:
            EXPECT_EQ(p.get_piece_at(sq), Piece::W_BISHOP);
            break;
        case Square::D1:
            EXPECT_EQ(p.get_piece_at(sq), Piece::W_QUEEN);
            break;
        case Square::E1:
            EXPECT_EQ(p.get_piece_at(sq), Piece::W_KING);
            break;
        case Square::A2:
        case Square::B2:
        case Square::C2:
        case Square::D2:
        case Square::E2:
        case Square::F2:
        case Square::G2:
        case Square::H2:
            EXPECT_EQ(p.get_piece_at(sq), Piece::W_PAWN);
            break;

        case Square::A8:
        case Square::H8:
            EXPECT_EQ(p.get_piece_at(sq), Piece::B_ROOK);
            break;
        case Square::B8:
        case Square::G8:
            EXPECT_EQ(p.get_piece_at(sq), Piece::B_KNIGHT);
            break;
        case Square::C8:
        case Square::F8:
            EXPECT_EQ(p.get_piece_at(sq), Piece::B_BISHOP);
            break;
        case Square::D8:
            EXPECT_EQ(p.get_piece_at(sq), Piece::B_QUEEN);
            break;
        case Square::E8:
            EXPECT_EQ(p.get_piece_at(sq), Piece::B_KING);
            break;
        case Square::A7:
        case Square::B7:
        case Square::C7:
        case Square::D7:
        case Square::E7:
        case Square::F7:
        case Square::G7:
        case Square::H7:
            EXPECT_EQ(p.get_piece_at(sq), Piece::B_PAWN);
            break;

        default:
            EXPECT_EQ(p.get_piece_at(sq), Piece::NO_PIECE);
        }
    }
}