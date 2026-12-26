#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

/* The private data of the object, as far as this file uses it. */
typedef struct OozlaPartSpawn2Vars {
    /* 0x00 */ u8 pad_00[0x224];
    /* 0x224 */ f32 unk_224;
} OozlaPartSpawn2Vars;

extern int coll_test_point_against_shapes(void *, int, int, int, int);
extern int func_001163B0(void);
extern float vec_distance_xy(void *, void *);
extern int math_random_int_below(int);
extern s32 math_closest_point_on_polygon_edge(void *, void *,void *,int);
extern int CollLine(void *, void *, int, void *, int);
extern char *g_path_l01_table[];
extern char g_coll_line_hit_point[];

typedef int TI128 __attribute__((mode(TI)));

typedef struct Buffer {
    float x;
    float y;
    int z;
} Buffer;


typedef struct OwnedData {
    char pad0[0x250];
    void *f250;
    int f254;
} OwnedData;

typedef struct FireflyAttackSlotMoby {
    char pad0[0x68];
    OwnedData *f68;
} FireflyAttackSlotMoby;

typedef struct FireflyGlowLightVars {
    char pad0[0x202];
    short f202;
    int f204;
} FireflyGlowLightVars;

typedef struct FireflyGlowLightMoby {
    char pad0[0x68];
    FireflyGlowLightVars *f68;
} FireflyGlowLightMoby;

typedef struct SwampMonsterAnimMoby {
    char pad0[0x43];
    unsigned char f43;
    char pad1[0x48 - 0x44];
    float f48;
} SwampMonsterAnimMoby;

extern int fast_dec_word_timer(void *);

extern void gfx_free_point_light(int);

extern float math_random_float_range(float, float);

extern void func_002A0F48(char *);


extern float FastCos(float);

extern float FastSin(float);

extern void FastVecAdd(void *, void *, void *);

extern void FastVecSub(void *, void *, void *);

extern void vec_scale_to_length(void *, void *, float);


extern void moby_choose_wander_destination(void *);

extern float math_random_angle(void);

extern int math_random_int_range(int, int);

extern void *part_l01_spawn_glow(void *, int, int, float, float, int);

extern void anim_start_blended();

/* Picks a random spot near the moby's home position as its next move target. */
void moby_pick_random_home_target(char *moby)
{
    char *moby_ptr = moby;
    char *vars = *(char **)(moby_ptr + 0x68);
    char *target_pos = vars + 0x1E0;
    Buffer offset;

    *(float *)(vars + 0x1E0) = FastCos(math_random_float_range(-3.1415927f, 3.1415927f)) * (float)*(unsigned char *)(vars + 0x201);
    *(float *)(vars + 0x1E4) = FastSin(math_random_float_range(-3.1415927f, 3.1415927f)) * (float)*(unsigned char *)(vars + 0x201);
    *(int *)(vars + 0x1E8) = 0;
    FastVecAdd(target_pos, target_pos, vars + 0x1D0);
    *(float *)(vars + 0x1E8) = *(float *)(vars + 0x1E8) + 1.7f;
    if (*(int *)(vars + 0x23C) != 0) {
        FastVecSub(&offset, target_pos, g_hero.motion.pos);
        offset.z = 0;
        vec_scale_to_length(&offset, &offset, 8.0f);
        FastVecAdd(target_pos, target_pos, &offset);
    }
    moby_choose_wander_destination(moby_ptr);
}

/* func_L01_003BB9D0 is in L01_003BB9D0-ocean-g8.c. */

/* func_L01_003BBF68 is in L01_003BBF68-g8.c. */


/* func_L01_003BC540 is in L01_003BB9D0-debris-g8.c. */

/* func_L01_003BCA38 is in L01_003BCA38.c. */

/* func_L01_003BCEC8 is in L01_003BB9D0-g8.c. */


/* func_L01_003BD410 */
/* Spawns five small splash particles near the water surface under the moby. */
void part_spawn_water_splash_particles(Moby *moby)
{
    float position[4];
    float angle, radius, first, second;
    OozlaPartSpawn2Vars *state;
    int life, i;

    state = moby->pvars;
    for (i = 0; i < 5; i++) {
        angle = math_random_angle();
        radius = math_random_float_range(0.0f, 0.8f);
        first = math_random_float_range(0.0f, 1.5f);
        second = math_random_float_range(1.5f, 5.7f);
        life = math_random_int_range(100, 180);
        position[0] = FastCos(angle) * radius;
        position[1] = FastSin(angle) * radius;
        position[2] = 0.0f;
        FastVecAdd(position, position, moby->position);
        position[2] = state->unk_224 + 0.025f;
        part_l01_spawn_glow(position, 0x38002028, 0x2020, first, second, life);
    }
}



/* func_L01_003BD6B0 is in L01_003BD6B0-g8.c. */

typedef struct {
    char pad0[0x280];
    int f280;
    int f284;
} State;

extern void moby_set_byte_on_group(int, int);

/* Switches on the linked trigger groups of the moby and flags it as triggered. */
void moby_trigger_linked_groups(Moby *moby)
{
    State *vars = moby->pvars;

    if (moby->group != 0xFF) {
        moby_set_byte_on_group(moby->group, 1);
    }
    if (vars->f280 != -1) {
        moby_set_byte_on_group(vars->f280, 1);
    }
    if (vars->f284 != -1) {
        moby_set_byte_on_group(vars->f280, 1);
    }
    moby->unk_BC = 1;
}

/* func_L01_003BDBB0 */

/* Gives back the attack slot the moby was using, so another enemy can attack. */
void moby_release_attack_slot(FireflyAttackSlotMoby *moby)
{
    OwnedData *vars = moby->f68;

    if (vars->f254 != 0) {
        fast_dec_word_timer(vars->f250);
        vars->f254 = 0;
    }
}

/* Chooses where the moby should fly next, keeping the spot clear of walls and away from the moby's own position. */
void moby_choose_wander_destination(void *object)
{
    Moby *moby = object;
    char *vars = moby->pvars;
    int index = -1;
    float offset, coordinate;

    if (moby->state < 7) {
        index = (*(int *)(vars + 0x214) != -1) ? *(int *)(vars + 0x214) : *(int *)(vars + 0x210);
    } else {
        index = *(int *)(vars + 0x210);
    }
    *(int *)(vars + 0xCC) = index;
    if (!coll_test_point_against_shapes(vars + 0x1E0, index, *(int *)(vars + 0x218), *(int *)(vars + 0x21C), -1)) {
        if ((func_001163B0() & 1) || *(int *)(vars + 0x114) != 1 || *(int *)(vars + 0x23C)) {
            if (vec_distance_xy(vars + 0x1E0, moby->position) < 0.5f || !math_random_int_below(1)) {
                qcopy(vars + 0x1E0, vars + 0x1D0);
                *(float *)(vars + 0x1E8) += 1.7f;
            }
            math_closest_point_on_polygon_edge(vars + 0x1E0, vars + 0x1E0, g_path_l01_table[index] + 0x10, *(int *)g_path_l01_table[index]);
        } else {
            *(float *)(vars + 0x1E0) = FastCos(math_random_float_range(-3.1415927f, 3.1415927f)) * 1.2f;
            *(float *)(vars + 0x1E4) = FastSin(math_random_float_range(-3.1415927f, 3.1415927f)) * 1.2f;
            *(int *)(vars + 0x1E8) = 0;
            FastVecAdd(vars + 0x1E0, vars + 0x1E0, g_hero.motion.pos);
            *(float *)(vars + 0x1E8) += 1.7f;
            math_closest_point_on_polygon_edge(vars + 0x1E0, vars + 0x1E0, g_path_l01_table[index] + 0x10, *(int *)g_path_l01_table[index]);
        }
        if ((*(int *)(vars + 0x23C) && vec_distance_xy(vars + 0x1E0, g_hero.motion.pos) < 3.0f) || vec_distance_xy(vars + 0x1E0, moby->position) < 0.5f) {
            offset = math_random_float_range(3.0f, 5.0f);
            coordinate = *(float *)(vars + 0x1E0);
            *(float *)(vars + 0x1E0) = (func_001163B0() & 1) ? coordinate - offset : coordinate + offset;
            offset = math_random_float_range(3.0f, 5.0f);
            coordinate = *(float *)(vars + 0x1E4);
            *(float *)(vars + 0x1E4) = (func_001163B0() & 1) ? coordinate - offset : coordinate + offset;
        }
    }
    if (CollLine(moby->position, vars + 0x1E0, 2, moby, 0)) {
        FastVecSub(vars + 0x1E0, g_coll_line_hit_point, vars + 0x1E0);
        vec_scale_to_length(vars + 0x1E0, vars + 0x1E0, 2.0f);
        FastVecAdd(vars + 0x1E0, vars + 0x1E0, g_coll_line_hit_point);
    }
}

/* func_L01_003BE058 is in L01_003BB9D0-steer.c. */

/* func_L01_003BE488 */

/* Turns off the moby's glow light and clears its light slot. */
void moby_free_glow_light(FireflyGlowLightMoby *moby)
{
    FireflyGlowLightVars *vars = moby->f68;

    if (vars->f202 != -1) {
        vars->f204 = 0;
        gfx_free_point_light(vars->f202);
        vars->f202 = -1;
    }
}

typedef struct FireflyMoby {
    char pad0[0x20];
    unsigned char f20;
    char pad21[0x68 - 0x21];
    struct FireflyVars *f68;
    char pad6C[0x96 - 0x6C];
    unsigned short f96;
    char pad98[0xBC - 0x98];
    unsigned char fBC;
} FireflyMoby;

typedef struct FireflyVars {
    char pad0[0x114];
    int f114;
    char pad118[0x230 - 0x118];
    int timer230;
    char pad234[0x238 - 0x234];
    int timer238;
    int timer23C;
    char pad240[0x290 - 0x240];
    int f290;
} FireflyVars;

extern void get_moby_color(void *, int *, int *, int *);
extern void set_moby_color(void *, int, int, int);
extern int func_002E4600(unsigned int, unsigned int, float);

/* Counts down the moby's timers and fades its colour towards the glow colour or back to dark. */
void firefly_update_timers_and_color(FireflyMoby *moby)
{
    FireflyVars *vars = moby->f68;
    int red, green, blue;
    unsigned int target;
    int color;

    if (moby->fBC != 0) {
        moby->fBC = 0;
        if (vars->timer238 < 200) {
            vars->timer238 = math_random_int_range(300, 360);
        }
    }
    if (vars->f114 != 1) {
        fast_dec_word_timer(&vars->timer238);
    }
    if (moby->f96 <= 0xFFFD) {
        moby->f96 = moby->f96 + 1;
    }
    fast_dec_word_timer(&vars->timer230);
    fast_dec_word_timer(&vars->timer23C);
    /* Pack the current colour as 0x80BBGGRR, then blend it towards the target. */
    get_moby_color(moby, &red, &green, &blue);
    {
        unsigned int alpha_green = (green << 8) | 0x80000000u;
        unsigned int alpha_blue_green = (blue << 16) | alpha_green;
        color = alpha_blue_green | red;
    }
    if (vars->f290 != 0 && moby->f20 < 9) {
        target = 0x8040E0F0;
        color = func_002E4600(color, target, 0.05f);
    } else {
        target = 0x00404040;
        color = func_002E4600(color, target, 0.08f);
    }
    red = color & 0xFF;
    green = (color >> 8) & 0xFF;
    blue = (color >> 16) & 0xFF;
    set_moby_color(moby, red, green, blue);
}

/* func_L01_003BE628 is in L01_003BE628.c. */

/* func_L01_003BFDC8 */

/* Switches the moby to a new animation when it is not already playing it and sets its animation speed. */
void moby_set_animation_and_speed(SwampMonsterAnimMoby *moby, int anim_index, int unused_param, int blend_frames)
{
    SwampMonsterAnimMoby *obj = moby;

    if (obj->f43 != anim_index) {
        anim_start_blended(moby);
    }
    if (anim_index != 12) {
        obj->f48 = 0.6666667f;
    }
    if ((unsigned int)(anim_index - 6) < 3) {
        obj->f48 = obj->f48 * 1.25f;
    }
}

/* func_L01_003BFE48 is in L01_003BFE48-g8.c. */

/* func_L01_003C01C0 is in L01_003C01C0-g8.c. */

/* func_L01_003C0408 is in L01_003C0408-g8.c. */

/* func_L01_003C08A0 is in L01_003C08A0.c. */


/* func_L01_003C2680 is in L01_003C2680-g8.c. */


/* func_L01_003C97D8 is in L01_003C97D8-draw.c. */

/* func_L01_003C9D00 is in L01_003C9D00.c. */
