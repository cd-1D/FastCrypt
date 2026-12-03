#include "file_manager.hpp"
#include "crypto.hpp"
#include <iostream>
#include <fstream>
#include <ios>
void file_manager::encrFile(const std::string &directory, const std::string &password)
{
    // открываем расшифрованный файл
    std::ifstream file(directory, std::ios::binary | std::ios::ate);
    if (file.is_open())
    {
        sizeFile = file.tellg();
        file.seekg(0);
        std::vector<uint8_t> buffer(sizeFile);

        file.read(reinterpret_cast<char *>(buffer.data()), sizeFile); // заливаем данныев буфер

        cryptResult CR = encrypt(buffer, password);
        buffer.clear();

        if (CR.successFile == 0)
        {
            std::cerr << "File error!\n";
            return;
        }
        if (CR.successKey == 0)
        {
            std::cerr << "Key error!\n";
            return;
        }
        else
        {
            std::cout << "success!\n";
        }
        // открываем файл для записи зашифрованных данных
        std::ofstream fileEncr(directory, std::ios::binary);
        if (fileEncr.is_open())
        {
            fileEncr.write(reinterpret_cast<const char *>(CR.data.data()),
                           CR.data.size());
        }
        else
        {
            std::cerr << "failed to create file.\n";
            return;
        }
    }
    else
    {
        std::cerr << "failed to open file.\n";
        return;
    }
}
void file_manager::decrFile(const std::string &directory, const std::string &password)
{
    // открываем зашифрованный файл
    std::ifstream file(directory, std::ios::binary | std::ios::ate);
    if (file.is_open())
    {
        sizeFile = file.tellg();
        file.seekg(0);
        if (sizeFile <= 56)
        {
            std::cerr << "File read error\n";
            return;
        }
        std::vector<uint8_t> buffer(sizeFile);

        file.read(reinterpret_cast<char *>(buffer.data()), sizeFile); // заливаем данные в буфер

        cryptResult CR = decrypt(buffer, password);
        buffer.clear();

        if (CR.successFile == 0)
        {
            std::cerr << "File error!\n";
            return;
        }
        if (CR.successKey == 0)
        {
            std::cerr << "Key error!\n";
            return;
        }
        else
        {
            std::cout << "success!\n";
        }
        // открываем файл для записи расшифрованных данных
        std::ofstream fileDecr(directory, std::ios::binary);
        if (fileDecr.is_open())
        {
            fileDecr.write(reinterpret_cast<char *>(CR.data.data()),
                           CR.data.size());
        }
        else
        {
            std::cerr << "failed to create file.\n";
            return;
        }
    }
    else
    {
        std::cerr << "failed to open file.\n";
        return;
    }
}