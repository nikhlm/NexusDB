#include "nexusdb/core/database.hpp"
#include "nexusdb/core/command_processor.hpp"

#include <iostream>
#include <string>

int main() {

    // Create the database.
    nexusdb::Database database;

    // Connect the command processor to the database.
    nexusdb::CommandProcessor processor(database);

    std::string command;

    std::cout << "================================\n";
    std::cout << "       Welcome to NexusDB       \n";
    std::cout << "================================\n";
    std::cout << "Type EXIT to quit.\n\n";

    // REPL loop
    while (true) {

        std::cout << "NexusDB> ";

        // Read user input.
        if (!std::getline(std::cin, command)) {
            break;
        }

        // Exit the application.
        if (command == "EXIT" || command == "QUIT") {
            std::cout << "Shutting down NexusDB...\n";
            break;
        }

        // Process the command.
        std::string response = processor.execute(command);

        // Display the response.
        std::cout << response << '\n';
    }

    return 0;
}