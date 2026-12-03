#include "crypto.hpp"
#include "sodium.h"
#include <vector>
#include <iostream>

cryptResult encrypt(std::vector<uint8_t> &buffer, const std::string &password)
{

    cryptResult CR;
    std::vector<uint8_t> encryptBuffer(buffer.size() + crypto_secretbox_MACBYTES); // сюда будем записывать зашифрованные данные
    std::vector<uint8_t> salt(crypto_pwhash_SALTBYTES);
    randombytes_buf(salt.data(), crypto_pwhash_SALTBYTES); // создаем соль (16 байт)
    std::vector<uint8_t> nonce(crypto_secretbox_NONCEBYTES);
    randombytes_buf(nonce.data(), crypto_secretbox_NONCEBYTES); // создаем nonce (24 байта)
    // Создаём буфер под будущий 32-байтный ключ
    std::vector<uint8_t> key(crypto_secretbox_KEYBYTES);
    // создаем ключ
    if (crypto_pwhash(key.data(), key.size(),
                      password.c_str(), password.size(),
                      salt.data(),
                      crypto_pwhash_OPSLIMIT_INTERACTIVE,
                      crypto_pwhash_MEMLIMIT_INTERACTIVE,
                      crypto_pwhash_ALG_DEFAULT) != 0)
    {
        std::cerr << "failed to create key\n";
        CR.successKey = false;
    }
    else
    {
        CR.successKey = true;
    }
    if (crypto_secretbox_easy(encryptBuffer.data(), buffer.data(), buffer.size(),
                              nonce.data(), key.data()) == -1)
    {
        CR.successFile = false;
        std::cerr << "error encrypt!\n";
    }
    else
    {
        CR.successFile = true;
    }
    buffer.clear();
    encryptBuffer.insert(encryptBuffer.begin(), salt.begin(), salt.end());
    encryptBuffer.insert(encryptBuffer.begin(), nonce.begin(), nonce.end());

    CR.data = encryptBuffer;

    return CR;
}

cryptResult decrypt(std::vector<uint8_t> &buffer, const std::string &password)
{
    cryptResult CR;
    // считаем размер самих зашифр данных
    const size_t cipherSizeData = buffer.size() - crypto_secretbox_NONCEBYTES - crypto_pwhash_SALTBYTES - crypto_secretbox_MACBYTES;
    // считаем размер nonce + salt
    std::vector<uint8_t> salt(crypto_pwhash_SALTBYTES);
    std::vector<uint8_t> nonce(crypto_secretbox_NONCEBYTES);
    std::vector<uint8_t> decryptBufferData(cipherSizeData);
    std::vector<uint8_t> key(crypto_secretbox_KEYBYTES);
    for (int i = 0; i < crypto_secretbox_NONCEBYTES; i++)//читаем первые 24 байта
    {
        nonce[i] = buffer[i];
    }
    for (int i = crypto_secretbox_NONCEBYTES; i < crypto_pwhash_SALTBYTES + crypto_secretbox_NONCEBYTES; i++)//читаем след 16 байт
    {
        salt[i - crypto_secretbox_NONCEBYTES] = buffer[i];
    }
    if (crypto_pwhash(key.data(),
                      crypto_secretbox_KEYBYTES,
                      password.data(), password.size(), salt.data(),
                      crypto_pwhash_OPSLIMIT_INTERACTIVE,
                      crypto_pwhash_MEMLIMIT_INTERACTIVE,
                      crypto_pwhash_ALG_DEFAULT))
    {
        CR.successKey = false;
        std::cerr << "failed to create key\n";
    }
    else
    {
        CR.successKey = true;
    }
    if (crypto_secretbox_open_easy(decryptBufferData.data(), buffer.data() + 40,
                                   cipherSizeData + crypto_box_MACBYTES,
                                   nonce.data(), key.data()) == -1)
    {
        std::cerr << "error decrypt!\n";
        CR.successFile = false;
    }
    else
    {
        CR.successFile = true;
        CR.data = decryptBufferData;
    }
    return CR;
}