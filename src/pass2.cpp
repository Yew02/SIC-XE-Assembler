#include "pass2.hpp"

pass2::pass2(reader& r, opTable& o, symTable& s, std::vector<int> locctrList, 
    std::unordered_map<std::string, int> literalPool,
    std::string progName, int proglen, int starting, std::string filename) : readerPart(r), optab(o), symtab(s), 
    pass2ObjectWriter(filename), locctrList(locctrList), literalPool(literalPool), progName(progName)
    , proglen(proglen), starting(starting){

    pass2Error = false;
    base = -1;
    locctr = starting;
    locctrIndex = 0;
}

void pass2::startPass2(){
    if(pass2ObjectWriter.objectWritterHasError()){
        std::cerr << "Warning pass2 : Error in object writter" << std::endl;
        return;
    }

    std::cout << "***************Pass 2***************" << std::endl;
    //before start print symtab , literal pool

    symtab.printSymTable();

    for(auto loc : locctrList){
        std::cout << "Locctr: " <<std::hex<< loc << std::dec<<std::endl;
    }

    for(auto literal : literalPool){
        std::cout <<std::endl << "Literal: " << literal.first << " address: " << literal.second << std::endl;
    }

    while(readerPart.hasNextLine()){
        readerPart.parse();
        std::string currLabel = readerPart.getLabel();
        std::string currOperation = readerPart.getOperation();
        std::string currOperand = readerPart.getOperand();
        std::vector<operandDetails> currOperandList = readerPart.getOperandList();
        std::cout <<std::endl<< "Pass 2: "<< locctrList[locctrIndex] << " " << currLabel << " " << currOperation << " " << currOperand << std::endl;
        locctr = locctrList[locctrIndex];
        if(currOperation == "START"){
            handleStart();
        }else if(optab.isOpcode(currOperation)){
            handleOperation(currOperation, currOperandList);
            locctrIndex++;
        }else if(currOperation == "WORD"){
            handleWord(currOperandList);
        }else if(currOperation == "BYTE"){
            handleByte(currOperandList);
            locctrIndex++;
        }else if(currOperation == "RESW"){
            handleRes(currOperandList);
            locctrIndex++;
        }else if(currOperation == "RESB"){
            handleRes(currOperandList);
            locctrIndex++;
        }else if(currOperation == "LTORG"){
            handleLtorg();
        }else if(currOperation == "BASE"){
            handleBase(currOperandList);
        }else if(currOperation == "NOBASE"){
            base = -1;
        }else if(currOperation == "END"){
            break;
        }else if(DIRECTIVE.find(currOperation) != DIRECTIVE.end()){
            continue;
        }else{
            std::cerr << "Invalid operation" << std::endl;
            pass2Error = true;
        }
        
        if(pass2Error){
            std::cerr << "Pass 2 got error check the warning above" << std::endl;
            return;
        }
        std::cout << "complete line" << std::endl;
        
    }
    //handleLtorg();
    pass2ObjectWriter.endCurrTextRecord(locctrList.back(), locctrList.back());
    pass2ObjectWriter.writeModificationRecord();
    pass2ObjectWriter.writeEndRecord(int2HexStr(locctr, 6));
    pass2ObjectWriter.closeOutputFile();

    std::cout << "Pass 2 completed" << std::endl;
}

void pass2::handleOperation(std::string operation, std::vector<operandDetails> operandList){
    std::string tmpOperation = operation[0] == '+' ? operation.substr(1) : operation;
    std::string opcode = optab.getInstructionOpcode(tmpOperation);
    int numOperandsReq = optab.getInstructionOperandCount(tmpOperation);
    int currFormat = optab.getInstructionFormat(tmpOperation);
    currFormat = operation[0] == '+' ? 4 : currFormat;
    std::string flags = "000000";
    std::string addresswrite = "";
    std::cout << "operation: " << operation << " opcode: " << opcode << " format: " << currFormat << " req:" << numOperandsReq << std::endl;
    if(numOperandsReq > 0){
        if(currFormat == 2){
            addresswrite = int2HexStr(evaluateOperand(operandList[0]).address, 1);
            if(addresswrite == "ERROR"){
                std::cerr << "Error in evaluating operand" << std::endl;
                pass2Error = true;
                return;
            }  
            if(numOperandsReq == 2 && operandList.size() == 2){
                addresswrite += int2HexStr(evaluateOperand(operandList[1]).address, 1);
                if(addresswrite == "ERROR"){
                    std::cerr << "Error in evaluating operand" << std::endl;
                    pass2Error = true;
                    return;
                }  
            }else{
                addresswrite += "0";
            }
            std::cout << "opcode(format1/2): " << opcode << " address: " << addresswrite << std::endl;
            pass2ObjectWriter.writeCurrTextRecord(opcode, addresswrite, locctr, locctrList[locctrIndex + 1]);
        }else{
            flags[0] = operandList[0].isIndirect ? '1' : '0';
            flags[1] = operandList[0].isImmediate ? '1' : '0';
            if(!operandList[0].isIndirect && !operandList[0].isImmediate){
                flags[0] = '1';
                flags[1] = '1';
            }
            flags[2] = operandList[0].isIndexed ? '1' : '0';
            flags[5] = currFormat == 4 ? '1' : '0';

            sym currAddress = evaluateOperand(operandList[0]);

            if(currAddress.address == -1){
                std::cerr << "Error in evaluating operand" << std::endl;
                pass2Error = true;
                return;
            }
            if(!currAddress.isAbs && currFormat == 3){
                int disp = currAddress.address - locctrList[locctrIndex + 1];
                std::cout << operandList[0].operand << " disp: " << disp << std::endl;
                if(disp > 2047 || disp < -2048){
                    if(base == -1){
                        std::cerr << "Error in evaluating operand: Displacement out of range and no base value set" << std::endl;
                        pass2Error = true;
                        return;
                    } else{
                        disp = currAddress.address - base;
                        if(disp > 4095 || disp < 0){
                            std::cerr << "Error in evaluating operand: Displacement out of range and base value set" << std::endl;
                            pass2Error = true;
                            return;
                        }
                    }
                    flags[3] = '1';

                }else{
                    flags[4] = '1';
                }
                addresswrite = int2HexStr(disp, 3);
                if(addresswrite == "ERROR"){
                    std::cerr << "Error in evaluating operand: current address : ";
                    std::cerr << currAddress.address << " locctr: " << locctrList[locctrIndex + 1] << std::endl;
                    pass2Error = true;
                    return;
                }  
            }else if(currFormat == 3 && currAddress.isAbs){
                flags[3] = '0';
                flags[4] = '0';
                addresswrite = int2HexStr(currAddress.address, 3);
                if(addresswrite == "ERROR"){
                    std::cerr << "Error in evaluating operand" << std::endl;
                    pass2Error = true;
                    return;
                }

            }else if(currFormat == 4 && currAddress.address > MAX_MEMORY){
                std::cerr << "Error in format 4: Address out of range" << std::endl;
                pass2Error = true;
                return;
            }else if(currFormat == 4 && currAddress.isAbs){
                flags[3] = '0';
                flags[4] = '0';
                addresswrite = int2HexStr(currAddress.address, 5);
                if(addresswrite == "ERROR"){
                    std::cerr << "Error in evaluating operand" << std::endl;
                    pass2Error = true;
                    return;
                }
            }

            if(currFormat == 4 && starting == 0 && !operandList[0].isImmediate){
                pass2ObjectWriter.addModificationList(locctr+1);
            }
            std::cout << "opcode(format3/4): " << opcode << " flags: " << flags << " address: " << addresswrite << std::endl;
            pass2ObjectWriter.writeCurrTextRecord(opcode, flags, addresswrite, locctr, locctrList[locctrIndex + 1]);
        
        }
    }else{ // no operand 
        if(currFormat == 4){
            std::cout << "opcode: " << opcode << " flags: 110001" << std::endl;
            pass2ObjectWriter.writeCurrTextRecord(opcode, "110001","00000", locctr, locctrList[locctrIndex + 1]);
        }else if(currFormat == 3){
            std::cout << "opcode: " << opcode << " flags: 110000" << std::endl;
            pass2ObjectWriter.writeCurrTextRecord(opcode, "110000","000", locctr, locctrList[locctrIndex + 1]);
        }else{
            std::cout << "opcode: " << opcode << std::endl;
            pass2ObjectWriter.writeCurrTextRecord(opcode, "00", locctr, locctrList[locctrIndex + 1]);
        }
    }
    return;
}


void pass2::handleStart(){
    pass2ObjectWriter.writeHeader(progName, int2HexStr(starting, 6), int2HexStr(proglen, 6));
}

void pass2::handleWord(std::vector<operandDetails> operandList){
    for(auto arg : operandList){
        pass2ObjectWriter.writeCurrTextRecord(arg.operand, locctr, locctrList[locctrIndex + 1]);
        locctrIndex++;
        locctr = locctrList[locctrIndex];
    }
}

void pass2::handleByte(std::vector<operandDetails> operandList){
    std::cout << "HandleByte " << operandList[0].operand << std::endl;
    if(operandList[0].operand[0] == '='){
        std::string tmp = operandList[0].operand.substr(2, operandList[0].operand.size() - 4);
        if(operandList[0].type == operandType::cBytesType){
            tmp = ascii2HexStr(tmp);
        }
        pass2ObjectWriter.writeCurrTextRecord(tmp, locctr, locctrList[locctrIndex + 1]);
    }else{
        std::string tmp = operandList[0].operand.substr(2, operandList[0].operand.size() - 3);
        if(operandList[0].type == operandType::cBytesType){
            tmp = ascii2HexStr(tmp);
            std::cout << tmp << std::endl;
        }
        try{
            pass2ObjectWriter.writeCurrTextRecord(tmp, locctr, locctrList[locctrIndex + 1]);
        }catch(std::exception e){
            std::cerr << e.what() << std::endl;
            pass2Error = true;
        }
    }
    std::cout << "HandleByte finish" << std::endl; 
}

void pass2::handleRes(std::vector<operandDetails> operandList){
    try{
        pass2ObjectWriter.writeCurrTextRecord("",locctr, locctrList[locctrIndex + 1]);
    }catch(std::exception e){
        std::cerr << e.what() << std::endl;
        locctrIndex++;
        pass2Error = true;
    }
}

void pass2::handleLtorg(){
    for(auto literal : literalUnassigned){
        literal = trim(literal);
        std::string currAddress = str2hex(literal.substr(3, literal.size() - 2));
        std::cout << "literal: "<< literal.substr(3, literal.size() - 1) << std::endl;
        pass2ObjectWriter.writeCurrTextRecord(currAddress, locctr, locctrList[locctrIndex + 1]);
        locctrIndex++;
        locctr = locctrList[locctrIndex];
    }
    literalUnassigned.clear();
}

void pass2::handleBase(std::vector<operandDetails> operandList){
    if(operandList.size() == 1){
        if(operandList[0].type == operandType::labelType){
            base = symtab.getSymInfo(operandList[0].operand).address;
        }else if(operandList[0].type == operandType::numberType){
            base = std::stoi(operandList[0].operand);
        }else{
            std::cerr << "Invalid operand for base" << std::endl;
            pass2Error = true;
        }
    }else{
        std::cerr << "Warning pass2: Length of operand for base must be 1" << std::endl;
    }
    return;
}

sym pass2::evaluateOperand(operandDetails arg){
    sym result;
    if(arg.type == operandType::labelType){
        std::string tmpOperand = arg.operand;
        if (arg.operand[0] == '#' || arg.operand[0] == '@')tmpOperand = arg.operand.substr(1);
        result = symtab.getSymInfo(tmpOperand);
        if(arg.operand[0] == '#')result.isAbs = true;
        std::cout << "operand: " << arg.operand << " address: " << result.address << " (evaluateOperand)" << std::endl;
    }else if(arg.type == operandType::numberType || arg.type == operandType::posNumberType){
        if(arg.operand[0] == '#' || arg.operand[0] == '@')arg.operand = arg.operand.substr(1);
        result.address = std::stoi(arg.operand);
        result.isAbs = true;
    }else if(arg.type == operandType::hexType){
        result.address = hexStr2Int(arg.operand);
        result.isAbs = true;
    }else if(arg.type == operandType::literalType){
        result.address = literalPool[arg.operand];
        result.isAbs = false;
        std::cout << "literal operand: " << arg.operand << " address: " << result.address << std::endl;
        auto it = std::find(literalUnassigned.begin(), literalUnassigned.end(), arg.operand);
        if(it == literalUnassigned.end()){
            literalUnassigned.push_back(arg.operand);
        }

    }else if(arg.type == operandType::labelType){
        if(symtab.isSymbol(arg.operand)){
            result = symtab.getSymInfo(arg.operand);
        }else{
            std::cerr << "Warning pass2: Undefined symbol " << arg.operand << std::endl;
            pass2Error = true;
        }
    }else if(arg.type == operandType::expressionType){
        std::optional<sym> symResult = symtab.evaluateExpression(arg.operand);
        if(symResult.has_value()){
            result = symResult.value();
        }else{
            std::cerr << "Warning pass2: Error in evaluating expression " << arg.operand << std::endl;
            pass2Error = true;
        }
    }else if(arg.type == operandType::registerType){
        result.address = symtab.getRegisterValue(arg.operand);
        result.isAbs = false;
    }else if(arg.type == operandType::cBytesType){
        result.address = hexStr2Int(arg.operand.substr(2, arg.operand.size() -1));
        result.isAbs = true;
    }else{
        std::cerr << "Warning pass2: Fuck up " << std::endl;
        result.address = -1;
        result.isAbs = true;
        pass2Error = true;
    }

    return result;

}

