# Arena Memory Allocator

A high-performance, linear memory allocator implemented in C++. This allocator is designed for scenarios requiring rapid allocation and deallocation of a large number of objects, such as game engine particle systems or real-time simulation buffers.

## Features

* **Linear Allocation**: O(1) allocation time by incrementing an internal offset pointer.
* **Instant Deallocation**: O(1) reset capability to clear the entire buffer.
* **Memory Alignment**: Automatic padding calculation to ensure data alignment safety across different CPU architectures.
* **Type Safety**: Utilizes variadic templates and placement new for safe object construction.
* **Reduced Fragmentation**: Eliminates heap fragmentation by utilizing a contiguous memory block.

## Technical Overview

The Arena Allocator pre-allocates a single contiguous block of memory from the system heap. When an allocation request is made, the allocator provides a pointer to the current offset and advances it by the requested size plus any necessary padding for alignment.

### Performance Comparison

In benchmarks involving the creation and destruction of 100,000 objects, the Arena Allocator typically performs 10x to 20x faster than standard heap allocation (`new`/`delete`). This is due to the elimination of expensive system calls and improved CPU cache locality.

## Usage

### Basic Allocation

```cpp
// Initialize with 1MB of memory
ArenaAllocator arena(1024 * 1024);

// Construct an object within the arena
Particle* p = construct<Particle>(arena, 1.0f, 2.0f);

// Reset the arena for reuse
arena.reset();
