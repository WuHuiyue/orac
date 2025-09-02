#include <fstream>
#include <sstream>
#include <iostream>

#include "puzzle.h"
#include "utils.h"
#include "logger.h"
#include "chess.h"

Puzzle& Puzzle::getInstance() {
    static Puzzle instance;
    return instance;
}

int Puzzle::init(const std::string &file_path) {
    std::ifstream fin(file_path);
    if (!fin.is_open()) {
        SPDLOG_ERROR("无法打开文件: {}", file_path);
        return -1;
    }

    std::unordered_map<std::string, std::string> keyMap;
    std::string line;
    while (std::getline(fin, line)) {
        size_t separatorPos = line.find(':');
        if (separatorPos != std::string::npos) {
            std::string key = line.substr(0, separatorPos);
            std::string value = line.substr(separatorPos + 1);
            trim(key);
            trim(value);
            keyMap[key] = value;
        }
    }

    for (auto &[key, value] : keyMap) {
        SPDLOG_INFO("get key=>value: {} => {}", key, value);

        if (key == "aimChessCount") {
            aimChessCount = std::stoi(value);
        }
        else if (key == "beginDistribute") {
            std::vector<std::string> temp;
            split(value, ';', temp);
            beginDistribute.clear();
            for (const auto& val : temp) {
                std::vector<std::string> temp2;
                split(val, ',', temp2);
                if (temp2.size() % 2 != 0) {
                    std::cerr << "beginDistribute parse error!" << std::endl;
                    return -2;
                }
                
                std::vector<Position> positions;
                for (int i = 0; i < temp2.size(); i += 2) {
                    Position p(std::stoi(trim(temp2[i])), std::stoi(trim(temp2[i + 1])));
                    positions.emplace_back(p);
                }
                beginDistribute.emplace_back(Chess(positions.size(), positions));
            }
        } else if (key == "endDistribute") {
            std::vector<std::string> temp;
            split(value, ';', temp);
            endDistribute.clear();
            for (const auto& val : temp) {
                std::vector<std::string> temp2;
                split(val, ',', temp2);
                if (temp2.size() % 2 != 0) {
                    std::cerr << "endDistribute parse error!" << std::endl;
                    return -2;
                }

                std::vector<Position> positions;
                for (int i = 0; i < temp2.size(); i += 2) {
                    Position p(std::stoi(trim(temp2[i])), std::stoi(trim(temp2[i + 1])));
                    positions.emplace_back(p);
                }
                endDistribute.emplace_back(Chess(positions.size(), positions));
            }
        } else if (key == "rowBlocks") {
            std::vector<std::string> temp;
            split(value, ';', temp);
            rowBlocks.clear();
            for (const auto& val : temp) {
                std::vector<std::string> temp2;
                split(val, ',', temp2);
                // std::cout << "val: " << val << " temp2: " << toString(temp2) << std::endl;
                if (temp2.size() % 2 != 0) {
                    std::cerr << "rowBlocks format error!" << std::endl;
                    return -4;
                }

                std::unordered_map<int, int> rowBound;
                for (int i = 0; i < temp2.size(); i += 2) {
                    int pos = std::stoi(trim(temp2[i]));
                    int type = std::stoi(trim(temp2[i + 1]));
                    rowBound[pos] = type;
                }
                rowBlocks.emplace_back(rowBound);
            }
        } else if (key == "colBlocks") {
            std::vector<std::string> temp;
            split(value, ';', temp);
            colBlocks.clear();
            for (const auto& val : temp) {
                std::vector<std::string> temp2;
                split(val, ',', temp2);
                // std::cout << "val: " << val << " temp2: " << toString(temp2) << std::endl;
                if (temp2.size() % 2 != 0) {
                    std::cerr << "colBlocks format error!" << std::endl;
                    return -4;
                }

                std::unordered_map<int, int> colBound;
                for (int i = 0; i < temp2.size(); i += 2) {
                    int pos = std::stoi(trim(temp2[i]));
                    int type = std::stoi(trim(temp2[i + 1]));
                    colBound[pos] = type;
                }
                colBlocks.emplace_back(colBound);
            }
        }
    }


    fin.close();
    return 0;
}

void Puzzle::printStatus() const {
    SPDLOG_INFO("目标棋子数量: {}", aimChessCount);

    SPDLOG_INFO("起始棋子分布: ");
    for (const auto &chess : beginDistribute) {
        SPDLOG_INFO("{}", toString(chess));
    }

    SPDLOG_INFO("目标棋子分布: ");
    for (const auto &chess : endDistribute) {
        SPDLOG_INFO("{}", toString(chess));
    }

    SPDLOG_INFO("行阻挡信息:");
    for (size_t i = 0; i < rowBlocks.size(); ++i) {
        std::string blockStr = "";
        for (const auto &block : rowBlocks[i]) {
            blockStr += toString(block);
            blockStr += ", ";
        }
        SPDLOG_INFO("行 {}: {}", i, blockStr);
    }

    SPDLOG_INFO("列阻挡信息:");
    for (size_t i = 0; i < colBlocks.size(); ++i) {
        std::string blockStr = "";
        for (const auto &block : colBlocks[i]) {
            blockStr += toString(block);
            blockStr += ", ";
        }
        SPDLOG_INFO("列 {}: {}", i, blockStr);
    }
}

const int& Puzzle::getAimChessCount() const {
    return aimChessCount;
}

const std::vector<Chess>& Puzzle::getBeginDistribute() const {
    return beginDistribute;
}

const std::vector<Chess>& Puzzle::getEndDistribute() const {
    return endDistribute;
}

const std::vector<std::unordered_map<int, int>>& Puzzle::getRowBlocks() const {
    return rowBlocks;
}

const std::vector<std::unordered_map<int, int>>& Puzzle::getColBlocks() const {
    return colBlocks;
}
