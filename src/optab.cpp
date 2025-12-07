#include "optab.hpp"

opTable::opTable(){
    OPTAB = {
        {"ADD", {3, "18", 1, "m"}},
        {"ADDF", {3, "58", 1, "m"}},
        {"ADDR", {2, "90", 2, "rr"}},
        {"AND", {3, "40", 1, "m"}},
        {"CLEAR", {2, "B4", 1, "r"}},
        {"COMP", {3, "28", 1, "m"}},
        {"COMPF", {3, "88", 1, "m"}},
        {"COMPR", {2, "A0", 2, "rr"}},
        {"DIV", {3, "24", 1, "m"}},
        {"DIVF", {3, "64", 1, "m"}},
        {"DIVR", {2, "9C", 2, "rr"}},
        {"FIX", {1, "C4", 0, ""}},
        {"FLOAT", {1, "C0", 0, ""}},
        {"HIO", {1, "F4", 0, ""}},
        {"J", {3, "3C", 1, "m"}},
        {"JEQ", {3, "30", 1, "m"}},
        {"JGT", {3, "34", 1, "m"}},
        {"JLT", {3, "38", 1, "m"}},
        {"JSUB", {3, "48", 1, "m"}},
        {"LDA", {3, "00", 1, "m"}},
        {"LDB", {3, "68", 1, "m"}},
        {"LDCH", {3, "50", 1, "m"}},
        {"LDF", {3, "70", 1, "m"}},
        {"LDL", {3, "08", 1, "m"}},
        {"LDS", {3, "6C", 1, "m"}},
        {"LDT", {3, "74", 1, "m"}},
        {"LDX", {3, "04", 1, "m"}},
        {"LPS", {3, "D0", 1, "m"}},
        {"MUL", {3, "20", 1, "m"}},
        {"MULF", {3, "60", 1, "m"}},
        {"MULR", {2, "98", 2, "rr"}},
        {"NORM", {1, "C8", 0, ""}},
        {"OR", {3, "44", 1, "m"}},
        {"RD", {3, "D8", 1, "m"}},
        {"RMO", {2, "AC", 2, "rr"}},
        {"RSUB", {3, "4C", 0, ""}},
        {"SHIFTL", {2, "A4", 2, "rn"}},
        {"SHIFTR", {2, "A8", 2, "rn"}},
        {"SIO", {1, "F0", 0, ""}},
        {"SSK", {3, "EC", 1, "m"}},
        {"STA", {3, "0C", 1, "m"}},
        {"STB", {3, "78", 1, "m"}},
        {"STCH", {3, "54", 1, "m"}},
        {"STF", {3, "80", 1, "m"}},
        {"STI", {3, "D4", 1, "m"}},
        {"STL", {3, "14", 1, "m"}},
        {"STS", {3, "7C", 1, "m"}},
        {"STSW", {3, "E8", 1, "m"}},
        {"STT", {3, "84", 1, "m"}},
        {"STX", {3, "10", 1, "m"}},
        {"SUB", {3, "1C", 1, "m"}},
        {"SUBF", {3, "5C", 1, "m"}},
        {"SUBR", {2, "94", 2, "rr"}},
        {"SVC", {2, "B0", 1, "n"}},
        {"TD", {3, "E0", 1, "m"}},
        {"TIO", {1, "F8", 0, ""}},
        {"TIX", {3, "2C", 1, "m"}},
        {"TIXR", {2, "B8", 1, "r"}},
        {"WD", {3, "DC", 1, "m"}}
    };
}

opTable::~opTable(){
    OPTAB.clear();
}

bool opTable::isOpcode(std::string mnemonic){
    if(mnemonic[0] == '+') {
        mnemonic = mnemonic.substr(1);
        std::cout << "plus sign removed" << std::endl;
    };
    return OPTAB.find(mnemonic) != OPTAB.end();
}

int opTable::getInstructionFormat(std::string mnemonic){
    return OPTAB[mnemonic].format;
}

std::string opTable::getInstructionOpcode(std::string mnemonic){
    return OPTAB[mnemonic].opcode;
}

int opTable::getInstructionOperandCount(std::string mnemonic){
    return OPTAB[mnemonic].operandCount;
}

std::string opTable::getInstructionOperandType(std::string mnemonic){
    return OPTAB[mnemonic].operandType;
}

void opTable::printTable(){
    for(auto i : OPTAB){
        std::cout << i.first << " " << i.second.format << " " << i.second.opcode << " " << i.second.operandCount << " " << i.second.operandType << std::endl;
    }
}
