/**
 * @file bitboard.h
 * @brief Bitboard utilities
 *
 * @license GPLv3 (see LICENSE file)
 */

#pragma once

#include <cstdint>

#include "types.h"

namespace aim::bitboards {

using Bitboard = uint64_t;

Bitboard mask_rank(types::Rank);
Bitboard mask_file(types::File);
Bitboard clear_rank(types::Rank);
Bitboard clear_file(types::File);
Bitboard mask_square(types::Square);
Bitboard clear_square(types::Square);

constexpr Bitboard empty_bb() {
    Bitboard b = 0;
    return b;
}

constexpr Bitboard full_bb() {
    Bitboard b = 0;
    return ~b;
}

types::Square msb(Bitboard);
types::Square lsb(Bitboard);

} // namespace aim::bitboards
