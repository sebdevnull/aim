/**
 * @file types.h
 * @brief Fundamental types and enums
 *
 * @license GPLv3 (see LICENSE file)
 */

#pragma once

#include <concepts>
#include <cstddef>

namespace aim::types {

enum class PieceType {
    PAWN,
    KNIGHT,
    BISHOP,
    ROOK,
    QUEEN,
    KING,
    NO_PIECE_TYPE,
};
constexpr size_t kPieceTypeCount = 6;

enum class Color {
    WHITE,
    BLACK,
    NO_COLOR,
};
constexpr size_t kColorCount = 2;

enum class Piece {
    W_PAWN,
    W_KNIGHT,
    W_BISHOP,
    W_ROOK,
    W_QUEEN,
    W_KING,
    B_PAWN,
    B_KNIGHT,
    B_BISHOP,
    B_ROOK,
    B_QUEEN,
    B_KING,
    NO_PIECE,
};
constexpr size_t kPieceCount = 16;

enum class Rank {
    RANK_1,
    RANK_2,
    RANK_3,
    RANK_4,
    RANK_5,
    RANK_6,
    RANK_7,
    RANK_8,
    NO_RANK,
};
constexpr size_t kRankCount = 8;

enum class File {
    FILE_A,
    FILE_B,
    FILE_C,
    FILE_D,
    FILE_E,
    FILE_F,
    FILE_G,
    FILE_H,
    NO_FILE,
};
constexpr size_t kFileCount = 8;

enum class Square {
    // clang-format off
    A1, B1, C1, D1, E1, F1, G1, H1,
    A2, B2, C2, D2, E2, F2, G2, H2,
    A3, B3, C3, D3, E3, F3, G3, H3,
    A4, B4, C4, D4, E4, F4, G4, H4,
    A5, B5, C5, D5, E5, F5, G5, H5,
    A6, B6, C6, D6, E6, F6, G6, H6,
    A7, B7, C7, D7, E7, F7, G7, H7,
    A8, B8, C8, D8, E8, F8, G8, H8,
    NO_SQUARE
    // clang-format on
};
constexpr size_t kSquareCount = 64;

// Move codes as specified in move.h
enum class MoveCode {
    QUIET_MOVE,
    DOUBLE_PAWN_PUSH,
    KING_CASTLE,
    QUEEN_CASTLE,
    CAPTURE,
    EP_CAPTURE,
    KNIGHT_PROMO,
    BISHOP_PROMO,
    ROOK_PROMO,
    QUEEN_PROMO,
    KNIGHT_PROMO_CAPTURE,
    BISHOP_PROMO_CAPTURE,
    ROOK_PROMO_CAPTURE,
    QUEEN_PROMO_CAPTURE,
};

// -------- Operators definitions for enums --------
template <typename T>
concept ChessEnum =
    std::same_as<T, PieceType> || std::same_as<T, Color> || std::same_as<T, Piece> ||
    std::same_as<T, Rank> || std::same_as<T, File> || std::same_as<T, Square>;

// Base operators
template <ChessEnum T> [[nodiscard]] constexpr T operator+(T a, T b) {
    return static_cast<T>(static_cast<int>(a) + static_cast<int>(b));
}

template <ChessEnum T> [[nodiscard]] constexpr T operator-(T a, T b) {
    return static_cast<T>(static_cast<int>(a) - static_cast<int>(b));
}

template <ChessEnum T> [[nodiscard]] constexpr T operator-(T a) {
    return static_cast<T>(-static_cast<int>(a));
}

template <ChessEnum T> constexpr T& operator+=(T& a, T b) {
    return a = a + b;
}

template <ChessEnum T> constexpr T& operator-=(T& a, T b) {
    return a = a - b;
}

// Full operators for arithmetic with integers
template <ChessEnum T> [[nodiscard]] constexpr T operator*(int i, T d) {
    return static_cast<T>(i * static_cast<int>(d));
}

template <ChessEnum T> [[nodiscard]] constexpr T operator*(T d, int i) {
    return static_cast<T>(static_cast<int>(d) * i);
}

template <ChessEnum T> constexpr T& operator++(T& d) { // ++d
    return d = static_cast<T>(static_cast<int>(d) + 1);
}

template <ChessEnum T> constexpr T& operator--(T& d) { // --d
    return d = static_cast<T>(static_cast<int>(d) - 1);
}

template <ChessEnum T> constexpr T operator++(T& d, int) { // d++
    T old = d;
    d = static_cast<T>(static_cast<int>(d) + 1);
    return old;
}

template <ChessEnum T> constexpr T operator--(T& d, int) { // d--
    T old = d;
    d = static_cast<T>(static_cast<int>(d) - 1);
    return old;
}

template <ChessEnum T> [[nodiscard]] constexpr T operator/(T d, int i) {
    return static_cast<T>(static_cast<int>(d) / i);
}

template <ChessEnum T> [[nodiscard]] constexpr int operator/(T d1, T d2) {
    return static_cast<int>(d1) / static_cast<int>(d2);
}

template <ChessEnum T> constexpr T& operator*=(T& d, int i) {
    return d = static_cast<T>(static_cast<int>(d) * i);
}

template <ChessEnum T> constexpr T& operator/=(T& d, int i) {
    return d = static_cast<T>(static_cast<int>(d) / i);
}

// ----- Helper functions -----
inline Color piece_color(Piece p) {
    return Color(int(p) / kPieceTypeCount);
}

inline PieceType piece_type(Piece p) {
    auto idx = static_cast<size_t>(p);
    if (idx >= kPieceTypeCount * 2) {
        return PieceType::NO_PIECE_TYPE;
    }

    return static_cast<PieceType>(idx % kPieceTypeCount);
}

} // namespace aim::types
