#include "common.h"
#include "pvars/group_switch.h"
#include "pvars/parent_linked_sound.h"
#include "pvars/spark_burst_on.h"
#include "structs/voice.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"

/* The bodies that reach a global through $gp live in this -G8 sibling of
   L06_0033BDC0.c; the declarations carry the sda attribute so that cc1 emits
   the one-instruction $gp form the retail code has. */

extern void moby_set_state(void *, int, int);
extern void *moby_get_hit(void *, int, int);
extern void part_explode_object_into_pieces(void *, void *, void *, void *, int, int, int, int,
                               int, int, int);
extern void moby_compute_local_point(char *, float *, float, float, float);
extern void part_emit_rings(char *);
extern void DeleteMoby(void *);
extern void anim_start_immediate();
extern float FastDiffRots(float, float);
extern float FastAddRotations(float, float);
extern float FastSin(float);
extern int PlayMobySound(int, int, char *);

extern float g_spark_explode_param_c __attribute__((sda));
extern float g_spark_explode_param_b __attribute__((sda));
extern float g_spark_explode_param_a __attribute__((sda));
extern int g_spark_explode_color __attribute__((sda));
extern float g_oscillation_speed __attribute__((sda));
extern char *g_moby_l06_table[] __attribute__((sda));

/* a moby's three states: idle, hit, and gone */
/* Updates a one-shot effect object (moby class 2322): it waits, then bursts into sparks and rings when hit, and goes away. */
void spark_burst_on_hit_update(char *moby_in)
{
    Moby *moby = moby_in;
    SparkBurstOnVars *vars;
    float scratch[4];

    vars = moby->pvars;

    switch (moby->state) {
    case 0:
        if (vars->hit_moby != 0)
            moby->flags |= MOBY_MIRRORED;
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (moby_get_hit(moby, 0x4010000, 0) != 0) {
            if (vars->has_exploded == 0)
                moby_set_state(moby, 2, -1);
        }
        moby->hit_slot = MOBY_NO_HIT;
        break;
    case 2:
        part_explode_object_into_pieces(moby, &g_spark_explode_param_a, &g_spark_explode_param_b, &g_spark_explode_param_c,
                          0xFFFF, 0, g_spark_explode_color, 6, 0xFFFF, 0xFF, 0);
        moby_compute_local_point(moby, scratch, 1.0f, 1.0f, 3.0f);
        part_emit_rings(moby);
        DeleteMoby(moby);
        break;
    }
}

/* a moby that has just come alive: it takes its state, its position and the
   level's step, and it is retired when its angle has turned too far */
extern void oscillating_height_update(char *a0);

extern SoundVoices g_sound_state;
extern int snd_is_voice_playing_for_owner(void *, int);
extern void snd_stop_voice(int);

/* a moby that wakes up: it takes the level's step, and it gives its handle
   back when the moby it is attached to is gone */
/* Updates a helper object (moby class 2376) that follows its parent's progress and plays or stops a looping sound as that changes. */
void parent_linked_sound_update(char *moby_in)
{
    Moby *moby = moby_in;
    ParentLinkedSoundVars *vars;
    char *parent_vars;
    char *parent_moby;
    VoicePoolRow *sound_slot;
    int parent_index;
    int sound_handle;
    long long saved_value;

    vars = moby->pvars;
    if (vars == 0)
        return;

    switch (moby->state) {
    case 0:
        vars->base_z = moby->position[2];
        saved_value = *(long long *)(*(char **)((char * *)&g_hero.moby) + 0x38);
        moby->state = 1;
        *(long long *)&moby->light = saved_value;
        *(int *)&vars->last_amount = 0;
        break;
    case 1:
        parent_index = vars->parent_index;
        if (parent_index == -1)
            break;
        parent_moby = g_moby_l06_table[0] + (parent_index << 8);
        if (parent_moby == 0)
            break;
        parent_vars = *(char **)(parent_moby + 0x68);
        moby->position[2] = *(float *)(parent_vars + 0) * vars->height_scale
                               + vars->base_z;
        if (*(float *)(parent_vars + 0) != vars->last_amount) {
            if (*(float *)(parent_vars + 0) == 1.0f || *(float *)(parent_vars + 0) == 0.0f) {
                if (snd_is_voice_playing_for_owner(moby, vars->sound_handle) != 0) {
                    sound_handle = vars->sound_handle;
                    if (sound_handle != -1) {
                        sound_slot = VOICE_ROW(sound_handle);
                        if ((int)sound_slot->voice.moby == (int)moby) {
                            if (sound_slot->voice.state != VOICE_FREE)
                                snd_stop_voice(sound_handle);
                        }
                    }
                    vars->sound_handle = -1;
                }
                PlayMobySound(1, 0, moby);
            } else {
                if (snd_is_voice_playing_for_owner(moby, vars->sound_handle) == 0)
                    vars->sound_handle = PlayMobySound(0, 4, moby);
            }
        } else {
            if (snd_is_voice_playing_for_owner(moby, vars->sound_handle) != 0) {
                sound_handle = vars->sound_handle;
                if (sound_handle != -1) {
                    sound_slot = VOICE_ROW(sound_handle);
                    if ((int)sound_slot->voice.moby == (int)moby) {
                        if (sound_slot->voice.state != VOICE_FREE)
                            snd_stop_voice(sound_handle);
                    }
                }
                vars->sound_handle = -1;
            }
        }
        vars->last_amount = *(float *)(parent_vars + 0);
        break;
    }
}

/* An object with five states, state 0 to 4. The dispatch reads the level's own jump table (five
   words in the level's data at 0x2E1DA0); `cases` only keeps the labels alive. The table's
   entry 3 is the end of the function. */
extern void *D_L06_002E1DA0[];
extern void InitializePathMobyGroup(int);
extern void UpdatePathMobySpacing(char *);
extern int coll_point_inside_region(void *, int);
extern int fast_dec_word_timer(void *);
extern int math_random_int_below(int);
extern char *SpawnExplosion(void *, int, int, int, int, int, int, int, float, float, int, int, int, int);
extern void euler_rotation_basis(void *, void *);
extern void part_l01_spawn_spark_burst(float *, float *, int, int, int, float, float, float);

extern int g_moby_l06_group_count __attribute__((sda));
extern char *D_L06_001B281C_abs[3] __attribute__((sda));
extern unsigned short *g_group_l06_id_lists[];
extern char g_hero_l06_position[];
extern int g_switch_explode_param_a __attribute__((sda));
extern int g_switch_explode_param_b __attribute__((sda));
extern int g_switch_explode_param_c __attribute__((sda));


#define GROUP (*(unsigned char *)((u8 *)s1 + 0x21))
#define FOR_EACH_ID(p) \
    for (p = D_L06_001FB3A0[GROUP]; \
         GROUP != 0xFF && GROUP <= D_L06_001B2838 && p != 0 && \
         ((p != 0 && (short)p[-1] >= 0) || p == D_L06_001FB3A0[GROUP]); \
         p++)

/* Updates a switch-like object (moby classes 2155 and 2157) that controls a group of other mobys, turning them on and off. */
void group_switch_update(char *moby_in)
{
    static void *cases[5] = {&&state_init, &&state_armed, &&state_broken, &&done, &&state_wait_exit};
    Moby *s1 = moby_in;
    GroupSwitchVars *vars;
    unsigned short *member_id;
    char *member;
    VoicePoolRow *sound_slot;
    char *member2;
    unsigned short *member_id2;
    int variant;
    unsigned int state;
    float spray_velocity[4];
    float spray_position[4];

    state = s1->state;
    vars = s1->pvars;
    if (state < 5)
        goto *D_L06_002E1DA0[state];
    goto done;
state_init:
    s1->update_dist = 0xFE;
    InitializePathMobyGroup(s1->group);
    goto done;
state_armed:
    if (vars->stop_region != -1 && coll_point_inside_region(g_hero_l06_position, vars->stop_region) != 0) {
        FOR_EACH_ID(member_id) {
            member = D_L06_001B281C_abs[0] + ((*member_id & 0x7FFF) << 8);
            if (member == 0)
                break;
            *(unsigned char *)(member + 0x31) = 0;
            *(unsigned short *)(member + 0x34) |= 1;
        }
        moby_set_state(s1, 4, -1);
    }
    UpdatePathMobySpacing(s1);
    sound_slot = VOICE_ROW(vars->sound);
    if ((int)sound_slot->voice.moby != (int)s1 || sound_slot->voice.state == VOICE_FREE)
        vars->sound = PlayMobySound(0, 4, s1);
    if (s1->in_view == 0)
        goto done;
    if (fast_dec_word_timer(&vars->delay)) {
        if (s1->flags & MOBY_GLOWS) {
            s1->flags &= ~MOBY_GLOWS;
            vars->delay = vars->delay_length;
        } else {
            s1->flags |= MOBY_GLOWS;
            vars->delay = 5;
        }
    }
    if (moby_get_hit(s1, 0x4010000, 0)) {
        variant = s1->oclass == 0x86B /* moby class 2155 */ ? 2 : 3;
        part_explode_object_into_pieces(s1, &g_switch_explode_param_a, &g_switch_explode_param_b, &g_switch_explode_param_c, 0xFFFF, 1, variant, 0, 0xFFFF,
                          0xFF, 0);
        s1->parts_left = (1 << variant) - 0x8000;
        SpawnExplosion(s1->position, 0, 0x19, 0x14, 0x14, 0x14, 0x14, 1, 1.0f, 20.0f, 1, 0, 0, 0);
        moby_set_state(s1, 2, -1);
        *(int *)&vars->next_speed = 0;
        *(int *)&vars->speed = 0;
        vars->restart_delay = 0xB4;
        s1->collision = 0;
    }
    s1->hit_slot = MOBY_NO_HIT;
    s1->rot[2] = FastAddRotations(s1->rot[2], 3.141593f);
    euler_rotation_basis(s1->rot_rows, s1->rot);
    goto done;
state_wait_exit:
    if (coll_point_inside_region(g_hero_l06_position, vars->stop_region) == 0) {
        FOR_EACH_ID(member_id2) {
            member2 = D_L06_001B281C_abs[0] + ((*member_id2 & 0x7FFF) << 8);
            if (member2 == 0)
                break;
            *(unsigned char *)(member2 + 0x31) = 1;
            *(unsigned short *)(member2 + 0x34) &= 0xFFFE;
        }
        moby_set_state(s1, 1, -1);
    }
    goto done;
state_broken:
    s1->rot[1] = (s1->rot[1] - 0.7853982f) * 0.95f + 0.7853982f;
    euler_rotation_basis(s1->rot_rows, s1->rot);
    s1->position[2] = s1->position[2] - 0.0200000014f;
    if (math_random_int_below(4) == 0 && s1->oclass == 0x86B /* moby class 2155 */) {
        *(VecQuad *)spray_velocity = 0;
        spray_velocity[2] = 0.083333336f;
        moby_compute_local_point(s1, spray_position, -1.5f, 0.0f, 1.0f);
        part_l01_spawn_spark_burst(spray_position, spray_velocity, 1, 0x40F0E0D0, 0, 0.041666668f, 2.0f, 1.02f);
    }
    if (fast_dec_word_timer(&vars->restart_delay)) {
        s1->in_view = 0;
        s1->flags |= MOBY_HIDDEN;
        moby_set_state(s1, 3, -1);
    }
done:
    return;
}
