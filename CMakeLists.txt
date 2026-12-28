cmake_minimum_required(VERSION 3.20)

project(NexusDB VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Main application
add_executable(nexusdb
    src/main.cpp
    src/storage/hash_table.cpp
    src/core/database.cpp
    src/core/command_processor.cpp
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
# Database tests
add_executable(database_test
    tests/database_test.cpp
    src/core/database.cpp
    src/storage/hash_table.cpp
)

target_include_directories(database_test PRIVATE include)

add_test(NAME DatabaseTests COMMAND database_test)
# CommandProcessor tests
add_executable(command_processor_test
    tests/command_processor_test.cpp
    src/core/command_processor.cpp
    src/core/database.cpp
    src/storage/hash_table.cpp
)
add_executable(protocol_test
    tests/protocol_test.cpp
    src/network/protocol.cpp
)

target_include_directories(protocol_test PRIVATE include)
target_include_directories(command_processor_test PRIVATE include)

add_test(
    NAME CommandProcessorTests
    COMMAND command_processor_test
)
add_test(NAME ProtocolTests COMMAND protocol_test)