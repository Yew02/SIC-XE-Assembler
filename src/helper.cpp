#include "helper.hpp"

std::string toUpperCase(const std::string& str) {
    std::string result = str;  // Make a copy of the input string

    // Loop through each character of the string
    for (char& ch : result) {
        ch = std::toupper(ch);  // Convert the character to uppercase
    }

    return result;  // Return the modified string
}

bool isNumeric(const std::string& str) {
    // Check if the string is empty
    if (str.empty()) {
        return false;
    }

    // Loop through each character in the string
    for (char ch : str) {
        if (!std::isdigit(ch)) {  // If a character is not a digit
            return false;
        }
    }

    return true;  // All characters are digits
}

std::string trim(const std::string& str) {
    auto start = str.find_first_not_of(" \t\n\r");
    auto end = str.find_last_not_of(" \t\n\r");
    return (start == std::string::npos) ? "" : str.substr(start, end - start + 1);
}

std::string int2HexStr(int num, int width) {
    std::stringstream ss;
    ss << std::hex << num;
    std::string result = ss.str();
    std::cout << "num: " << num << " result: " << result << std::endl;
    if(result.length() > width && num >=0){ 
        std::cerr << "Warning convert int to hex: width is not enough" << std::endl;
        std::cerr << "num: " << num << " width: " << width << std::endl;
        return "ERROR";
    }else if(result.length() > width && num < 0){
        return result.substr(result.length() - width, result.length());
    }
    return std::string(width - result.length(), '0') + result;
}

std::string ascii2HexStr(const std::string& str) {
    std::string result;
    for (char ch : str) {
        result += int2HexStr(ch, 2);
    }
    return result;
}

int hexStr2Int(const std::string& hexStr) {
    if (hexStr.empty()) {
        throw std::invalid_argument("Input string is empty.");
    }

    size_t startIndex = 0;
    while (startIndex < hexStr.length() && hexStr[startIndex] == '0') {
        startIndex++;
    }

    if (startIndex == hexStr.length()) {
        return 0;
    }

    for (size_t i = startIndex; i < hexStr.length(); ++i) {
        char c = hexStr[i];
        if (!((c >= '0' && c <= '9') || (c >= 'a' && c <= 'f') || (c >= 'A' && c <= 'F'))) {
            std::cerr << "Invalid hexadecimal string :" << hexStr <<"/end" << std::endl; 
            throw std::invalid_argument("Invalid hexadecimal string.");
        }
    }

    unsigned int result = 0;
    for (size_t i = startIndex; i < hexStr.length(); ++i) {
        char c = hexStr[i];
        int digit = 0;
        if (c >= '0' && c <= '9') {
            digit = c - '0';
        } else if (c >= 'a' && c <= 'f') {
            digit = 10 + (c - 'a');
        } else if (c >= 'A' && c <= 'F') {
            digit = 10 + (c - 'A');
        }
        result = result * 16 + digit;
    }

    constexpr unsigned int signBit = 1u << (sizeof(int) * 8 - 1);
    if (result & signBit) {
        result = ~result + 1;
        return -static_cast<int>(result);
    }

    return static_cast<int>(result);
}



std::string int2bin(int num, int width) {
    std::string result;
    while (num > 0) {
        result = std::to_string(num % 2) + result;
        num /= 2;
    }
    return std::string(width - result.length(), '0') + result;
}

int bin2int(const std::string& str) {
    int result = 0;
    for (char ch : str) {
        result = result * 2 + (ch - '0');
    }
    return result;
}

std::string bin2hex(const std::string& str) {
    int num = bin2int(str);
    return int2HexStr(num, (str.length() + 3) / 4);
}

std::string str2hex(const std::string& str) {
    std::string result;
    for (char ch : str) {
        result += int2HexStr(ch, 2);
    }
    return result;
}