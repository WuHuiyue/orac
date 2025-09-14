

#include "puzzle_solution.h"
#include "base_state.h"
#include "set_state.h"

PuzzleSolution::PuzzleSolution(const Puzzle& _puzzle) : puzzle(_puzzle) {

}

void PuzzleSolution::solve() {
    // 解决问题的方法

    // 1. 根据 Puzzle 对象进行初始化
    // 主要是初始化起始和最终状态，并为双向BFS做准备

    // 在这里定义具体地state实现方式
    typedef BaseState base_state_t;
    typedef SetState state_t;

    // 获取棋子数
    const int& aimChessCount = puzzle.getAimChessCount();

    // 获取起始和最终状态
    const auto& beginState = puzzle.getBeginDistribute();
    const auto& endState = puzzle.getEndDistribute();

    // 获取行和列的阻挡信息
    const auto& rowBlocks = puzzle.getRowBlocks();
    const auto& colBlocks = puzzle.getColBlocks();

    // 初始化起始和最终状态
    base_state_t beginStateObj, endStateObj;
    ConcurrentStateSet forwardVisited, backwardVisited;

    // std::queue<std::string> forwardQueue, backwardQueue;

    // forwardQueue.push(beginState);
    // backwardQueue.push(endState);
    // forwardVisited.insert(beginState);
    // backwardVisited.insert(endState);

    // 2. 初始化双向BFS所需的数据结构
    // 主要是前向和后向的队列，以及访问标记
}
