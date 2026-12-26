/* func_PAL_L01_003BD328, the PAL copy of func_L01_003B9798: the same C, where 0.00194444449f
   becomes 0.0028000001f; 0.00166666671f becomes 0.0024f; 0.100000009f becomes 0.120000005f. */
#include "common.h"
#include "structs/moby.h"
#include "structs/hero.h"

typedef float Vec[4] __attribute__((aligned(16)));
typedef struct { char pad[0x80]; Vec position; } PlayerView;
typedef struct {
    char pad0[0x20];
    char body[0x3C];
    int flags;
    Vec home;
    char pad70[0x10];
    int down;
    int timer;
    int sound;
    float travel;
    int startDown;
    float upperZ;
    float lowerZ;
    int active;
    float speed;
    int contact;
} Lift;
typedef struct { char pad[0x74]; unsigned char active; char pad75[0x13]; void *owner; char pad8c[0x70-0x8c+0x70]; } SoundSlot;
extern struct { char pad[0x70]; } g_sound_state[];
extern unsigned char g_moby_group_flags[], g_moby_nibble_table[];
extern int g_current_map_index __attribute__((sda));
typedef struct { char pad[0x464]; unsigned char locked[1]; } Entry;
extern Entry g_level_save_state_backup;
extern int hero_is_current_selected_id(void *);
extern float math_fabs(float);
extern void FastVecSub(void *, void *, void *);
extern float fast_vec_dist(void *, void *);
extern void moby_set_state(void *, int, int);
extern float math_step_value_toward_target(float *, float *, float, float, float, float);
extern int IsPointInCuboid(void *, int);
extern void mat_combine_and_store(void *, void *, void *, void *);
extern s32 flag_set_first_pending(void *);
extern int snd_is_voice_playing_for_owner(void *, int);
extern void snd_stop_voice(int);
extern int PlayMobySound(int, int, void *);

#define Z(o) (*(float *)((o) + 0x18))
#define W(o) (*(unsigned short *)((o) + 0xB2))
#define SLOT(id) ((SoundSlot *)&D_00188660[id])

void lift_platform_update_pal(Moby *obj)
{
    Vec old, oldRot, delta;
    Lift *s = obj->pvars;
    int id;
    unsigned char *p;
    int w;
    int v, v2;
    unsigned char *q;
    int w2;
    unsigned int u;

    qcopy(old, ((Moby *)obj)->position);
    qcopy(oldRot, ((Moby *)obj)->rot);
    switch (obj->state) {
    case 0:
        s->active = 0;
        s->flags |= 1;
        qcopy(s->home, ((Moby *)obj)->position);
        obj->state = 1;
        if (s->startDown == 0) {
            s->upperZ = s->home[2];
            s->lowerZ = s->travel;
            s->down = 0;
        } else {
            s->down = 1;
            s->upperZ = s->travel;
            s->lowerZ = s->home[2];
        }
        s->timer = 0;
        s->sound = -1;
        break;
    case 1:
        if (hero_is_current_selected_id(obj)) {
            s->active = 1;
            w = W(((unsigned char *)obj));
            if (w & 1) {
                p = &g_moby_nibble_table[((short)w >> 1) + (g_current_map_index << 10)];
                u = *p;
                if (((u >> 4) & 7) != 7) {
                    *p = u + 0x10;
                }
            } else {
                p = &g_moby_nibble_table[((short)w >> 1) + (g_current_map_index << 10)];
                u = *p;
                if ((u & 7) != 7) {
                    *p = u + 1;
                }
            }
            if (s->down == 0) {
                moby_set_state(obj, 3, -1);
                if (!snd_is_voice_playing_for_owner(obj, s->sound)) {
                    s->sound = PlayMobySound(0, 4, obj);
                }
            } else {
                moby_set_state(obj, 2, -1);
                if (!snd_is_voice_playing_for_owner(obj, s->sound)) {
                    s->sound = PlayMobySound(0, 4, obj);
                }
            }
        }
        if (math_fabs(Z(((unsigned char *)obj)) - ((PlayerView *)&g_hero)->position[2]) > 3.0f && s->down == 0 && Z(((unsigned char *)obj)) > ((PlayerView *)&g_hero)->position[2]) {
            if (s->active != 1 && !(g_moby_group_flags[obj->mission + (g_current_map_index << 4)] & 0x80)) {
                w2 = W(((unsigned char *)obj));
                if (g_level_save_state_backup.locked[(short)w2] == 0) {
                    v = g_moby_nibble_table[((short)w2 >> 1) + (g_current_map_index << 10)];
                    if (w2 & 1) {
                        if (((v >> 4) & 7) != 0) goto play;
                        goto second;
                    }
                    if ((v & 7) == 0) goto second;
                }
            }
play:
            if (!snd_is_voice_playing_for_owner(obj, s->sound)) {
                s->sound = PlayMobySound(0, 4, obj);
            }
            moby_set_state(obj, 3, -1);
            break;
        }
second:
        if (math_fabs(Z(((unsigned char *)obj)) - ((PlayerView *)&g_hero)->position[2]) > 3.0f && s->down == 1 && ((PlayerView *)&g_hero)->position[2] > Z(((unsigned char *)obj))) {
            if (s->active != 1 && !(g_moby_group_flags[obj->mission + (g_current_map_index << 4)] & 0x80)) {
                w2 = W(((unsigned char *)obj));
                if (g_level_save_state_backup.locked[(short)w2] == 0) {
                    v2 = g_moby_nibble_table[((short)w2 >> 1) + (g_current_map_index << 10)];
                    if (w2 & 1) {
                        if (((v2 >> 4) & 7) != 0) goto play2;
                        break;
                    }
                    if ((v2 & 7) == 0) break;
                }
            }
play2:
            if (!snd_is_voice_playing_for_owner(obj, s->sound)) {
                s->sound = PlayMobySound(0, 4, obj);
            }
            moby_set_state(obj, 2, -1);
        }
        break;
    case 2:
        qcopy(delta, ((Moby *)obj)->position);
        delta[2] = s->upperZ;
        if (fast_vec_dist(((Moby *)obj)->position, delta) > 0.04f) {
            math_step_value_toward_target((float *)&obj->position[2], (float *)&s->speed, delta[2], 0.0028000001f, 0.0024f, 0.120000005f);
            s->timer++;
        } else if (!hero_is_current_selected_id(obj)) {
            id = s->sound;
            s->down = 0;
            if (id != -1 && SLOT(id)->owner == obj && SLOT(id)->active) {
                snd_stop_voice(id);
            }
            s->sound = -1;
            moby_set_state(obj, 1, -1);
            qcopy(((Moby *)obj)->position, delta);
            s->timer = 0;
        } else {
            id = s->sound;
            if (id != -1 && SLOT(id)->owner == obj && SLOT(id)->active) {
                snd_stop_voice(id);
            }
            s->sound = -1;
        }
        break;
    case 3:
        flag_set_first_pending(obj);
        if (s->lowerZ < Z(((unsigned char *)obj))) {
            if (Z(((unsigned char *)obj)) - ((PlayerView *)&g_hero)->position[2] < 2.8f && Z(((unsigned char *)obj)) > ((PlayerView *)&g_hero)->position[2]) {
                if (IsPointInCuboid(&g_hero.motion, s->contact) == 0) {
                    math_step_value_toward_target((float *)&obj->position[2], (float *)&s->speed, s->lowerZ, 0.0028000001f, 0.0024f, 0.120000005f);
                    s->timer++;
                }
            } else {
                math_step_value_toward_target((float *)&obj->position[2], (float *)&s->speed, s->lowerZ, 0.0028000001f, 0.0024f, 0.120000005f);
                s->timer++;
            }
        } else if (!hero_is_current_selected_id(obj) && Z(((unsigned char *)obj)) <= s->lowerZ) {
            id = s->sound;
            s->down = 1;
            if (id != -1 && SLOT(id)->owner == obj && SLOT(id)->active) {
                snd_stop_voice(id);
            }
            s->sound = -1;
            moby_set_state(obj, 1, -1);
            s->timer = 0;
        } else {
            id = s->sound;
            if (id != -1 && SLOT(id)->owner == obj && SLOT(id)->active) {
                snd_stop_voice(id);
            }
            s->sound = -1;
        }
        break;
    }
    FastVecSub(delta, ((Moby *)obj)->position, old);
    mat_combine_and_store(s->body, delta, oldRot, ((Moby *)obj)->rot);
}
