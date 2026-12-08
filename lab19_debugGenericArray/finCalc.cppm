module;

#include <array>
#include <cstddef>

export module finCalc;
export class FinancialCalculator {
    private:
    double interestRate;
    int calculationCount;    
public:
    FinancialCalculator(double rate);
    double calculateCompoundInterest(double principal, int years);
    
    // Templated functions need to be defined directly in the .cpm module file and 
    // NOT in the _impl.cpp file: 
    template<std::size_t SIZE>
    double calculatePortfolioValue(const std::array<double, SIZE>& investments) {
        calculationCount++;
        double total = 0.0;        
        // Intentional bug: potential out-of-bounds access
        //for (size_t i = 0; i <= investments.size(); i++) {
        // Fix for out-of-bounds error: 
        for (size_t i = 0; i < investments.size(); i++) {
            total += investments[i];
        }        
        return total;
    }
    void displayStats() const;
};
