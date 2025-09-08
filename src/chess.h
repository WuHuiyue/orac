#pragma once

#include <string>
#include <vector>

#include "logger.h"
#include "utils.h"

typedef std::pair<int, int> Position;
typedef std::pair<int, int> pii;

class Chess {
public:
    std::vector<Position> positions;
    int count;

    bool operator==(const Chess& rhs) const {
        return positions == rhs.positions;
    }

    Chess(int _count, std::vector<Position> _positions) noexcept : count(_count), positions(_positions) {}

    Chess(const Chess& rhs) noexcept :
            count(rhs.count), positions(rhs.positions)
    { }
};

template<typename DelimiterType = std::string>
std::string toString(const Chess& chess, const DelimiterType& innerDelimiter = ",", 
                     const DelimiterType& outerDelimiter = ";")
{
    std::stringstream ss;
    ss << "Chess: { count: " << toString(chess.count) 
        << " positions: " << toString(chess.positions, innerDelimiter, outerDelimiter) << " }";
    return ss.str();
}
