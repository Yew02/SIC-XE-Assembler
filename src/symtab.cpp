#include "symtab.hpp"

symTable::symTable(){
    SYMTAB = std::unordered_map<std::string, sym>();
}

symTable::~symTable(){
    SYMTAB.clear();
}

bool symTable::isSymbol(std::string symbol){
    return SYMTAB.find(symbol) != SYMTAB.end();
}

void symTable::insertSymbol(std::string symbol, int address, bool isAbs){
    sym s = {address, isAbs};
    SYMTAB[symbol] = s;
}

void symTable::insertSymbol(std::string symbol, sym s){
    SYMTAB[symbol] = s;
}

bool symTable::checkAbs(std::string symbol){
    return SYMTAB[symbol].isAbs;
}

sym symTable::getSymInfo(std::string symbol){
    return SYMTAB[symbol];
}

std::optional <sym> symTable::evaluateExpression(std::string expression){
    std::smatch match;
    sym result;
    if(std::regex_match(expression, match, SYMTAB_OPERAND_EXPRESSION_REGEX)){
        std::string symbolFirst = match[1];
        std::string symbolSecond = match[3];
        std::string operatorSymbol = match[2];
        if(isSymbol(symbolFirst) == false){
            std::cerr << "Undefined symbol" << std::endl;
            return std::nullopt;
        }
        if(operatorSymbol == "+"){
            result =  plusExpression(symbolFirst, symbolSecond);
        }else if(operatorSymbol == "-"){
            result = minusExpresion(symbolFirst, symbolSecond);
        }else if(operatorSymbol == "*"){
            result = multiplyExpresion(symbolFirst, symbolSecond);
        }else if(operatorSymbol == "/"){
            result = divideExpresion(symbolFirst, symbolSecond);
        }
        //return result;
    }
    return result;
}

int symTable::getRegisterValue(std::string reg){
    if(reg == "A"){
        return 0;
    }else if(reg == "X"){
        return 1;
    }else if(reg == "L"){
        return 2;
    }else if(reg == "B"){
        return 3;
    }else if(reg == "S"){
        return 4;
    }else if(reg == "T"){
        return 5;
    }else if(reg == "F"){
        return 6;
    }else if(reg == "PC"){
        return 8;
    }else if(reg == "SW"){
        return 9;
    }
    return -1;
}

sym symTable::plusExpression(std::string symbolFirst, std::string symbolSecond){
    sym result;
    result.address = SYMTAB[symbolFirst].address + SYMTAB[symbolSecond].address;
    result.isAbs = SYMTAB[symbolFirst].isAbs && SYMTAB[symbolSecond].isAbs;
    return result;
}

sym symTable::minusExpresion(std::string symbolFirst, std::string symbolSecond){
    sym result;
    result.address = SYMTAB[symbolFirst].address - SYMTAB[symbolSecond].address;
    result.isAbs = (SYMTAB[symbolFirst].isAbs && SYMTAB[symbolSecond].isAbs) || 
        (!SYMTAB[symbolFirst].isAbs && !SYMTAB[symbolSecond].isAbs);
    return result;
}

sym symTable::multiplyExpresion(std::string symbolFirst, std::string symbolSecond){
    sym result;
    result.address = SYMTAB[symbolFirst].address * SYMTAB[symbolSecond].address;
    result.isAbs = true;
    return result;
}

sym symTable::divideExpresion(std::string symbolFirst, std::string symbolSecond){
    sym result;
    result.address = SYMTAB[symbolFirst].address / SYMTAB[symbolSecond].address;
    result.isAbs = true;
    return result;
}

void symTable::printSymTable(){
    if(SYMTAB.empty()){
        std::cout<< "SymTable is empty" << std::endl;
        return;
    }

    for(auto i : SYMTAB){
        std::cout << i.first << " " << std::hex << i.second.address << " " <<std::dec<< i.second.isAbs << std::endl;
    }
}
    