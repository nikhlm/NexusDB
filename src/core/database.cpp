
#include "nexusdb/core/database.hpp"

namespace nexusdb {

void Database::set(
    const std::string& key,
    const std::string& value
) {
    storage.set(key, value);
}

std::optional<std::string> Database::get(
    const std::string& key
) const {
    return storage.get(key);
}

bool Database::remove(
    const std::string& key
) {
    return storage.remove(key);
}

bool Database::exists(
    const std::string& key
) const {
    return storage.exists(key);
}

std::size_t Database::size() const {
    return storage.size();
}

}
