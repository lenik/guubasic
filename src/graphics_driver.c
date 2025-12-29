#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <math.h>
#include "../include/hal.h"

/* Graphics state */
static graph_meminfo_t graphics_info;
static uint32_t *framebuffer = NULL;
static int graphics_initialized = 0;
static int locked_region_x = 0, locked_region_y = 0;
static int locked_region_w = 0, locked_region_h = 0;
static int region_locked = 0;

/* Default graphics settings */
#define DEFAULT_WIDTH 640
#define DEFAULT_HEIGHT 480
#define DEFAULT_BITDEPTH 32

/* Function prototypes */
static void graphics_initialize(void);
static void graphics_set_display_mode(int mode);
static void graphics_get_display_modes(int *mode_count, int **modes);
static void graphics_region_lock(int x, int y, int width, int height);
static void graphics_region_unlock(void);
static graph_meminfo_t graphics_get_meminfo(void);
static void graphics_display_output(const char *output);
static void graphics_set_pixel(int x, int y, uint32_t color);
static uint32_t graphics_get_pixel(int x, int y);
static void graphics_draw_line(int x1, int y1, int x2, int y2, uint32_t color);
static void graphics_draw_rect(int x, int y, int width, int height, uint32_t color);
static void graphics_fill_rect(int x, int y, int width, int height, uint32_t color);
static void graphics_clear_screen(uint32_t color);

/* Helper functions */
static void swap_int(int *a, int *b);
static uint32_t rgb_to_color(int r, int g, int b);
static void color_to_rgb(uint32_t color, int *r, int *g, int *b);

/* Graphics driver implementation */
static void graphics_initialize(void) {
    if (graphics_initialized) return;
    
    /* Initialize graphics memory info */
    graphics_info.width = DEFAULT_WIDTH;
    graphics_info.height = DEFAULT_HEIGHT;
    graphics_info.pitch = DEFAULT_WIDTH * (DEFAULT_BITDEPTH / 8);
    graphics_info.bitdepth = DEFAULT_BITDEPTH;
    graphics_info.pixelformat = 0; /* RGB format */
    
    /* Allocate framebuffer memory */
    size_t buffer_size = graphics_info.width * graphics_info.height * sizeof(uint32_t);
    framebuffer = (uint32_t*)malloc(buffer_size);
    if (!framebuffer) {
        fprintf(stderr, "Failed to allocate graphics framebuffer\n");
        return;
    }
    
    graphics_info.framebuffer = framebuffer;
    
    /* Clear the screen to black */
    graphics_clear_screen(0x000000);
    
    graphics_initialized = 1;
    printf("Graphics mode initialized: %dx%d, %d-bit\n", 
           graphics_info.width, graphics_info.height, graphics_info.bitdepth);
}

static void graphics_set_display_mode(int mode) {
    if (mode == DISPLAY_MODE_GRAPHICS) {
        if (!graphics_initialized) {
            graphics_initialize();
        }
        printf("\033[?1049h"); /* Switch to alternate screen buffer */
        printf("\033[2J\033[H"); /* Clear screen and home cursor */
    } else if (mode == DISPLAY_MODE_TEXT) {
        printf("\033[?1049l"); /* Switch back to main screen buffer */
    }
}

static void graphics_get_display_modes(int *mode_count, int **modes) {
    static int available_modes[] = {DISPLAY_MODE_TEXT, DISPLAY_MODE_GRAPHICS};
    if (mode_count) *mode_count = 2;
    if (modes) *modes = available_modes;
}

static void graphics_region_lock(int x, int y, int width, int height) {
    locked_region_x = x;
    locked_region_y = y;
    locked_region_w = width;
    locked_region_h = height;
    region_locked = 1;
}

static void graphics_region_unlock(void) {
    region_locked = 0;
    /* In a real implementation, this would flush the locked region to display */
}

static graph_meminfo_t graphics_get_meminfo(void) {
    return graphics_info;
}

static void graphics_display_output(const char *output) {
    /* Simple text rendering in graphics mode */
    /* This is a basic implementation - in practice you'd want proper font rendering */
    if (!output || !graphics_initialized) return;
    
    static int text_x = 0, text_y = 0;
    const int char_width = 8, char_height = 16;
    
    for (const char *p = output; *p; p++) {
        if (*p == '\n') {
            text_y += char_height;
            text_x = 0;
        } else if (*p == '\r') {
            text_x = 0;
        } else if (*p >= 32) {
            /* Draw a simple character representation */
            graphics_fill_rect(text_x, text_y, char_width, char_height, 0xFFFFFF);
            text_x += char_width;
            
            if (text_x >= graphics_info.width) {
                text_x = 0;
                text_y += char_height;
            }
        }
    }
}

static void graphics_set_pixel(int x, int y, uint32_t color) {
    if (!graphics_initialized || !framebuffer) return;
    if (x < 0 || x >= graphics_info.width || y < 0 || y >= graphics_info.height) return;
    
    framebuffer[y * graphics_info.width + x] = color;
}

static uint32_t graphics_get_pixel(int x, int y) {
    if (!graphics_initialized || !framebuffer) return 0;
    if (x < 0 || x >= graphics_info.width || y < 0 || y >= graphics_info.height) return 0;
    
    return framebuffer[y * graphics_info.width + x];
}

static void graphics_draw_line(int x1, int y1, int x2, int y2, uint32_t color) {
    /* Bresenham's line algorithm */
    int dx = abs(x2 - x1);
    int dy = abs(y2 - y1);
    int sx = (x1 < x2) ? 1 : -1;
    int sy = (y1 < y2) ? 1 : -1;
    int err = dx - dy;
    
    while (1) {
        graphics_set_pixel(x1, y1, color);
        
        if (x1 == x2 && y1 == y2) break;
        
        int e2 = 2 * err;
        if (e2 > -dy) {
            err -= dy;
            x1 += sx;
        }
        if (e2 < dx) {
            err += dx;
            y1 += sy;
        }
    }
}

static void graphics_draw_rect(int x, int y, int width, int height, uint32_t color) {
    /* Draw rectangle outline */
    graphics_draw_line(x, y, x + width - 1, y, color);
    graphics_draw_line(x + width - 1, y, x + width - 1, y + height - 1, color);
    graphics_draw_line(x + width - 1, y + height - 1, x, y + height - 1, color);
    graphics_draw_line(x, y + height - 1, x, y, color);
}

static void graphics_fill_rect(int x, int y, int width, int height, uint32_t color) {
    for (int py = y; py < y + height; py++) {
        for (int px = x; px < x + width; px++) {
            graphics_set_pixel(px, py, color);
        }
    }
}

static void graphics_clear_screen(uint32_t color) {
    if (!graphics_initialized || !framebuffer) return;
    
    for (int i = 0; i < graphics_info.width * graphics_info.height; i++) {
        framebuffer[i] = color;
    }
}

/* Helper functions */
static void swap_int(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

static uint32_t rgb_to_color(int r, int g, int b) {
    return ((r & 0xFF) << 16) | ((g & 0xFF) << 8) | (b & 0xFF);
}

static void color_to_rgb(uint32_t color, int *r, int *g, int *b) {
    if (r) *r = (color >> 16) & 0xFF;
    if (g) *g = (color >> 8) & 0xFF;
    if (b) *b = color & 0xFF;
}

/* Public interface */
graphics_driver_t* get_memory_graphics_driver(void) {
    static graphics_driver_t driver = {
        .initialize = graphics_initialize,
        .set_display_mode = graphics_set_display_mode,
        .get_display_modes = graphics_get_display_modes,
        .region_lock = graphics_region_lock,
        .region_unlock = graphics_region_unlock,
        .get_meminfo = graphics_get_meminfo,
        .display_output = graphics_display_output,
        .set_pixel = graphics_set_pixel,
        .get_pixel = graphics_get_pixel,
        .draw_line = graphics_draw_line,
        .draw_rect = graphics_draw_rect,
        .fill_rect = graphics_fill_rect,
        .clear_screen = graphics_clear_screen
    };
    
    return &driver;
}
