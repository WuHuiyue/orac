#include <iostream>

#include "spdlog/spdlog.h"

#include "puzzle.h"
#include "logger.h"

#include "test/test.h"

int main() {
    init_global_logger("logs/basic.log");

    std::string puzzleLetter = "A1";
    char puzzleFile[256];
    sprintf(puzzleFile, "./game/%c/%s.txt", puzzleLetter[0], puzzleLetter.c_str());
    SPDLOG_INFO("加载文件: {}", puzzleFile);

    Puzzle& puzzle = Puzzle::getInstance();
    puzzle.init(puzzleFile);
    puzzle.printStatus();

    Test test;
    test.run();



    return 0;
}