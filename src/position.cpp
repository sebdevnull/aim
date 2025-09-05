/**
 * @file position.cpp
 * @brief Chess position representation
 *
 * @license GPLv3 (see LICENSE file)
 */

#include "position.h"

#include <iostream>
#include <sstream>

#include "types.h"
#include "utils.h"

namespace aim::position {

using namespace aim::types;
using namespace aim::bitboards;
using namespace aim::utils;

/*

Sets the position in the given FEN. The FEN notation is as follows, being each
field separated by an ASCII space character:

1: Piece placement data

The first field represents the placement of the pieces on the board.  The board
contents are specified starting with the eighth rank and ending with the first
rank.  For each rank, the squares are specified from file a to file h.  White
pieces are identified by uppercase SAN piece letters ("PNBRQK") and black
pieces are identified by lowercase SAN piece letters ("pnbrqk").  Empty squares
are represented by the digits one through eight; the digit used represents the
count of contiguous empty squares along a rank.  A solidus character "/" is
used to separate data of adjacent ranks.


2: Active color

The second field represents the active color.  A lower case "w" is used if
White is to move; a lower case "b" is used if Black is the active player.


3: Castling availability

The third field represents castling availability.  This indicates potential
future castling that may of may not be possible at the moment due to blocking
pieces or enemy attacks.  If there is no castling availability for either side,
the single character symbol "-" is used.  Otherwise, a combination of from one
to four characters are present.  If White has kingside castling availability,
the uppercase letter "K" appears.  If White has queenside castling
availability, the uppercase letter "Q" appears.  If Black has kingside castling
availability, the lowercase letter "k" appears.  If Black has queenside
castling availability, then the lowercase letter "q" appears.  Those letters
which appear will be ordered first uppercase before lowercase and second
kingside before queenside.  There is no white space between the letters.


4: En passant target square

The fourth field is the en passant target square.  If there is no en passant
target square then the single character symbol "-" appears.  If there is an en
passant target square then is represented by a lowercase file character
immediately followed by a rank digit.  Obviously, the rank digit will be "3"
following a white pawn double advance (Black is the active color) or else be
the digit "6" after a black pawn double advance (White being the active color).

An en passant target square is given if and only if the last move was a pawn
advance of two squares.  Therefore, an en passant target square field may have
a square name even if there is no pawn of the opposing side that may
immediately execute the en passant capture.


5: Halfmove clock

The fifth field is a nonnegative integer representing the halfmove clock.  This
number is the count of halfmoves (or ply) since the last pawn advance or
capturing move.  This value is used for the fifty move draw rule.


6: Fullmove number

The sixth and last field is a positive integer that gives the fullmove number.
This will have the value "1" for the first move of a game for both White and
Black.  It is incremented by one immediately after each move by Black.

*/

void Position::set(const std::string& fen) {
    reset();

    char token{};
    Square sq = Square::A8;
    Bitboard sq_bb{};
    Piece p{};
    PieceType pt{};
    Color pc{};

    std::istringstream iss(fen);
    iss >> std::noskipws;

    // TODO: check boundaries for enum arithmetic
    // 1 - Piece placement data
    while ((iss >> token) && isspace(token) == 0) {
        if (isdigit(token) != 0) {
            sq += Square(token - '0');
        } else if (token == '/') {
            sq -= Square(kFileCount * 2);
        } else {
            sq_bb = mask_square(sq);
            p = char_to_piece(token);
            pt = piece_type(p);
            pc = piece_color(p);

            if (p != Piece::NO_PIECE && pt != PieceType::NO_PIECE_TYPE && pc != Color::NO_COLOR) {
                byTypeBB.at(static_cast<size_t>(pt)) |= sq_bb;
                byColorBB.at(static_cast<size_t>(pc)) |= sq_bb;
                pieces.at(static_cast<size_t>(sq)) = p;
            }

            sq++;
        }
    }
}

void Position::print() {
    size_t sq_idx = 0;
    char sq = ' ';
    Piece piece{};

    std::cout << " -------------------------------" << "\n";

    for (int rank = 8 - 1; rank >= 0; rank--) {
        for (int file = 0; file < 8; file++) {

            sq_idx = file + rank * 8;
            piece = pieces.at(sq_idx);
            //			std::cout << piece << std::endl;

            switch (piece) {
            case Piece::W_PAWN:
                sq = 'P';
                break;
            case Piece::B_PAWN:
                sq = 'p';
                break;
            case Piece::W_KNIGHT:
                sq = 'N';
                break;
            case Piece::B_KNIGHT:
                sq = 'n';
                break;
            case Piece::W_BISHOP:
                sq = 'B';
                break;
            case Piece::B_BISHOP:
                sq = 'b';
                break;
            case Piece::W_ROOK:
                sq = 'R';
                break;
            case Piece::B_ROOK:
                sq = 'r';
                break;
            case Piece::W_QUEEN:
                sq = 'Q';
                break;
            case Piece::B_QUEEN:
                sq = 'q';
                break;
            case Piece::W_KING:
                sq = 'K';
                break;
            case Piece::B_KING:
                sq = 'k';
                break;
            default:
                sq = ' ';
                break;
            }

            std::cout << "| " << sq << " ";
        }

        std::cout << "|" << "\n";
        std::cout << " -------------------------------" << "\n";
    }
    std::cout << "\n";
}

void Position::reset() {
    byTypeBB.fill(0);
    byColorBB.fill(0);
    pieces.fill(Piece::NO_PIECE);
}

} // namespace aim::position