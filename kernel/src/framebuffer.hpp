#ifndef FRAMEBUFFER_HPP
#define FRAMEBUFFER_HPP

#include <limine.h>
#include <cstdint>

void fb_rect(limine_framebuffer *fb, std::uint16_t width, std::uint16_t height);
void fb_pattern(limine_framebuffer *fb);

#endif
