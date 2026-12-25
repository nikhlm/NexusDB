cmake_minimum_required(VERSION 3.20)

project(NexusDB VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Main application
add_executable(nexusdb
    src/main.cpp
    src/storage/hash_table.cpp
)

target_include_directories(nexusdb PRIVATE include)

# HashTable tests
add_executable(hash_table_test
    tests/hash_table_test.cpp
    src/storage/hash_table.cpp
)

target_include_directories(hash_table_test PRIVATE include)

enable_testing()

add_test(NAME HashTableTests COMMAND hash_table_test)
# HashTable benchmark
add_executable(hash_table_benchmark
    benchmarks/hash_table_benchmark.cpp
    src/storage/hash_table.cpp
)

target_include_directories(hash_table_benchmark PRIVATE include)