#pragma once

#include <string>
#include <vector>
#include <unordered_map>

#include "chess.h"

// 描述问题的类
class Puzzle {
public:
    // 获取全局静态类
    static Puzzle& getInstance();

    // 根据文件初始化
    int init(const std::string &file_path);

    // 打印当前状态
    void printStatus() const;

    const int& getAimChessCount() const;

    const std::vector<Chess>& getBeginDistribute() const;
    const std::vector<Chess>& getEndDistribute() const;

    const std::vector<std::unordered_map<int, int>>& getRowBlocks() const;
    const std::vector<std::unordered_map<int, int>>& getColBlocks() const;

private:
    // 目标棋子数量
    int aimChessCount;

    // 起始的棋子分布, 形如 {x1, y1, ..., xn, yn, xa, ya, xb, yb, ... }
    std::vector<Chess> beginDistribute;

    // 目标的棋子分布，形如 {x1, y1, ..., xn, yn}
    std::vector<Chess> endDistribute;

    // 每一行每一列的边界、阻挡等已经存在的块，及类型
    // 类型: 0->阻挡
    std::vector<std::unordered_map<int, int>> rowBlocks;
    std::vector<std::unordered_map<int, int>> colBlocks;

    // 是否已进行初始化
    bool initialized = false;

    // 私有默认构造函数
    Puzzle() = default;
};