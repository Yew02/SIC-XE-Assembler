#include "pass1.hpp"
#include "helper.hpp"
#include <sstream>
#include <fstream>
#include <cctype>
#include <ostream>

pass1::pass1(reader& r, opTable& o, symTable& s) : readerPart(r), optab(o), symtab(s) {
    locctr = 0;
    starting = -1;
    proglen = 0;
    pass1Error = false;
    hasEnd = false;
}



void pass1::startPass1(){
    if(readerPart.fileOpened()){
        std::cerr << "Error in opening file" << std::endl;
        return;
    }
    while(readerPart.hasNextLine()){
        readerPart.parse();
        std::string currLabel = readerPart.getLabel();
        std::string currOperation = readerPart.getOperation();
        std::string currOperand = readerPart.getOperand();
        std::vector<operandDetails> currOperandList = readerPart.getOperandList();
        std::cout << "line: " << currLabel << " " << currOperation << " " << currOperand << std::endl;
        if(readerPart.getOperation() == "START"){
            handleStart(currLabel, currOperandList);
        }else{
            if(starting == -1){
                std::cerr << "Warning: No start directive" << std::endl;
                starting = 0;
                locctr = starting;
            }

            if(currLabel != "" && currOperation !="EQU"){
                if(symtab.isSymbol(readerPart.getLabel())){
                    std::cerr << "Duplicate label name" << std::endl;
                    pass1Error = true;
                }else if(readerPart.getLabel().length() > 6){
                    std::cerr << "The length of the label name cannot excess 6" << std::endl;
                    pass1Error = true;
                }
                symtab.insertSymbol(readerPart.getLabel(), locctr, false);
            }

            if(currOperandList.empty() && currOperand != ""){
                std::cerr << "Invalid operand" << std::endl;
                pass1Error = true;
            }

            if(currOperation != ""){
                if(optab.isOpcode(currOperation)){
                    handleOperation(currOperation, currOperandList);
                    std::cout << "finish check operation " << currOperation << std::endl;
                }else if(currOperation[0] == '+'){
                    std::cerr << currOperation << "has no format 4" << std::endl;
                    pass1Error = true;
                }else if(currOperation == "WORD"){
                    handleWord(currOperandList);
                }else if(currOperation == "RESW" || currOperation == "RESB"){
                    handleRes(currOperation, currOperandList);
                }else if(currOperation == "BYTE"){
                    handleByte(currOperandList);
                }else if(currOperation == "ORG"){
                    handleOrg(currOperandList);
                }else if(currOperation == "LTORG"){
                    handleLtorg();
                }else if(currOperation == "EQU"){
                    handleEqu(currLabel, currOperandList);
                }else if(currOperation == "END"){
                    if(hasEnd){
                        std::cerr << "Duplicate end directive" << std::endl;
                        pass1Error = true;
                    }
                    hasEnd = true;
                    endOperand = currOperandList;
                }else if(DIRECTIVE.find(currOperation) != DIRECTIVE.end()){
                    std::cerr << currOperation << " not doing anything in pass1" << std::endl;
                }else{
                    std::cerr << "Invalid operation" << std::endl;
                    pass1Error = true;
                }

                if(currOperandList.size() > 0 && currOperandList[0].type == operandType::literalType){
                    unassignedLiteral.push_back(currOperandList[0]);
                }
            }
        }
        if (pass1Error){
            std::cerr << "Pass 1 got error check the warning above" << std::endl;
            return; 
        }else{
            std::cout << "loccctr: " << locctr << std::endl;
        }
    }

    if(unassignedLiteral.size() > 0){
        handleLtorg();
    }

    if(hasEnd){
        handleEnd(endOperand);
    }else{
        std::cerr << "No end directive" << std::endl;
        pass1Error = true;
    }        
    std::cout << "Program name: " << progName << std::endl;
    std::cout << "Program length: " << proglen << std::endl;
    std::cout << "Starting address: " << starting << std::endl;

    symtab.printSymTable();
    readerPart.resetState();
}

bool pass1::validatorInstructionOperand(std::string operation, std::vector<operandDetails> operandList){
    std::string operandTypeReq = optab.getInstructionOperandType(operation);
    if(operandTypeReq.size() > operandList.size()){
        std::cerr << operation << " has too few operands" << std::endl;
    }else if(operandTypeReq.size() < operandList.size()){
        std::cerr << operation << " has too many operands" << std::endl;
    }

    for(int i = 0; i < operandTypeReq.size(); i++){
        if(operandTypeReq[i] == 'r' && operandList[i].type != operandType::registerType){
            std::cerr << operation << " invalid operand type" << std::endl;
            return false;
        }else if(operandTypeReq[i] == 'n' && operandList[i].type != operandType::posNumberType){
            std::cerr << operation << " invalid operand type" << std::endl;
            return false;
        }else if(operandTypeReq[i] == 'm' && isMemory(operandList[i])){
            std::cerr << operation << " invalid operand type" << std::endl;
            return false;
        }
    }
    return true;
}
        


void pass1::handleStart(std::string label, std::vector<operandDetails> operandList){
    if(label == ""){
        std::cerr << "Missing program name" << std::endl;
        pass1Error = true;
        return;
    }else{
        progName = label;
    }
    if (starting != -1) {
        std::cerr << "Duplicate start" << std::endl;
        pass1Error = true;
        return;
    }

    if (operandList.size() != 1 || operandList[0].type != operandType::posNumberType){
        std::cerr << "Invalid start directive" << std::endl;
        pass1Error = true;
        return;
    }

    locctr = std::stoi(operandList[0].operand);
    starting = locctr;
    return;
}

void pass1::handleOperation(std::string operation, std::vector<operandDetails> operandList){
    int format = optab.getInstructionFormat(operation[0] == '+' ? operation.substr(1) : operation);
    if(operation[0] == '+' && format != 3){
        std::cerr << operation << " is format " << format << " not format 4 (handle operation)" << std::endl;
        pass1Error = true;
        return;
    }

    locctrList.push_back(locctr);

    if (format == 3 && operation[0] == '+'){
        locctr += 4;
    }else if(format == 3){
        locctr += 3;
    }else if(format == 2){
        locctr += 2;
    }else if(format == 1){
        locctr += 1;
    }else{
        std::cerr << "Invalid operation" << std::endl;
        pass1Error = true;
        return;
    }

    int requiredOperand = optab.getInstructionOperandCount(operation[0] == '+' ? operation.substr(1) : operation);
    if(operandList.size() > requiredOperand){
        std::cerr << operation << " has too many operands" << std::endl;
        pass1Error = true;
        return;
    }else if(operandList.size() < requiredOperand){
        std::cerr << operation << " has too few operands" << std::endl;
        pass1Error = true;
        return;
    }
    return;
}

void pass1::handleWord(std::vector<operandDetails> operandList){
    if(operandList.size() != 1){
        std::cerr << "WORD has too many operands" << std::endl;
        pass1Error = true;
        return;
    }

    for(auto arg : operandList){
        if(arg.type != operandType::numberType && arg.isImmediate == false
        && arg.isIndirect == false && arg.isIndexed == false){
            std::cerr << "WORD operand must be a number" << std::endl;
            pass1Error = true;
            return;
        }
        locctrList.push_back(locctr);
        locctr += 3;
        return;
    }
}

void pass1::handleByte(std::vector<operandDetails> operandList){
    if(operandList.size() < 1){
        std::cerr << "BYTE missing operands" << std::endl;
        pass1Error = true;
        return;
    }else if(operandList.size() > 1){
        std::cerr << "BYTE has too many operands" << std::endl;
        pass1Error = true;
        return;
    }

    int arrSize = (operandList[0].operand[0] == '=' ? operandList[0].operand.size() - 4 : operandList[0].operand.size() - 3);
    std::cout << "operand: " << operandList[0].operand << " arrSize: " << arrSize << std::endl;
    if(operandList[0].type == operandType::cBytesType){
        locctrList.push_back(locctr);
        locctr += arrSize;
    }else if(operandList[0].type == operandType::xBytesType){
        if(arrSize % 2 != 0){
            std::cerr << "Odd number of hex digits" << std::endl;
            pass1Error = true;
            return;
        }
        locctrList.push_back(locctr);
        locctr += arrSize / 2;
    }else{
        std::cerr << "Invalid BYTE operand" << std::endl;
        pass1Error = true;
        return;
    }
    return;   
} 

void pass1::handleRes(std::string operation, std::vector<operandDetails> operandList){
    if(operandList.size() > 1){
        std::cerr << "RESW/RESB has too many operands" << std::endl;
        pass1Error = true;
        return;
    }else if(operandList.size() < 1){
        std::cerr << "RESW/RESB missing operands" << std::endl;
        pass1Error = true;
        return;
    }

    if(operandList[0].type != operandType::posNumberType){
        std::cerr << "RESW/RESB operand must be a positive number" << std::endl;
        pass1Error = true;
        return;
    }else{
        int arrSize = std::stoi(operandList[0].operand);
        locctrList.push_back(locctr);
        locctr += arrSize * (operation == "RESW" ? 3 : 1);
        return;

    }
}

void pass1::handleOrg(std::vector<operandDetails> operandList){
    if(operandList.empty() && tempLocctr != -1){
        locctr = tempLocctr;
        tempLocctr = -1;
    }else if(operandList.size() == 1){
        if(operandList[0].type != operandType::posNumberType){
            tempLocctr = locctr;
            locctr = std::stoi(operandList[0].operand);
        }else if(operandList[0].type == operandType::labelType || operandList[0].type == operandType::expressionType){
            auto result = symtab.evaluateExpression(operandList[0].operand);
            if(!result.has_value()){
                std::cerr << "Operand must defined before ORG" << std::endl;
                pass1Error = true;
                return;
            }
            sym value = result.value();
            tempLocctr = locctr;
            locctr = value.address;
        }else{
            std::cerr << "invalid operand for ORG" << std::endl;
            pass1Error = true;
            return;
        }
    }else{
        std::cerr << "ORG has too many operands" << std::endl;
        pass1Error = true;
        return;
    }
}

void pass1::handleLtorg(){
    if(!unassignedLiteral.empty()){
        for(auto literal : unassignedLiteral){
            if(literalAssigned.find(literal.operand) != literalAssigned.end())continue; 
            std::cout << "literal: " << literal.operand << " locctr: " << locctr << std::endl;
            literalPool.insert({literal.operand, locctr});
            literalAssigned.insert(literal.operand);
            operandType lit = readerPart.getLiteralType(literal.operand);
            operandDetails temp = {literal.operand, lit};
            if(lit == operandType::cBytesType || lit == operandType::xBytesType){
                handleByte(std::vector<operandDetails>{temp});
            }else if(lit == operandType::numberType){
                handleWord(std::vector<operandDetails>{temp});
            }else{
                std::cerr << "current literal type is " << readerPart.printOutType(lit) << " , its is not support" << std::endl;
                pass1Error = true;
                return;
            }
        }
        unassignedLiteral.clear();
    }
    return;
}

void pass1::handleEqu(std::string label, std::vector<operandDetails> operandList){
    if(operandList.size() == 1){
        if(operandList[0].type == operandType::posNumberType){
            symtab.insertSymbol(label, std::stoi(operandList[0].operand), true);
        }else if(operandList[0].type == operandType::expressionType){
            auto result = symtab.evaluateExpression(operandList[0].operand);
            if(!result.has_value()){
                std::cerr << "Operand must defined before EQU" << std::endl;
                pass1Error = true;
                return;
            }
            sym value = result.value();
            symtab.insertSymbol(label, value.address, value.isAbs);
        }else if(operandList[0].type == operandType::labelType){
            symtab.insertSymbol(label, symtab.getSymInfo(operandList[0].operand));
        }else if(operandList[0].type == operandType::currPCType){
            symtab.insertSymbol(label, locctr, true);
        }else{
            std::cerr << "Invalid operand for EQU" << std::endl;
            pass1Error = true;
            return;
        }
    }
    return;
}

void pass1::handleEnd(std::vector<operandDetails> operandList){
    if(operandList.size() == 1 &&  operandList[0].type == operandType::labelType){
        if(symtab.isSymbol(operandList[0].operand)){
            proglen = locctr - symtab.getSymInfo(operandList[0].operand).address;
            locctrList.push_back(locctr);
        }else{
            std::cerr << "Undefined label" << std::endl;
            pass1Error = true;
            return;
        }
    }else if(operandList.size() > 1){
        std::cerr << "END has too many operands" << std::endl;
        pass1Error = true;
        return;
    }else{
        std::cerr << "END missing operand" << std::endl;
        proglen = locctr - starting;
    }
    return;
}

std::vector<int> pass1::getLocctrList(){
    return locctrList;
}

int pass1::getProglen(){
    return proglen;
}

int pass1::getStarting(){
    return starting;
}

std::string pass1::getProgName(){
    return progName;
}

std::unordered_map<std::string, int> pass1::getLiteralPool(){
    return literalPool;
}