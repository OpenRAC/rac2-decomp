#include "include_asm.h"
#include "names.h"

/* func_L13_002D5ED8 is in the sibling file L13_002D5ED8-decider.c (its own profile). */

#ifndef RAC2_T_TABLE_389848
#define RAC2_T_TABLE_389848
typedef struct {
    int entries[64];    /* +0x000 */
    int count;          /* +0x100 */
} Table;
#endif

#ifndef RAC2_T_OBJ_389848
#define RAC2_T_OBJ_389848
typedef struct {
    char pad[0xAA];
    short key;          /* +0xAA */
} ObjectView;
#endif

extern Table g_recorded_moby_classes;

/* Adds the object's key to the level's list when it is not already there: the count at +0x100
 * bounds a linear search over the words at +0, and an absent key is appended at the count
 * before the count is bumped. */
/* Remembers this object in the level list so it is only added once. */
void level_list_add_key(ObjectView *object)
{
    int found = 0;
    int i;

    for (i = 0; i < g_recorded_moby_classes.count; i++) {
        if (g_recorded_moby_classes.entries[i] == object->key) {
            found = 1;
            break;
        }
    }
    if (found == 0) {
        g_recorded_moby_classes.entries[g_recorded_moby_classes.count] = object->key;
        ++g_recorded_moby_classes.count;
    }
}

typedef struct {
    char pad_00[0x20];        /* +0x000 */
    unsigned char state;      /* +0x020 */
    char pad_21[0x0F];
    unsigned char flag;       /* +0x030 */
    char pad_31[0x37];
    Table *table;      /* +0x068 */
} TriggerListMoby;

extern int IsPointInCuboid(void *, int);
extern void FadeToBlack(int);
extern void hero_record_play_counters(void);
extern void ref_L13_0038C1B8_00(int, int);
extern char g_hero_position[];
extern char g_hero_state[];

/* The state byte at +0x20 drives the work: state 0 clears the flag at +0x30 and moves the
 * object to state 1, state 1 walks the sixty-four entries of the table at +0x68 in two
 * halves of thirty-two, and any other state does nothing.  D_00189EA0 is the pointer the
 * entry test hands to func_002ACBC8, and the map selection block D_00189E20 sits 0x80
 * before it. */
/* Checks the listed objects each frame and sends the hero into a new state when the hero reaches one of them. */
void trigger_list_check_hero(TriggerListMoby *moby)
{
    Table *table = moby->table;
    int *second_half;
    unsigned char *hero;
    unsigned char *hero_state;
    int i;
    int j;
    int cuboid;

    switch (moby->state) {
    case 0:
        moby->state = 1;
        moby->flag = 0xFF;
        break;
    case 1:
        hero = (unsigned char *)g_hero_state;
        second_half = table->entries + 32;
        for (i = 0; i < 32; i++) {
            cuboid = table->entries[i];
            if (cuboid < 0)
                continue;
            if (IsPointInCuboid(g_hero_position, cuboid) == 0)
                continue;
            if (table->count != 0) {
                *(float *)(hero + 0x24C8) = 0.25f;
                continue;
            }
            hero_state = (unsigned char *)g_hero_position - 0x80;
            if (hero_state[0x22B4] != 0) {
                FadeToBlack(10);
                hero_record_play_counters();
            } else if (*(int *)(hero_state + 0x2294) != 0x74) {
                ref_L13_0038C1B8_00(0x74, 1);
            }
        }
        /* Reaching a cuboid in the second half of the list always fades the screen to black. */
        for (j = 0; j < 32; j++) {
            cuboid = second_half[j];
            if (cuboid < 0)
                continue;
            if (IsPointInCuboid(g_hero_position, cuboid) == 0)
                continue;
            FadeToBlack(10);
            hero_record_play_counters();
        }
        break;
    }
}

/* Read at +0xC0: a symbol-plus-offset address stays one two-instruction macro load, which reorg
 * cannot move into a branch delay slot. */
extern unsigned char g_unlocked_item_flags[] __attribute__((sda));
extern int FloatToInt(float);
extern float math_fast_sin_or_cos_b(float);
extern void moby_set_state(char *, int, int);
extern int flag_set_first_pending(char *);
extern void cam_lock_entry(int);
extern int ForceClaimNotice(int, int, int);
extern void ref_L13_003C5908_00(int, int);
extern float FastAddRotations(float, float);

/* State 0 opens the trigger; state 1 reacts to the hero being on the object, or being in state
 * 0x82 inside its cuboid. Then pulses the object's colour, in the channel the flag selects. */
/* Updates a levitator pad that lifts the hero, and makes its glow pulse. */
void levitator_l13_pad_update(char *moby)
{
    char *pvars = *(char **)(moby + 0x68);
    char *hero, *hero_state;
    int cam_lock, cuboid, glow;
    float turn, pulse;

    switch (*(unsigned char *)(moby + 0x20)) {
    case 0:
        *(unsigned short *)(moby + 0x34) |= 0x10;
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (flag_set_first_pending(moby) != 0) {
            cam_lock = *(int *)pvars;
            if (cam_lock != -1) {
                cam_lock_entry(cam_lock);
                *(int *)pvars = -1;
            }
        }
        hero = g_hero_state;
        if (*(char **)(hero + 0x33C) == moby && *(int *)(hero + 0x340) != 0) {
            if (g_unlocked_item_flags[0xC0] != 0) {
                ForceClaimNotice(0xC, 0x27F7, 1);
                *(short *)(hero + 0x1F2) = 0xA;
                turn = *(float *)(pvars + 0xC);
                if (turn != 0.0f)
                    *(float *)(hero + 0x5B8) = turn;
            }
        } else {
            hero_state = g_hero_state;
            if (*(int *)(hero_state + 0x2294) == 0x82) {
                cuboid = *(int *)(pvars + 8);
                if (cuboid >= 0 && IsPointInCuboid(hero_state + 0x80, cuboid) != 0)
                    ref_L13_003C5908_00(6, 1);
            }
        }
        break;
    }
    if (*(unsigned char *)(moby + 0x31) != 0) {
        pulse = FastAddRotations(*(float *)(pvars + 4), 0.10471977f);
        *(float *)(pvars + 4) = pulse;
        glow = FloatToInt(math_fast_sin_or_cos_b(pulse) * 128.0f);
        if (glow > 0x80)
            glow = 0x80;
        else if (glow < 0x20)
            glow = 0x20;
        if (g_unlocked_item_flags[0xC0] != 0)
            *(int *)(moby + 0x78) = (glow << 8) | 0x80000000;
        else
            *(int *)(moby + 0x78) = glow | 0x80000000;
    }
}

static __inline__ void qcopy(void *dst, const void *src) {
    __asm__ __volatile__("lq $2,0x0(%1)\n\tsq $2,0x0(%0)"
                         : : "r"(dst), "r"(src) : "$2", "memory");
}

extern int moby_apply_damage_to_object(void *, void *, int);
extern int PlayMobySound(int, int, char *);
extern void vec_scale_to_length(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);
extern void *SpawnExplosion(void *, int, int, int, int, int, int, int, float, float, int, int, int, int);
extern void moby_mark_spawned(void *);

typedef struct {
    unsigned char pad0[0x20];
    float health;
    unsigned char pad24[0x50 - 0x24];
    unsigned char sub50[0x11];
    unsigned char b61;
    unsigned char b62;
    unsigned char pad63[0x6A - 0x63];
    unsigned char b6A;
    unsigned char pad6B[0xA8 - 0x6B];
    float fA8;
} L13_CD48Vars;

/* Keeps an enemy object alive, and when its health runs out makes a small explosion and removes it. */
void enemy_update_explode(unsigned char *moby)
{
    L13_CD48Vars *pvars = *(L13_CD48Vars **)(moby + 0x68);
    float explosion_pos[4] __attribute__((aligned(16)));
    float offset_axis_c0[4] __attribute__((aligned(16)));
    float offset_axis_d0[4] __attribute__((aligned(16)));

    if (moby[0x20] == 0) {
        level_list_add_key((ObjectView *)moby);
        moby[0x20] = 1;
    }
    pvars->b6A = 2;
    pvars->fA8 = 0.01f;
    pvars->b61 = 0xFF;
    pvars->b62 = 0xFF;
    if (moby_apply_damage_to_object(moby, pvars->sub50, 0) != 0) {
        PlayMobySound(0, 0, (char *)moby);
    }
    if (pvars->health <= 0.0f) {
        qcopy(explosion_pos, moby + 0x10);
        vec_scale_to_length(offset_axis_d0, moby + 0xD0, -2.0f);
        FastVecAdd(explosion_pos, offset_axis_d0, explosion_pos);
        vec_scale_to_length(offset_axis_c0, moby + 0xC0, 1.5f);
        FastVecAdd(explosion_pos, offset_axis_c0, explosion_pos);
        SpawnExplosion(explosion_pos, 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 1, 0.75f, 20.0f, 1, 0, 0, 0);
        moby_mark_spawned(moby);
    }
}


/* The level's entity table: 0x100 bytes an entry. */
extern char *g_object_table_base __attribute__((section(".sdata")));

/* Compares the choice (0, 1 or 2) at +0x2CC of the object's state with its opponent's:
 * the entity the state names at +0x2C8 decides the opponent by its kind at +0xAA (0xEA3
 * reads the partner state's +0x2CC, 0xEA4 its +0x2C4; any other kind is a draw). Returns
 * 2 for a draw, 1 when the object's choice wins (0 over 1, 1 over 2, 2 over 0), else 0. */
/* Plays rock-paper-scissors for two creatures and says who wins: 2 is a draw, 1 means this one wins, 0 means it loses. */
int rps_judge(char *object)
{
    char *state = *(char **)(object + 0x68);
    char *entity = g_object_table_base + (*(int *)(state + 0x2C8) << 8);
    int mine;
    int other;

    if (*(short *)(entity + 0xAA) == 0xEA3 /* moby class 3747 */) {
        mine = *(int *)(state + 0x2CC);
        other = *(int *)(*(char **)(entity + 0x68) + 0x2CC);
    } else if (*(short *)(entity + 0xAA) == 0xEA4 /* moby class 3748 */) {
        mine = *(int *)(state + 0x2CC);
        other = *(int *)(*(char **)(entity + 0x68) + 0x2C4);
    } else {
        other = *(int *)(state + 0x2CC);
        mine = other;
    }

    if (mine == other)
        return 2;
    if (mine == 0 && other == 1)
        return 1;
    if (mine == 1 && other == 2)
        return 1;
    if (mine == 2 && other == 0)
        return 1;
    if (mine == 0 && other == 2)
        return 0;
    if (mine == 1 && other == 0)
        return 0;
    if (mine == 2 && other == 1)
        return 0;
    return 2;
}
