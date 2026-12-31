#include "framebuffer.hpp"
#include <cstdint>
#include <cstddef>


namespace {
    // Scale an 8-bit colour channel value to the size the framebuffer gives the
    // channel and move it into place within a pixel.
    std::uint32_t fb_channel(std::uint8_t value, std::uint8_t mask_size, std::uint8_t mask_shift) {
        std::uint64_t max = (std::uint64_t{1} << mask_size) - 1;
        return static_cast<std::uint32_t>((value * max / 255) << mask_shift);
    }

    // Build a pixel from 8-bit red, green, and blue values following the channel
    // layout of the framebuffer.
    std::uint32_t fb_pixel(
        limine_framebuffer *fb,
        std::uint8_t red,
        std::uint8_t green,
        std::uint8_t blue
    ) {
        return fb_channel(red, fb->red_mask_size, fb->red_mask_shift)
            | fb_channel(green, fb->green_mask_size, fb->green_mask_shift)
            | fb_channel(blue, fb->blue_mask_size, fb->blue_mask_shift);
    }
}

namespace fb {
    void pattern(limine_framebuffer *fb) {
        volatile std::uint32_t *fb_ptr = static_cast<volatile std::uint32_t *>(fb->address);
        for (std::size_t y = 0; y < fb->height; y++) {
            for (std::size_t x = 0; x < fb->width; x++) {
                std::uint8_t blue = x * 255 / fb->width;
                std::uint8_t green = y * 255 / fb->height;
                fb_ptr[y * (fb->pitch / 4) + x] = fb_pixel(fb, 0, green, blue);
            }
        }
    }

    void rect(limine_framebuffer *fb, uint16_t width, uint16_t height) {    
        if (width % 2 != 0 || height % 2 != 0 || width > fb->width || height > fb->height || fb->bpp != 32) { return; }

        volatile unsigned int* pixels = static_cast<unsigned int*>(fb->address);

        std::size_t cols = fb->pitch/4;

        std::size_t row_pading = height == fb->height ? 0 : (fb->height-height)/2;
        std::size_t col_pading = width == fb->width ? 0 : (fb->width-width)/2;
        
        for (int i = 0; i < height; i++) {
            for (int j = 0; j < width; j++) {
                pixels[(cols*(row_pading+i)) + col_pading + j] = 0xFFFFFFFF;
            }
        }
    }
}

