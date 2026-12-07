#include <iostream>
#include <exception>
#include <string>

class AppException : public std::exception {
protected: 
    std::string errorMsg;
    int errorCode;
public: 
    AppException(const std::string& msg, int code = 0): errorMsg(msg), errorCode(code) 
    {}
    
    const char* what() const noexcept override {
        return errorMsg.c_str();
    }  
};

class FileErrorException : public AppException { 
public: 
    FileErrorException(std::string& filename): 
        AppException("FileIO error while accessing " + filename, 101) {}
};

class ValidationErrorException : public AppException { 
public: 
    ValidationErrorException(): AppException("Validation error.", 201) {}
};

class ProcessingErrorException : public AppException { 
public: 
    ProcessingErrorException(): AppException("Processing error.", 302) {}
};

/*
class InsufficientFundsException : public BankingException {
public:
    InsufficientFundsException(double requested, double available) 
    : BankingException("Insufficient funds: requested $" + std::to_string(requested) + 
      ", available $" + std::to_string(available), 1001) {}
};
*/

int main() {
    try {
        throw ValidationErrorException();
    } catch (const ValidationErrorException& e) {
        std::cout << "Error type: " << e.what() << std::endl;
    }
    
    return 0;
}
