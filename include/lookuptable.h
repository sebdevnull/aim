/**
 * @file lookuptable.h
 * @brief Lookup tables for bitboard masks
 *
 * @license GPLv3 (see LICENSE file)
 */

#pragma once

#include <array>

#include "bitboard.h"

namespace aim::lookup {

class LookupTable {

public:
    LookupTable() { this->init(); }

    bitboards::Bitboard mask_file(int file) { return _mask_file.at(file); }
    bitboards::Bitboard mask_rank(int rank) { return _mask_rank.at(rank); }
    bitboards::Bitboard clear_file(int file) { return _clear_file.at(file); }
    bitboards::Bitboard clear_rank(int rank) { return _clear_rank.at(rank); }

private:
    std::array<bitboards::Bitboard, 8> _mask_file{};
    std::array<bitboards::Bitboard, 8> _mask_rank{};
    std::array<bitboards::Bitboard, 8> _clear_file{};
    std::array<bitboards::Bitboard, 8> _clear_rank{};

    void init();
};

} // namespace aim::lookup