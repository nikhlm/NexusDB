#include "nexusdb/core/database.hpp"

#include <cassert>
#include <iostream>

int main() {

    nexusdb::Database db;

    // Test 1: Insert and retrieve
    db.set("name", "NexusDB");

    assert(db.get("name").has_value());
    assert(db.get("name").value() == "NexusDB");

    std::cout << "Test 1 passed: Insert and retrieve\n";

    // Test 2: Update existing key
    db.set("name", "NexusDB v1.0");

    assert(db.get("name").value() == "NexusDB v1.0");

    std::cout << "Test 2 passed: Update existing key\n";

    // Test 3: Missing key
    assert(!db.get("missing").has_value());

    std::cout << "Test 3 passed: Missing key\n";

    // Test 4: Delete key
    assert(db.remove("name"));
    assert(!db.exists("name"));

    std::cout << "Test 4 passed: Delete key\n";

    // Test 5: Size tracking
    db.set("a", "1");
    db.set("b", "2");

    assert(db.size() == 2);

    std::cout << "Test 5 passed: Size tracking\n";

    std::cout << "\nAll 5 Database tests passed!\n";

    return 0;
}