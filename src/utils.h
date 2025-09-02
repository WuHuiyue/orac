#pragma once
    
#include <string>
#include <vector>
#include <sstream>

std::string& trim(std::string& str);

int split(const std::string& str, char seperator, std::vector<std::string>& tokens);

template<typename DelimiterType = std::string>
std::string toString(const int& value, const DelimiterType& innerDelimiter = ",", 
                     const DelimiterType& outerDelimiter = ";")
{
    return std::to_string(value);
}

template<typename DelimiterType = std::string>
std::string toString(const std::string& value, const DelimiterType& innerDelimiter = ",", 
                     const DelimiterType& outerDelimiter = ";")
{
    return value;
}

template<typename DelimiterType = std::string, typename A, typename B>
std::string toString(const std::pair<A, B>& pair, const DelimiterType& innerDelimeter = ",", 
                     const DelimiterType& outerDelimeter = ";")
{
    std::stringstream ss;
    ss << "( " << toString(pair.first) << innerDelimeter << toString(pair.second) << " )";
    return ss.str();
}

template<typename DelimiterType = std::string>
std::string toString(const std::pair<const int, int>& pair, const DelimiterType& innerDelimeter = ",", 
                     const DelimiterType& outerDelimeter = ";")
{
    std::stringstream ss;
    ss << "( " << pair.first << innerDelimeter << pair.second << " )";
    return ss.str();
}

template<typename T, typename DelimiterType = std::string>
std::string toString(const T& container, const DelimiterType& innerDelimeter = ",", 
                     const DelimiterType& outerDelimeter = ";")
{
    std::stringstream ss;
    for (auto it = container.begin(); it != container.end(); ++it) {
        if (std::next(it) != container.end()) {
            ss << "[ " << toString(*it, innerDelimeter, outerDelimeter) << " ]" << outerDelimeter;
        }
        else {
            ss << "[ " << toString(*it, innerDelimeter, outerDelimeter) << " ]";
        }  
    }
    return ss.str();
}