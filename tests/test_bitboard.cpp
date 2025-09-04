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
    EXPECT_EQ(mask_rank(RANK_1), 0xFFULL);

    SCOPED_TRACE("Rank8");
    EXPECT_EQ(mask_rank(RANK_8), 0xFF00000000000000ULL);

    EXPECT_EQ(mask_rank(NO_RANK), 0);
}

TEST(BitboardTest, MaskFile) {
    SCOPED_TRACE("FileA");
    EXPECT_EQ(mask_file(FILE_A), 0x0101010101010101ULL);

    SCOPED_TRACE("FileH");
    EXPECT_EQ(mask_file(FILE_H), 0x8080808080808080ULL);

    EXPECT_EQ(mask_file(NO_FILE), 0);
}

TEST(BitboardTest, ClearRank) {
    SCOPED_TRACE("Rank1");
    EXPECT_EQ(clear_rank(RANK_1), ~0xFFULL);

    SCOPED_TRACE("Rank8");
    EXPECT_EQ(clear_rank(RANK_8), ~0xFF00000000000000ULL);

    EXPECT_EQ(clear_rank(NO_RANK), ~0ULL);
}

TEST(BitboardTest, ClearFile) {
    SCOPED_TRACE("FileA");
    EXPECT_EQ(clear_file(FILE_A), ~0x0101010101010101ULL);

    SCOPED_TRACE("FileH");
    EXPECT_EQ(clear_file(FILE_H), ~0x8080808080808080ULL);

    EXPECT_EQ(clear_file(NO_FILE), ~0ULL);
}

TEST(BitboardTest, MaskSquare) {
    SCOPED_TRACE("A1");
    EXPECT_EQ(mask_square(A1), 0x1ULL);

    SCOPED_TRACE("H8");
    EXPECT_EQ(mask_square(H8), 0x8000000000000000ULL);

    EXPECT_EQ(mask_square(NO_SQUARE), 0);
}

TEST(BitboardTest, ClearSquare) {
    SCOPED_TRACE("A1");
    EXPECT_EQ(clear_square(A1), ~0x1ULL);

    SCOPED_TRACE("H8");
    EXPECT_EQ(clear_square(H8), ~0x8000000000000000ULL);

    EXPECT_EQ(clear_square(NO_SQUARE), ~0ULL);
}