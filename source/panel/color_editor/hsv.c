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
    Color full_rgb = hsv_to_rgb(h, 1.0, 1.0);
    float full_r = full_rgb.r;
    float full_g = full_rgb.g;
    float full_b = full_rgb.b;
    float delta_r_v = full_r / SV_SIZE;
    float delta_g_v = full_g / SV_SIZE;
    float delta_b_v = full_b / SV_SIZE;
    float grayscale = 255.0;
    for (u8 y = 0; y < SV_SIZE; y++) {
        float r = grayscale;
        float g = grayscale;
        float b = grayscale;
        float delta_r_s = (grayscale - full_r) / SV_SIZE;
        float delta_g_s = (grayscale - full_g) / SV_SIZE;
        float delta_b_s = (grayscale - full_b) / SV_SIZE;
        for (u8 x = 0; x < SV_SIZE; x++) {
            FramebufferPixel* pixel = Framebuffer_get_pixel(fb, x, y);
            pixel->r = r;
            pixel->g = g;
            pixel->b = b;
            r -= delta_r_s;
            g -= delta_g_s;
            b -= delta_b_s;
        }
        full_r -= delta_r_v;
        full_g -= delta_g_v;
        full_b -= delta_b_v;
        grayscale -= 1.0;
    }

    // H/A
    for (u8 v = 0; v < HA_HEIGHT; v++) {
        Color h = hsv_to_rgb(
            v / (float)HA_HEIGHT * 360.0,
            1.0,
            1.0
        );
        Color a;
        a.r = v;
        a.g = v;
        a.b = v;

        for (u16 x = SV_SIZE; x < SCREEN_BOTTOM_WIDTH; x++) {
            FramebufferPixel* pixel = Framebuffer_get_pixel(fb, x, v);

            if (x < HA_SPLIT) {
                pixel->r = h.r;
                pixel->g = h.g;
                pixel->b = h.b;
            } else {
                pixel->r = a.r;
                pixel->g = a.g;
                pixel->b = a.b;
            }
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
