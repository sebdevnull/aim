/**
 * @file lookuptable.cpp
 * @brief Lookup tables for bitboard masks
 *
 * @license GPLv3 (see LICENSE file)
 */

#include "lookuptable.h"

#include "bitboard.h"

namespace aim::lookup {

void LookupTable::init() {
    bitboards::Bitboard base_maskrank = 0xFF;
    bitboards::Bitboard base_maskfile = 0x101010101010101;

    for (int i = 0; i < 8; i++) {
        this->_mask_rank.at(i) = base_maskrank << 8 * i;
        this->_mask_file.at(i) = base_maskfile << i;

        this->_clear_rank.at(i) = ~(this->_mask_rank.at(i));
        this->_clear_file.at(i) = ~(this->_mask_file.at(i));
    }
}

} // namespace aim::lookup