#include <gtest/gtest.h>

import finCalc;

TEST(FinCalcTests, calculations) {
    FinancialCalculator calculator(0.1); // 5% interest rate  
    double result = calculator.calculateCompoundInterest(100.0, 3);
    
    // This test fails due to inevitable round-off errors:
    //EXPECT_DOUBLE_EQ(result, 21.0);
    
    // This test will instead pass without errors: 
    double delta = 0.0001;
    EXPECT_TRUE((result > 21.0 - delta) && (result < 21.0 + delta));
    
    // portfolio sum test: 
    std::array<double, 2> investments = {50, 80};
    double result2 = calculator.calculatePortfolioValue(investments);
    EXPECT_TRUE((result2 > 130.0 - delta) && (result2 < 130.0 + delta));
}

int main(int argc, char **argv) {
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}

