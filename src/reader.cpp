#include "reader.hpp"
#include <regex>



reader::reader(opTable& optab, std::string filename){
    this->optab = optab;
    fileOpenedError = false;
    currLine = 0;
    readFile(filename);
}

void reader::readFile(std::string filename){
    std::ifstream file(filename);
    if (!file.is_open()){
        std::cerr << "Cannot open the file: " << filename  << " (error in reader)"<< std::endl;
        fileOpenedError = true;
        return;
    }

    std::string line;
    while (std::getline(file, line)) {

        if(std::regex_match(line, COMMENT_REGEX))continue;
        if(line.empty() || std::all_of(line.begin(), line.end(), ::isspace))continue;

        //remove the comment
        line = line.substr(0, line.find_first_of("."));

        assemblyCode.push_back(trim(line));
    }

    file.close();
    fileOpenedError = false;
    std::cout << "File read successfully" << std::endl;
}

bool reader::hasNextLine(){
    return currLine < assemblyCode.size();
}

bool reader::parse(){
    std::smatch match;
    std::string line = assemblyCode[currLine];

    label = "", operation = "", operand = "";
    operandType currOperandType = operandType::noMatch;
    isLabelValid = NULL, isOperationValid = NULL, isOperandValid = NULL;
    if (std::regex_match(line, match, FREEFORMAT_REGEX1)){
        label = match[2];
        operation = match[3];
        operand = match[4];
    }else if (std::regex_match(line, match, FREEFORMAT_REGEX0)){
        label = match[2];
        operation = match[3];
    }else{
        std::cerr << "Invalid format (error in reader)" << std::endl;
        return false;
    }

    if ((!label.empty() && optab.isOpcode(label)) || DIRECTIVE.find(label ) != DIRECTIVE.end()){
        operand = operation;
        operation = label;
        label = "";
    }

    //check the format of the label , operation and operand
    validateLabel();
    validateOperation();
    operandList = splitOperand(operand);
    operation = trim(operation);
    operand = trim(operand);
    currLine++;
    return true;
}

bool reader::validateLabel(){
    if (label == ""){
        return true;
    }
    if (!std::regex_match(label, LABEL_REGEX)){
        std::cerr << "Invalid label (error in reader)" << std::endl;
        isLabelValid = false;
        return false;
    }
    isLabelValid = true;
    return true;
}

bool reader::validateOperation(){
    if (operation == ""){
        std::cerr << "Invalid operation (error in reader)" << std::endl;
        isOperationValid = false;
        return false;
    }
    if (!std::regex_match(operation, OPERATION_REGEX)){
        std::cerr << "Invalid operation (error in reader)" << std::endl;
        isOperationValid = false;
        return false;
    }
    isOperationValid = true;
    return true;
}

std::string reader::getOperation(){
    return operation;
}

std::string reader::getOperand(){
    return operand;
}

std::string reader::getLabel(){
    return label;
}

std::vector<operandDetails> reader::splitOperand(std::string operandInput){
    std::vector<operandDetails> result;
    std::vector<std::string> splittedOperand = splitComma(operandInput);
    for (std::string currentOperand : splittedOperand){
        operandDetails curr = defineOperandDetails(currentOperand);
        if((currentOperand == "X" || currentOperand == "x") && result.size() > 0 
        && isMemory(result.back())){

            if(result.back().isIndirect || result.back().isImmediate){
                std::cerr << "Invalid operand (error in reader [indexed checking])" << std::endl;
                isOperandValid = false;
            }
            result.back().isIndexed = true;
            // if is indexed, no need to add the X to the operand
        }else{
            result.push_back(curr);
        }
        
    }
    isOperandValid = true;
    return result;
}

operandDetails reader::defineOperandDetails(std::string operandInput){
    operandDetails temp;
    std::smatch match;
    temp.operand = operandInput;
    if (std::regex_match(operandInput, match, REGISTER_REGEX)){
        temp.type = operandType::registerType;
    }else if (std::regex_match(operandInput, match, CBYTES_REGEX)){
        match[1] == "=" ? temp.type = operandType::literalType : temp.type = operandType::cBytesType;
    }else if (std::regex_match(operandInput, match, XBYTES_REGEX)){
        match[1] == "=" ? temp.type = operandType::literalType : temp.type = operandType::xBytesType;
    }else if (std::regex_match(operandInput, match, NUMBER_REGEX)){ 
        match[1] == "=" ? temp.type = operandType::literalType : temp.type = operandType::numberType;
        match[1] == "#" ? temp.isImmediate = true : temp.isImmediate = false;
        match[1] == "@" ? temp.isIndirect = true : temp.isIndirect = false;
        if(operandInput[0] != '-') temp.type = operandType::posNumberType;
        temp.type == operandType::noMatch ? temp.type = operandType::numberType : temp.type = temp.type;
    }else if (std::regex_match(operandInput,match, LABEL_OPERAND_REGEX)){
        match[1] == "#" ? temp.isImmediate = true : temp.isImmediate = false;
        match[1] == "@" ? temp.isIndirect = true : temp.isIndirect = false;
        temp.type = operandType::labelType;
    }else if (std::regex_match(operandInput, match, HEX_REGEX)){
        match[1] == "#" ? temp.isImmediate = true : temp.isImmediate = false;
        match[1] == "@" ? temp.isIndirect = true : temp.isIndirect = false;
        temp.type = operandType::hexType;
    }else if(std::regex_match(operandInput, match, OPERAND_EXPRESSION_REGEX)){
        temp.type = operandType::expressionType;
    }else if (operandInput == "*"){
        temp.type = operandType::currPCType;
    }else{
        temp.type = operandType::noMatch;
    }
    return temp;
}

operandType reader::getLiteralType(std::string operand){
    if (std::regex_match(operand, CBYTES_REGEX)){
        return operandType::cBytesType;
    }else if (std::regex_match(operand, XBYTES_REGEX)){
        return operandType::xBytesType;
    }else if (std::regex_match(operand, NUMBER_REGEX)){
        return operandType::numberType;
    }else{
        return operandType::noMatch;
    }
}

std::string reader::printOutType(operandType type){
    switch (type){
        case operandType::noMatch:
            return "noMatch";
        case operandType::registerType:
            return "registerType";
        case operandType::literalType:
            return "literalType";
        case operandType::labelType:
            return "labelType";
        case operandType::expressionType:
            return "expressionType";
        case operandType::numberType:
            return "numberType";
        case operandType::hexType:
            return "hexType";
        case operandType::xBytesType:
            return "xBytesType";
        case operandType::cBytesType:
            return "cBytesType";
        case operandType::currPCType:
            return "currPCType";
        default:
            return "noMatch";
    }
}

std::vector<operandDetails> reader::getOperandList(){
    return operandList;
}

void reader::resetState(){
    currLine = 0;
    label = "", operation = "", operand = "";
    operandList.clear();
    isLabelValid = NULL, isOperationValid = NULL, isOperandValid = NULL;
}

bool reader::fileOpened(){
    return fileOpenedError;
}

bool isMemory(operandDetails operand){
    return (operand.type == operandType::posNumberType || operand.type == operandType::labelType ||
        operand.type == operandType::hexType || operand.type == operandType::expressionType||
        operand.type == operandType::literalType || (operand.type == operandType::numberType && operand.isImmediate)
    );
}

