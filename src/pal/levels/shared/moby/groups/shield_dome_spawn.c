#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct ShieldDomeVars {
    /* 0x00 */ u8 pad_00[0x274];
    /* 0x274 */ s16 unk_274;
    /* 0x276 */ u8 pad_276[0xE];
    /* 0x284 */ f32 unk_284;
} ShieldDomeVars;

typedef int L04_FBD80Quad __attribute__((mode(TI)));
typedef struct {
    float jitter[28];
    float scale;
    unsigned char *owner;
    int timer;
    float age;
} L04_FBD80Vars;
extern unsigned char *ref_L04_003FBD80_00(int kind);
extern int ref_L04_003FBD80_01(int a0, int a1, void *owner);
extern float ref_L04_003FBD80_02(float low, float high);
extern void moby_damage_in_firing_cone_pal(unsigned char *object, L04_FBD80Vars *vars);
extern int g_shield_dome_sound_handle __attribute__((sda));

/* Spawns a kind-0xABE object for an entity of kind 0xBBC: it takes the entity's 8-byte
   word at +0x38, the given position raised by 0.2 and the entity's quadword at +0xF0 (with
   +0xF4 replaced by the entity state's +0x284 when its +0x274 is set), and its state
   points back at the entity with a 0.5 scale and a jitter table of 28 random floats in
   [-10, 10] / 75, the first and last zero. Returns the object, or 0. */
unsigned char *shield_dome_spawn_pal(Moby *entity, L04_FBD80Quad *position)
{
    float pos[4] __attribute__((aligned(16)));
    Moby *object;
    ShieldDomeVars *state;
    L04_FBD80Vars *vars;
    int result;
    long word;
    int i;

    *(L04_FBD80Quad *)pos = *position;
    if (entity == 0 || entity->oclass != 0xBBC)
        return 0;
    object = ref_L04_003FBD80_00(0xABE);
    if (object != 0) {
        state = entity->pvars;
        object->update_dist = 0x7F;
        object->draw_dist = 0x7F;
        object->in_view = 1;
        vars = object->pvars;
        result = ref_L04_003FBD80_01(9, 0, entity);
        word = entity->light;
        g_shield_dome_sound_handle = result;
        object->light = word;
        *(L04_FBD80Quad *)object->position = *(L04_FBD80Quad *)pos;
        object->position[2] += 0.2f;
        *(L04_FBD80Quad *)object->rot = *(L04_FBD80Quad *)entity->rot;
        if (state->unk_274 != 0)
            object->rot[1] = state->unk_284;
        vars->owner = entity;
        vars->scale = 0.6f;
        vars->timer = 0;
        vars->age = 0;
        for (i = 0; i < 28; i++) {
            vars->jitter[i] = ref_L04_003FBD80_02(-10.0f, 10.0f) * 0.018897636f;
            if (i == 0 || i == 27)
                vars->jitter[i] = 0;
        }
        moby_damage_in_firing_cone_pal(object, vars);
    }
    return object;
}
