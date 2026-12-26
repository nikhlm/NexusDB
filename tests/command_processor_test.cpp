#include "nexusdb/core/command_processor.hpp"

#include <iostream>
#include <string>

int main() {

    nexusdb::Database db;
    nexusdb::CommandProcessor processor(db);

    int passed = 0;
    int failed = 0;

    // A small test helper.
    auto check = [&](const std::string& test_name,
                     const std::string& actual,
                     const std::string& expected) {

        if (actual == expected) {
            std::cout << "[PASS] " << test_name << '\n';
            ++passed;
        } else {
            std::cout << "[FAIL] " << test_name
                      << " | Expected: " << expected
                      << " | Actual: " << actual << '\n';
            ++failed;
        }
    };

    // Test 1: PING
    check("PING command",
          processor.execute("PING"),
          "PONG");

    // Test 2: SET
    check("SET command",
          processor.execute("SET name NexusDB"),
          "OK");

    // Test 3: GET
    check("GET existing key",
          processor.execute("GET name"),
          "NexusDB");

    // Test 4: GET missing key
    check("GET missing key",
          processor.execute("GET unknown"),
          "NOT_FOUND");

    // Test 5: EXISTS true
    check("EXISTS existing key",
          processor.execute("EXISTS name"),
          "1");

    // Test 6: EXISTS false
    check("EXISTS missing key",
          processor.execute("EXISTS unknown"),
          "0");

    // Test 7: DELETE
    check("DELETE existing key",
          processor.execute("DELETE name"),
          "OK");

    // Test 8: DELETE again
    check("DELETE missing key",
          processor.execute("DELETE name"),
          "NOT_FOUND");

    // Test 9: Empty command
    check("Empty command",
          processor.execute(""),
          "ERROR: empty command");

    // Test 10: Unknown command
    check("Unknown command",
          processor.execute("INVALID"),
          "ERROR: unknown command");

    // Test 11: Missing key
    check("Missing key argument",
          processor.execute("GET"),
          "ERROR: missing key");

    // Test 12: Missing value
    check("Missing SET value",
          processor.execute("SET name"),
          "ERROR: missing value");

    // Test 13: Preserve spaces in value
    check("SET value containing spaces",
          processor.execute("SET project High Performance Database"),
          "OK");

    // Test 14: Retrieve value containing spaces
    check("GET value containing spaces",
          processor.execute("GET project"),
          "High Performance Database");

    // Test 15: PING with extra arguments
    check("PING with extra arguments",
          processor.execute("PING hello"),
          "ERROR: PING takes no arguments");

    // Test 16: GET with extra arguments
    check("GET with extra arguments",
          processor.execute("GET project extra"),
          "ERROR: too many arguments");

    std::cout << "\n========== TEST SUMMARY ==========\n";
    std::cout << "Passed: " << passed << '\n';
    std::cout << "Failed: " << failed << '\n';

    if (failed == 0) {
        std::cout << "All CommandProcessor tests passed!\n";
        return 0;
    }

    std::cout << "Some tests failed!\n";
    return 1;
}