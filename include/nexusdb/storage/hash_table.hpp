#pragma once

#include <string>
#include <vector>
#include <list>
#include <optional>
#include <cstddef>

namespace nexusdb {

struct Entry {
    std::string key;
    std::string value;
};

class HashTable {
public:
    explicit HashTable(std::size_t capacity = 16);

    void set(const std::string& key, const std::string& value);

    std::optional<std::string> get(const std::string& key) const;

    bool remove(const std::string& key);

    bool exists(const std::string& key) const;

    std::size_t size() const;

    std::size_t bucket_count() const;

    double load_factor() const;

private:
    std::vector<std::list<Entry>> buckets;

    std::size_t size_ = 0;

    const double max_load_factor_ = 0.75;

    std::size_t hash(const std::string& key) const;

    void rehash(std::size_t new_capacity);
};

}