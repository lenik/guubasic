#ifndef HAL_H
#define HAL_H

#include <stdint.h>

/* Display modes */
#define DISPLAY_MODE_TEXT     0
#define DISPLAY_MODE_GRAPHICS 1

/* Key codes */
#define KEY_ESC    27
#define KEY_ENTER  13
#define KEY_F5     315
#define KEY_F9     319
#define KEY_F10    320

/* Graphics memory information structure */
typedef struct {
    int width;
    int height;
    int pitch;
    int bitdepth;
    int pixelformat; /* 0 for RGB, 1 for indexed, etc. */
    void* framebuffer; /* Pointer to frame buffer memory */
} graph_meminfo_t;


/* Graphics Driver Interface */
typedef struct {
    void (*initialize)(void);
    void (*set_display_mode)(int mode);
    void (*get_display_modes)(int *mode_count, int **modes);
    void (*region_lock)(int x, int y, int width, int height);
    void (*region_unlock)(void);
    graph_meminfo_t (*get_meminfo)(void);
    void (*display_output)(const char *output);
    void (*set_pixel)(int x, int y, uint32_t color);
    uint32_t (*get_pixel)(int x, int y);
    void (*draw_line)(int x1, int y1, int x2, int y2, uint32_t color);
    void (*draw_rect)(int x, int y, int width, int height, uint32_t color);
    void (*fill_rect)(int x, int y, int width, int height, uint32_t color);
    void (*clear_screen)(uint32_t color);
} graphics_driver_t;

/* HAL Structure */
typedef struct {
    graphics_driver_t graphics;
    int current_mode;
    int initialized;
} hal_t;

/* HAL Function Prototypes */
int hal_initialize(hal_t *hal);
void hal_cleanup(hal_t *hal);
void hal_set_mode(hal_t *hal, int mode);
int hal_get_mode(hal_t *hal);

/* Driver registration functions */
void hal_register_graphics_driver(hal_t *hal, graphics_driver_t *driver);

/* Default driver implementations */
graphics_driver_t* get_memory_graphics_driver(void);

#endif /* HAL_H */
