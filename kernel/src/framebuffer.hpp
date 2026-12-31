#ifndef FRAMEBUFFER_HPP
#define FRAMEBUFFER_HPP

#include <limine.h>
#include <cstdint>

namespace fb{
    void rect(limine_framebuffer *fb, std::uint16_t width, std::uint16_t height);
    void pattern(limine_framebuffer *fb);
}

#endif
