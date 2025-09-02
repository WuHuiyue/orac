

#include "puzzle_solution.h"

PuzzleSolution::PuzzleSolution(const Puzzle& puzzle) {
    // 根据 Puzzle 对象进行初始化
    // 主要是初始化起始和最终状态，并为双向BFS做准备

    // 获取棋子数
    const int& aimChessCount = puzzle.getAimChessCount();

    // 获取起始和最终状态
    const auto& beginState = puzzle.getBeginDistribute();
    const auto& endState = puzzle.getEndDistribute();

    // 获取行和列的阻挡信息
    const auto& rowBlocks = puzzle.getRowBlocks();
    const auto& colBlocks = puzzle.getColBlocks();

    

}
