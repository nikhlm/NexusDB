
#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace nexusdb::network {

// Identifies packets belonging to NexusDB.
constexpr std::uint32_t MAGIC_NUMBER = 0x4E584442;

// Current protocol version.
constexpr std::uint8_t PROTOCOL_VERSION = 1;

// Maximum allowed payload: 16 MB.
constexpr std::uint32_t MAX_PAYLOAD_SIZE = 16 * 1024 * 1024;

// Identifies the kind of message.
enum class MessageType : std::uint8_t {
    PING = 1,
    SET = 2,
    GET = 3,
    DELETE_KEY = 4,
    EXISTS = 5,

    OK = 100,
    ERROR = 101
};

// Represents a decoded protocol message.
struct Message {
    MessageType type;
    std::string payload;
};

// Encodes a message into bytes.
std::vector<std::uint8_t> serialize(const Message& message);

// Decodes bytes into a message.
Message deserialize(const std::vector<std::uint8_t>& data);

}
