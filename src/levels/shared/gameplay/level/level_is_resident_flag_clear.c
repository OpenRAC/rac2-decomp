#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct TargetVars {
    /* 0x00 */ u8 pad_00[0x14];
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ u8 pad_18[0x48];
    /* 0x60 */ void *unk_60;
    /* 0x64 */ u8 pad_64[0xC];
    /* 0x70 */ s16 seg;
} TargetVars;

extern unsigned int g_arena_state_words;

/* Report whether the resident flag word is still clear. */
int level_is_resident_flag_clear(void) {
    return g_arena_state_words == 0;
}

typedef int TI128 __attribute__((mode(TI)));

typedef union {
    TI128 q;
    float f[4];
} Vec4;

typedef struct Ent {
    unsigned char pad00[0x31];
    unsigned char f31;
    unsigned char pad32[2];
    unsigned short f34;
    unsigned char pad36[0x98 - 0x36];
    int f98;
} Ent;

extern unsigned int g_entity_group_lists[];
extern char *g_moby_l02_pool;
extern int g_group_max_index __attribute__((sda));
extern int g_destroyed_target_count;
extern float g_target_spin_rate __attribute__((sda));
extern float g_explode_piece_params_a[2] __attribute__((sda));
extern float g_explode_piece_params_b[2] __attribute__((sda));
extern float g_explode_piece_params_c[2] __attribute__((sda));
extern int g_explode_color __attribute__((sda));
extern float FastSin(float x);
extern float FastAddRotations(float a, float b);
extern float fast_subtract_rotations(float a, float b);
extern void path_sample_position(int *path, int seg, void *pos, void *rot, int flags, float t);
extern void *moby_get_hit(void *e, int a1, int a2);
extern void part_explode_object_into_pieces(void *a0, void *a1, void *a2, void *a3, int t0, int t1, int t2, int t3,
                              int s0, int s1, int s2);
extern void moby_compute_local_point(char *a0, float *a1, float f12, float f13, float f14);
extern int PlayMobySound(int a0, int a1, void *a2);
extern void SpawnExplosionEffects(void *a0, float f12, void *a1, float f13, void *a2, float f14, int a3,
                          float f15, int t0, int t1, float f16, float f17, int t2, float f18,
                          int t3, int s0, int s1, int s2, int s3);
extern float ApproachValue(float *p, float a, float b);
extern void UpdateLampGlowEffects(void *e);
extern void blinking_lamp_update(void *e);
extern void func_002A0F48(void *e);

/* Walks the group's entity list: each one moves along the path object (func_002C9828), turns its
   angle and advances its phase; a hit by the player while it is active switches it off and spawns
   the debris (func_L00_0032A258, func_002ABBB8); a live one tilts toward its turning speed
   (func_002AA2E8) and runs the level's two update calls. */
void target_update_moving_on_path(Moby *moby) {
    TargetVars *vars = moby->pvars;
    int *path = vars->unk_60;
    float range = (float)*path;
    float step = vars->unk_14;
    int seg = vars->seg;
    float rate = g_target_spin_rate * 0.00029088825f;
    unsigned short *q;
    Moby *target;
    unsigned char *targetVars;
    float prev;
    float h;

    q = (unsigned short *)g_entity_group_lists[moby->group];
    while (moby->group != MOBY_NO_GROUP && moby->group <= g_group_max_index && q != 0 &&
           ((q != 0 && (short)q[-1] >= 0) || q == (unsigned short *)g_entity_group_lists[moby->group])) {
        target = (unsigned char *)(g_moby_l02_pool + ((*q & 0x7FFF) << 8));
        if (target == 0)
            break;
        targetVars = target->pvars;
        prev = target->rot[2];
        h = *(float *)(targetVars + 0x10) + *(float *)(targetVars + 0x7C) * FastSin(*(float *)(targetVars + 0x80));
        if (range <= h)
            h -= range;
        else if (h < 0.0f)
            h += range;
        path_sample_position(path, seg, target->position, target->rot, 0, h);
        *(float *)(targetVars + 0x68) = FastAddRotations(*(float *)(targetVars + 0x68), *(float *)(targetVars + 0x6C));
        target->position[2] += FastSin(*(float *)(targetVars + 0x68));
        *(float *)(targetVars + 0x10) += step;
        if (range <= *(float *)(targetVars + 0x10))
            *(float *)(targetVars + 0x10) -= range;
        *(float *)(targetVars + 0x80) = FastAddRotations(*(float *)(targetVars + 0x80), *(float *)(targetVars + 0x84));
        if (moby_get_hit(target, 0x4010000, 0) != 0) {
            if (target->in_view != 0) {
                Vec4 dir;
                float pos[4] __attribute__((aligned(16)));

                ((Ent *)target)->f31 = 0;
                ((Ent *)target)->f34 |= 1;
                ((Ent *)target)->f98 = 0;
                g_destroyed_target_count++;
                part_explode_object_into_pieces(target, g_explode_piece_params_a, g_explode_piece_params_b, g_explode_piece_params_c, 0x3F, 2,
                                  g_explode_color, 0, 0xFFFF, 0xFF, 0);
                dir.q = 0;
                dir.f[2] = 0.05000000447f;
                moby_compute_local_point((char *)target, pos, 0.0f, 0.0f, 0.0f);
                if (target->oclass == 0x1290 /* moby class 4752 */)
                    PlayMobySound(0, 0, target);
                if (target->oclass == 0x134B /* moby class 4939 */)
                    PlayMobySound(0, 0, target);
                if (target->oclass == 0xB15 /* moby class 2837 */)
                    PlayMobySound(1, 0, target);
                if (target->oclass == 0xB13 /* moby class 2835 */)
                    PlayMobySound(1, 0, target);
                SpawnExplosionEffects(target, 0.0f, &dir, 0.0f, pos, 5.0f, 0x23, 2.5f, 8, 0x10, 0.0f, 3.0f, -1,
                              15.0f, 1, 10, -1, 0, 0x810001);
            }
        }
        target->hit_slot = MOBY_NO_HIT;
        if (target->in_view != 0) {
            if ((target->flags ^ 1) & 1) {
                h = -fast_subtract_rotations(target->rot[2], prev) * 50.0f;
                if (0.78539824f < h)
                    h = 0.78539824f;
                if (h < -0.78539824f)
                    h = -0.78539824f;
                ApproachValue(target->rot, h, rate);
                if (*(short *)(targetVars + 0x72) != 0)
                    UpdateLampGlowEffects(target);
                blinking_lamp_update(target);
            }
        }
        func_002A0F48(target);
        q++;
    }
}
