
#include "nexusdb/network/protocol.hpp"

#include <stdexcept>
#include <limits>

namespace nexusdb::network {

namespace {

// Writes a 32-bit integer in big-endian format.
void write_uint32(
    std::vector<std::uint8_t>& output,
    std::uint32_t value
) {
    output.push_back(
        static_cast<std::uint8_t>((value >> 24) & 0xFF)
    );

    output.push_back(
        static_cast<std::uint8_t>((value >> 16) & 0xFF)
    );

    output.push_back(
        static_cast<std::uint8_t>((value >> 8) & 0xFF)
    );

    output.push_back(
        static_cast<std::uint8_t>(value & 0xFF)
    );
}

// Reads a 32-bit integer in big-endian format.
std::uint32_t read_uint32(
    const std::vector<std::uint8_t>& input,
    std::size_t offset
) {
    if (offset > input.size() ||
        input.size() - offset < 4) {
        throw std::runtime_error(
            "Not enough bytes to read uint32"
        );
    }

    return
        (static_cast<std::uint32_t>(input[offset]) << 24) |
        (static_cast<std::uint32_t>(input[offset + 1]) << 16) |
        (static_cast<std::uint32_t>(input[offset + 2]) << 8) |
        static_cast<std::uint32_t>(input[offset + 3]);
}

// Checks whether a message type is supported.
bool is_valid_message_type(std::uint8_t type) {
    switch (static_cast<MessageType>(type)) {
        case MessageType::PING:
        case MessageType::SET:
        case MessageType::GET:
        case MessageType::DELETE_KEY:
        case MessageType::EXISTS:
        case MessageType::OK:
        case MessageType::ERROR:
            return true;

        default:
            return false;
    }
}

}

// --------------------------------------------------
// SERIALIZATION
// --------------------------------------------------

std::vector<std::uint8_t> serialize(const Message& message) {

    if (message.payload.size() > MAX_PAYLOAD_SIZE) {
        throw std::length_error("Payload exceeds maximum size");
    }

    std::uint8_t type =
        static_cast<std::uint8_t>(message.type);

    if (!is_valid_message_type(type)) {
        throw std::invalid_argument("Invalid message type");
    }

    std::vector<std::uint8_t> output;

    output.reserve(10 + message.payload.size());

    // 1. Magic number (4 bytes)
    write_uint32(output, MAGIC_NUMBER);

    // 2. Protocol version (1 byte)
    output.push_back(PROTOCOL_VERSION);

    // 3. Message type (1 byte)
    output.push_back(type);

    // 4. Payload length (4 bytes)
    write_uint32(
        output,
        static_cast<std::uint32_t>(message.payload.size())
    );

    // 5. Payload bytes
    for (unsigned char byte : message.payload) {
        output.push_back(byte);
    }

    return output;
}

// --------------------------------------------------
// DESERIALIZATION
// --------------------------------------------------

Message deserialize(const std::vector<std::uint8_t>& data) {

    constexpr std::size_t HEADER_SIZE = 10;

    // Check minimum header size.
    if (data.size() < HEADER_SIZE) {
        throw std::runtime_error("Incomplete packet header");
    }

    // Read and validate magic number.
    std::uint32_t magic = read_uint32(data, 0);

    if (magic != MAGIC_NUMBER) {
        throw std::runtime_error("Invalid packet magic number");
    }

    // Validate protocol version.
    if (data[4] != PROTOCOL_VERSION) {
        throw std::runtime_error("Unsupported protocol version");
    }

    // Validate message type.
    std::uint8_t raw_type = data[5];

    if (!is_valid_message_type(raw_type)) {
        throw std::runtime_error("Invalid message type");
    }

    // Read payload length.
    std::uint32_t payload_length = read_uint32(data, 6);

    if (payload_length > MAX_PAYLOAD_SIZE) {
        throw std::runtime_error("Payload exceeds maximum size");
    }

    // Validate packet size.
    if (data.size() - HEADER_SIZE != payload_length) {
        throw std::runtime_error("Packet size does not match payload length");
    }

    // Extract payload.
    std::string payload;

    payload.reserve(payload_length);

    for (std::size_t i = HEADER_SIZE; i < data.size(); ++i) {
        payload.push_back(static_cast<char>(data[i]));
    }

    return {
        static_cast<MessageType>(raw_type),
        std::move(payload)
    };
}

}

