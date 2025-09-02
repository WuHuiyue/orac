#pragma once

#include "puzzle.h"

class PuzzleSolution {
public:
    PuzzleSolution(const Puzzle& puzzle);

private:
    std::vector<std::string> wordList;
};