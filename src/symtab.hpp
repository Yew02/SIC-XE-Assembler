#pragma once

#include <iostream>
#include <vector>
#include <string>
#include <regex>
#include <optional>
#include <unordered_map>


const std::regex SYMTAB_OPERAND_EXPRESSION_REGEX("\\s*([a-zA-Z][a-zA-Z0-9]*)\\s*([\\+\\-*\\/])\\s*([a-zA-Z][a-zA-Z0-9]*)");

struct sym{
    int address;
    bool isAbs;
};

class symTable{
    private:
        std::unordered_map<std::string, sym> SYMTAB;

    public:
        symTable();

        ~symTable();

        bool isSymbol(std::string symbol);

        void insertSymbol(std::string symbol, int address, bool isAbs);

        void insertSymbol(std::string symbol, sym s);

        bool checkAbs(std::string symbol);
        
        sym getSymInfo(std::string symbol);

        std::optional<sym> evaluateExpression(std::string expression);

        int getRegisterValue(std::string reg);

        sym plusExpression(std::string symbolFirst, std::string symbolSecond);

        sym minusExpresion(std::string symbolFirst, std::string symbolSecond);

        sym multiplyExpresion(std::string symbolFirst, std::string symbolSecond);
        
        sym divideExpresion(std::string symbolFirst, std::string symbolSecond);

        void printSymTable();
};