
#pragma once

#include "nexusdb/storage/hash_table.hpp"

#include <string>
#include <optional>

namespace nexusdb {

class Database {
public:

    Database() = default;

    void set(
        const std::string& key,
        const std::string& value
    );

    std::optional<std::string> get(
        const std::string& key
    ) const;

    bool remove(
        const std::string& key
    );

    bool exists(
        const std::string& key
    ) const;

    std::size_t size() const;

private:

    HashTable storage;
};

}
