#include "serial.hpp"
#include "io.hpp"

namespace {
    constexpr std::uint8_t transmit_ready = 1 << 5;
    constexpr std::uint16_t status_port = 0x3FD;
    constexpr std::uint16_t serial_port = 0x3F8;
}

namespace {
    void putc(char c) {
        while ((transmit_ready & io::inb(status_port)) != transmit_ready) {}

        io::outb(serial_port, c);
    }

}

namespace serial {
    void write(const char* s) {
        while (*s != '\0') { putc(*s); s++; }
    }
}
