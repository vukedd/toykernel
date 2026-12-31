#ifndef IO_HPP
#define IO_HPP

#include <cstdint>

namespace io {
    static inline void outb(std::uint16_t port, std::uint8_t byte) {
        asm volatile("outb %0, %1" : : "a"(byte), "d"(port));
    }

    static inline std::uint8_t inb(std::uint16_t port) {
        std::uint8_t b;
        asm volatile("inb %1, %0" : "=a"(b) : "d"(port));

        return b;
    }
}

#endif