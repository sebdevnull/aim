/**
 * @file lookuptable.h
 * @brief Lookup tables for bitboard masks
 *
 * @license GPLv3 (see LICENSE file)
 */

#pragma once

#include "bitboard.h"

namespace aim::lookup {

class LookupTable {
    bitboards::Bitboard _mask_file[8];
    bitboards::Bitboard _mask_rank[8];
    bitboards::Bitboard _clear_file[8];
    bitboards::Bitboard _clear_rank[8];

public:
    LookupTable();

    bitboards::Bitboard mask_file(int file) { return _mask_file[file]; }
    bitboards::Bitboard mask_rank(int rank) { return _mask_rank[rank]; }
    bitboards::Bitboard clear_file(int file) { return _clear_file[file]; }
    bitboards::Bitboard clear_rank(int rank) { return _clear_rank[rank]; }

private:
    void init();
};

} // namespace aim::lookup