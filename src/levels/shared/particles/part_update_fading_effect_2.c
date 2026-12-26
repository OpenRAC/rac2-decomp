/*
 * Three particle updates of level 0, the nearest point on a path, and the small functions that the pages of the pause
 * menu call. The functions stay together because they are one compiled object.
 */
#include "structs/moby.h"
#include "names.h"
#include "structs/particle.h"
#include "structs/particles/fading_drift_alt.h"
#include "structs/particles/growing_fading.h"
#include "vector_math.h"

typedef int Quadword __attribute__((mode(TI)));
typedef union {
    Quadword q;
    float f[4];
} Vector;

/* ---- Particles ---- */

/*
 * KEPT: these are the shared helpers by other linker names, which are part of the object. The
 * comment gives the name in the headers.
 */
extern int func_00282978_1(void *timer); /* FastDecTimer */
extern int func_00282978_3(void *timer); /* FastDecTimer */
extern int func_00282978_11(void *timer); /* FastDecTimer */
extern void func_002B9180_1(void *particle); /* part_kill */
extern void func_002B9180_6(void *particle); /* part_kill */
extern void func_002B9180_17(void *particle); /* part_kill */
extern void func_00282CC0_1(void *out, void *a, void *b); /* FastVecAdd */
extern void func_00282CC0_13(void *out, void *a, void *b); /* FastVecAdd */
extern void func_00282D30_13(void *out, void *vector, float scale); /* FastVecScale */
extern int func_00283CF0_2(float value); /* FloatToInt */
extern int func_00283D38_1(int from, int to, float amount); /* FastTweenColor */
extern float func_002A7878_3(float low, float high); /* math_random_float_range */
extern void func_00300190_1(void *out, void *position); /* vec_transform_or_copy */
extern float func_00282C48_4(float value); /* math_fabs */

/* Turns a vector along with what the hero stands on (assumed). */
extern void shop_trigger_current_state_effect(void *out, void *vector);

/* Updates a particle that fades in or out while it drifts and falls. It is removed when its life runs out. */
void part_l00_update_fading_effect_2(Particle *particle)
{
    f32 velocity[4];
    FadingFall *fall;
    int color;
    int alpha;

    if (func_00282978_1(&particle->timer) != 0) {
        func_002B9180_1(particle);
        return;
    }
    fall = (FadingFall *)particle->data;
    color = particle->color;
    alpha = (color >> 24) + fall->alpha_rate;
    particle->color = (color & PARTICLE_RGB) | (alpha << 24);
    velocity[0] = fall->velocity[0];
    velocity[1] = fall->velocity[1];
    velocity[2] = fall->velocity[2];
    velocity[3] = 0.0f;
    func_00282CC0_1(particle->position, particle->position, velocity);
    fall->velocity[2] -= fall->gravity;
    particle->spin += fall->spin_speed;
    particle->size += fall->size_rate;
}

/* Removes a particle when its life runs out. */
void part_remove_finished_effect(Particle *particle)
{
    if (func_00282978_11(&particle->timer)) {
        func_002B9180_17(particle);
    }
}

/* Updates a particle that fades in or out while it drifts and falls. It is removed when its life runs out. */
void part_l00_update_fading_effect_3(Particle *particle)
{
    f32 velocity[4];
    FadingFall *fall;
    int color;
    int alpha;

    if (func_00282978_1(&particle->timer) != 0) {
        func_002B9180_1(particle);
        return;
    }
    fall = (FadingFall *)particle->data;
    color = particle->color;
    alpha = (color >> 24) + fall->alpha_rate;
    particle->color = (color & PARTICLE_RGB) | (alpha << 24);
    velocity[0] = fall->velocity[0];
    velocity[1] = fall->velocity[1];
    velocity[2] = fall->velocity[2];
    velocity[3] = 0.0f;
    func_00282CC0_1(particle->position, particle->position, velocity);
    fall->velocity[2] -= fall->gravity;
    particle->spin += fall->spin_speed;
    particle->size += fall->size_rate;
}

/* Updates a particle that grows, drifts and slows down while it fades out, and is removed when its life ends. */
void part_update_growing_effect(Particle *particle)
{
    GrowingFading *data = (GrowingFading *)particle->data;
    f32 *position = particle->position;
    float left, life, full_alpha, growth;
    int alpha, color;

    left = IntToFloat(particle->timer);
    life = IntToFloat(data->life);
    left = left / life;
    full_alpha = IntToFloat(data->alpha);
    alpha = func_00283CF0_2(full_alpha * left);
    color = func_00283D38_1(0, data->color, left * 0.5f);
    particle->spin++;
    growth = func_002A7878_3(0.004f, 0.012f);
    particle->size += growth * PARTICLE_SIZE_ONE;
    func_00282CC0_13(position, position, data->velocity);
    func_00282D30_13(data->velocity, data->velocity, 0.99f);
    func_00300190_1(position, position);
    shop_trigger_current_state_effect(data->velocity, data->velocity);
    particle->color = color | (alpha << 24);
    if (func_00282978_3(&particle->timer) != 0) {
        func_002B9180_6(particle);
    }
}

/* ---- Path ---- */

/* A path of the level: points joined by straight pieces. */
typedef struct {
    int count;
    int unk_04[3];
    Vector points[0]; /* count of them */
} Path;

/* KEPT: the head of a path is as long as one point; path->points[i] compiles to another order. */
#define PATH_POINT(path, i) (((const Vector *)(path))[(i) + 1])

#define VERY_FAR 1000000000.0f

/* Moves an index of a list by delta. With wrap it goes round, else it stops at the ends. */
s32 path_advance_index(const s32 *count, s32 index, s32 delta, s32 wrap)
{
    if (wrap != 0) {
        index = (index + delta + *count) % *count;
    } else {
        index += delta;
        if (delta < 0) {
            if (index < 0) {
                index = 0;
            }
        } else if (index > *count - 1) {
            index = *count - 1;
        }
    }
    return index;
}

/* Gives the distance of two points. A difference in height below max_height does not count; 0: it always counts. */
float vec_measure_distance_with_height(void *a, void *b, float max_height)
{
    Quadword copy_a;
    Quadword copy_b;
    float *point_a;
    float *point_b;
    float z_a;
    float z_b;

    copy_a = *(Quadword *)a;
    copy_b = *(Quadword *)b;
    point_a = (float *)&copy_a;
    point_b = (float *)&copy_b;
    if (0.0f < max_height) {
        z_a = point_a[2];
        z_b = point_b[2];
        if (func_00282C48_4(z_a - z_b) < max_height) {
            return vec_distance_xy(point_a, point_b);
        }
    }
    return fast_vec_dist(point_a, point_b);
}

/* Moves a point along a path; returns whether it came to the end. */
extern int Spline_AdvanceByDistance(const Path *path, Vector *point, int *index, float *offset, float distance,
                                    int wrap);
/* Gives the nearest place on a piece of a path, and returns how far it is. */
extern float ProjectPointOntoSegment(Vector *out, const Vector *point, const Vector *start, const Vector *end,
                                     float max_height);

/* Find the nearby path segment and the projected position on that segment.
 * Counterpart of rac1-decomp's find_nearest_path_point (moby_ground_collision.c). */
/* It first looks every step units along the path and returns 0 when nothing is within range, then looks closely around
   the best place. index and offset say where on the path the result is. */
int find_nearest_path_point(const Path *path, const Vector *point, Vector *out, int *index, float *offset, int wrap,
                            float range, float step, float max_height)
{
    Vector current, a, b, candidate;
    int scan_index = 0;
    float scan_offset = 0.0f;
    int left, right;
    int nearest_index;
    float nearest_offset;
    float nearest_distance, distance, search_range;
    int finished, previous, next;

    qcopy(&current, &PATH_POINT(path, 0));
    a.q = point->q;
    nearest_index = 0;
    nearest_offset = 0.0f;
    nearest_distance = vec_measure_distance_with_height(&current, &a, max_height);
    if (path->count == 0) {
        vec_clear_128(out);
        return 0;
    }

    search_range = step + range;
    do {
        finished = Spline_AdvanceByDistance(path, &current, &scan_index, &scan_offset, step, wrap);
        a.q = point->q;
        distance = vec_measure_distance_with_height(&current, &a, max_height);
        if (distance < nearest_distance) {
            nearest_index = scan_index;
            nearest_distance = distance;
            nearest_offset = scan_offset;
        }
    } while (!finished);
    if (search_range < nearest_distance) {
        return 0;
    }

    /* The nearest point of the path, from one step before that place to one step after it. */
    left = nearest_index;
    scan_offset = nearest_offset;
    Spline_AdvanceByDistance(path, &current, &left, &scan_offset, -step, wrap);
    right = nearest_index;
    scan_offset = nearest_offset;
    Spline_AdvanceByDistance(path, &current, &right, &scan_offset, step, wrap);
    right = path_advance_index(&path->count, right, 1, wrap);
    scan_index = left;
    nearest_distance = VERY_FAR;
    for (;;) {
        a.q = PATH_POINT(path, scan_index).q;
        b.q = point->q;
        distance = vec_measure_distance_with_height(&a, &b, max_height);
        if (distance < nearest_distance) {
            nearest_index = scan_index;
            nearest_distance = distance;
        }
        if (scan_index == right) {
            break;
        }
        scan_index = (scan_index + 1) % path->count;
    }

    /* The nearest place on the piece before that point and on the piece after it. */
    nearest_distance = VERY_FAR;
    /* As in RAC1's find_nearest_path_point, the projection distance is kept in an
     * arm-local and becomes the best distance only after the offset call. */
    if ((nearest_index > 0) || wrap) {
        float projected;

        previous = path->count - 1;
        previous = (nearest_index + previous) % path->count;
        projected = ProjectPointOntoSegment(out, point, &PATH_POINT(path, previous), &PATH_POINT(path, nearest_index),
                                            max_height);
        *index = previous;
        a.q = PATH_POINT(path, previous).q;
        b.q = out->q;
        *offset = vec_measure_distance_with_height(&a, &b, 0.0f);
        nearest_distance = projected;
    }
    if ((nearest_index < path->count - 1) || wrap) {
        next = (nearest_index + 1) % path->count;
        distance = ProjectPointOntoSegment(&a, point, &PATH_POINT(path, nearest_index), &PATH_POINT(path, next),
                                           max_height);
        if (distance < nearest_distance) {
            qcopy(out, &a);
            *index = nearest_index;
            b.q = PATH_POINT(path, nearest_index).q;
            candidate.q = out->q;
            *offset = vec_measure_distance_with_height(&b, &candidate, 0.0f);
        }
    }
    return 1;
}

extern void *r1_D_0012F86C NOT_SDA; /* linker name; what it holds is not known */

/* rac1-decomp src/core/001138A8.c: func_001138A8 */
/* Returns a stored global pointer. */
int level_get_stored_global_pointer(void)
{
    return (int)r1_D_0012F86C;
}

/* ---- Pause menu ---- */

typedef struct MenuPage {
    /* 0x00 */ u8 unk_00[0xE0];
    /* 0xE0 */ struct MenuPage *back; /* the page for the back button, 0: none */
} MenuPage;

/* The first part of PauseMenu in src/game/particles/part_update_fading_drift_alt.c. KEPT: a shorter copy, since the
   object notes the size of an extern. */
typedef struct {
    /* 0x000 */ u8 unk_000[0x14];
    /* 0x014 */ MenuPage *current;
    /* 0x018 */ MenuPage *next; /* the page asked for */
    /* 0x01C */ u8 unk_01C[0x118];
    /* 0x134 */ s32 close_locked; /* not 0: the buttons do not close the menu */
} PauseMenu;

typedef struct {
    u8 unk_00[0x1C4];
    /* 0x1C4 */ s32 pressed;
} PadState;

#define PAD_TRIANGLE 0x0010
#define PAD_CROSS 0x0040
#define PAD_SELECT 0x0100
#define PAD_START 0x0800

typedef struct {
    /* 0x00 */ u8 unk_00[0x34];
    /* 0x34 */ s32 text;
} MenuWidget;

/* The chosen entry of a list. */
typedef struct {
    /* 0x00 */ u8 unk_00[8];
    /* 0x08 */ u16 action;
    /* 0x0C */ s32 value;
} MenuEntry;

/* What menu_start_action takes. */
typedef struct {
    s16 unk_00; /* not set here */
    u16 id;
    s32 value;
} MenuAction;

/* The places of some widgets in the menu's module (assumed), from its address on. */
#define MENU_GRID 0x39F38
#define MENU_TABS 0x3BE08
#define MENU_LIST 0x3E1D8
#define MENU_LIST_PAGE 0x3EDB8

extern PauseMenu g_pause_input_state;
extern PadState g_pad_state[];
extern int g_menu_input_flags; /* the pressed buttons */
extern int g_level_reset_value;
extern int D_L00_001A904C_3 __attribute__((sda)); /* linker name; the address of the module, 0: not loaded (assumed) */

extern int grid_menu_get_selected_text_id(int grid);
extern void *tab_menu_get_selected_value(int tabs); /* a text */
extern MenuEntry *tab_menu_get_selected_entry(int tabs);
extern int list_page_get_selected_record(int page); /* a MenuEntry * */
extern int list_menu_get_selected_record(int list); /* a MenuEntry * */
extern void menu_start_action(MenuAction *action);

extern void SetupGifPaging(long arg);
extern void DoGifPaging(void);
/* KEPT: the same two by other linker names, which are part of the object. */
extern void func_0027C540_1(long arg); /* SetupGifPaging */
extern void func_0027C540_2(long arg); /* SetupGifPaging */
extern void func_0027C540_3(long arg); /* SetupGifPaging */
extern void func_0027C540_4(long arg); /* SetupGifPaging */
extern void func_0027C540_5(long arg); /* SetupGifPaging */
extern void func_0027C540_6(long arg); /* SetupGifPaging */
extern void func_0027C540_7(long arg); /* SetupGifPaging */
extern void func_0027C540_8(long arg); /* SetupGifPaging */
extern void func_0027C540_9(long arg); /* SetupGifPaging */
extern void func_0027C660_1(void); /* DoGifPaging */
extern void func_0027C660_2(void); /* DoGifPaging */
extern void func_0027C660_3(void); /* DoGifPaging */
extern void func_0027C660_4(void); /* DoGifPaging */
extern void func_0027C660_5(void); /* DoGifPaging */
extern void func_0027C660_6(void); /* DoGifPaging */
extern void func_0027C660_7(void); /* DoGifPaging */
extern void func_0027C660_8(void); /* DoGifPaging */
extern void func_0027C660_9(void); /* DoGifPaging */

/* These call into the module: they draw a part of the menu, */
extern void module_l00_call_handler_4(void);
extern void module_l00_call_handler_6(void);
extern void module_l00_call_handler_9(void);
extern void module_l00_call_handler_10(void);
extern void module_l00_call_handler_11(void);
extern void module_l00_call_handler_14(void);
extern void module_l00_call_handler_15(void);
extern void module_l00_call_handler_16(void);
extern void module_l00_call_handler_17(void);
extern void module_l00_call_handler_18(void);
extern void module_l00_call_handler_19(void);
extern void level_l00_call_module_handler(void);
extern void level_l00_call_module_handler_2(void);
extern void level_l00_call_module_handler_3(void);
extern void level_l00_call_module_handler_4(void);
extern void level_l00_call_module_handler_5(void);
extern void level_l00_call_module_handler_6(void);
extern void level_l00_call_module_handler_7(void);
extern void level_l00_call_module_handler_8(void);
extern void menu_draw_module_prompts(void);
/* and these give it the pressed buttons. */
extern int module_l00_call_handler_with_arg_9(int pressed);
extern int module_l00_call_handler_with_arg_12(int pressed);
extern int module_l00_call_handler_with_arg_15(int pressed);
extern int module_l00_call_handler_with_arg_16(int pressed);
extern int module_l00_call_handler_with_arg_18(int pressed);
extern int module_l00_call_handler_with_arg_19(int pressed);
extern int level_l00_call_module_handler_with_arg(int pressed);
extern int level_l00_call_module_handler_with_arg_2(int pressed);
extern int level_l00_call_module_handler_with_arg_3(int pressed);
extern int level_l00_call_module_handler_with_arg_4(int pressed);
extern int level_l00_call_module_handler_with_arg_5(int pressed);
extern int level_l00_call_module_handler_with_arg_11(int pressed);

/*
 * The functions that handle the buttons of a page are alike. Triangle goes to the page before this one, or returns -1
 * to close the menu when there is none. Start and Select return 1, which closes it too. Else they return 0.
 *
 * KEPT: a goto to one return, because separate returns compile to other branches.
 */

/* Does nothing and returns 0. */
unsigned int return_l00_zero(void)
{
    return 0;
}

/* Does nothing and returns 0. */
int return_l00_zero_2(void)
{
    return 0;
}

/* Draws a part of the menu. Returns 0. */
int level_l00_run_setup_return_zero(void)
{
    func_0027C540_2(0);
    module_l00_call_handler_4();
    func_0027C660_2();
    return 0;
}

/* Draws a part of the menu. Returns 0. */
unsigned long long level_l00_run_setup_return_zero_long(void)
{
    func_0027C540_9(0);
    module_l00_call_handler_6();
    func_0027C660_9();
    return 0;
}

/* Does nothing and returns 0. */
int return_l00_zero_3(void)
{
    return 0;
}

/* Does nothing and returns 0. */
int return_l00_zero_4(void)
{
    return 0;
}

/* Draws a part of the menu. Returns 0. */
int level_l00_run_setup_return_zero_2(void)
{
    SetupGifPaging(0);
    level_l00_call_module_handler_8();
    DoGifPaging();
    return 0;
}

/* Gives a widget the text of the chosen entry. Returns 0. */
int level_l00_store_table_entry_in_object(MenuWidget *widget)
{
    if (D_L00_001A904C_3 != 0) {
        widget->text = grid_menu_get_selected_text_id(D_L00_001A904C_3 + MENU_GRID);
    }
    return 0;
}

/* Draws a part of the menu. Returns 0. */
long long level_l00_run_setup_return_zero_long_2(void)
{
    func_0027C540_7(0);
    module_l00_call_handler_11();
    func_0027C660_7();
    return 0;
}

/* Does nothing and returns 0. */
int return_l00_zero_5(void)
{
    return 0;
}

/* Gives a widget the text of the chosen entry. Returns 0. */
int level_l00_store_table_entry_in_object_2(MenuWidget *widget)
{
    if (D_L00_001A904C_3 != 0) {
        widget->text = (int)tab_menu_get_selected_value(D_L00_001A904C_3 + MENU_TABS);
    }
    return 0;
}

/* Does nothing and returns 0. */
int return_l00_zero_6(void)
{
    return 0;
}

/* Does nothing and returns 0. */
int return_l00_zero_7(void)
{
    return 0;
}

/* Does nothing and returns 0. */
int return_l00_zero_8(void)
{
    return 0;
}

/* Does nothing and returns 0. */
int return_l00_zero_9(void)
{
    return 0;
}

/* Gives the pressed buttons to a part of the menu. Returns 0. */
int pad_run_input_update_return_zero(void)
{
    module_l00_call_handler_with_arg_15(g_menu_input_flags);
    return 0;
}

/* Draws a part of the menu. Returns 0. */
int level_l00_run_setup_return_zero_3(void)
{
    SetupGifPaging(0);
    module_l00_call_handler_15();
    DoGifPaging();
    return 0;
}

/* Handles the buttons of a page. */
int pad_l00_update_input_callback(void)
{
    int result = 0;
    int pressed = g_menu_input_flags;

    if (pressed & PAD_TRIANGLE) {
        MenuPage *back = g_pause_input_state.current->back;
        int close;

        if (back != 0) {
            g_pause_input_state.next = back;
        } else if (g_pause_input_state.close_locked == 0) {
            close = -1;
            goto done;
        }
        close = 0;
done:
        return close;
    }
    if (pressed & (PAD_START | PAD_SELECT)) {
        result = 1;
    } else {
        module_l00_call_handler_with_arg_16(pressed);
    }
    return result;
}

/* Handles the buttons of a page with a list; Cross starts what the chosen entry stands for. */
int pad_update_input_callback_with_request(void)
{
    int result = 0;
    PadState *pad = g_pad_state;
    int pressed = pad->pressed;

    if (pressed & PAD_TRIANGLE) {
        MenuPage *back = g_pause_input_state.current->back;
        int close;

        if (back != 0) {
            g_pause_input_state.next = back;
        } else if (g_pause_input_state.close_locked == 0) {
            close = -1;
            goto done;
        }
        close = 0;
done:
        return close;
    }
    if (pressed & (PAD_START | PAD_SELECT)) {
        result = 1;
    } else {
        module_l00_call_handler_with_arg_12(pressed);
        if ((pad->pressed & PAD_CROSS) && D_L00_001A904C_3) {
            MenuEntry *entry = tab_menu_get_selected_entry(D_L00_001A904C_3 + MENU_TABS);
            MenuAction request;

            request.id = entry->action;
            request.value = entry->value;
            menu_start_action(&request);
        }
    }
    return result;
}

/* Draws a part of the menu. Returns 0. */
int level_l00_run_setup_return_zero_4(void)
{
    func_0027C540_6(0);
    module_l00_call_handler_16();
    func_0027C660_6();
    return 0;
}

/* Draws a part of the menu. Returns 0. */
unsigned long long level_l00_run_setup_return_zero_long_3(void)
{
    func_0027C540_3(0);
    module_l00_call_handler_17();
    func_0027C660_3();
    return 0;
}

/* Handles the buttons of a page. */
int pad_l00_update_input_callback_2(void)
{
    int result = 0;
    int pressed = g_menu_input_flags;

    if (pressed & PAD_TRIANGLE) {
        MenuPage *back = g_pause_input_state.current->back;
        int close;

        if (back != 0) {
            g_pause_input_state.next = back;
        } else if (g_pause_input_state.close_locked == 0) {
            close = -1;
            goto done;
        }
        close = 0;
done:
        return close;
    }
    if (pressed & (PAD_START | PAD_SELECT)) {
        result = 1;
    } else {
        module_l00_call_handler_with_arg_18(pressed);
    }
    return result;
}

/* Draws a part of the menu. Returns 0. */
unsigned long long level_l00_run_setup_return_zero_long_4(void)
{
    func_0027C540_4(0);
    module_l00_call_handler_18();
    func_0027C660_4();
    return 0;
}

/* Handles the buttons of a page. */
int pad_l00_update_input_callback_3(void)
{
    int result = 0;
    int pressed = g_menu_input_flags;

    if (pressed & PAD_TRIANGLE) {
        MenuPage *back = g_pause_input_state.current->back;
        int close;

        if (back != 0) {
            g_pause_input_state.next = back;
        } else if (g_pause_input_state.close_locked == 0) {
            close = -1;
            goto done;
        }
        close = 0;
done:
        return close;
    }
    if (pressed & (PAD_START | PAD_SELECT)) {
        result = 1;
    } else {
        module_l00_call_handler_with_arg_19(pressed);
    }
    return result;
}

/* Draws a part of the menu. Returns 0. */
int level_l00_run_setup_return_zero_5(void)
{
    SetupGifPaging(0);
    module_l00_call_handler_19();
    DoGifPaging();
    return 0;
}

/* Handles the buttons of a page. */
int pad_l00_update_input_callback_4(void)
{
    int result = 0;
    int pressed = g_menu_input_flags;

    if (pressed & PAD_TRIANGLE) {
        MenuPage *back = g_pause_input_state.current->back;
        int close;

        if (back != 0) {
            g_pause_input_state.next = back;
        } else if (g_pause_input_state.close_locked == 0) {
            close = -1;
            goto done;
        }
        close = 0;
done:
        return close;
    }
    if (pressed & (PAD_START | PAD_SELECT)) {
        result = 1;
    } else {
        level_l00_call_module_handler_with_arg_4(pressed);
    }
    return result;
}

/* Draws a part of the menu. Returns 0. */
int level_l00_run_setup_return_zero_6(void)
{
    SetupGifPaging(0);
    level_l00_call_module_handler_5();
    DoGifPaging();
    return 0;
}

/* Handles the buttons of a page. */
int pad_l00_update_input_callback_5(void)
{
    int result = 0;
    int pressed = g_menu_input_flags;

    if (pressed & PAD_TRIANGLE) {
        MenuPage *back = g_pause_input_state.current->back;
        int close;

        if (back != 0) {
            g_pause_input_state.next = back;
        } else if (g_pause_input_state.close_locked == 0) {
            close = -1;
            goto done;
        }
        close = 0;
done:
        return close;
    }
    if (pressed & (PAD_START | PAD_SELECT)) {
        result = 1;
    } else {
        level_l00_call_module_handler_with_arg_3(pressed);
    }
    return result;
}

/* Draws a part of the menu. Returns 0. */
int level_l00_run_setup_return_zero_7(void)
{
    SetupGifPaging(0);
    level_l00_call_module_handler_4();
    DoGifPaging();
    return 0;
}

/* Draws a part of the menu. Returns 0. */
int level_l00_run_setup_return_zero_8(void)
{
    SetupGifPaging(0);
    level_l00_call_module_handler();
    DoGifPaging();
    return 0;
}

/* Handles the buttons of a page. */
int pad_l00_update_input_callback_6(void)
{
    int result = 0;
    int pressed = g_menu_input_flags;

    if (pressed & PAD_TRIANGLE) {
        MenuPage *back = g_pause_input_state.current->back;
        int close;

        if (back != 0) {
            g_pause_input_state.next = back;
        } else if (g_pause_input_state.close_locked == 0) {
            close = -1;
            goto done;
        }
        close = 0;
done:
        return close;
    }
    if (pressed & (PAD_START | PAD_SELECT)) {
        result = 1;
    } else {
        level_l00_call_module_handler_with_arg(pressed);
    }
    return result;
}

/* Draws a part of the menu. Returns 0. */
long setup_l00_run_three_return_zero(void)
{
    func_0027C540_5(0);
    level_l00_call_module_handler_2();
    func_0027C660_5();
    return 0;
}

/* Handles the buttons of a page with a list; Cross starts what the chosen entry stands for. */
int input_l00_callback_send_request(void)
{
    int result = 0;
    PadState *pad = g_pad_state;
    int pressed = pad->pressed;

    if (pressed & PAD_TRIANGLE) {
        MenuPage *back = g_pause_input_state.current->back;
        int close;

        if (back != 0) {
            g_pause_input_state.next = back;
        } else if (g_pause_input_state.close_locked == 0) {
            close = -1;
            goto done;
        }
        close = 0;
done:
        return close;
    }
    if (pressed & (PAD_START | PAD_SELECT)) {
        result = 1;
    } else {
        level_l00_call_module_handler_with_arg_2(pressed);
        if ((pad->pressed & PAD_CROSS) && D_L00_001A904C_3) {
            MenuEntry *entry = (MenuEntry *)list_page_get_selected_record(D_L00_001A904C_3 + MENU_LIST_PAGE);
            MenuAction request;

            request.id = entry->action;
            request.value = entry->value;
            menu_start_action(&request);
        }
    }
    return result;
}

/* Draws a part of the menu. Returns 0. */
unsigned long long setup_l00_run_three_return_zero_2(void)
{
    func_0027C540_8(0);
    level_l00_call_module_handler_3();
    func_0027C660_8();
    return 0;
}

/* Draws a part of the menu. Returns 0. */
int setup_l00_run_three_return_zero_3(void)
{
    SetupGifPaging(0);
    module_l00_call_handler_14();
    DoGifPaging();
    return 0;
}

/* Gives a widget the text of the chosen entry. Returns 0. */
int table_store_entry_in_object(MenuWidget *widget)
{
    if (D_L00_001A904C_3 != 0) {
        widget->text = (int)tab_menu_get_selected_value(D_L00_001A904C_3 + MENU_TABS);
    }
    return 0;
}

/* Gives the pressed buttons to a part of the menu. Returns 0. */
int input_l00_update_return_zero(void)
{
    level_l00_call_module_handler_with_arg_11(g_menu_input_flags);
    return 0;
}

/* Gives the pressed buttons to a part of the menu. Returns 0. */
int input_l00_update_return_zero_2(void)
{
    level_l00_call_module_handler_with_arg_11(g_menu_input_flags);
    return 0;
}

/* Draws a part of the menu. Returns 0. */
long long setup_l00_run_three_return_zero_4(void)
{
    func_0027C540_1(0);
    menu_draw_module_prompts();
    func_0027C660_1();
    return 0;
}

/* Does nothing and returns 0. */
int stub_l00_return_zero(void)
{
    return 0;
}

/* Draws a part of the menu. Returns 0. */
int setup_l00_run_three_return_zero_5(void)
{
    SetupGifPaging(0);
    level_l00_call_module_handler_7();
    DoGifPaging();
    return 0;
}

/* Handles the buttons of a page with a list; Cross starts what the chosen entry stands for. */
int input_l00_callback_send_request_2(void)
{
    int result = 0;
    PadState *pad = g_pad_state;
    int pressed = pad->pressed;

    if (pressed & PAD_TRIANGLE) {
        MenuPage *back = g_pause_input_state.current->back;
        int close;

        if (back != 0) {
            g_pause_input_state.next = back;
        } else if (g_pause_input_state.close_locked == 0) {
            close = -1;
            goto done;
        }
        close = 0;
done:
        return close;
    }
    if (pressed & (PAD_START | PAD_SELECT)) {
        result = 1;
    } else {
        level_l00_call_module_handler_with_arg_5(pressed);
        if ((pad->pressed & PAD_CROSS) && D_L00_001A904C_3) {
            MenuEntry *entry = (MenuEntry *)list_menu_get_selected_record(D_L00_001A904C_3 + MENU_LIST);
            MenuAction request;

            request.id = entry->action;
            request.value = entry->value;
            menu_start_action(&request);
        }
    }
    return result;
}

/* Draws a part of the menu. Returns 0. */
int setup_l00_run_three_return_zero_6(void)
{
    SetupGifPaging(0);
    level_l00_call_module_handler_6();
    DoGifPaging();
    return 0;
}

/* Gives the pressed buttons to a part of the menu. Returns 0. */
int input_l00_update_return_zero_3(void)
{
    module_l00_call_handler_with_arg_9(g_menu_input_flags);
    return 0;
}

/* Draws a part of the menu. Returns 0. */
int setup_l00_run_three_return_zero_7(void)
{
    SetupGifPaging(0);
    module_l00_call_handler_9();
    DoGifPaging();
    return 0;
}

/* Sets a value back to -1. Returns 0. */
int state_l00_reset_to_minus_one(void)
{
    g_level_reset_value = -1;
    return 0;
}

/* Does nothing and returns 0. */
int stub_l00_return_zero_2(void)
{
    return 0;
}

/* Draws a part of the menu. Returns 0. */
int setup_l00_run_three_return_zero_8(void)
{
    SetupGifPaging(0);
    module_l00_call_handler_10();
    DoGifPaging();
    return 0;
}

/* Sets a value back to -1. Returns 0. */
int state_l00_reset_to_minus_one_2(void)
{
    g_level_reset_value = -1;
    return 0;
}

/* Does nothing and returns 0. */
unsigned int stub_l00_return_zero_3(void)
{
    return 0;
}

/* ---- Small helpers ---- */

extern s32 g_call_counter[] __attribute__((sda));
extern s32 g_frame_counter_2[] __attribute__((sda));
extern s32 g_pal_video_flag[] __attribute__((sda));

/* Counts frames while g_call_counter is 0. For PAL's 50 frames in a second it skips 10 now and then, to count 60.
   BUG: it skips at every multiple of 50, which is every 40 frames, so it counts 62.5 in a second. */
void counter_count_calls_bump(void)
{
    if (g_call_counter[0] == 0) {
        s32 counter = g_frame_counter_2[0] + 1;

        g_frame_counter_2[0] = counter;
        if (counter % 50 == 0) {
            if (g_pal_video_flag[0]) {
                g_frame_counter_2[0] = counter + 10;
            }
        }
    }
}

/* Always returns 1. */
int stub_l00_return_one(void)
{
    return 1;
}

extern void FastMemSet(void *memory, unsigned int value, int size);
extern char g_level_work_area[];
extern char g_controller_level_state[];
extern char g_work_area_clear_buffer[] __attribute__((sda));

/* Clears three work areas. */
void mem_clear_work_areas(void)
{
    FastMemSet(g_level_work_area, 0, 0xC70);
    FastMemSet(g_controller_level_state, 0, 0xC70);
    FastMemSet(g_work_area_clear_buffer, 0, 0x40);
}

extern Moby *g_moby_array_base __attribute__((sda));
extern Moby *g_moby_array_end_sentinel __attribute__((sda));

/* Finds the moby with an id. Returns 0 when there is none. */
Moby *record_find_by_id(int unused, int id)
{
    Moby *moby;

    for (moby = g_moby_array_base; moby != g_moby_array_end_sentinel; moby++) {
        if (moby->uid == id) {
            return moby;
        }
    }
    return 0;
}
