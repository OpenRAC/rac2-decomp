#include "common.h"
#include "structs/moby.h"

/* The private data of the object, as far as this file uses it. */
typedef struct SparkDestroyVars {
    /* 0x00 */ u8 pad_00[0x14];
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ u8 pad_18[0x2C];
    /* 0x44 */ s32 unk_44;
} SparkDestroyVars;

/* The private data of the object, as far as this file uses it. */
typedef struct GfxDraw2Vars {
    /* 0x00 */ u8 pad_00[0x280];
    /* 0x280 */ s32 step_count;
    /* 0x284 */ s32 newest;
    /* 0x288 */ f32 first_blend;
    /* 0x28C */ u8 pad_28C[0x114];
    /* 0x3A0 */ f32 positions[4];
    /* 0x3B0 */ u8 pad_3B0[0xF0];
    /* 0x4A0 */ f32 rotations[4];
} GfxDraw2Vars;

/* The private data of the object, as far as this file uses it. */
typedef struct GroupClaimVars {
    /* 0x00 */ u8 pad_00[0x350];
    /* 0x350 */ s32 unk_350;
} GroupClaimVars;

/* The private data of the object, as far as this file uses it. */
typedef struct GroupPassVars {
    /* 0x00 */ u8 pad_00[0x350];
    /* 0x350 */ s32 unk_350;
} GroupPassVars;

extern int g_sheepinator_record_count __attribute__((sda));
extern int g_sheepinator_slot_table[][4];
extern void glow_ring_free_entries(void *);
extern void table_clear_entry_flag(int);
extern void DeleteMoby(void *);

/* Cleans up when the object is removed: frees its effect slot and its sound, then deletes it. */
void spark_destroy_moby_free_slot(Moby *object)
{
    SparkDestroyVars *data = object->pvars;
    int index = data->unk_14;
    --g_sheepinator_record_count;
    g_sheepinator_slot_table[index][0] = 0;
    glow_ring_free_entries(object);
    table_clear_entry_flag(data->unk_44);
    DeleteMoby(object);
}

extern int g_flyer_trail_start_color __attribute__((sda));
extern char g_flyer_trail_vertices __attribute__((sda));
extern int g_flyer_trail_end_color;
extern void part_draw_trail_ribbon(void *, int, void *, void *, int, int, int, int, float);

/* Draws the glowing trail behind the object from its recent saved positions. */
void gfx_draw_trail_ribbon(Moby *object)
{
    int count = g_flyer_trail_start_color;
    int state = g_flyer_trail_end_color;
    GfxDraw2Vars *data = object->pvars;
    part_draw_trail_ribbon(&g_flyer_trail_vertices, 4, data->positions, data->rotations,
        data->newest, data->step_count,
        count, state, data->first_blend);
}

extern unsigned short *g_moby_group_lists[];
extern char *g_moby_pool_start __attribute__((sda));

/* Wakes up every live object of the same group that is a type 2460 moby. */
void flyer_alert_group(Moby *self)
{
    if (self->group != MOBY_NO_GROUP) {
        unsigned short *list = g_moby_group_lists[self->group];
        if (list != 0) {
            char *base = g_moby_pool_start;
            unsigned short *entry = list;
            int key;
            do {
                Moby *object = (char *)((unsigned int)base + ((*entry & 0x7FFF) << 8));
                if ((s8)object->state >= 0 && object->oclass == 0x99C /* moby class 2460 */)
                    *(short *)(object->pvars + 0x276) = 1;
                key = *(short *)entry++;
            } while (key >= 0);
        }
    }
}

/* Wakes up every live object of the same group that is a type 2484 moby. */
void hover_enemy_alert_group(Moby *self)
{
    if (self->group != MOBY_NO_GROUP) {
        unsigned short *list = g_moby_group_lists[self->group];
        if (list != 0) {
            char *base = g_moby_pool_start;
            unsigned short *entry = list;
            int key;
            do {
                Moby *object = (char *)((unsigned int)base + ((*entry & 0x7FFF) << 8));
                if ((s8)object->state >= 0 && object->oclass == 0x9B4 /* moby class 2484 */)
                    *(short *)(object->pvars + 0x286) = 1;
                key = *(short *)entry++;
            } while (key >= 0);
        }
    }
}

/* Wakes up every live object of the same group that is a type 2485 moby. */
void three_part_turret_alert_group(Moby *self)
{
    if (self->group != MOBY_NO_GROUP) {
        unsigned short *list = g_moby_group_lists[self->group];
        if (list != 0) {
            char *base = g_moby_pool_start;
            unsigned short *entry = list;
            int key;
            do {
                Moby *object = (char *)((unsigned int)base + ((*entry & 0x7FFF) << 8));
                if ((s8)object->state >= 0 && object->oclass == 0x9B5 /* moby class 2485 */)
                    *(short *)(object->pvars + 0x246) = 1;
                key = *(short *)entry++;
            } while (key >= 0);
        }
    }
}

/* Takes the group's lead token if no other group member of the same kind holds it. Returns whether this object has it. */
int group_claim_lead_token(Moby *self)
{
    GroupClaimVars *data = self->pvars;
    unsigned short *list;
    unsigned short *entry;
    Moby *object;

    if (self->group == MOBY_NO_GROUP)
        return 0;
    list = g_moby_group_lists[self->group];
    if (list == 0)
        return 0;
    {
        int busy = 0;
        entry = list;
        do {
            object = (char *)((unsigned int)g_moby_pool_start + ((*entry & 0x7FFF) << 8));
            if ((s8)object->state >= 0 && object->oclass == 0x9B4 /* moby class 2484 */
                && *(int *)(object->pvars + 0x350) != 0) {
                busy = 1;
                break;
            }
        } while ((short)*entry++ >= 0);
        if (!busy)
            data->unk_350 = 1;
    }
    return data->unk_350;
}

/* Hands the group's lead token to another group member of the same kind. Returns 1 if it was passed on. */
int group_pass_lead_token(Moby *self)
{
    GroupPassVars *data = self->pvars;
    char *found = 0;
    int prev = -1;
    unsigned short *list;
    unsigned short *entry;
    Moby *object;
    char *other;
    int value;

    if (self->group == MOBY_NO_GROUP)
        return 0;
    list = g_moby_group_lists[self->group];
    if (list == 0)
        return 0;
    if (data->unk_350 == 0)
        return 0;
    entry = list;
    do {
        object = (char *)((unsigned int)g_moby_pool_start + ((*entry & 0x7FFF) << 8));
        if ((unsigned char)(s8)object->behavior != 4 && (s8)object->state >= 0
            && object->oclass == 0x9B4 /* moby class 2484 */) {
            value = object->state_time;
            other = object->pvars;
            if (prev < value) {
                if (object != self) {
                    found = other;
                    prev = value;
                }
            }
        }
    } while ((short)*entry++ >= 0);
    if (found != 0) {
        *(int *)(found + 0x350) = 1;
        data->unk_350 = 0;
        return 1;
    }
    return 0;
}

extern int g_spark_slot_pool;
extern void gfx_draw_lightning_bolt_ribbon(char *, char *);
extern int math_random_int_range(int, int);
extern float math_random_angle(void);
extern void gfx_draw_glow_sprite(char *, unsigned int, float, char *, float, int, int);

/* Updates every spark slot owned by this object and adds small glow sprites while they fly. */
void spark_update_owned_slots(char *owner)
{
    int offset = 0;
    int count = 0xB;
    char *entry;
    char *sparkTexture;
    float f;

    do {
        count--;
        entry = (char *)(offset + (unsigned int)g_spark_slot_pool);
        if (*(int *)(entry + 0x8C) == (int)owner) {
            gfx_draw_lightning_bolt_ribbon(owner, entry);
            if (*(int *)(entry + 0x94) == 0) {
                sparkTexture = math_random_int_range(0x50, 0x60);
                f = math_random_angle();
                gfx_draw_glow_sprite(entry + 0x30, 0x103080, 0.5f, sparkTexture, f, 0x31, 2);
                sparkTexture = math_random_int_range(0x50, 0x60);
                f = math_random_angle();
                gfx_draw_glow_sprite(entry + 0x30, 0xFFFFFF, 0.3f, sparkTexture, f, 0x31, 2);
            }
        }
        offset += 0xA0;
    } while (count >= 0);
}
