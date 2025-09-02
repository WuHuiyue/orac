#include "chess_state/base_state.h"
#include "puzzle.h"

size_t BaseState::getHash() const {
    // 如果已经计算过哈希值，直接返回
    if (hash_num != 0) {
        return hash_num;
    }

    // 计算哈希值，这里需要区分是否目标棋子
    const int aimChessCount = Puzzle::getInstance().getAimChessCount();

    for (int i = 0; i < chesses.size(); ++i) {
        const Chess& chess = chesses[i];
        
        // 参与哈希值的计算：目标棋子-棋子索引+每个位置的横纵坐标；非目标棋子-每个位置的横纵坐标
        int chess_identify = (i < aimChessCount ? (i + 1) : 0);
        for (const auto& pos : chess.positions) {
            chess_identify = (chess_identify << 8) | (pos.first << 4) | pos.second;
        }
        hash_num ^= chess_identify;
    }
    return hash_num;
}