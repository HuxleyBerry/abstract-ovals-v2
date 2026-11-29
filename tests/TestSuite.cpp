#include "TestSuite.h"
#include <iostream>

namespace {
    constexpr const char* redSequence = "\033[31m";
    constexpr const char* greenSequence = "\033[32m";
    constexpr const char* clearSequence = "\033[0m";
}

void TestSuite::setUp() {}

void TestSuite::tearDown() {}

void TestSuite::runAllTests() {
    for (const auto& [ testFunc, name ] : m_testFunctions ) {
        setUp();
        std::cout << greenSequence << "\tRunning " << name << " test" << clearSequence << "\n";
        try {
            testFunc();
        } catch (const TestException& ex) {
            std::cout << redSequence << "\tTest \"" << name << "\" failed with the following error:\n\t" << ex.what() << clearSequence << "\n";
        }
        catch (const std::exception& ex) {
            std::cout << redSequence << "\tTest \"" << name << "\" failed with an unexpected exception:\n\t" << ex.what() << clearSequence << "\n";
        }
        tearDown();
    }
}

void TestSuite::addFunctionToSuite(const std::function<void()>& fun, const char* name) {
    std::string funcName = std::string(name);
    m_testFunctions.push_back({fun, funcName});
}