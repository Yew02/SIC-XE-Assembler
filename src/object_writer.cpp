#include "object_writter.hpp"

objectWritter::objectWritter(std::string filename){
    //check if the file exist in the directory
    outputFile.open(filename, std::ios::out);

    if(!outputFile.is_open()){
        std::cerr << "Object Writter Error: Cannot open the file" << std::endl;
        objectWritterError = true;
        return;
    }
}

void objectWritter::writeHeader(std::string programName, std::string startingAddress, std::string prolen){
    if(programName.length() > 6){
        std::cerr << "Object Writter Header Error: Program name is too long" << std::endl;
        objectWritterError = true;
        return;
    }

    if(startingAddress.length() != 6){
        std::cerr << "Object Writter Header Error: Length of starting address must be 6" << std::endl;
        objectWritterError = true;
        return;
    }

    if(prolen.length() > 6){
        std::cerr << "Object Writter Header Error: Program length is too long" << std::endl;
        objectWritterError = true;
        return;
    }else if (prolen.length() < 6){
        std::cerr << "Object Writter Header Error: Program length is too short" << std::endl;
    }

    currRecord = 'H' + programName + startingAddress + prolen;
        
    writeCurrRecord2File();
    currRecord.clear();
    return;
}

void objectWritter::writeNewTextRecord(std::string startingAddress){
    if(startingAddress.length() != 6){
        std::cerr << "Object Writter Text Record Error: Length of starting address must be 6" << std::endl;
        objectWritterError = true;
        return;
    }
    currRecord.clear();
    currRecord = 'T' + startingAddress + "00";
    currRecordLength = 0;
    currRecrodType = recordType::TEXT;
}

void objectWritter::writeCurrTextRecord(std::string operand, int currAddress, int nextAddress){

    if(isCurrTextRecordLengthExceed(currAddress, nextAddress)){
        std::cout << "currAddress: " << currAddress << " nextAddress: " << nextAddress << std::endl;
        int tmp = currAddress - hexStr2Int(currRecord.substr(1, 6));
        addObjectCodeLen(int2HexStr(tmp, 2));
        writeCurrRecord2File();
        writeNewTextRecord(int2HexStr(currAddress, 6));
    }
    std::cout <<"finsih" << std::endl;
    currRecord += operand;
    currRecordLength += operand.length();
    return;
}

void objectWritter::writeCurrTextRecord(std::string opcode, std::string operand, int currAddress, int nextAddress){
    if(currRecord.empty()){
        writeNewTextRecord(int2HexStr(currAddress, 6));
    }

    if(opcode.length() != 2){
        std::cerr << "Object Writter Text Record Error: Length of opcode (format1/2) is not correct" << std::endl;
        objectWritterError = true;
        return;
    }

    if(operand.length() > 2){
        std::cerr << "Object Writter Text Record Error: Length of operand(format1/2) is not correct" << std::endl;
        objectWritterError = true;
        return;
    }

    if(isCurrTextRecordLengthExceed(currAddress, nextAddress)){
        int tmp = currAddress - hexStr2Int(currRecord.substr(1, 6));
        addObjectCodeLen(int2HexStr(tmp, 2));
        writeCurrRecord2File();
        writeNewTextRecord(int2HexStr(currAddress, 6));
    }

    if(operand.empty()){
        currRecord += opcode;
        currRecordLength += 1;
    }else{
        currRecord += opcode + operand;
        currRecordLength += 2;
    }
    return;
}

void objectWritter::writeCurrTextRecord(std::string opcode, std::string flag, std::string operand, int currAddress, int nextAddress){
    if(currRecord.empty()){
        writeNewTextRecord(int2HexStr(currAddress, 6));
    }

    if(isCurrTextRecordLengthExceed(currAddress, nextAddress)){
        int tmp = currAddress - hexStr2Int(currRecord.substr(1, 6));
        addObjectCodeLen(int2HexStr(tmp, 2));
        writeCurrRecord2File();
        writeNewTextRecord(int2HexStr(currAddress, 6));
    }

    std::string opcodeFlag = combineOpcodeFlags(opcode, flag);
    if(operand.length() == 3){
        currRecord += opcodeFlag + operand;
        currRecordLength += 3;
        return;
    }else if(operand.length() == 5){
        currRecord += opcodeFlag + operand;
        currRecordLength += 4;
        return;
    }else{
        std::cerr << "Object Writter Text Record Error: Length of operand is not correct in format 3/4" << std::endl;
        objectWritterError = true;
        return;
    }
}

void objectWritter::endCurrTextRecord(int endAddress, int nextAddress){
    if(currRecordLength == 0){
        return;
    }
    int tmp = endAddress - hexStr2Int(currRecord.substr(1, 6));
    addObjectCodeLen(int2HexStr(tmp, 2));
    writeCurrRecord2File();
    if(endAddress == nextAddress)return; // dont need write new text record
    writeNewTextRecord(int2HexStr(nextAddress, 6));
}

void objectWritter::addModificationList(int address){
    modifacationAddressList.push_back(address);
}

void objectWritter::writeModificationRecord(){
    for(auto address : modifacationAddressList){
        currRecord.clear();
        currRecord = 'M' + int2HexStr(address, 6) + "05";
        writeCurrRecord2File();
    }
}

void objectWritter::writeEndRecord(std::string endAddress){
    if(endAddress.length() != 6){
        std::cerr << "Object Writter End Record Error: End address length must be 6" << std::endl;
        objectWritterError = true;
        return;
    }
    currRecord.clear();
    currRecord = 'E' + endAddress;
    writeCurrRecord2File();
    return;
}

bool objectWritter::isCurrTextRecordLengthExceed(int currAddress, int nextAddress){
    if(currRecordLength + (nextAddress - currAddress) > 30){
        return true;
    }
    return false;
}

void objectWritter::writeCurrRecord2File(){
    if(currRecord.empty()){
        return;
    }
    if(outputFile.is_open()){
        std::cout << "Object writter write: " << currRecord << std::endl;
        outputFile << currRecord << std::endl;
    }else{
        std::cerr << "Object Writter Error: Cannot write to the file" << std::endl;
        objectWritterError = true;
    }
}

void objectWritter::closeOutputFile(){
    outputFile.close();
}

bool objectWritter::objectWritterHasError(){
    return objectWritterError;
}

void objectWritter::addObjectCodeLen(std::string len){
    if(currRecord.empty()){
        return;
    }
    currRecord[7] = len[0];
    currRecord[8] = len[1];
    return;
}

void objectWritter::resetCurrRecord(){
    currRecord.clear();
    currRecrodType = recordType::UNDEFINED;
    currRecordLength = 0;
    return;
}


std::string objectWritter::combineOpcodeFlags(std::string opcode, std::string flags){
    std::string opcodeBin = int2bin(hexStr2Int(opcode), 8);
    opcodeBin[6] = flags[0];
    opcodeBin[7] = flags[1];
    opcodeBin += flags.substr(2, flags.length());
    return bin2hex(opcodeBin);
}    
// Compare this snippet from src/object_writter.cpp:

    
