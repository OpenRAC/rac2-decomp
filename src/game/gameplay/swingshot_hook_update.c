#include "common.h"
#include "pvars/nanotech_ball.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/world_quad.h"
#include "structs/vector.h"

/* One of the three 0xA0-byte effect slots of D_0022AA10, filled by func_00316400. */
typedef struct {
    float offset[4];            /* 0x00 */
    float rotation[4];          /* 0x10 */
    float origin[4];            /* 0x20 */
    float position[4];          /* 0x30 */
    float angle[3];             /* 0x40 */
    float speed[3];             /* 0x4C */
    float amplitude[3];         /* 0x58 */
    float angle2[3];            /* 0x64 */
    float speed2[3];            /* 0x70 */
    float amplitude2[3];        /* 0x7C */
    int fade;                   /* 0x88 */
    void *owner;                /* 0x8C: 0 for a free slot */
    char *object;               /* 0x90 */
    int timer;                  /* 0x94 */
    int duration;               /* 0x98 */
    int expired;                /* 0x9C */
} PoolEffect;

extern PoolEffect g_pool_effect_slots[3];
extern char g_emitter_origin[] MACRO_ADDR;
extern float math_random_float_range(float min, float max);
extern float math_random_signed_float_range(float min, float max);
extern void vec_clear_128(void *vector);
extern char *moby_get_private_value_0(void *object);
extern void gravity_get_dir_at_object(void *object, void *out, int);
extern void FastVecScale(void *out, void *vector, float scale);

extern char *Ffc961fca_FUN_002AD0B0(char *a1);

extern void Ffc961fca_FUN_00283410(char *dst, char *src);

extern void Ffc961fca_FUN_00282CC0(char *dst, char *src, char *tail);

extern void Ffc961fca_FUN_00282CF0(char *dst, char *src, char *tail);

extern void Ffc961fca_FUN_00283698(char *dst, char *src);

extern void Ffc961fca_FUN_00283098(char *dst, char *src, char *tail);

extern void Ffc961fca_FUN_00283738(char *dst, char *src, char *tail);

typedef struct {
    char pad0[0x20];
    unsigned char state;
} Level16VendorMoby;

extern void Fc936841d_FUN_00282CF0(char *local, char *first, char *second);

extern void Fc936841d_FUN_00282CC0(char *target, char *first, char *local);

#ifndef RAC2_T_VEC16_FC936841D
#define RAC2_T_VEC16_FC936841D
#endif



extern int D_L00_002A27F0[];
extern void anim_start_blended(void *, int, int, int);
extern void DeleteMoby(void *);
extern void func_002A10E8(void *);

/* Updates the Swingshot hook. It copies the Swingshot's state into matching animations and removes itself when the Swingshot is gone. */
void swingshot_hook_update(Moby *hook)
{
    static void *cases[8] = {&&c0, &&c1, &&c2, &&c3, &&c4, &&c5, &&c6, &&c7};
    Moby *swingshot;
    unsigned char *hook_vars;
    int state;

    if (hook == 0)
        return;
    hook_vars = hook->pvars;
    if (hook_vars == 0)
        return;
    swingshot = *(unsigned char **)hook_vars;
    if (swingshot == 0 || swingshot->oclass != MOBY_CLASS_SWINGSHOT || swingshot->state == MOBY_FREE ||
        swingshot->state == MOBY_DELETED || *(unsigned char **)(swingshot->pvars + 0x14) != hook)
        goto destroy;
    if ((swingshot->flags & MOBY_HIDDEN) || g_hero.hide_item != 0)
        hook->flags |= MOBY_HIDDEN | MOBY_NO_ANIM;
    else
        hook->flags &= ~(MOBY_HIDDEN | MOBY_NO_ANIM);
    state = hook->state;
    if ((unsigned int)state < 8)
        goto *D_L00_002A27F0[state];
    goto activate_one;
c0:
    if (hook->anim_flags & MOBY_ANIM_ENDED) {
        if (hook->next_seq != 1)
            anim_start_blended(hook, 1, 0, 10);
        hook->state = 1;
        hook->anim_speed = 1.0f;
    }
    goto finish;
c1:
    if ((*(unsigned char **)hook_vars)[0x20] == 2) {
        if (hook->next_seq != 3)
            anim_start_blended(hook, 3, 0, 10);
        hook->state = 3;
        hook->anim_speed = 1.0f;
    } else if ((*(unsigned char **)hook_vars)[0x20] == 8) {
        if (hook->next_seq != 2)
            anim_start_blended(hook, 2, 0, 10);
        hook->state = 2;
        hook->anim_speed = 1.0f;
    }
    goto finish;
c2:
    if (!(hook->anim_flags & MOBY_ANIM_ENDED))
        goto finish;
destroy:
    DeleteMoby(hook);
    return;
c3:
    if (hook->anim_flags & MOBY_ANIM_ENDED) {
        if (hook->next_seq != 4)
            anim_start_blended(hook, 4, 0, 10);
        hook->state = 4;
    }
    goto finish;
c4:
    if ((unsigned int)((*(unsigned char **)hook_vars)[0x20] - 3) < 3) {
        if (hook->next_seq != 5)
            anim_start_blended(hook, 5, 0, 10);
        hook->state = 5;
    }
    goto finish;
c5:
    if (hook->anim_flags & MOBY_ANIM_ENDED)
        hook->anim_speed = 0.0f;
    if ((unsigned int)((*(unsigned char **)hook_vars)[0x20] - 6) < 2) {
        hook->anim_speed = 1.0f;
        if (hook->next_seq != 7)
            anim_start_blended(hook, 7, 0, 10);
        hook->state = 7;
    }
    goto finish;
c7:
    if (!(hook->anim_flags & MOBY_ANIM_ENDED))
        goto finish;
activate_one:
    if (hook->next_seq != 1)
        anim_start_blended(hook, 1, 0, 10);
    hook->state = 1;
c6:
finish:
    func_002A10E8(hook);
}

extern char *g_turret_target_moby __attribute__((sda));
extern float g_tick_time_scale[] __attribute__((sda));
extern void moby_carry_with_surface(Moby *, char *);
extern int cam_moby_update(unsigned char *);
extern int math_random_int_below(int);
extern void moby_set_state(unsigned char *, unsigned char, int);
extern void DeleteMoby(void *);

/* Waits to be hit or set off at random, then fades out and removes itself. */
void moby_fade_out_update(Moby *moby)
{
    if (g_turret_target_moby != 0)
        moby_carry_with_surface((char *)moby, g_turret_target_moby);
    switch (moby->state) {
    case 0:
        if (cam_moby_update(moby) != 0 ||
            (g_tick_time_scale[0] > 0.949999988079071044921875f && math_random_int_below(10) == 0)) {
            moby_set_state(moby, 1, -1);
            moby->flags |= 0x2800;
        }
        break;
    case 1:
        cam_moby_update(moby);
        if (moby->alpha < 2)
            DeleteMoby(moby);
        else
            moby->alpha -= 2;
        break;
    }
}


/* Moves the first object along with the moving surface the second one stands on, so it keeps its place on it. */
void moby_carry_with_surface(Moby *moby, char *surface_moby)
{
    char surface_rotation[64];
    char inverse_rotation[64];
    char record_rotation[64];
    char *surface_record = Ffc961fca_FUN_002AD0B0(surface_moby);

    if (surface_record == 0)
        return;
    Ffc961fca_FUN_00283410(surface_rotation, surface_record);
    Ffc961fca_FUN_00282CC0(moby->position, moby->position, surface_record + 16);
    Ffc961fca_FUN_00282CF0(moby->position, moby->position, surface_moby + 16);
    if ((*(int *)(surface_record + 0x3C) & 2) != 0) {
        Ffc961fca_FUN_00283410(record_rotation, surface_record + 32);
        Ffc961fca_FUN_00283698(inverse_rotation, record_rotation);
        Ffc961fca_FUN_00283098(moby->position, moby->position, inverse_rotation);
        Ffc961fca_FUN_00283098(moby->position, moby->position, surface_moby + 192);
    } else {
        Ffc961fca_FUN_00283098(moby->position, moby->position, surface_rotation);
    }
    Ffc961fca_FUN_00282CC0(moby->position, moby->position, surface_moby + 16);
    Ffc961fca_FUN_00283738(moby->rot_rows, surface_rotation, moby->rot_rows);
}

/* func_00310E98 is in 0030F7B0-update.c. */

/* func_003116E8: per-frame update of ground-attached crates and their stacks, after RAC1's
 * ground_attached_update (OpenRAC/rac1-decomp, GPL-3.0); RAC2 adds class 0x200 and drops iCC.
 * The group==255 path passes the uninitialized member slot, as retail and RAC1 do. */
extern int math_random_int_below(int);
extern void DeleteMoby(void *);
extern void FastVecAdd(void *,void *,void *);
typedef struct SupportMoby SupportMoby;
typedef struct SupportVars SupportVars;
typedef struct { float x, y, z, w; } __attribute__((aligned(16))) SupportVector;
struct SupportMoby {
    char pad0[0x10];
    SupportVector position;
    unsigned char state, group;
    char pad22[0x30-0x22];
    unsigned char update_distance;
    char pad31[5];
    unsigned short occlusion;
    char pad38[0x68-0x38];
    SupportVars *vars;
    char pad6C[0xAA-0x6C];
    short oclass;
    unsigned short model;
    char padAE[2];
    unsigned char mission;
    char padB1[0xE0-0xB1];
    SupportVector offset;
    float rotation[3];
};
struct SupportVars {
    char pad0[0xA0];
    SupportMoby *above, *support;
    int padA8;
    int flags;
    float height;
    char padB4[0xC0-0xB4];
    int route_index;
    unsigned short model;
    short hC6;
    int padC8, iCC;
    SupportVector link_pos, link_rot;
    SupportMoby *standing_on;
    float stack_level;
    int death_count;
};
typedef struct {
    char pad0[0x18];
    SupportMoby *moby;
    char pad1C[0x28-0x1C];
    float point_z;
} SupportHit;
typedef struct { int pad[3], state; } SupportPathEntry;
typedef struct { int count, pad[3]; SupportPathEntry entries[1]; } SupportPath;
extern int g_slot_play_counters[] MACRO_ADDR;
extern char g_collision_hit[];
extern SupportPath *g_path_table[];
extern float FastAddRotations(float,float);
extern int CollLine(void *,void *,int,void *,int);
extern int moby_is_in_special_class_range(void *);
extern char *moby_get_private_value_2(void *);
extern int moby_get_attachment_rotation_angles(void *,void *,void *,void *,void *,void *);
extern int GetFirstMobyInGroup(void *,int,int,int);
extern int GetNextMobyInGroup(void *,void *,int,int);
extern void raise_kernel_trap(void);
extern float fast_vec_dist(void *,void *);
/* Settles a crate or similar moby onto whatever is below it: the ground, another crate of its
   group or a moving surface. With a group it handles every member, restacking them and advancing
   the path of special stacks. */
void GroundAttachedUpdate(SupportMoby *moby) {
    SupportVector probe_top;
    SupportVector probe_bottom;
    SupportVector probe_up;
    SupportVector probe_down;
    SupportMoby *member;
    SupportMoby *other;
    SupportVars *vars;
    SupportVars *below_vars;
    SupportVector *own_position, *member_position, *stacked_position, *support_probe_position;
    SupportPath *route;
    s32 group, old_flags, i, member_flags;
    SupportMoby *below;

    vars = moby->vars;
    group = moby->group;
    vars->flags |= 4;
    if (group == 0xFF) {
        if (moby->oclass == MOBY_CLASS_CRATE && math_random_int_below(2) != 0 && moby->rotation[0] == 0.0f && moby->rotation[1] == 0.0f) {
            moby->rotation[2] = FastAddRotations(moby->rotation[2], 1.5707964897155762f);
        }
        if ((moby->oclass == MOBY_CLASS_NANOTECH_CRATE || moby->oclass == MOBY_CLASS_PURPLE_NANOTECH_CRATE) && moby->mission != 0xFF && g_slot_play_counters[moby->mission] < vars->death_count) {
            DeleteMoby(moby);
            return;
        }
        old_flags = vars->flags;
        vars->model = moby->model;
        vars->height = 1.0f;
        vars->flags = old_flags | 1;
        own_position = &moby->position;
        qcopy_nc(&probe_top, own_position);
        qcopy_nc(&probe_bottom, own_position);
        probe_top.z += 0.5f;
        probe_bottom.z = 0.1f;
        if (CollLine(&probe_top, &probe_bottom, 2, 0, 0) == 0) {
            vars->support = 0;
            return;
        }
        if ((*(SupportHit *)g_collision_hit).moby == 0) {
            moby->position.z = (*(SupportHit *)g_collision_hit).point_z;
            vars->support = 0;
            return;
        }
        if (moby_is_in_special_class_range((*(SupportHit *)g_collision_hit).moby) != 0) return;
        vars->support = 0;
        vars->flags |= 8;
        if (moby_get_private_value_2((*(SupportHit *)g_collision_hit).moby) != 0) {
            if (moby != 0) moby->occlusion = 0x7F80;
            moby_get_attachment_rotation_angles(member, (*(SupportHit *)g_collision_hit).moby, &moby->position, moby->rotation, &vars->link_pos, &vars->link_rot);
            vars->stack_level = 0;
            vars->standing_on = (*(SupportHit *)g_collision_hit).moby;
        }
        return;
    }

    GetFirstMobyInGroup(&moby, group, 0, 0);
    while (moby != 0) {
        vars = moby->vars;
        if (moby_is_in_special_class_range(moby) != 0) {
            if (moby->oclass == MOBY_CLASS_CRATE && math_random_int_below(2) != 0 && moby->rotation[0] == 0.0f && moby->rotation[1] == 0.0f) {
                moby->rotation[2] = FastAddRotations(moby->rotation[2], 1.5707964897155762f);
            }
            if ((moby->oclass == MOBY_CLASS_NANOTECH_CRATE || moby->oclass == MOBY_CLASS_PURPLE_NANOTECH_CRATE) && moby->mission != 0xFF && g_slot_play_counters[moby->mission] < vars->death_count) {
                DeleteMoby(moby);
            } else {
                member_flags = vars->flags;
                vars->model = moby->model;
                vars->height = 1.0f;
                vars->flags = member_flags | 1;
                member_position = &moby->position;
                qcopy_nc(&probe_top, member_position);
                qcopy_nc(&probe_bottom, member_position);
                probe_top.z += 0.5f;
                probe_bottom.z = 0.1f;
                if (CollLine(&probe_top, &probe_bottom, 2, 0, 0) == 0) {
                    vars->support = 0;
                } else {
                    if ((*(SupportHit *)g_collision_hit).moby == 0) {
                        moby->position.z = (*(SupportHit *)g_collision_hit).point_z;
                        vars->support = 0;
                    } else if (moby_is_in_special_class_range((*(SupportHit *)g_collision_hit).moby) == 0 && (u16)((*(SupportHit *)g_collision_hit).moby->oclass - 0x128) >= 2) {
                        vars->support = 0;
                        moby->update_distance = 0xFF;
                        vars->flags |= 8;
                    } else if ((*(SupportHit *)g_collision_hit).moby->vars == 0) {
                        vars->support = 0;
                    } else if ((*(SupportHit *)g_collision_hit).moby->group != moby->group) {
                        vars->support = 0;
                    } else if (moby_is_in_special_class_range((*(SupportHit *)g_collision_hit).moby) != 0) {
                        vars->support = (*(SupportHit *)g_collision_hit).moby;
                        stacked_position = &moby->position;
                        below = (*(SupportHit *)g_collision_hit).moby;
                        qcopy_nc(stacked_position, &below->position);
                        FastVecAdd(stacked_position, stacked_position, &below->offset);
                        vars = (*(SupportHit *)g_collision_hit).moby->vars;
                        if (moby_is_in_special_class_range(moby) != 0) {
                            vars->above = moby;
                        } else {
                            raise_kernel_trap();
                            vars->above = 0;
                        }
                    } else {
                        vars->support = 0;
                        moby->position.z = (*(SupportHit *)g_collision_hit).point_z;
                    }
                }
            }
        }
        GetNextMobyInGroup(&moby, moby, 0, 0);
    }

    GetFirstMobyInGroup(&member, group, 0, 0);
    while (member != 0) {
        vars = member->vars;
        if (moby_is_in_special_class_range(member) != 0 && vars->support == 0) {
            support_probe_position = &member->position;
            qcopy_nc(&probe_up, support_probe_position);
            qcopy_nc(&probe_down, support_probe_position);
            probe_up.z += vars->height * 0.5f;
            probe_down.z = 0.1f;
            if (CollLine(&probe_up, &probe_down, 2, moby, 0) != 0) {
                if ((*(SupportHit *)g_collision_hit).moby != 0 && moby_get_private_value_2((*(SupportHit *)g_collision_hit).moby) != 0) {
                    if (moby != 0) moby->occlusion = 0x7F80;
                    moby_get_attachment_rotation_angles(member, (*(SupportHit *)g_collision_hit).moby, &member->position, member->rotation, &vars->link_pos, &vars->link_rot);
                    vars->stack_level = 0;
                    vars->standing_on = (*(SupportHit *)g_collision_hit).moby;
                    vars->flags |= 8;
                }
            }
            for (moby = member; moby != 0; moby = vars->above) {
                vars = moby->vars;
                if (vars->support != 0) below_vars = vars->support->vars;
                else below_vars = 0;
                if (below_vars != 0) {
                    if (below_vars->standing_on != 0) {
                        moby->update_distance = 0xFF;
                        vars->flags |= 8;
                        qcopy_nc(&vars->link_pos, &below_vars->link_pos);
                        qcopy_nc(&vars->link_rot, &below_vars->link_rot);
                        vars->standing_on = below_vars->standing_on;
                        vars->stack_level = below_vars->stack_level + 1.0f;
                    }
                }
                if ((vars->hC6 != 0 || (moby->oclass == MOBY_CLASS_NANOTECH_CRATE || moby->oclass == MOBY_CLASS_PURPLE_NANOTECH_CRATE)) && vars->above != 0 && vars->route_index != -1) {
                    route = g_path_table[vars->route_index];
                    if (route->count == 0) {
                        vars->route_index = -1;
                    } else {
                        s32 entry_state = route->entries[0].state;
                        if (entry_state == 1 || entry_state == 3) {
                            vars->route_index = -1;
                        } else if (entry_state == 0x111) {
                            vars->route_index = -1;
                        } else if ((u32)(entry_state - 0x11) < 0x100) {
                            if (entry_state - 0x10 >= route->count) {
                                vars->route_index = -1;
                            } else {
                                route->entries[0].state = entry_state + 1;
                            }
                        } else {
                            route->entries[0].state = 0x11;
                            for (i = 0; i < g_path_table[vars->route_index]->count; i++) {
                                g_path_table[vars->route_index]->entries[i].state = 0;
                            }
                        }
                    }
                }
            }
        }
        GetNextMobyInGroup(&member, member, 0, 0);
    }

    GetFirstMobyInGroup(&moby, group, 0, 0);
    while (moby != 0) {
        if (moby_is_in_special_class_range(moby) != 0) {
            GetNextMobyInGroup(&other, moby, 0, 0);
            while (other != 0) {
                if (moby_is_in_special_class_range(other) != 0) {
                    fast_vec_dist(&moby->position, &other->position);
                }
                GetNextMobyInGroup(&other, other, 0, 0);
            }
        }
        GetNextMobyInGroup(&moby, moby, 0, 0);
    }
}

/* func_00311F70 is in 0030F7B0-loot-g8.c. */

/* func_003120C8 is in 0030F7B0-death-g8.c. */


/* func_00312600 is in 0030F7B0-crate-g8.c. */

/* Returns 1 when the object is in state 6. */
int moby_is_state_six(Level16VendorMoby *moby) {
    return moby->state == 6;
}






/* Returns 1 when the object is in state 1. */
int moby_is_state_one(Moby *p) { return (p->state) == 1; }



/* func_00312EB0 is defined in 00312EB0-qcopy.c. */

/* func_00313210 is in 0030F7B0-g16.c. */

extern char g_nanotech_ball_axes[][16];
extern void math_apply_axis_rotation_to_quat(void *, void *, void *, float);
extern void vec_scale_to_length(void *, void *, float);
extern void FastVecAdd(void *, void *, void *);

typedef struct { char pad[0x30]; char *entries[1]; } SolEmitterData;

/* Finds the position of one of the emitter's slots, turned by the emitter's angle and lifted by its height. */
void emitter_get_slot_position(Moby *emitter, float *position, int index)
{
    char offset[16];
    NanotechBallVars *pvars = emitter->pvars;
    char *slot_particle;
    math_apply_axis_rotation_to_quat(offset, g_nanotech_ball_axes[index], (char *)pvars + 0x20, pvars->spin);
    slot_particle = ((SolEmitterData *)pvars)->entries[index];
    if (slot_particle && emitter->state == 2)
        vec_scale_to_length(offset, offset, *(float *)(slot_particle + 0x28));
    FastVecAdd(position, pvars->gravity_offset, offset);
    position[2] += pvars->rise_speed;
}


/* func_00313678 uses the profile in 0030F7B0-qcopy.c. */

/* func_003136D0 is in 0030F7B0-ball-sw-g8.c. */

/* func_003146C0 is in 0030F7B0-ball-g8.c. */


/* func_00314FD0 is in 0030F7B0-throw.c. */


/* func_003158A8 uses the profile in 0030F7B0-spawn.c. */

/* func_003159D0 is defined in 0030F7B0-thrown.c. */

/* func_00315C78 is in 0030F7B0-nearest.c. */


/* func_00316248 is in 0030F7B0-g8.c. */

/* Fills the first free effect slot for owner: random angles, speeds and amplitudes, a timer
 * of duration frames, and the object's position as the start (offset when it has a record). */
void AllocEffectSlot(void *owner, char *target, int duration)
{
    PoolEffect *pool = g_pool_effect_slots;
    int i = 0;
    const char *origin = g_emitter_origin;
    PoolEffect *effect;
    float displacement[4] __attribute__((aligned(16)));
    char *pvars;

    for (; i < 3; i++) {
        effect = &pool[i];
        if (effect->owner != 0)
            continue;

        effect->owner = owner;
        qcopy(effect->origin, origin);
        effect->angle[0] = math_random_float_range(-3.1415927f, 3.1415927f);
        effect->angle[1] = math_random_float_range(-3.1415927f, 3.1415927f);
        effect->angle[2] = math_random_float_range(-3.1415927f, 3.1415927f);
        effect->angle2[0] = math_random_float_range(-3.1415927f, 3.1415927f);
        effect->angle2[1] = math_random_float_range(-3.1415927f, 3.1415927f);
        effect->angle2[2] = math_random_float_range(-3.1415927f, 3.1415927f);
        effect->speed[0] = math_random_signed_float_range(0.001f, 0.005f);
        effect->speed[1] = math_random_signed_float_range(0.001f, 0.005f);
        effect->speed[2] = math_random_signed_float_range(0.001f, 0.005f);
        effect->speed2[0] = math_random_signed_float_range(0.001f, 0.005f);
        effect->speed2[1] = math_random_signed_float_range(0.001f, 0.005f);
        effect->speed2[2] = math_random_signed_float_range(0.001f, 0.005f);
        effect->amplitude[0] = math_random_float_range(3.25f, 4.75f) * 0.5f;
        effect->amplitude[1] = math_random_float_range(3.25f, 4.75f) * 0.5f;
        effect->amplitude[2] = math_random_float_range(3.25f, 4.75f) * 0.5f;
        effect->amplitude2[0] = math_random_float_range(3.25f, 4.75f) * 0.5f;
        effect->amplitude2[1] = math_random_float_range(3.25f, 4.75f) * 0.5f;
        effect->amplitude2[2] = math_random_float_range(3.25f, 4.75f) * 0.5f;
        vec_clear_128(effect->offset);
        vec_clear_128(effect->rotation);
        effect->timer = duration;
        effect->duration = duration;
        effect->fade = 15;
        effect->object = target;
        effect->expired = 0;

        pvars = moby_get_private_value_0(target);
        if (pvars != 0) {
            gravity_get_dir_at_object(target, displacement, 1);
            FastVecScale(displacement, displacement, *(float *)(pvars + 0x10));
            FastVecAdd(effect->position, displacement, target + 16);
        } else {
            char *target_position = target + 16;

            qcopy(effect->position, target_position);
        }
        break;
    }
}

extern float FastAddRotations(float, float);
extern float FastCos(float);
extern float FastSin(float);
extern void lerp_vector(void *, void *, void *, float);
extern float IntToFloat(int);
extern int fast_dec_word_timer(void *);

/* Advances the owner's effect slots. p is set only after the owner test, in the block of the
 * origin copy: there p + 0x20 is not anticipatable, so gcse leaves the last call's own address
 * instead of keeping it in a saved register. */
void UpdateEffectSlots(void *owner)
{
    int i;
    PoolEffect *effect, *slot;
    char *pvars;
    char up_offset[16] __attribute__((aligned(16)));
    float time_left_fraction;
    for (i = 0; i < 3; i++) {
        slot = &g_pool_effect_slots[i];
        if (slot->owner != owner) continue;
        effect = slot;
        qcopy(effect->origin, g_emitter_origin);
        if (effect->timer) {
            effect->angle[0] = FastAddRotations(effect->angle[0], effect->speed[0] * 100.0f);
            effect->angle[1] = FastAddRotations(effect->angle[1], effect->speed[1] * 100.0f);
            effect->angle[2] = FastAddRotations(effect->angle[2], effect->speed[2] * 100.0f);
            effect->angle2[0] = FastAddRotations(effect->angle2[0], effect->speed2[0] * 100.0f);
            effect->angle2[1] = FastAddRotations(effect->angle2[1], effect->speed2[1] * 100.0f);
            effect->angle2[2] = FastAddRotations(effect->angle2[2], effect->speed2[2] * 100.0f);
        } else {
            effect->angle[0] = FastAddRotations(effect->angle[0], effect->speed[0] * 50.0f);
            effect->angle[1] = FastAddRotations(effect->angle[1], effect->speed[1] * 50.0f);
            effect->angle[2] = FastAddRotations(effect->angle[2], effect->speed[2] * 50.0f);
            effect->angle2[0] = FastAddRotations(effect->angle2[0], effect->speed2[0] * 50.0f);
            effect->angle2[1] = FastAddRotations(effect->angle2[1], effect->speed2[1] * 50.0f);
            effect->angle2[2] = FastAddRotations(effect->angle2[2], effect->speed2[2] * 50.0f);
        }
        effect->offset[0] = FastCos(effect->angle[0]) * effect->amplitude[0];
        effect->offset[1] = FastSin(effect->angle[1]) * effect->amplitude[1];
        effect->offset[2] = -FastSin(effect->angle[2]) * effect->amplitude[2];
        effect->rotation[0] = FastCos(effect->angle2[0]) * effect->amplitude2[0];
        effect->rotation[1] = FastSin(effect->angle2[1]) * effect->amplitude2[1];
        effect->rotation[2] = -FastSin(effect->angle2[2]) * effect->amplitude2[2];
        if (effect->object) {
            pvars = moby_get_private_value_0(effect->object);
            if (pvars) {
                gravity_get_dir_at_object(effect->object, up_offset, 1);
                FastVecScale(up_offset, up_offset, *(float *)(pvars + 0x10));
                FastVecAdd(effect->position, up_offset, effect->object + 16);
            } else {
                qcopy(effect->position, effect->object + 16);
            }
            time_left_fraction = IntToFloat(effect->timer);
            time_left_fraction /= IntToFloat(effect->duration);
            lerp_vector(effect->position, effect->origin, effect->position, 1.0f - time_left_fraction);
        }
        if (fast_dec_word_timer(&effect->timer)) {
            if (!effect->expired) effect->expired = 1;
            if (fast_dec_word_timer(&effect->fade)) effect->owner = 0;
        }
    }
}


/* Fills a draw packet with its default corner positions, colors and settings. */
void gfx_init_draw_packet_defaults(WorldQuad *packet)
{
    packet->clamp = 0;
    packet->uv[0][0] = 0.0f;
    packet->uv[0][1] = 0.0f;
    packet->uv[1][0] = 1.0f;
    packet->uv[1][1] = 0.0f;
    packet->uv[2][0] = 0.0f;
    packet->uv[2][1] = 1.0f;
    packet->uv[3][0] = 1.0f;
    packet->uv[3][1] = 1.0f;
    packet->corners[0][2] = -1.0f;
    packet->corners[1][2] = 1.0f;
    packet->corners[2][2] = -1.0f;
    packet->corners[3][2] = 1.0f;
    packet->corners[0][1] = -1.0f;
    packet->corners[2][1] = 1.0f;
    packet->corners[3][1] = 1.0f;
    packet->corners[0][0] = 0.0f;
    packet->corners[1][0] = 0.0f;
    packet->corners[2][0] = 0.0f;
    packet->corners[3][0] = 0.0f;
    packet->corners[0][3] = 1.0f;
    packet->corners[1][3] = 1.0f;
    packet->corners[2][3] = 1.0f;
    packet->tex1 = TEX1_SMOOTH;
    packet->corners[1][1] = -1.0f;
    packet->corners[3][3] = 1.0f;
}

/* func_00316BC8 is defined in 00316BC8-qcopy.c. */

/* Adds one more point to the end of a curve by continuing the direction of the last two points. */
void gfx_extrapolate_curve_end(Vec4f *points, int count)
{
    char step[16];

    Fc936841d_FUN_00282CF0(step, (char *)&points[count - 2], (char *)&points[count - 3]);
    Fc936841d_FUN_00282CC0((char *)&points[count - 1], (char *)&points[count - 2], step);
}
