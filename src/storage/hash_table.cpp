#include "nexusdb/storage/hash_table.hpp"

#include <functional>
#include <stdexcept>
#include <utility>
#include <limits>

namespace nexusdb
{

    HashTable::HashTable(std::size_t capacity)
        : buckets(capacity)
    {

        if (capacity == 0)
        {
            throw std::invalid_argument(
                "Hash table capacity cannot be zero");
        }
    }

    std::size_t HashTable::hash(
        const std::string &key) const
    {
        return std::hash<std::string>{}(key) % buckets.size();
    }

    void HashTable::set(
        const std::string &key,
        const std::string &value)
    {
        // Update existing key.
        std::size_t index = hash(key);

        for (Entry &entry : buckets[index])
        {
            if (entry.key == key)
            {
                std::string new_value(value);
                entry.value.swap(new_value);
                return;
            }
        }

        // Prevent size overflow.
        if (size_ == std::numeric_limits<std::size_t>::max())
        {
            throw std::length_error("Hash table size limit reached");
        }

        // Resize before inserting if necessary.
        if (static_cast<double>(size_ + 1) / buckets.size() > max_load_factor_)
        {

            // Prevent capacity overflow.
            if (buckets.size() > buckets.max_size() / 2)
            {
                throw std::length_error("Hash table capacity limit reached");
            }

            rehash(buckets.size() * 2);
        }

        // Recalculate index after resizing.
        index = hash(key);

        buckets[index].push_back({key, value});

        ++size_;
    }

    std::optional<std::string> HashTable::get(
        const std::string &key) const
    {

        std::size_t index = hash(key);

        for (const Entry &entry : buckets[index])
        {
            if (entry.key == key)
            {
                return entry.value;
            }
        }

        return std::nullopt;
    }

    bool HashTable::remove(const std::string &key)
    {

        std::size_t index = hash(key);

        auto &bucket = buckets[index];

        for (auto it = bucket.begin(); it != bucket.end(); ++it)
        {
            if (it->key == key)
            {
                bucket.erase(it);
                --size_;
                return true;
            }
        }

        return false;
    }

    bool HashTable::exists(const std::string &key) const
    {
        return get(key).has_value();
    }

    std::size_t HashTable::size() const
    {
        return size_;
    }

    std::size_t HashTable::bucket_count() const
    {
        return buckets.size();
    }

    double HashTable::load_factor() const
    {
        return static_cast<double>(size_) / buckets.size();
    }

    void HashTable::rehash(std::size_t new_capacity)
    {

        // Step 1: Create a new bucket array.
        std::vector<std::list<Entry>> new_buckets(new_capacity);

        // Step 2: Copy all existing entries.
        for (const auto &bucket : buckets)
        {

            for (const Entry &entry : bucket)
            {

                std::size_t new_index =
                    std::hash<std::string>{}(entry.key) % new_capacity;

                new_buckets[new_index].push_back(entry);
            }
        }

        // Step 3: Replace old buckets only after copying succeeds.
        buckets.swap(new_buckets);
    }

}
