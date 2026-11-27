#include "core/orchestrator.hpp"

#include <gtest/gtest.h>

TEST(Orchestrator, FirstTest) {
    EXPECT_EQ(4+4, 8);
}

TEST(Orchestrator, SecondTest) {
    EXPECT_EQ(3+2, 5);
}

TEST(Orchestrator, NotInitialized)
{
    EXPECT_FALSE(false);
    Orchestrator orchestrator;
    
    EXPECT_FALSE(orchestrator.isInitialized());
    
    

}