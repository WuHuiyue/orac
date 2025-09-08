#pragma once

#include "puzzle.h"

class PuzzleSolution {
public:
    PuzzleSolution(const Puzzle& puzzle);

    void solve();

private:
    const Puzzle& puzzle;
};