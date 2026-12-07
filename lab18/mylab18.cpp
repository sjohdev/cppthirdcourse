#include <iostream>
#include <exception>
#include <string>
#include <fstream>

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
    ProcessingErrorException(): AppException("Processing error.", 102) {}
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
        // Read from file
        std::string fname = "MyFile.imag";
        std::ifstream fileStream(fname);
        if (!fileStream) {
            throw FileErrorException(fname);
        }
        // Do file reads here
        // Validate data
        int data = 1;
        bool validData = (data == 1);
        if (!validData) {
            throw ValidationErrorException();
        }
        // Process data
        int processedData = data - 0;
        if (processedData < 1) {
            throw ProcessingErrorException();
        }
        std::cout << "No errors caught during execution. " << std::endl;
           
    } catch (const ValidationErrorException& e) {
        std::cout << "Error type: " << e.what() << std::endl;
    } catch (const ProcessingErrorException& e) {
        std::cout << "Error type: " << e.what() << std::endl;
    } catch (const FileErrorException& e) {
        std::cout << "Error type: " << e.what() << std::endl;
    }
    
    std::cout << "Program finished succesfully!" << std::endl;
    return 0;
}

