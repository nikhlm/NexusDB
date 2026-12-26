#pragma once

#include "nexusdb/core/database.hpp"

#include <string>

namespace nexusdb {

class CommandProcessor {

public:

    explicit CommandProcessor(Database& database);

    std::string execute(const std::string& command);

private:

    Database& database;
};

}
