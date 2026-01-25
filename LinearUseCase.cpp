#include <iostream>
#include <chrono>
#include <vector>
#include <cstddef>

class ArenaAllocator {
private:
    size_t size;
    size_t offset;
    std::byte* buffer;

public:
    ArenaAllocator(size_t total_size) : size(total_size), offset(0) {
        buffer = new std::byte[size];
    }

    ~ArenaAllocator() { delete[] buffer; }

    void* alloc(size_t bytes, size_t alignment = alignof(std::max_align_t)) {
        uintptr_t current_ptr = reinterpret_cast<uintptr_t>(buffer + offset);
        size_t padding = (alignment - (current_ptr % alignment)) % alignment;

        if (offset + padding + bytes > size) return nullptr;

        offset += padding;
        void* ptr = &buffer[offset];
        offset += bytes;
        return ptr;
    }

    void reset() { offset = 0; }
};

template <typename T, typename... Args>
T* construct(ArenaAllocator& arena, Args&&... args) {
    void* mem = arena.alloc(sizeof(T), alignof(T));
    if (!mem) return nullptr;
    return new (mem) T(std::forward<Args>(args)...);
}

struct Particle {
    double x, y, z;
    float velocity;
    int id;

    Particle(int i) : x(0), y(0), z(0), velocity(1.0f), id(i) {}
};

int main() {
    const int NUM_PARTICLES = 100'000;
    
    auto start_heap = std::chrono::high_resolution_clock::now();
    
    std::vector<Particle*> heap_particles;
    heap_particles.reserve(NUM_PARTICLES);

    for (int i = 0; i < NUM_PARTICLES; ++i) {
        heap_particles.push_back(new Particle(i));
    }
    for (auto p : heap_particles) {
        delete p;
    }

    auto end_heap = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double, std::milli> heap_time = end_heap - start_heap;

    auto start_arena = std::chrono::high_resolution_clock::now();

    ArenaAllocator arena(NUM_PARTICLES * (sizeof(Particle) + 16)); 
    
    for (int i = 0; i < NUM_PARTICLES; ++i) {
        Particle* p = construct<Particle>(arena, i);
    }
    arena.reset();

    auto end_arena = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double, std::milli> arena_time = end_arena - start_arena;

    std::cout << "Standard Heap: " << heap_time.count() << " ms" << std::endl;
    std::cout << "Arena Allocator: " << arena_time.count() << " ms" << std::endl;
    std::cout << "Speedup: " << heap_time.count() / arena_time.count() << "x" << std::endl;

    return 0;
}
