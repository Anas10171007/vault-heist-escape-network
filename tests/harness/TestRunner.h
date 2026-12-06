#pragma once

#include <string>

struct TestRunner {

    static constexpr int MAX_CASES = 2000;

    std::string suite[MAX_CASES];
    std::string caseName[MAX_CASES];
    std::string input[MAX_CASES];
    std::string expected[MAX_CASES];
    std::string actual[MAX_CASES];
    bool passedFlags[MAX_CASES];
    int count;
    int passedCount;
    int failedCount;
    int overflow;

    TestRunner() : suite{}, caseName{}, input{}, expected{}, actual{},
                   passedFlags{}, count(0), passedCount(0), failedCount(0), overflow(0) {
    }

    void check(const char* suiteText, const char* caseText,
               const char* inputText, const char* expectedText,
               const char* actualText, bool passed);
    void checkInt(const char* suiteText, const char* caseText,
                  const char* inputText, long expected, long actual);
    void checkBool(const char* suiteText, const char* caseText,
                   const char* inputText, bool expected, bool actual);
    void checkStr(const char* suiteText, const char* caseText,
                  const char* inputText, const char* expectedText,
                  const char* actualText);

    int passed() const;
    int failed() const;
    int total() const;

    void writeReport(const char* path);
    int summary();

private:
    static void longText(char* buffer, int size, long value);
    static const char* boolText(bool value);
    static std::string escapeCell(const std::string& text);
};
