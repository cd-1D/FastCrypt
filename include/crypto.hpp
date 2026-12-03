#pragma once
#include <cstdint>
#include <vector>
#include <string>
struct cryptResult
{   
    bool success;
    std::vector<uint8_t> ciphertext;
} ;

cryptResult encrypt(std::vector<uint8_t> &buffer, const std::string &password);
cryptResult decrypt(std::vector<uint8_t> &buffer, const std::string &password);
