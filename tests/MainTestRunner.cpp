#include <iostream>
#include <string>
#include "TestSuite.h"
#include "TestAbstractOvalFinder.h"
#include "TestAbstractOvalUtils.h"
#include "TestAlgoX.h"
#include "TestMinimalImage.h"
#include "TestSymmetricGroupUtils.h"

#define RunTestSuite(SuiteName) { SuiteName s = SuiteName(); runTestSuite(s, #SuiteName); }

namespace {
    constexpr const char* greenSequence = "\033[32m";
    constexpr const char* clearSequence = "\033[0m";
}

void runTestSuite(TestSuite& suite, const char* name) {
    std::cout << greenSequence << "Running " << std::string(name) << " Test Suite" << clearSequence << "\n";
    suite.runAllTests();
}

int main() {
    RunTestSuite(TestSymmetricGroupUtils);
    RunTestSuite(TestAlgoX);
    RunTestSuite(TestAbstractOvalFinder);
    RunTestSuite(TestAbstractOvalUtils);
    RunTestSuite(TestMinimalImage);
}