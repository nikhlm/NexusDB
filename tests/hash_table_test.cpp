#include "nexusdb/storage/hash_table.hpp"

#include <cassert>
#include <iostream>
#include <string>

int main() {
    nexusdb::HashTable db(1);

    // TEST 1: Insert and retrieve
    db.set("name", "NexusDB");

    auto value = db.get("name");

    assert(value.has_value());
    assert(value.value() == "NexusDB");

    std::cout << "Test 1 passed: Insert and retrieve\n";

    // TEST 2: Update an existing key
    db.set("name", "NexusDB v1.0");

    value = db.get("name");

    assert(value.has_value());
    assert(value.value() == "NexusDB v1.0");

    std::cout << "Test 2 passed: Update existing key\n";

    // TEST 3: Retrieve a missing key
    value = db.get("missing");

    assert(!value.has_value());

    std::cout << "Test 3 passed: Missing key\n";

    // TEST 4: Store an empty value
    db.set("empty", "");

    value = db.get("empty");

    assert(value.has_value());
    assert(value.value().empty());

    std::cout << "Test 4 passed: Empty value\n";

    // TEST 5: Handle collisions
    // Capacity is 1, so every key maps to the same bucket.
    db.set("key1", "value1");
    db.set("key2", "value2");
    db.set("key3", "value3");

    assert(db.get("key1").value() == "value1");
    assert(db.get("key2").value() == "value2");
    assert(db.get("key3").value() == "value3");

    std::cout << "Test 5 passed: Collision handling\n";

    // TEST 6: Check existence
    assert(db.exists("key1"));
    assert(!db.exists("unknown"));

    std::cout << "Test 6 passed: Exists operation\n";

    // TEST 7: Delete a key
    bool deleted = db.remove("key2");

    assert(deleted);
    assert(!db.exists("key2"));

    std::cout << "Test 7 passed: Delete operation\n";

    // TEST 8: Delete a nonexistent key
    deleted = db.remove("unknown");

    assert(!deleted);

    // TEST 9: Dynamic resizing

    nexusdb::HashTable large_db(4);

    for (int i = 0; i < 1000; ++i) {
        large_db.set(
            "key" + std::to_string(i),
            "value" + std::to_string(i)
        );
    }

    assert(large_db.size() == 1000);
    assert(large_db.bucket_count() > 4);
    assert(large_db.load_factor() <= 0.75);

    std::cout << "Test 9 passed: Dynamic resizing\n";


    // TEST 10: Data integrity after rehashing

    for (int i = 0; i < 1000; ++i) {
        auto result = large_db.get(
            "key" + std::to_string(i)
        );

        assert(result.has_value());

        assert(
            result.value() == "value" + std::to_string(i)
        );
    }

    std::cout << "Test 10 passed: Data integrity after rehashing\n";


    // TEST 11: Size tracking after deletion

    large_db.remove("key10");

    assert(large_db.size() == 999);
    assert(!large_db.exists("key10"));

#include <stdexcept>

// TEST 12: Updating must not increase size
nexusdb::HashTable edge_db;

edge_db.set("name", "Nikhil");
edge_db.set("name", "NexusDB");

assert(edge_db.size() == 1);
assert(edge_db.get("name").value() == "NexusDB");

std::cout << "Test 12 passed: Updating preserves size\n";

// TEST 13: Removing missing key preserves size
std::size_t old_size = edge_db.size();

assert(!edge_db.remove("missing"));

assert(edge_db.size() == old_size);

std::cout << "Test 13 passed: Missing deletion preserves size\n";

// TEST 14: Repeated insertion must not create duplicates
edge_db.set("name", "First");
edge_db.set("name", "Second");
edge_db.set("name", "Third");

assert(edge_db.size() == 1);
assert(edge_db.get("name").value() == "Third");

std::cout << "Test 14 passed: No duplicate keys\n";

// TEST 15: Zero capacity must throw an exception
bool exception_caught = false;

try {
    nexusdb::HashTable invalid_db(0);
} catch (const std::invalid_argument&) {
    exception_caught = true;
}

assert(exception_caught);

std::cout << "Test 15 passed: Zero capacity rejected\n";


    std::cout << "Test 15 passed: Size tracking after deletion\n";


    std::cout << "Test 15 passed: Delete missing key\n";

    
std::cout << "\nAll 15 tests passed! NexusDB HashTable is working.\n";
    return 0;
}