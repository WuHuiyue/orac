#pragma once

#include <set>
#include <map>

#include "base_state.h"

// 每行每列的棋子或物体分布，以set 或 map等有序容器形式记录
class SetState : public BaseState {
public:
    // 每行每列的棋子或物体分布，以set形式记录
    std::vector<std::map<int, int>> rowSets;
    std::vector<std::map<int, int>> colSets;
};