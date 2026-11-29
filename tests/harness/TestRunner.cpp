#include "TestRunner.h"

#include <cstdio>

void TestRunner::longText(char* buffer, int size, long value) {
    std::snprintf(buffer, static_cast<std::size_t>(size), "%ld", value);
}

const char* TestRunner::boolText(bool value) {
    if (value) {
        return "true";
    }
    return "false";
}

std::string TestRunner::escapeCell(const std::string& text) {
    std::string out;
    for (int i = 0; i < static_cast<int>(text.size()); ++i) {
        if (text[i] == '|') {
            out += "\\|";
        } else {
            out += text[i];
        }
    }
    return out;
}

void TestRunner::check(const char* suiteText, const char* caseText,
                       const char* inputText, const char* expectedText,
                       const char* actualText, bool passed) {
    if (passed) {
        std::printf("PASS %s/%s\n", suiteText, caseText);
    } else {
        std::printf("FAIL %s/%s expected=%s actual=%s\n",
                    suiteText, caseText, expectedText, actualText);
    }
    if (count >= MAX_CASES) {
        ++overflow;
        return;
    }
    suite[count] = suiteText;
    caseName[count] = caseText;
    input[count] = inputText;
    expected[count] = expectedText;
    actual[count] = actualText;
    passedFlags[count] = passed;
    ++count;
    if (passed) {
        ++passedCount;
    } else {
        ++failedCount;
    }
}

void TestRunner::checkInt(const char* suiteText, const char* caseText,
                          const char* inputText, long expected, long actual) {
    char expectedBuffer[32];
    char actualBuffer[32];
    longText(expectedBuffer, 32, expected);
    longText(actualBuffer, 32, actual);
    check(suiteText, caseText, inputText, expectedBuffer, actualBuffer,
          expected == actual);
}

void TestRunner::checkBool(const char* suiteText, const char* caseText,
                           const char* inputText, bool expected, bool actual) {
    check(suiteText, caseText, inputText, boolText(expected), boolText(actual),
          expected == actual);
}

void TestRunner::checkStr(const char* suiteText, const char* caseText,
                          const char* inputText, const char* expectedText,
                          const char* actualText) {
    check(suiteText, caseText, inputText, expectedText, actualText,
          std::string(expectedText) == std::string(actualText));
}

int TestRunner::passed() const {
    return passedCount;
}

int TestRunner::failed() const {
    return failedCount;
}

int TestRunner::total() const {
    return count;
}

void TestRunner::writeReport(const char* path) {
    std::FILE* file = std::fopen(path, "w");
    if (file == nullptr) {
        return;
    }
    std::fprintf(file, "# Test Report\n\n");
    std::fprintf(file, "| suite | case | input | expected | actual | result |\n");
    std::fprintf(file, "|---|---|---|---|---|---|\n");
    for (int i = 0; i < count; ++i) {
        const std::string a = escapeCell(suite[i]);
        const std::string b = escapeCell(caseName[i]);
        const std::string c = escapeCell(input[i]);
        const std::string d = escapeCell(expected[i]);
        const std::string e = escapeCell(actual[i]);
        std::fprintf(file, "| %s | %s | %s | %s | %s | %s |\n",
                     a.c_str(), b.c_str(), c.c_str(), d.c_str(), e.c_str(),
                     passedFlags[i] ? "PASS" : "FAIL");
    }
    std::fprintf(file, "\nTotal: %d, Passed: %d, Failed: %d\n",
                 count, passedCount, failedCount);
    if (overflow > 0) {
        std::fprintf(file, "Overflow: %d cases dropped\n", overflow);
    }
    std::fclose(file);
}

int TestRunner::summary() {
    if (failedCount == 0) {
        std::printf("all passed\n");
        return 0;
    }
    std::printf("some failed\n");
    return 1;
}
