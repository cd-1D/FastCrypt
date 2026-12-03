#include "checkNewPass.hpp"
#include <cctype>
bool checkNewPass(const std::string& password)
{
    int punct = 0;
    int slowerSym = 0;
    int superSym = 0;
    int num = 0;
    int space = 0;
    int TotalSym = 0;
    for(const unsigned char symbol : password){
        if(std::ispunct(symbol)){
            punct++;
        }
        if(std::islower(symbol)){
            slowerSym++;
        }
        if(std::isupper(symbol)){
            superSym++;
        }
        if(std::isdigit(symbol)){
            num++;
        }
        if(std::isspace(symbol)){
            space++;
        }
        TotalSym++;
    }
    if(TotalSym < 10){
        std::cout << "too short password! (min length 10)\n";
        return 0;
    }
    if(num == 0 || punct == 0 || slowerSym == 0 || superSym == 0 || space > 0){
        std::cout << "Password requires digits, punctuation, lower & uppercase letters, and no spaces.\n";
        return 0;
    }

    
    return 1;
}