# Arena Memory Allocator

A high-performance linear (arena) memory allocator implemented in **C++17**. Designed for workloads requiring rapid allocation and bulk deallocation of many objects, such as game engine particle systems or real-time simulation buffers.

## Features

- **Linear Allocation**: $O(1)$ allocation time by advancing an internal byte offset pointer.
- **Instant Deallocation**: $O(1)$ `reset()` to reclaim the entire buffer at once.
- **Memory Alignment**: Automatic padding calculation using `alignof(std::max_align_t)` (or custom alignment).
- **Reduced Fragmentation**: Uses a single contiguous memory block instead of repeated heap calls.

## Files

- `LinearAllocator.cpp` — Core `ArenaAllocator` implementation.
- `LinearUseCase.cpp` — `ArenaAllocator` + placement-new `construct<T>()` helper and benchmark comparing arena vs. standard `new`/`delete`.

## Prerequisites

- A **C++17** compiler (`g++`, `clang++`, or MSVC) because the allocator uses `std::byte`.

## Build & Run

```bash
# 1. Clone the repository
git clone https://github.com/Ali-HF/Memory-Allocator.git
cd Memory-Allocator

# 2. Compile and run the benchmark (C++17 required)
g++ -std=c++17 -O2 LinearUseCase.cpp -o arena_benchmark
./arena_benchmark
```

## Usage Example

```cpp
// Initialize a 1 MB arena
ArenaAllocator arena(1024 * 1024);

// Construct an object inside the arena
Particle* p = construct<Particle>(arena, 1.0f, 2.0f);

// Reset the entire arena for reuse in O(1)
arena.reset();
```
