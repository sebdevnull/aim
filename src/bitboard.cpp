/**
 * @file bitboard.cpp
 * @brief Bitboard utilities implementation
 *
 * @license GPLv3 (see LICENSE file)
 */

#include "bitboard.h"

#include <array>
#include <cstddef>

#include "types.h"

namespace aim::bitboards {

using namespace aim::types;

namespace {

// --- Rank masks ---
template <std::size_t... I> consteval auto make_rank_bb(std::index_sequence<I...> /*indices*/) {
    return std::array<Bitboard, kRankCount>{(0xFFULL << (8 * I))...};
}
inline constexpr auto kRankBB = make_rank_bb(std::make_index_sequence<kRankCount>{});

// --- File masks ---
template <std::size_t... I> consteval auto make_file_bb(std::index_sequence<I...> /*indices*/) {
    return std::array<Bitboard, kFileCount>{(0x0101010101010101ULL << I)...};
}
inline constexpr auto kFileBB = make_file_bb(std::make_index_sequence<kFileCount>{});

// --- Square masks ---
template <std::size_t... I> consteval auto make_square_bb(std::index_sequence<I...> /*indices*/) {
    return std::array<Bitboard, kSquareCount>{(1ULL << I)...};
}
inline constexpr auto kSquareBB = make_square_bb(std::make_index_sequence<kSquareCount>{});
} // namespace

Bitboard mask_rank(Rank r) {
    return r >= Rank::RANK_1 && r <= Rank::RANK_8 ? kRankBB.at(static_cast<size_t>(r)) : empty_bb();
}

Bitboard mask_file(File f) {
    return f >= File::FILE_A && f <= File::FILE_H ? kFileBB.at(static_cast<size_t>(f)) : empty_bb();
}

Bitboard clear_rank(Rank r) {
    return r >= Rank::RANK_1 && r <= Rank::RANK_8 ? ~kRankBB.at(static_cast<size_t>(r)) : full_bb();
}

Bitboard clear_file(File f) {
    return f >= File::FILE_A && f <= File::FILE_H ? ~kFileBB.at(static_cast<size_t>(f)) : full_bb();
}

Bitboard mask_square(Square sq) {
    return sq >= Square::A1 && sq <= Square::H8 ? kSquareBB.at(static_cast<size_t>(sq))
                                                : empty_bb();
}

Bitboard clear_square(Square sq) {
    return sq >= Square::A1 && sq <= Square::H8 ? ~kSquareBB.at(static_cast<size_t>(sq))
                                                : full_bb();
}

} // namespace aim::bitboards