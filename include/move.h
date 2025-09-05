/**
 * @file move.h
 * @brief Move representation and utilities
 *
 * @license GPLv3 (see LICENSE file)
 */

#pragma once

#include <cstdint>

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

using move_t = uint16_t;
using flag_t = uint8_t;

class Move {

public:
    Move(types::Square from, types::Square to, flag_t flags) : move(calc_move(from, to, flags)) {}

    [[nodiscard]] types::Square get_from() const { return types::Square(move & 0x3f); }
    [[nodiscard]] types::Square get_to() const { return types::Square(move & (0x3f << 6)); }
    [[nodiscard]] flag_t get_flags() const { return move & (0xf << 12); }

    void set_from(types::Square from) {
        move &= ~0x3f;
        move |= static_cast<uint8_t>(from) & 0x3f;
    }
    void set_to(types::Square to) {
        move &= ~(0x3f << 6);
        move |= static_cast<uint8_t>(to) & (0x3f << 6);
    }
    void set_flags(flag_t flags) {
        move &= ~(0xf << 12);
        move |= flags & (0xf << 12);
    }

    [[nodiscard]] bool is_capture() const { return (move & CAPTURE_FLAG) != 0; }
    [[nodiscard]] bool is_promotion() const { return (move & PROMOTION_FLAG) != 0; }

private:
    move_t move;

    enum MoveFlag {
        SPECIAL_FLAG = 0x3 << 12,
        CAPTURE_FLAG = 0x4 << 12,
        PROMOTION_FLAG = 0x8 << 12
    };

    constexpr move_t calc_move(types::Square from, types::Square to, unsigned int flags) {
        return ((flags & 0xf) << 12) | ((static_cast<uint8_t>(to) & 0x3f) << 6) |
               (static_cast<uint8_t>(from) & 0x3f);
    }
};

} // namespace aim::move