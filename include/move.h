/**
 * @file move.h
 * @brief Move representation and utilities
 *
 * @license GPLv3 (see LICENSE file)
 */

#pragma once

#include "types.h"

namespace aim::move {

/* Moves are encoded in a 16 bit integer.

    Bits 0-5:   Encode origin square
    Bits 6-11:  Encode destination square
    Bits 12-15: Flags for special moves such as castling, capture, ep, etc.

    Flags structure:

        Bits 0-1: Special bits (castling, ep, etc)
        Bit 2:    Capture
        Bit 3:    Promotion

    For more insight in flags codes see MoveFlags in types.h.

*/
class Move {

    unsigned int move;

    enum MoveFlag : unsigned int {
        SPECIAL_FLAG = 0x3 << 12,
        CAPTURE_FLAG = 0x4 << 12,
        PROMOTION_FLAG = 0x8 << 12
    };

public:
    Move(types::Square from, types::Square to, unsigned int flags) {
        move = ((flags & 0xf) << 12) | ((to & 0x3f) << 6) | (from & 0x3f);
    }

    types::Square get_from() { return types::Square(move & 0x3f); }
    types::Square get_to() { return types::Square(move & (0x3f << 6)); }
    unsigned int get_flags() { return move & (0xf << 12); }

    void set_from(types::Square from) {
        move &= ~0x3f;
        move |= from & 0x3f;
    }
    void set_to(types::Square to) {
        move &= ~(0x3f << 6);
        move |= to & (0x3f << 6);
    }
    void set_flags(unsigned int flags) {
        move &= ~(0xf << 12);
        move |= flags & (0xf << 12);
    }

    bool is_capture() { return (move & CAPTURE_FLAG) != 0; }
    bool is_promotion() { return (move & PROMOTION_FLAG) != 0; }
};

} // namespace aim::move