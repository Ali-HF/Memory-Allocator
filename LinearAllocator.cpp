#include <iostream>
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

    ~ArenaAllocator() {
        delete[] buffer;
    }

    void* alloc(size_t bytes) {
        if (offset + bytes > size) {
            return nullptr; 
        }

        void* ptr = &buffer[offset];
        offset += bytes;
        return ptr;
    }

    void reset() {
        offset = 0;
    }
};
