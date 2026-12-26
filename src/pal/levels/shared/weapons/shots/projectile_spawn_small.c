#include "include_asm.h"

#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct ProjectileSpawnVars {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ void *unk_08;
} ProjectileSpawnVars;

typedef struct BFObject {
    char pad[0x30];
    unsigned char field_30;
    unsigned char field_31;
    unsigned short field_32;
} BFObject;
extern char *ref_L00_003DBF50_00(int);
extern float ref_L00_003DBF50_01(void);
extern float ref_L00_003DBF50_02(float, float);
extern int g_projectile_buffers_ready SDATA(ref_L00_003DBF50_03);
extern char *g_projectile_effect_buffer_a;
extern char *g_projectile_effect_buffer_b;
extern char *g_projectile_effect_buffer_c;
extern char *ref_L00_003DBF50_07(char *);
extern void ref_L00_003DBF50_08(void);
extern struct BFPlayer { char pad[0xbf8]; char *target; } g_hero NOT_SDA;
extern float ref_L00_003DBF50_10(char *);
extern void ref_L00_003DBF50_11(char *, char *, char *, float);
extern void ref_L00_003DBF50_12(char *, char *);
extern float g_projectile_speed_min SDATA(ref_L00_003DBF50_13);
extern float g_projectile_speed_max SDATA(ref_L00_003DBF50_14);
extern void ref_L00_003DBF50_15(void *, void *, float);
extern int ref_L00_003DBF50_16(char *, float, float, float, int);

/* Spawns moby class 0xB2E at pos for parent and sets its state up (the three shared buffers
 * on first use), hands dir to the target record at g_hero + 0xBF8 when there is one,
 * and passes dir with a random spread and a random speed through ref_L00_003DBF50_15. */
char *projectile_spawn_small_pal(Moby *parent, int arg, char *pos, char *dir)
{
    float velocity[4];
    Moby *object = ref_L00_003DBF50_00(0xb2e);
    char *state;
    float length;

    if (object) {
        object->state = 0;
        state = object->pvars;
        ((BFObject *)object)->field_30 = 255;
        ((BFObject *)object)->field_32 = 255;
        *(float *)(state + 0x64) = ref_L00_003DBF50_01();
        *(float *)(state + 0x68) = ref_L00_003DBF50_02(0.44680437f, 0.75398237f);
        *(int *)(state + 0x74) = parent->oclass;
        *(int *)(state + 0x7c) = 0;
        qcopy(object->position, pos);
        object->scale = ref_L00_003DBF50_02(0.01f, 0.0125f);
        object->flags |= MOBY_OWN_MATRIX;
        object->glow_color = 0x7f4080ff;
        *(int *)(state + 0x70) = arg;
        {
            ProjectileSpawnVars *parentState = parent->pvars;

            if (!g_projectile_buffers_ready) {
                char *p = parentState->unk_08;

                g_projectile_effect_buffer_a = p;
                p = ref_L00_003DBF50_07(p + 0x100);
                g_projectile_effect_buffer_b = p;
                p = ref_L00_003DBF50_07(p + 0x4b00);
                g_projectile_effect_buffer_c = p;
                ref_L00_003DBF50_07(p + 0xa0);
                ref_L00_003DBF50_08();
                g_projectile_buffers_ready = 1;
            }
        }
        if (g_hero.target) {
            length = ref_L00_003DBF50_10(dir);
            if (length == 0.0f)
                length = 1.0f;
            ref_L00_003DBF50_11(g_hero.target, pos, dir, length);
            qcopy(state, dir);
        } else {
            ref_L00_003DBF50_12(object, state);
        }
        qcopy(velocity, dir);
        velocity[0] += ref_L00_003DBF50_02(-0.15f, 0.15f);
        velocity[1] += ref_L00_003DBF50_02(-0.15f, 0.15f);
        length = ref_L00_003DBF50_02(g_projectile_speed_min * (0.020000001f),
                                     g_projectile_speed_max * (0.020000001f));
        ref_L00_003DBF50_15(velocity, velocity, length * 0.5f);
        *(int *)(state + 0x6c) = 96;
        *(int *)(state + 0x60) = 567;
        *(int *)(state + 0x78) = ref_L00_003DBF50_16(object, 1.0f, 1.0f, 1.0f, 0);
    }
    return object;
}
