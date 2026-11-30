#include "composite.h"
#include "state.h"
#include <stdio.h>

void export(char* path) {
    u16 image_size = state_cache.image_size;
    u32 image_bytes = image_size * image_size * 32;
    u32 bmp_size = image_bytes + 64;

    FILE* f = fopen(path, "wb");
    if (f == NULL) return; // TODO: better error handling

    u8 headers[64] = {
        // BITMAPFILEHEADER
        'B', 'M',                   // Identifier
        (bmp_size >>  0) & 0xff,
        (bmp_size >>  8) & 0xff,
        (bmp_size >> 16) & 0xff,
        (bmp_size >> 24) & 0xff,    // File size
        0x00, 0x00, 0x00, 0x00,     // Reserved 1 and 2
        0x40, 0x00, 0x00, 0x00,     // Pixel start index

        // BITMAPINFOHEADER
        0x28, 0x00, 0x00, 0x00,     // Header size
        (image_size >> 0) & 0xff,
        (image_size >> 8) & 0xff,
        0x00, 0x00,                 // Width
        (image_size >> 0) & 0xff,
        (image_size >> 8) & 0xff,
        0x00, 0x00,                 // Height
        0x01, 0x00,                 // Color planes
        0x20, 0x00,                 // Bits per pixel
        0x00, 0x00, 0x00, 0x00,     // Compression
        (image_bytes >>  0) & 0xff,
        (image_bytes >>  8) & 0xff,
        (image_bytes >> 16) & 0xff,
        (image_bytes >> 24) & 0xff, // Data size
        0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00,     // Pixels per meter
        0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00,     // Color table info
        0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00,
        0x00, 0x00,                 // Padding
    };

    fwrite(&headers, 1, 64, f);

    u16 y = image_size;
    while (y > 0) {
        y--;
        for (u16 x = 0; x < image_size; x++) {
            Color c = image_color_at(x, y);
            u8 bytes[4] = { c.b, c.g, c.r, 0x00 };
            fwrite(&bytes, 1, 4, f);
        }
    }

    fclose(f);
}
