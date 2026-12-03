#pragma once
#include <cstdint>
#include <vector>
#include <string>
struct cryptResult
{   
    bool successFile = true;
    bool successKey = true;
    std::vector<uint8_t> data;
} ;

cryptResult encrypt(std::vector<uint8_t> &buffer, const std::string &password);
cryptResult decrypt(std::vector<uint8_t> &buffer, const std::string &password);
