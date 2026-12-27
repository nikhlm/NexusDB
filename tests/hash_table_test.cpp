
#include "nexusdb/storage/hash_table.hpp"

#include <iostream>
#include <string>
#include <vector>
#include <functional>
#include <stdexcept>

int main() {

    int passed = 0;
    int failed = 0;

    // Our test-checking function.
    auto check = [&](const std::string& name, bool condition) {

        if (condition) {
            std::cout << "[PASS] " << name << '\n';
            ++passed;
        }
        else {
            std::cout << "[FAIL] " << name << '\n';
            ++failed;
        }
    };

    // TEST 1: Insert and retrieve
    {
        nexusdb::HashTable db;

        db.set("name", "NexusDB");

        auto value = db.get("name");

        check(
            "Insert and retrieve",
            value.has_value() && value.value() == "NexusDB"
        );
    }

    // TEST 2: Update existing key
    {
        nexusdb::HashTable db;

        db.set("name", "NexusDB");
        db.set("name", "NexusDB v1.0");

        auto value = db.get("name");

        check(
            "Update existing key",
            value.has_value() && value.value() == "NexusDB v1.0"
        );
    }

    // TEST 3: Retrieve missing key
    {
        nexusdb::HashTable db;

        check(
            "Retrieve missing key",
            !db.get("missing").has_value()
        );
    }

    // TEST 4: Store empty value
    {
        nexusdb::HashTable db;

        db.set("empty", "");

        auto value = db.get("empty");

        check(
            "Store empty value",
            value.has_value() && value.value().empty()
        );
    }

    // TEST 5: Collision handling
    {
        constexpr std::size_t capacity = 16;

        nexusdb::HashTable db(capacity);

        std::vector<std::vector<std::string>> groups(capacity);

        // Find three keys mapping to the same bucket.
        for (int i = 0; i < 10000; ++i) {

            std::string key = "collision_" + std::to_string(i);

            std::size_t bucket =
                std::hash<std::string>{}(key) % capacity;

            groups[bucket].push_back(key);

            if (groups[bucket].size() == 3) {
                break;
            }
        }

        bool found = false;

        for (const auto& group : groups) {
            if (group.size() == 3) {
                found = true;
                break;
            }
        }

        if (found) {

            std::size_t bucket = 0;

            while (groups[bucket].size() != 3) {
                ++bucket;
            }

            db.set(groups[bucket][0], "value1");
            db.set(groups[bucket][1], "value2");
            db.set(groups[bucket][2], "value3");

            check(
                "Collision handling",
                db.get(groups[bucket][0]) == "value1" &&
                db.get(groups[bucket][1]) == "value2" &&
                db.get(groups[bucket][2]) == "value3"
            );
        }
        else {
            check("Collision handling", false);
        }
    }

    // TEST 6: Check existence
    {
        nexusdb::HashTable db;

        db.set("key1", "value1");

        check(
            "Exists operation",
            db.exists("key1") && !db.exists("unknown")
        );
    }

    // TEST 7: Delete existing key
    {
        nexusdb::HashTable db;

        db.set("key1", "value1");

        bool deleted = db.remove("key1");

        check(
            "Delete existing key",
            deleted && !db.exists("key1")
        );
    }

    // TEST 8: Delete nonexistent key
    {
        nexusdb::HashTable db;

        check(
            "Delete nonexistent key",
            !db.remove("unknown")
        );
    }

    // TEST 9: Dynamic resizing
    nexusdb::HashTable large_db(4);

    for (int i = 0; i < 1000; ++i) {
        large_db.set(
            "key" + std::to_string(i),
            "value" + std::to_string(i)
        );
    }

    check(
        "Dynamic resizing",
        large_db.size() == 1000 &&
        large_db.bucket_count() > 4 &&
        large_db.load_factor() <= 0.75
    );

    // TEST 10: Data integrity after rehashing
    bool integrity = true;

    for (int i = 0; i < 1000; ++i) {

        auto result = large_db.get(
            "key" + std::to_string(i)
        );

        if (!result.has_value() ||
            result.value() != "value" + std::to_string(i)) {

            integrity = false;
            break;
        }
    }

    check("Data integrity after rehashing", integrity);

    // TEST 11: Size tracking after deletion
    large_db.remove("key10");

    check(
        "Size tracking after deletion",
        large_db.size() == 999 &&
        !large_db.exists("key10")
    );

    // TEST 12: Updating must not increase size
    {
        nexusdb::HashTable db;

        db.set("name", "Nikhil");
        db.set("name", "NexusDB");

        auto value = db.get("name");

        check(
            "Updating preserves size",
            db.size() == 1 &&
            value.has_value() &&
            value.value() == "NexusDB"
        );
    }

    // TEST 13: Missing deletion preserves size
    {
        nexusdb::HashTable db;

        db.set("a", "1");
        db.set("b", "2");

        std::size_t old_size = db.size();

        bool deleted = db.remove("missing");

        check(
            "Missing deletion preserves size",
            !deleted && db.size() == old_size
        );
    }

    // TEST 14: Repeated insertion must not create duplicates
    {
        nexusdb::HashTable db;

        db.set("name", "First");
        db.set("name", "Second");
        db.set("name", "Third");

        auto value = db.get("name");

        check(
            "Repeated insertion creates no duplicates",
            db.size() == 1 &&
            value.has_value() &&
            value.value() == "Third"
        );
    }

    // TEST 15: Zero capacity must throw an exception
    {
        bool exception_caught = false;

        try {
            nexusdb::HashTable invalid_db(0);
        }
        catch (const std::invalid_argument&) {
            exception_caught = true;
        }

        check("Zero capacity rejected", exception_caught);
    }

    // TEST 16: Empty key
    {
        nexusdb::HashTable db;

        db.set("", "empty-key-value");

        auto value = db.get("");

        check(
            "Empty key handling",
            value.has_value() &&
            value.value() == "empty-key-value"
        );
    }

    // TEST 17: Large value
    {
        nexusdb::HashTable db;

        std::string large_value(1'000'000, 'X');

        db.set("large", large_value);

        auto result = db.get("large");

        check(
            "Large value handling",
            result.has_value() &&
            result.value() == large_value
        );
    }

    // FINAL SUMMARY
    std::cout << "\n========== TEST SUMMARY ==========\n";

    std::cout << "Passed: " << passed << '\n';
    std::cout << "Failed: " << failed << '\n';

    if (failed == 0) {
        std::cout << "All tests passed!\n";
        return 0;
    }

    std::cout << "Some tests failed!\n";
    return 1;
}
