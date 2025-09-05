/**
 * @file main.cpp
 * @brief Main entry point
 *
 * @license GPLv3 (see LICENSE file)
 */

#include <cstdlib>
#include <string>

#include "position.h"
#include "uci.h"

using namespace aim;

int main() {
    // Bitboards::init();

    // CBoard board;
    // CLI cli(&board);

    /*
    while (1) {
        if (turn == human) {
        }
        else {
        }
    }
    */

    // cli.update(white);

    position::Position pos;
    pos.set(uci::kStartingFEN);
    pos.print();
    pos.set("rnbqkbnr/pppppppp/8/8/4P3/8/PPPP1PPP/RNBQKBNR b KQkq - 0 1");
    pos.print();

    return EXIT_SUCCESS;
}