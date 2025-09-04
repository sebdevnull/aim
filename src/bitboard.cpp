/**
 * @file bitboard.cpp
 * @brief Bitboard utilities implementation
 *
 * @license GPLv3 (see LICENSE file)
 */

#include "bitboard.h"

#include <array>

namespace aim::bitboards {

using namespace aim::types;

namespace {

// --- Rank masks ---
template <std::size_t... I> consteval auto make_rank_bb(std::index_sequence<I...> /*indices*/) {
    return std::array<Bitboard, RANK_NUM>{(0xFFULL << (8 * I))...};
}
inline constexpr auto kRankBB = make_rank_bb(std::make_index_sequence<RANK_NUM>{});

// --- File masks ---
template <std::size_t... I> consteval auto make_file_bb(std::index_sequence<I...> /*indices*/) {
    return std::array<Bitboard, FILE_NUM>{(0x0101010101010101ULL << I)...};
}
inline constexpr auto kFileBB = make_file_bb(std::make_index_sequence<FILE_NUM>{});

// --- Square masks ---
template <std::size_t... I> consteval auto make_square_bb(std::index_sequence<I...> /*indices*/) {
    return std::array<Bitboard, SQUARE_NUM>{(1ULL << I)...};
}
inline constexpr auto kSquareBB = make_square_bb(std::make_index_sequence<SQUARE_NUM>{});
} // namespace

const Bitboard maskRank(Rank r) {
    return r >= RANK_1 && r <= RANK_8 ? kRankBB[r] : emptyBB();
}

const Bitboard maskFile(File f) {
    return f >= FILE_A && f <= FILE_H ? kFileBB[f] : emptyBB();
}

const Bitboard clearRank(Rank r) {
    return r >= RANK_1 && r <= RANK_8 ? ~kRankBB[r] : fullBB();
}

const Bitboard clearFile(File f) {
    return f >= FILE_A && f <= FILE_H ? ~kFileBB[f] : fullBB();
}

const Bitboard maskSquare(Square sq) {
    return sq >= A1 && sq <= H8 ? kSquareBB[sq] : emptyBB();
}

const Bitboard clearSquare(Square sq) {
    return sq >= A1 && sq <= H8 ? ~kSquareBB[sq] : fullBB();
}

} // namespace aim::bitboards