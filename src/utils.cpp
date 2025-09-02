#include "utils.h"

#include <algorithm>
#include <sstream>
#include <vector>

std::string& trim(std::string& str) {
    str.erase(str.begin(), std::find_if(str.begin(), str.end(), [](unsigned char ch) {
        return !std::isspace(ch);
    }));
    str.erase(std::find_if(str.rbegin(), str.rend(), [](unsigned char ch) {
        return !std::isspace(ch);
    }).base(), str.end());
    return str;
}

int split(const std::string& str, char delimeter, std::vector<std::string>& tokens) {
    std::string token;
    std::stringstream tokenStream(str);

    while (std::getline(tokenStream, token, delimeter)) {
        tokens.emplace_back(token);
    }
    return 0;
}