/**
 * @file test_position.cpp
 * @brief Unit tests for Position class
 *
 * @license GPLv3 (see LICENSE file)
 */

#include <gtest/gtest.h>

#include "bitboard.h"
#include "position.h"
#include "uci.h"

using namespace aim::position;
using namespace aim::bitboards;
using namespace aim::types;

TEST(PositionTest, InitializeEmptyPosition) {
    Position p;

    EXPECT_EQ(p.getAllPieces(), 0);
    EXPECT_EQ(p.getPieceSet(PAWN), 0);
    EXPECT_EQ(p.getPieceSet(KNIGHT), 0);
    EXPECT_EQ(p.getPieceSet(BISHOP), 0);
    EXPECT_EQ(p.getPieceSet(ROOK), 0);
    EXPECT_EQ(p.getPieceSet(QUEEN), 0);
    EXPECT_EQ(p.getPieceSet(KING), 0);

    for (Square sq = A1; sq <= H8; sq++) {
        EXPECT_EQ(p.getPieceAt(sq), NO_PIECE) << "Square: " << sq;
    }
}

TEST(PositionTest, SetWithFEN) {
    Position p;

    p.set(aim::uci::startingFEN);

    Bitboard all = 0xFFFF00000000FFFF;
    Bitboard pawn = 0xFF00000000FF00;
    Bitboard knight = 0x4200000000000042;
    Bitboard bishop = 0x2400000000000024;
    Bitboard rook = 0x8100000000000081;
    Bitboard queen = 0x0800000000000008;
    Bitboard king = 0x1000000000000010;

    EXPECT_EQ(p.getAllPieces(), all);
    EXPECT_EQ(p.getPieceSet(PAWN), pawn);
    EXPECT_EQ(p.getPieceSet(KNIGHT), knight);
    EXPECT_EQ(p.getPieceSet(BISHOP), bishop);
    EXPECT_EQ(p.getPieceSet(ROOK), rook);
    EXPECT_EQ(p.getPieceSet(QUEEN), queen);
    EXPECT_EQ(p.getPieceSet(KING), king);

    // Assert each square
    for (Square sq = A1; sq <= H8; sq++) {
        switch (sq) {
        case A1:
        case H1:
            EXPECT_EQ(p.getPieceAt(sq), W_ROOK);
            break;
        case B1:
        case G1:
            EXPECT_EQ(p.getPieceAt(sq), W_KNIGHT);
            break;
        case C1:
        case F1:
            EXPECT_EQ(p.getPieceAt(sq), W_BISHOP);
            break;
        case D1:
            EXPECT_EQ(p.getPieceAt(sq), W_QUEEN);
            break;
        case E1:
            EXPECT_EQ(p.getPieceAt(sq), W_KING);
            break;
        case A2:
        case B2:
        case C2:
        case D2:
        case E2:
        case F2:
        case G2:
        case H2:
            EXPECT_EQ(p.getPieceAt(sq), W_PAWN);
            break;

        case A8:
        case H8:
            EXPECT_EQ(p.getPieceAt(sq), B_ROOK);
            break;
        case B8:
        case G8:
            EXPECT_EQ(p.getPieceAt(sq), B_KNIGHT);
            break;
        case C8:
        case F8:
            EXPECT_EQ(p.getPieceAt(sq), B_BISHOP);
            break;
        case D8:
            EXPECT_EQ(p.getPieceAt(sq), B_QUEEN);
            break;
        case E8:
            EXPECT_EQ(p.getPieceAt(sq), B_KING);
            break;
        case A7:
        case B7:
        case C7:
        case D7:
        case E7:
        case F7:
        case G7:
        case H7:
            EXPECT_EQ(p.getPieceAt(sq), B_PAWN);
            break;

        default:
            EXPECT_EQ(p.getPieceAt(sq), NO_PIECE);
        }
    }
}