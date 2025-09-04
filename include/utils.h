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

types::Piece charToPiece(char p);
char pieceToChar(types::Piece p);

void printBB(bitboards::Bitboard b);

} // namespace aim::utils
