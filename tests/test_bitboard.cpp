/**
 * @file test_bitboard.cpp
 * @brief Unit tests for Bitboard class
 *
 * @license GPLv3 (see LICENSE file)
 */

#include <gtest/gtest.h>

#include "bitboard.h"

using namespace aim::bitboards;
using namespace aim::types;

TEST(BitboardTest, MaskRank) {
    SCOPED_TRACE("Rank1");
    EXPECT_EQ(maskRank(RANK_1), 0xFFULL);

    SCOPED_TRACE("Rank8");
    EXPECT_EQ(maskRank(RANK_8), 0xFF00000000000000ULL);

    EXPECT_EQ(maskRank(NO_RANK), 0);
}

TEST(BitboardTest, MaskFile) {
    SCOPED_TRACE("FileA");
    EXPECT_EQ(maskFile(FILE_A), 0x0101010101010101ULL);

    SCOPED_TRACE("FileH");
    EXPECT_EQ(maskFile(FILE_H), 0x8080808080808080ULL);

    EXPECT_EQ(maskFile(NO_FILE), 0);
}

TEST(BitboardTest, ClearRank) {
    SCOPED_TRACE("Rank1");
    EXPECT_EQ(clearRank(RANK_1), ~0xFFULL);

    SCOPED_TRACE("Rank8");
    EXPECT_EQ(clearRank(RANK_8), ~0xFF00000000000000ULL);

    EXPECT_EQ(clearRank(NO_RANK), ~0ULL);
}

TEST(BitboardTest, ClearFile) {
    SCOPED_TRACE("FileA");
    EXPECT_EQ(clearFile(FILE_A), ~0x0101010101010101ULL);

    SCOPED_TRACE("FileH");
    EXPECT_EQ(clearFile(FILE_H), ~0x8080808080808080ULL);

    EXPECT_EQ(clearFile(NO_FILE), ~0ULL);
}

TEST(BitboardTest, MaskSquare) {
    SCOPED_TRACE("A1");
    EXPECT_EQ(maskSquare(A1), 0x1ULL);

    SCOPED_TRACE("H8");
    EXPECT_EQ(maskSquare(H8), 0x8000000000000000ULL);

    EXPECT_EQ(maskSquare(NO_SQUARE), 0);
}

TEST(BitboardTest, ClearSquare) {
    SCOPED_TRACE("A1");
    EXPECT_EQ(clearSquare(A1), ~0x1ULL);

    SCOPED_TRACE("H8");
    EXPECT_EQ(clearSquare(H8), ~0x8000000000000000ULL);

    EXPECT_EQ(clearSquare(NO_SQUARE), ~0ULL);
}