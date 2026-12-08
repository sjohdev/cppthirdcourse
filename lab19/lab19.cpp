#include <iostream>
#include <array>

import finCalc;

int main() {
    FinancialCalculator calculator(0.05); // 5% interest rate    
    // Test compound interest calculation
    std::cout << "Testing compound interest calculation:" << std::endl;
    double interest = calculator.calculateCompoundInterest(1000.0, 3);
    std::cout << "Interest earned: $" << interest << std::endl;    
    // Test portfolio calculation
    std::cout << "\nTesting portfolio calculation:" << std::endl;
    std::array<double, 4> portfolio = {1500.0, 2300.0, 980.0, 1200.0};
    
    double totalValue = calculator.calculatePortfolioValue(portfolio);
    std::cout << "Total portfolio value: $" << totalValue << std::endl;    
    calculator.displayStats();    
    return 0;
}
