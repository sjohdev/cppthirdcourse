#include <iostream>
#include <exception>
#include <string>
class BankingException : public std::exception {
private:
    std::string message;
public:
    explicit BankingException(const std::string& msg) : message(msg) {}    
    const char* what() const noexcept override {
        return message.c_str();
    }
};

class NetworkException : public std::exception {
private:
    std::string message;
public:
    explicit NetworkException(const std::string& msg) : message(msg) {}    
    const char* what() const noexcept override {
        return message.c_str();
    }
};

void testBasicException() {
    try {
        bool networkError = false;
        bool bankError = true;
        if (networkError) {
            throw NetworkException("Basic network error occurred");
        } 
        if (bankError) {
            throw BankingException("Basic banking error occurred");
        }
    } catch (const BankingException& e) {
        std::cout << "Caught exception: " << e.what() << std::endl;
    } catch (const NetworkException& e) {
        std::cout << "Caught exception: " << e.what() << std::endl;
    }
}
int main() {
    testBasicException();
    return 0;
}
