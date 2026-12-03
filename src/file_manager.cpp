#include "file_manager.hpp"
#include "crypto.hpp"
#include <iostream>
#include <fstream>
#include <ios>
void file_manager::encrFile(std::string directory, const std::string &password)
{
    // открываем расшифрованный файл
    std::ifstream file(directory, std::ios::binary | std::ios::ate);
    if (file.is_open())
    {
        sizeFile = file.tellg();
        file.seekg(0);
        std::cout << "size file: " << sizeFile << "\n";
        std::vector<uint8_t> buffer(sizeFile);

        file.read(reinterpret_cast<char *>(buffer.data()), sizeFile); // заливаем данныев буфер
        cryptResult CR = encrypt(buffer, password);
        if (CR.success == 0)
        {
            std::cerr << "error!\n";
            return;
        }
        else
        {
            std::cout << "saccess!\n";
        }
        // открываем файл для записи зашифрованных данных
        std::ofstream fileEncr(directory, std::ios::binary);
        if (fileEncr.is_open())
        {
            fileEncr.write(reinterpret_cast<const char *>(CR.ciphertext.data()),
                           CR.ciphertext.size());
        }
        else
        {
            std::cerr << "failed to open file.\n";
        }
    }
    else
    {
        std::cerr << "failed to open file.\n";
    }
}
void file_manager::decrFile(std::string directory, const std::string &password)
{
    // открываем зашифрованный файл
    std::ifstream file(directory, std::ios::binary | std::ios::ate);
    if (file.is_open())
    {
        sizeFile = file.tellg();
        file.seekg(0);
        std::cout << "size file: " << sizeFile << "\n";
        std::vector<uint8_t> buffer(sizeFile);

        file.read(reinterpret_cast<char *>(buffer.data()), sizeFile); // заливаем данные в буфер

        std::ofstream fileDecr(directory, std::ios::binary);
        cryptResult CR = decrypt(buffer, password);
        // открываем файл для записи расшифрованных данных
        if (fileDecr.is_open())
        {
            fileDecr.write(reinterpret_cast<char *>(CR.ciphertext.data()), sizeFile - 56);
        }
        else
        {
            std::cerr << "failed to open file.\n";
        }
    }
    else
    {
        std::cerr << "failed to open file.\n";
    }
}