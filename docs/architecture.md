# NexusDB Architecture

## Overview

NexusDB is a high-performance concurrent
in-memory key-value database written in C++17.

## Interfaces

- Command-line client
- TCP server

## Core Modules

1. Network Layer
2. Protocol Layer
3. Query Engine
4. Storage Engine
5. Concurrency Engine
6. Persistence Engine
7. Benchmark Engine

## Initial Database Operations

- SET
- GET
- DELETE
- EXISTS
- PING

## Engineering Principles

- Correctness before performance.
- Thread-safe data access.
- Modular architecture.
- Reproducible benchmarks.
- Cross-platform compatibility.

## Technology Stack

- C++17
- CMake
- POSIX TCP sockets
- C++ threading
- GoogleTest
- Google Benchmark