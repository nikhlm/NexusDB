
#include "nexusdb/network/protocol.hpp"

#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

using namespace nexusdb::network;

int passed = 0;
int failed = 0;

void check(bool condition, const std::string& test_name) {
    if (condition) {
        std::cout << "[PASS] " << test_name << "\n";
        ++passed;
    } else {
        std::cout << "[FAIL] " << test_name << "\n";
        ++failed;
    }
}

template <typename Function>
void check_throws(
    Function function,
    const std::string& test_name
) {
    try {
        function();
        check(false, test_name);
    } catch (const std::exception&) {
        check(true, test_name);
    }
}

int main() {

    // Test 1: Basic serialization and deserialization.
    {
        Message original {
            MessageType::SET,
            "name=Nikhil"
        };

        auto bytes = serialize(original);
        auto decoded = deserialize(bytes);

        check(
            decoded.type == original.type &&
            decoded.payload == original.payload,
            "Basic serialization and deserialization"
        );
    }

    // Test 2: Correct header size.
    {
        Message message {
            MessageType::PING,
            ""
        };

        auto bytes = serialize(message);

        check(
            bytes.size() == 10,
            "Header is exactly 10 bytes"
        );
    }

    // Test 3: Empty payload.
    {
        Message original {
            MessageType::PING,
            ""
        };

        auto decoded = deserialize(serialize(original));

        check(
            decoded.payload.empty(),
            "Empty payload"
        );
    }

    // Test 4: Payload containing spaces.
    {
        Message original {
            MessageType::SET,
            "hello world"
        };

        auto decoded = deserialize(serialize(original));

        check(
            decoded.payload == original.payload,
            "Payload containing spaces"
        );
    }

    // Test 5: Binary data containing null bytes.
    {
        std::string binary_payload;
        binary_payload.push_back('A');
        binary_payload.push_back('\0');
        binary_payload.push_back('B');
        binary_payload.push_back('\0');
        binary_payload.push_back('C');

        Message original {
            MessageType::SET,
            binary_payload
        };

        auto decoded = deserialize(serialize(original));

        check(
            decoded.payload == binary_payload &&
            decoded.payload.size() == 5,
            "Binary payload containing null bytes"
        );
    }

    // Test 6: Payload containing newline.
    {
        Message original {
            MessageType::SET,
            "line1\nline2"
        };

        auto decoded = deserialize(serialize(original));

        check(
            decoded.payload == original.payload,
            "Payload containing newline"
        );
    }

    // Test 7: Invalid magic number.
    {
        Message original {
            MessageType::PING,
            ""
        };

        auto bytes = serialize(original);
        bytes[0] = 0;

        check_throws(
            [&]() { deserialize(bytes); },
            "Reject invalid magic number"
        );
    }

    // Test 8: Unsupported version.
    {
        auto bytes = serialize({MessageType::PING, ""});
        bytes[4] = 99;

        check_throws(
            [&]() { deserialize(bytes); },
            "Reject unsupported version"
        );
    }

    // Test 9: Invalid message type.
    {
        auto bytes = serialize({MessageType::PING, ""});
        bytes[5] = 99;

        check_throws(
            [&]() { deserialize(bytes); },
            "Reject invalid message type"
        );
    }

    // Test 10: Incomplete header.
    {
        std::vector<std::uint8_t> bytes = {1, 2, 3, 4};

        check_throws(
            [&]() { deserialize(bytes); },
            "Reject incomplete header"
        );
    }

    // Test 11: Incorrect payload length.
    {
        auto bytes = serialize({MessageType::SET, "hello"});

        // Change the last byte of the declared length.
        bytes[9] = 10;

        check_throws(
            [&]() { deserialize(bytes); },
            "Reject incorrect payload length"
        );
    }

    // Test 12: Extra bytes after payload.
    {
        auto bytes = serialize({MessageType::SET, "hello"});
        bytes.push_back(99);

        check_throws(
            [&]() { deserialize(bytes); },
            "Reject extra packet bytes"
        );
    }

    // Test 13: Invalid outgoing message type.
    {
        Message invalid {
            static_cast<MessageType>(99),
            ""
        };

        check_throws(
            [&]() { serialize(invalid); },
            "Reject invalid outgoing message type"
        );
    }

    std::cout << "\n================================\n";
    std::cout << "Protocol test results\n";
    std::cout << "Passed: " << passed << "\n";
    std::cout << "Failed: " << failed << "\n";
    std::cout << "================================\n";

    return failed == 0 ? 0 : 1;
}

