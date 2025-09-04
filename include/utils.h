/**
 * @file utils.h
 * @brief Utility functions
 *
 * @license GPLv3 (see LICENSE file)
 */

#pragma once

#include "bitboard.h"
#include "types.h"

namespace aim::utils {

types::Piece char_to_piece(char p);
char piece_to_char(types::Piece p);

void print_bb(bitboards::Bitboard b);

} // namespace aim::utils
