#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/hal.h"
#include "../ahcon/ahcon.h"

/* HAL implementation */
int hal_initialize(hal_t *hal) {
    if (!hal) return -1;
    
    memset(hal, 0, sizeof(hal_t));
    
    /* Initialize ahcon directly */
    output_init();
    input_init();
    
    /* Register graphics driver */
    graphics_driver_t *graphics_driver = get_memory_graphics_driver();
    if (!graphics_driver) {
        return -1;
    }
    
    hal_register_graphics_driver(hal, graphics_driver);
    
    /* Start in text mode */
    hal->current_mode = DISPLAY_MODE_TEXT;
    hal->initialized = 1;
    
    return 0;
}

void hal_cleanup(hal_t *hal) {
    if (!hal || !hal->initialized) return;
    
    /* Switch back to text mode */
    if (hal->current_mode == DISPLAY_MODE_GRAPHICS) {
        hal_set_mode(hal, DISPLAY_MODE_TEXT);
    }
    
    /* Cleanup ahcon directly */
    output_shutdown();
    input_shutdown();
    
    hal->initialized = 0;
}

void hal_set_mode(hal_t *hal, int mode) {
    if (!hal || !hal->initialized) return;
    
    if (mode == hal->current_mode) return;
    
    switch (mode) {
        case DISPLAY_MODE_TEXT:
            if (hal->graphics.set_display_mode) {
                hal->graphics.set_display_mode(mode);
            }
            break;
            
        case DISPLAY_MODE_GRAPHICS:
            if (hal->graphics.set_display_mode) {
                hal->graphics.set_display_mode(mode);
            }
            break;
            
        default:
            return;
    }
    
    hal->current_mode = mode;
}

int hal_get_mode(hal_t *hal) {
    if (!hal || !hal->initialized) return -1;
    return hal->current_mode;
}


void hal_register_graphics_driver(hal_t *hal, graphics_driver_t *driver) {
    if (!hal || !driver) return;
    hal->graphics = *driver;
}
