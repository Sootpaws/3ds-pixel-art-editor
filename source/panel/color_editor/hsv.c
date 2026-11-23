#include <math.h>
#include "../../common.h"

#define SV_SIZE SCREEN_HEIGHT
#define HA_HEIGHT SCREEN_HEIGHT
#define HA_SPLIT (SV_SIZE + (SCREEN_BOTTOM_WIDTH - SV_SIZE) / 2)

static Color hsv_to_rgb(float h, float s, float v);
static void rgb_to_hsv(Color rgb, float* h, float* s, float* v);

#include <stdio.h>

Color input_color_editor_hsv(Color current_color, touchPosition current_touch) {
    float y = current_touch.py / (float)SCREEN_HEIGHT;
    if (y < 0.0 || y > 1.0) return current_color;
    if (current_touch.px < HA_SPLIT) {
        float h;
        float s;
        float v;
        rgb_to_hsv(current_color, &h, &s, &v);

        if (current_touch.px < SV_SIZE) {
            // SV
            s = current_touch.px / (float)SV_SIZE;
            v = 1.0 - y;
        } else {
            // H
            h = y * 360.0;
        }

        return hsv_to_rgb(h, s, v);
    } else {
        // Alpha
        return current_color;
    }
}

void render_color_editor_hsv(Framebuffer fb, Color current_color) {
    float h;
    float s;
    float v;
    rgb_to_hsv(current_color, &h, &s, &v);

    // SV
    for (u8 s = 0; s < SV_SIZE; s++) {
        for (u8 vi = 0; vi < SV_SIZE; vi++) {
            FramebufferPixel* pixel = Framebuffer_get_pixel(fb, s, vi);
            Color rgb = hsv_to_rgb(
                h,
                s / (float)SV_SIZE,
                1.0 - vi / (float)SV_SIZE
            );
            pixel->r = rgb.r;
            pixel->g = rgb.g;
            pixel->b = rgb.b;
        }
    }

    // H/A
    for (u8 v = 0; v < HA_HEIGHT; v++) {
        for (u16 x = SV_SIZE; x < SCREEN_BOTTOM_WIDTH; x++) {
            FramebufferPixel* pixel = Framebuffer_get_pixel(fb, x, v);

            Color rgb;
            if (x < HA_SPLIT) {
                rgb = hsv_to_rgb(
                    v / (float)HA_HEIGHT * 360.0,
                    1.0,
                    1.0
                );
            } else {
                rgb.r = v;
                rgb.g = v;
                rgb.b = v;
            }

            pixel->r = rgb.r;
            pixel->g = rgb.g;
            pixel->b = rgb.b;
        }
    }
}

static Color hsv_to_rgb(float h, float s, float v) {
    // https://en.wikipedia.org/wiki/HSL_and_HSV
    float hm = h / 60.0;
    float vs = v * s;
    float k_r = fmod(5.0 + hm, 6.0);
    float k_g = fmod(3.0 + hm, 6.0);
    float k_b = fmod(1.0 + hm, 6.0);
    float r = v - vs * fmax(0.0, fmin(fmin(k_r, 4.0 - k_r), 1.0));
    float g = v - vs * fmax(0.0, fmin(fmin(k_g, 4.0 - k_g), 1.0));
    float b = v - vs * fmax(0.0, fmin(fmin(k_b, 4.0 - k_b), 1.0));
    Color out;
    out.r = r * 255;
    out.g = g * 255;
    out.b = b * 255;
    return out;
}

// "one return value should be enough for anyone"
// NO IT IS NOT I WANT MY TUPLES
static void rgb_to_hsv(Color rgb, float* h, float* s, float* v) {
    float r = rgb.r / 255.0;
    float g = rgb.g / 255.0;
    float b = rgb.b / 255.0;

    float vv = fmax(fmax(r, g), b);
    *v = vv;

    float xm = fmin(fmin(r, g), b);
    float c = vv - xm;
    if (vv == 0.0) {
        *s = 0.0;
    } else {
        *s = c / vv;
    }

    float hv;
    if (c == 0.0) {
        hv = 0.0;
    } else if (r >= g && r >= b) {
        hv = fmod((g - b) / c + 6.0, 6.0);
    } else if (g >= r && g >= b) {
        hv = (b - r) / c + 2.0;
    } else {
        hv = (r - g) / c + 4.0;
    }
    *h = hv * 60.0;
}
