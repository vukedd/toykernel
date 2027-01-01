#include "serial.hpp"
#include "io.hpp"

namespace {
    constexpr std::uint8_t transmit_ready = 1 << 5;
    constexpr std::uint8_t divisor_mode = 1 << 7;
    constexpr std::uint8_t transmission_mode = 0x03;

    constexpr std::uint16_t serial_port = 0x3F8;
    constexpr std::uint16_t interrupt_port = serial_port + 1;
    constexpr std::uint16_t transmission_settings_port = serial_port + 2;
    constexpr std::uint16_t line_control_port = serial_port + 3;
    constexpr std::uint16_t connection_port = serial_port + 4;
    constexpr std::uint16_t status_port = serial_port + 5;

    void putc(char c) {
        while ((transmit_ready & io::inb(status_port)) != transmit_ready) {}

        io::outb(serial_port, c);
    }
}

namespace serial {
    void write(const char* s) {
        while (*s != '\0') { putc(*s); s++; }
    }

    void init() {
        // switch to divisor mode
        io::outb(line_control_port, divisor_mode);
        
        // define and set high and low bytes
        std::uint8_t low_byte{1}, high_byte{0};
        io::outb(serial_port, low_byte);
        io::outb(serial_port+1, high_byte);

        // switch to transmission mode
        io::outb(line_control_port, transmission_mode);
        
        // turn interrupts off
        io::outb(interrupt_port, 0x00);
        
        // set up the waiting queue to avoid data loss on incoming bytes
        // make the input and output queue start fresh
        io::outb(transmission_settings_port, 0x07);

        // switch UART on and make it ready
        io::outb(connection_port, 0x03);
    }
}
