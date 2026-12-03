#include <iostream>
#include "sodium.h"
#include "file_manager.hpp"
#include "checkNewPass.hpp"
int main()
{
    std::string directory;
    std::string cryptFlag;
    std::string password;
    
    file_manager fm;

    if (sodium_init() == -1)
    {
        std::cout << "sodium no init.\n";
        return -1;
    }
    while (true)
    {
        std::cout << "path to file: ";
        std::getline(std::cin, directory);
        std::cout << "choose de/en: ";
        std::cin >> cryptFlag;

        if (cryptFlag == "en")
        {
            while (true)
            {
                std::cout << "create new password: ";
                std::cin >> password;
                if (checkNewPass(password))
                {
                    fm.encrFile(directory, password);
                    break;
                }
                else
                {
                    std::cout << "password invalid, try again\n";
                }
            }
            break;
        }
        else if (cryptFlag == "de")
        {
            std::cout << "enter password: ";
            std::cin >> password;
            fm.decrFile(directory, password);
            break;
        }
        std::cout << "unknown command, try again\n";
    }
    return 0;
}
