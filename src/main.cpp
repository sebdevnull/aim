/**
 * @file main.cpp
 * @brief Main entry point
 *
 * @license GPLv3 (see LICENSE file)
 */

#include <cstdlib>
#include <sstream>
#include <string>

#include "cli.h"
#include "position.h"
#include "types.h"
#include "uci.h"
#include "utils.h"

using namespace aim;

enum Turn { human, computer };

int main() {
    types::Color human_color = types::WHITE;
    types::Color computer_color = static_cast<types::Color>(!human_color);
    Turn turn = human_color == types::WHITE ? human : computer;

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