#include "common.h"
#include "units.h"
#include "structs/moby.h"
#include "structs/voice.h"
#include "vector_math.h"
#include "structs/impact.h"
#include "game/audio.h"
#include "game/gameplay.h"
#include "game/hero.h"


/* -G8 unit: the moby table's base is read through $gp in the first two group walks. */
typedef struct JobaGroupMoby {
    char pad00[0x10];
    float position[4];     /* 0x10 */
    unsigned char state;   /* 0x20 */
    char pad21[3];
    char *classData;       /* 0x24 */
    char pad28[0xC];
    unsigned short flags;  /* 0x34 */
    char pad36[0x32];
    int *vars;             /* 0x68 */
    char pad6C[0x29];
    unsigned char active;  /* 0x95 */
    unsigned short timer;  /* 0x96 */
    int update;            /* 0x98 */
    char pad9C[0xC];
    unsigned char slot;    /* 0xA8 */
    char padA9;
    short type;            /* 0xAA */
    char padAC[4];
    unsigned char index;   /* 0xB0 */
    char padB1[0xF];
    float target[4];       /* 0xC0 */
} JobaGroupMoby;

extern Moby *g_moby_pool_start_l11 MACRO_ADDR;
extern short *g_moby_group_lists_l11[];
extern int g_current_map_index;
extern unsigned char g_moby_group_flags[];
extern float *moby_get_target_info(void *moby);
extern char *moby_get_hit(void *moby, int mask, int arg);
extern void part_spawn_masked_debris(void *moby, int a1, void *vec, float f12, float f13, float f14, float f15, int a3);
extern void part_spawn_explosion_with_sparks(void *moby, void *position, int a2, float f12, float f13);
extern void DeleteMoby(void *moby);

#define GROUP_MEMBER(entry) ((JobaGroupMoby *)&D_L11_001B359C[(entry) & 0x7FFF])

#define HIDE_MEMBER(m) { (m)->flags = ((m)->flags & 0xEFFF) | 0x43; (m)->update = 0; }

/* The class-data read sits between the two flag writes, which stay separate halfword stores. */
#define ACTIVATE_MEMBER(m)                         \
    (m)->flags = ((m)->flags & 0xFFBE) | 0x1000;   \
    {                                              \
        int update = *(int *)((m)->classData + 0x10); \
        (m)->flags &= 0xFFFD;                      \
        (m)->update = update;                      \
    }

#define HIDE_GROUP(n, type1, type2, type3)                                        \
    {                                                                             \
        short *entries, *list;                                                    \
        if (data[n] == 255 || (entries = D_L11_001FC420[data[n]]) == 0) goto done; \
        list = entries;                                                           \
        do {                                                                      \
            JobaGroupMoby *m = GROUP_MEMBER(*list);                               \
            if ((signed char)m->state >= 0) {                                     \
                if (m->type == type1) { HIDE_MEMBER(m); }                         \
                else if (m->type == type2) { HIDE_MEMBER(m); }                    \
                else if (m->type == type3) { HIDE_MEMBER(m); }                    \
            }                                                                     \
        } while (*list++ >= 0);                                                   \
    }

/* A live member: the query's result is read before the member is tested. */
#define MEMBER_ALIVE(m) ((m) && (m)->state != MOBY_FREE && (m)->state != MOBY_DELETED && health > 0.0f)

/* Plays the group controller's destruction: throws debris along the given vector, spawns an
   explosion with sparks at its position and marks the moby as spawned. */
static __inline__ void FinishGroupMoby(float *debris_velocity, JobaGroupMoby *self) {
    part_spawn_masked_debris(self, 255, debris_velocity, 3.0f, 6.0f, 3.0f, 6.0f, 255);
    part_spawn_explosion_with_sparks(self, self->position, -1, 1.0f, 13.0f);
    DeleteMoby(self);
}

/* Parent moby in vars[0], two member groups in vars[1] and vars[2], sound handle in vars[5]. */
/* Updates a group controller: when the hero is near, it wakes up its tribesmen and saur-beasts, plays its sound, and fades out when hit. */
void UpdateMobyGroupTrigger(JobaGroupMoby *self) {
    float vec[4];
    int *data = self->vars;
    Moby *parent = &g_moby_pool_start_l11[data[0]];
    short *list;
    Impact *event;
    float health;

    if (self->state == 0) {
        self->state = 1;
        self->flags |= 0x800;
        parent->flags |= 0x41;
        HIDE_GROUP(1, MOBY_CLASS_JOBA_TRIBESMAN, 0xCF6 /* moby class 3318 */, MOBY_CLASS_JOBIAN_SAUR_BEAST)
        HIDE_GROUP(2, MOBY_CLASS_JOBIAN_SAUR_BEAST, 0xCF6 /* moby class 3318 */, MOBY_CLASS_JOBA_TRIBESMAN)
    }
    if (self->state == 1) {
        if (hero_is_current_selected_id((JobaGroupMoby *)parent) || flag_is_third_pending_set((JobaGroupMoby *)parent) ||
            (g_moby_group_flags[self->index + (g_current_map_index << 4)] & 0x80)) {
            self->timer = 0;
            self->state = 2;
            PlayMobySound(1, 0, self);
            {
                VoicePoolRow *record = VOICE_ROW(data[5]);
                if ((JobaGroupMoby *)record->voice.moby != self || record->voice.state == VOICE_FREE) {
                    data[5] = PlayMobySound(2, 4, self);
                }
            }
            {
                short *entries;
                if (data[1] == 255 || (entries = g_moby_group_lists_l11[data[1]]) == 0) return;
                list = entries;
                do {
                    JobaGroupMoby *m = GROUP_MEMBER(*list);
                    health = *moby_get_target_info(m);
                    if (MEMBER_ALIVE(m) && m->type == MOBY_CLASS_JOBA_TRIBESMAN) { m->active = 1; ACTIVATE_MEMBER(m); }
                    else if (MEMBER_ALIVE(m) && m->type == 0xCF6 /* moby class 3318 */) { m->active = 1; ACTIVATE_MEMBER(m); }
                    else if (MEMBER_ALIVE(m) && m->type == MOBY_CLASS_JOBIAN_SAUR_BEAST) { m->active = 1; ACTIVATE_MEMBER(m); }
                } while (*list++ >= 0);
            }
            {
                short *entries;
                if (data[2] == 255 || (entries = g_moby_group_lists_l11[data[2]]) == 0) goto done;
                list = entries;
                do {
                    JobaGroupMoby *m = GROUP_MEMBER(*list);
                    if ((signed char)m->state >= 0) {
                        if (m->type == MOBY_CLASS_JOBIAN_SAUR_BEAST) { m->active = 1; ACTIVATE_MEMBER(m); }
                        else if (m->type == 0xCF6 /* moby class 3318 */) { m->active = 1; ACTIVATE_MEMBER(m); }
                        else if (m->type == MOBY_CLASS_JOBA_TRIBESMAN) { m->active = 1; ACTIVATE_MEMBER(m); }
                    }
                } while (*list++ >= 0);
            }
        }
        event = moby_get_hit(self, 0x10000, 0);
        if (event) {
            vec_scale_to_length(vec, self->target, PER_SEC(25));
            if ((*(JobaGroupMoby **)(&event->source))->type == 0xDD9 /* moby class 3545 */) {
                short *entries, *list;
                PlayMobySound(0, 0, self);
                self->timer = 0;
                self->slot = 255;
                /* Each exit writes its calls out: jump2 shares only the last call between them. */
                if (data[1] == 255) { FinishGroupMoby(vec, self); return; }
                entries = g_moby_group_lists_l11[data[1]];
                if (entries == 0) { FinishGroupMoby(vec, self); return; }
                list = entries;
                do {
                    JobaGroupMoby *m = GROUP_MEMBER(*list);
                    if ((signed char)m->state >= 0) {
                        if (m->type == MOBY_CLASS_JOBA_TRIBESMAN) { ACTIVATE_MEMBER(m); m->active = 1; }
                        else if (m->type == 0xCF6 /* moby class 3318 */) { ACTIVATE_MEMBER(m); m->active = 1; }
                        else if (m->type == MOBY_CLASS_JOBIAN_SAUR_BEAST) { ACTIVATE_MEMBER(m); m->active = 1; }
                    }
                } while (*list++ >= 0);
                if (data[2] == 255) { FinishGroupMoby(vec, self); return; }
                entries = g_moby_group_lists_l11[data[2]];
                if (entries == 0) { FinishGroupMoby(vec, self); return; }
                list = entries;
                do {
                    JobaGroupMoby *m = GROUP_MEMBER(*list);
                    if ((signed char)m->state >= 0) {
                        if (m->type == MOBY_CLASS_JOBIAN_SAUR_BEAST) { ACTIVATE_MEMBER(m); m->active = 1; }
                        else if (m->type == 0xCF6 /* moby class 3318 */) { ACTIVATE_MEMBER(m); m->active = 1; }
                        else if (m->type == MOBY_CLASS_JOBA_TRIBESMAN) { ACTIVATE_MEMBER(m); m->active = 1; }
                    }
                } while (*list++ >= 0);
                part_spawn_explosion_with_sparks(self, self->position, -1, 1.0f, 13.0f);
                part_spawn_masked_debris(self, 255, vec, 3.0f, 6.0f, 3.0f, 6.0f, 255);
                DeleteMoby(self);
                return;
            }
            self->slot = 255;
        }
        self->slot = 255;
    }
    if (self->state == 2) {
        self->position[2] += 0.15f;
        if (++self->timer > 60) {
            if (data[5] != -1) {
                VoicePoolRow *record = VOICE_ROW(data[5]);
                if ((JobaGroupMoby *)record->voice.moby == self && record->voice.state) {
                    snd_stop_voice(data[5]);
                }
            }
            data[5] = -1;
            self->state = 3;
            self->update = 0;
            self->flags = (self->flags | 0x41) & 0xEFFF;
        }
    }
done:
    return;
}
