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

// void init();

const Bitboard maskRank(types::Rank);
const Bitboard maskFile(types::File);
const Bitboard clearRank(types::Rank);
const Bitboard clearFile(types::File);
const Bitboard maskSquare(types::Square);
const Bitboard clearSquare(types::Square);

inline const Bitboard emptyBB() {
    Bitboard b = 0;
    return b;
}

inline const Bitboard fullBB() {
    Bitboard b = 0;
    return ~b;
}

types::Square MSB(Bitboard);
types::Square LSB(Bitboard);

} // namespace aim::bitboards
