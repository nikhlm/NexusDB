# NexusDB

**A C++17 in-memory key-value database built from scratch.**

NexusDB is a systems-programming project focused on understanding how database engines work internally — from hash-based storage and command processing to networking, concurrency, and persistence.

The project is being developed incrementally, with an emphasis on correctness, performance measurement, clean architecture, and engineering fundamentals.

> **Development status:** Early development. The current implementation provides an in-memory storage engine and a command-processing layer. Networking, concurrency, and persistence are planned.

## Current Features

- Custom hash table using separate chaining.
- Dynamic hash-table resizing based on load factor.
- Key-value insertion, retrieval, updating, and deletion.
- Database abstraction over the storage engine.
- Command processor supporting:
  - `PING`
  - `SET`
  - `GET`
  - `DELETE`
  - `EXISTS`
- Values containing spaces are supported by the text command processor.
- Unit tests for storage, database operations, and command processing.
- CMake-based build system.
- Preliminary comparison benchmark against `std::unordered_map`.

## Architecture

The current architecture separates storage, database operations, and command processing.

```text
                 User Input
                     |
                     v
             Command Processor
                     |
                     v
                 Database
                     |
                     v
                Hash Table
                     |
                     v
              In-Memory Data
```

### Project Structure

```text
NexusDB/
|
|-- benchmarks/
|   |-- hash_table_benchmark.cpp
|
|-- docs/
|
|-- include/
|   |-- nexusdb/
|       |-- core/
|       |   |-- database.hpp
|       |   |-- command_processor.hpp
|       |
|       |-- storage/
|           |-- hash_table.hpp
|
|-- src/
|   |-- core/
|   |   |-- database.cpp
|   |   |-- command_processor.cpp
|   |
|   |-- storage/
|   |   |-- hash_table.cpp
|   |
|   |-- main.cpp
|
|-- tests/
|   |-- hash_table_test.cpp
|   |-- database_test.cpp
|   |-- command_processor_test.cpp
|
|-- CMakeLists.txt
|-- README.md
```

## Technology Stack

| Technology | Purpose |
|---|---|
| C++17 | Core implementation |
| CMake | Build configuration |
| Git | Version control |
| GoogleTest | Not currently used; tests are standalone executables |

## Getting Started

### Requirements

- C++17-compatible compiler
- CMake 3.20 or newer
- Git

### Clone the Repository

```bash
git clone https://github.com/nikhlm/NexusDB.git
cd NexusDB
```

### Build

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

### Run the Database

```bash
./build/nexusdb
```

### Run Tests

```bash
ctest --test-dir build --output-on-failure
```

## Command Examples

The command processor currently supports the following operations:

| Command | Description | Example |
|---|---|---|
| `PING` | Check command processor response | `PING` |
| `SET` | Insert or update a key | `SET name NexusDB` |
| `GET` | Retrieve a value | `GET name` |
| `DELETE` | Remove a key | `DELETE name` |
| `EXISTS` | Check whether a key exists | `EXISTS name` |

Example session:

```text
NexusDB> PING
PONG

NexusDB> SET language C++
OK

NexusDB> GET language
C++

NexusDB> EXISTS language
1

NexusDB> DELETE language
OK
```

## Storage Engine Design

The current storage engine uses a hash table implemented with:

- `std::vector` for bucket management.
- `std::list` for separate chaining.
- `std::hash<std::string>` for key hashing.
- Dynamic resizing when the load factor exceeds 0.75.

### Complexity

| Operation | Average | Worst case |
|---|---:|---:|
| Insert | O(1) | O(n) |
| Lookup | O(1) | O(n) |
| Delete | O(1) | O(n) |

These are expected hash-table complexities, assuming a reasonably distributed hash function.

## Testing

The project currently includes three test suites:

- HashTable tests
- Database tests
- CommandProcessor tests

Run all registered tests using:

```bash
ctest --test-dir build --output-on-failure
```

The current development milestone has passed all three registered CTest suites.

## Roadmap

The following features are planned, not yet implemented.

- [x] Custom hash-table storage engine
- [x] Dynamic resizing
- [x] Database abstraction
- [x] Command processor
- [x] Basic command support
- [x] Initial automated tests
- [ ] TCP server and client
- [ ] Binary-safe network protocol
- [ ] Concurrent client handling
- [ ] Thread pool
- [ ] Thread-safe storage
- [ ] Write-Ahead Log (WAL)
- [ ] Snapshotting and crash recovery
- [ ] Benchmarking and performance optimization
- [ ] Robustness and stress testing

## Project Goals

NexusDB is intended to explore important systems-engineering concepts:

- Data structures and memory management
- Database storage-engine design
- Networking and socket programming
- Multithreading and synchronization
- File I/O and crash recovery
- Performance benchmarking and optimization

## License

No open-source license has been selected yet.