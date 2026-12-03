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
        std::cerr << "Not enough RAM\n";
        CR.success = false;
    }
    else
    {
        CR.success = true;
    }
    if(crypto_secretbox_easy(encryptBuffer.data(), buffer.data(), buffer.size(),
                          nonce.data(), key.data()) == -1){
                            CR.success = false;
                            std::cerr << "error encrypt!\n";
                          }
    encryptBuffer.insert(encryptBuffer.begin(), salt.begin(), salt.end());
    encryptBuffer.insert(encryptBuffer.begin(), nonce.begin(), nonce.end());

    buffer.clear();
    CR.ciphertext = encryptBuffer;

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
    for (int i = 0; i < crypto_secretbox_NONCEBYTES; i++)
    {
        nonce[i] = buffer[i];
    }
    for (int i = crypto_secretbox_NONCEBYTES; i < crypto_pwhash_SALTBYTES + crypto_secretbox_NONCEBYTES; i++)
    {
        salt[i - crypto_secretbox_NONCEBYTES] = buffer[i];
    }
    if(crypto_pwhash(key.data(),
                  crypto_secretbox_KEYBYTES,
                  password.data(), password.size(), salt.data(),
                  crypto_pwhash_OPSLIMIT_INTERACTIVE,
                  crypto_pwhash_MEMLIMIT_INTERACTIVE,
                  crypto_pwhash_ALG_DEFAULT)){
                    CR.success = false;
                    std::cerr << "error key\n";
                  }else{
                    CR.success = true;
                  }
    if(crypto_secretbox_open_easy(decryptBufferData.data(), buffer.data() + 40,
                               cipherSizeData + crypto_box_MACBYTES,
                               nonce.data(), key.data()) == -1){
                                    std::cerr << "error decrypt!\n";
                                    CR.success = false;
                               }else{
                                    CR.success = true;
                                    CR.ciphertext = decryptBufferData;
                               }
    return CR;
}