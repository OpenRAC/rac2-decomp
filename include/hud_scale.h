#ifndef HUD_SCALE_H
#define HUD_SCALE_H

/*
 * HUD_SCALE_Y(scale, mode) makes hud_scale_y for a file: a height on the screen, scaled for the display and
 * rounded to a whole pixel. scale and mode are the globals of the level.
 *
 * The three tests change nothing. The game's own code has an offset for display mode 1 here, as
 * draw_level_status_hud.c still shows with -4 and -6. Where the offset is 0, only traces of the test are left in the
 * compiled code, and these tests leave the same traces.
 */
#define HUD_SCALE_Y(scale, display_mode) \
    static __inline__ int hud_scale_y(float value) \
    { \
        int mode = display_mode; \
        float half = 0.5f; \
        float scaled = value * scale + half; \
        int result = (int)scaled; \
        int copy; \
 \
        if (mode == 1) \
            scaled = half; \
        if (result != 0) \
            scaled = half; \
        copy = result; \
        if (copy != 0) \
            scaled = half; \
        return result; \
    }

/* The same for the height of a picture or a text. What it is for takes part in the tests, as the game's code used it here. */
#define HUD_LABEL_Y(scale, display_mode) \
    static __inline__ int hud_label_y(void *label, float value) \
    { \
        int mode = display_mode; \
        float scaled = value * scale + 0.5f; \
        int result = (int)scaled; \
        void *copy; \
 \
        if (mode == 1) \
            scaled = 1.0f; \
        if (label != 0) \
            scaled = 1.0f; \
        copy = label; \
        if (copy != 0) \
            scaled = 1.0f; \
        return result; \
    }

/* The two forms for a function that keeps the scale, the rounding half and the display mode with an offset (1) in
 * locals of its own. */
#define HUD_SCALE_Y_WITH(display_mode) \
    static __inline__ int hud_scale_y_with(float value, float scale, float half, int offset_mode) \
    { \
        int mode = display_mode; \
        float scaled = value * scale + half; \
        int result = (int)scaled; \
        int copy; \
 \
        if (mode == offset_mode) \
            scaled = scale; \
        if (result != 0) \
            scaled = scale; \
        copy = result; \
        if (copy != 0) \
            scaled = half; \
        return result; \
    }

#define HUD_LABEL_Y_WITH(display_mode) \
    static __inline__ int hud_label_y_with(void *label, float value, float scale, float half, int offset_mode) \
    { \
        int mode = display_mode; \
        float scaled = value * scale + half; \
        int result = (int)scaled; \
        void *copy; \
 \
        if (mode == offset_mode) \
            scaled = scale; \
        if (label != 0) \
            scaled = scale; \
        copy = label; \
        if (copy != 0) \
            scaled = half; \
        return result; \
    }

#endif /* HUD_SCALE_H */
