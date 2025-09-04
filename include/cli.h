/**
 * @file cli.h
 * @brief Command Line Interface
 *
 * @license GPLv3 (see LICENSE file)
 */

#pragma once

#include "types.h"

namespace aim::cli {

class CLI {
    // CBoard *_board;

public:
    // CLI(CBoard *board) : _board(board) { }

    void update(types::Color ct);
};

} // namespace aim::cli
