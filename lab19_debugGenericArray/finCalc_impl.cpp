module;

#include <iostream>
#include <array>
#include <string>

module finCalc;

FinancialCalculator::FinancialCalculator(double rate) : interestRate(rate), calculationCount(0) {}   

// Bug: Compound interest calculation has logic error
double FinancialCalculator::calculateCompoundInterest(double principal, int years) {
    calculationCount++;
    double result = principal;        
    // Intentional bug: off-by-one error in loop
    //for (int i = 0; i < years; i++) {
    // Fix off-by-one error: 
    for (int i = 1; i < years; i++) {
        result = result * (1 + interestRate);
    }        
    return result - principal; // Return only the interest earned
} 

void FinancialCalculator::displayStats() const {
    std::cout << "Calculations performed: " << calculationCount << std::endl;
    std::cout << "Interest rate: " << interestRate * 100 << "%" << std::endl;
}

