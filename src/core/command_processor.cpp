#include "nexusdb/core/command_processor.hpp"

#include <sstream>

namespace nexusdb {

// Constructor
CommandProcessor::CommandProcessor(Database& database)
    : database(database) {
}

// Process a command and return its response.
std::string CommandProcessor::execute(
    const std::string& command
) {

    std::istringstream input(command);

    std::string operation;

    // Extract the operation.
    if (!(input >> operation)) {
        return "ERROR: empty command";
    }

    // PING command
    if (operation == "PING") {

        std::string extra;

        if (input >> extra) {
            return "ERROR: PING takes no arguments";
        }

        return "PONG";
    }

    // Reject unknown commands.
    if (operation != "SET" &&
        operation != "GET" &&
        operation != "DELETE" &&
        operation != "EXISTS") {

        return "ERROR: unknown command";
    }

    // Extract the key.
    std::string key;

    if (!(input >> key)) {
        return "ERROR: missing key";
    }

    // SET command
    if (operation == "SET") {

        std::string value;

        // Read everything remaining as the value.
        std::getline(input, value);

        // Remove leading whitespace before the value.
        std::size_t start = value.find_first_not_of(" \t");

        if (start == std::string::npos) {
            return "ERROR: missing value";
        }

        value = value.substr(start);

        database.set(key, value);

        return "OK";
    }

    // GET, DELETE and EXISTS accept only one key.
    std::string extra;

    if (input >> extra) {
        return "ERROR: too many arguments";
    }

    // GET command
    if (operation == "GET") {

        auto result = database.get(key);

        if (!result.has_value()) {
            return "NOT_FOUND";
        }

        return result.value();
    }

    // DELETE command
    if (operation == "DELETE") {

        if (database.remove(key)) {
            return "OK";
        }

        return "NOT_FOUND";
    }

    // EXISTS command
    if (operation == "EXISTS") {

        return database.exists(key) ? "1" : "0";
    }

    return "ERROR: unknown command";
}

}
