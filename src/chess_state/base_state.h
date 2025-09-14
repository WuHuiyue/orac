#pragma once

#include <vector>
#include "concurrent_flat_map.hpp"
#include "concurrent_flat_set.hpp"

#include "chess.h"

// 定义棋盘状态的基类
// 棋盘状态不变的在于棋子的分布本身；还需要记录该状态的来源信息
// 棋盘状态需要比较，需要定义=和哈希
// 而具体的行列分布，可以通过map/set 或者 位运算实现
class BaseState {
public:
    BaseState() : hash_num(0) {}

    BaseState(BaseState&& rhs) noexcept :
        chesses(std::move(rhs.chesses)),
        moveSteps(std::move(rhs.moveSteps)),
        hash_num(rhs.hash_num)
    { }

    virtual ~BaseState() = default;

    // 棋盘状态比较，这里为了语义和容器支持(如std::set)保留const特性
    bool operator==(const BaseState& rhs) const {
        return this->getHash() == rhs.getHash();
    }

    // 获取棋盘状态的哈希值
    size_t getHash() const;

public:
    // 棋子分布
    std::vector<Chess> chesses;

    // 棋盘状态的来源信息
    std::vector<std::vector<pii>> moveSteps;

    // 棋盘状态的哈希值
    mutable size_t hash_num;
};

struct StateHash {
    size_t operator()(const BaseState& state) const {
        return state.getHash();
    }
};

struct StateEqual {
    bool operator()(const BaseState& lhs, const BaseState& rhs) const {
        return lhs.chesses == rhs.chesses;
    }
};

typedef boost::unordered::concurrent_flat_set<BaseState, StateHash, StateEqual> ConcurrentStateSet;
