#include "common.h"
#include "pvars/snapper.h"
#include "pvars/fan.h"
#include "pvars/grulch.h"
#include "pvars/proximity_pickup.h"
#include "structs/moby.h"
#include "structs/hero.h"

extern s32 g_path_l17_table[];

extern void func_2EEAF8(s32);
extern int func_2EEB28(s32);
extern void func_320B58(s32, s32);
extern void func_327E68(s32, s32, s32, s32, f32);
extern s32 func_31B160(s32);
extern f32 func_2EF0B0(s32, s32);

extern s32 g_flash_frame_counter __attribute__((sda));
extern s32 func_2F0108(u32, u32, f32);
extern f32 FastSin(f32);

extern s32 g_moby_l17_pool __attribute__((sda));

extern s32 g_aim_hit_result;
extern s32 func_2DF570(s32, s32, s32, s32, s32);

/* func_L17_003C7C70 is defined in L17_003C7C70-tilt-g8.c. */

/* Slowly pulses the object between two colours (moby class 2363). */
void color_pulse_update(Moby *moby)
{
    f32 t = (f32)(g_flash_frame_counter % 150) * (1.0f / 150.0f);
    f32 ang = (t + t) * 3.1415927f;

    if (ang > 3.1415927f)
        ang = ang - 6.2831855f;
    moby->glow_color = func_2F0108(0x80464646u, 0x80828282u,
                                      (FastSin(ang) + 1.0f) * 0.5f);
}

typedef int TI128 __attribute__((mode(TI)));

/* A 16-byte vector: the engine's helpers take and return these, and the copies between
   them are quadword moves. */
typedef union {
    TI128 q;
    struct {
        f32 x;
        f32 y;
        f32 z;
        f32 w;
    } f;
} Vec4;

extern void matrix_from_basis_rows(void *, void *);
extern void FastVecSub(void *, void *, void *);
extern void transform_vector(void *, void *, void *);
extern f32 math_fabs(f32);

/* Converts the point into the moby's local frame (using the rows at moby+0xC0) and returns 1 if
   it is within limit_x of the moby along local x and within limit_y along local y, else 0.
   Height is ignored. */
s32 coll_is_point_inside_bounds(Moby *moby, TI128 *point, f32 limit_y, f32 limit_x) {
    Vec4 point_copy[1];
    Vec4 to_local[4];
    Vec4 local_offset[1];
    Vec4 offset[1];

    point_copy[0].q = *point;
    matrix_from_basis_rows(to_local, moby->rot_rows);
    FastVecSub(&offset[0].q, &point_copy[0].q, moby->position);
    local_offset[0].q = offset[0].q;
    transform_vector(&local_offset[0].q, &local_offset[0].q, to_local);
    if (math_fabs(local_offset[0].f.x) < limit_x) {
        if (math_fabs(local_offset[0].f.y) < limit_y)
            return 1;
    }
    return 0;
}

extern f32 g_fan_var_value SDATA(D_L17_001B04BC);
extern f32 fast_arc_tan(f32, f32);
extern f32 FastDiffRots(f32, f32);
extern f32 FastCos(f32);
extern f32 ApproachValue(void *, f32, f32);
extern void add_vectors(void *, void *, void *);

/* Blows the player along the direction it faces, like a fan, while the player stands in
   front of it (moby class 2478). */
void fan_l17_update(Moby *moby)
{
    FanVars *vars = moby->pvars;
    TI128 here __attribute__((aligned(16)));
    f32 dir[4] __attribute__((aligned(16)));

    vars->full_speed = g_fan_var_value;
    switch (moby->state) {
    case 0:
        moby->position[2] = moby->position[2] - 0.05f;
        moby->state = 1;
        moby->flags |= 0x41;
        break;
    case 1:
        break;
    case 2:
        if (!(g_hero.motion.pos[2] < moby->position[2])) {
            break;
        }
        if (!(FastDiffRots(moby->rot[2],
                          fast_arc_tan(g_hero.motion.pos[0] - moby->position[0],
                                      g_hero.motion.pos[1] - moby->position[1])) < 1.5707965f)) {
            break;
        }
        if (g_hero.grounded_frames != 0) {
            break;
        }
        moby->state = 3;
        vars->speed = 0;
        /* fall through */
    case 3:
        if (g_hero.grounded_frames != 0) {
            moby->state = 1;
            break;
        }
        here = *(TI128 *)&g_hero.motion;
        if (coll_is_point_inside_bounds(moby, &here, 60.0f, 2.5f)) {
            ApproachValue(&vars->speed, vars->full_speed * (1.0f / 60.0f), vars->full_speed * 0.0011111112544313073f);
        } else {
            ApproachValue(&vars->speed, 0.0f, vars->full_speed * 0.0005555556272156537f);
        }
        dir[0] = FastCos(moby->rot[2]) * vars->speed;
        dir[1] = FastSin(moby->rot[2]) * vars->speed;
        dir[2] = 0;
        add_vectors(&here, g_hero.motion.platform_delta, dir);
        break;
    }
    if (moby->state != 3) {
        if (moby->position[2] <= g_hero.motion.pos[2]) {
            *(TI128 *)dir = *(TI128 *)&g_hero.motion;
            if (coll_is_point_inside_bounds(moby, (TI128 *)dir, vars->limit_y, vars->limit_x)) {
                moby->state = 2;
                return;
            }
        }
        if (moby->state != 3) {
            moby->state = 1;
        }
    }
}

extern u16 *g_group_l17_member_table[];

/* `sda` on an array of unknown size: cc1 emits the one-instruction load, which the assembler
   expands absolute (`lui $r` / `lw $r,%lo($r)`), as retail has it in this -G0 unit; the limit
   word is loaded in a branch delay slot, so there it becomes the `$gp` form. The pool base is
   the word D_L17_001B2C1C declared above as an int, reached here as a pointer under a second
   name. */
extern u8 *D_L17_001B2C1C_base[] __asm__("D_L17_001B2C1C") __attribute__((sda));
extern s32 g_max_l17_group_id[] __attribute__((sda));

/* The object's state record up to the group word and the word stored beside it. */
typedef struct {
    u8 pad[0x43C];
    s32 group;
    s32 mode;
} L17GroupState;

/* Walks the id list of the state's group and sets the state's mode word to 0x57 for every id
   that has an entity, stopping at the first that has none. */
void grulch_activate_group_members(Moby *moby)
{
    L17GroupState *state = moby->pvars;
    u16 *group_ids;
    u8 *entity;

    for (group_ids = g_group_l17_member_table[state->group];
         (state->group & 0xFF) != 0xFF && state->group <= g_max_l17_group_id[0] && group_ids != 0 &&
         ((group_ids != 0 && (s16)group_ids[-1] >= 0) || group_ids == g_group_l17_member_table[state->group]);
         group_ids++) {
        entity = D_L17_001B2C1C_base[0] + ((*group_ids & 0x7FFF) << 8);
        if (entity == 0)
            break;
        state->mode = 0x57;
    }
}

/* Updates the creature's animation and counts up a frame counter. */
void grulch_update_animation(Moby *moby) {
    GrulchVars *vars = (s32)moby->pvars;

    func_320B58(moby, (s32)vars + 0x50);
    func_2EEAF8((int)&vars->bark_delay);
    func_2EEB28((s32)vars + 0x402);
    if (moby->state_time < 0xFFFF) {
        moby->state_time = moby->state_time + 1;
    }
    func_327E68(moby, (s32)vars + 0x350, 1, 1, 2.5f);
}

/* Claims the shared slot at state+0x720 for this object (index into the object array):
   taken when free or when its holder is in state 0xFE/0xFD, then in mode 1 handed to the
   nearest candidate; returns 1 once this object holds it in mode 2. func_L17_003E6F20
   releases it. */
extern float fast_vec_dist(void *, void *);

int ClaimNearestObjectSlot(Moby *object)
{
    char *base = (char *)g_moby_l17_pool;
    int index = ((char *)object - base) >> 8;
    SnapperVars *state = object->pvars;
    int other;
    char *target;
    float *nearest;
    float *best;
    float distance;

    if (object->group == MOBY_NO_GROUP)
        return 1;
    other = *((int *)state->group_leader);
    if (other == -1 || (target = base + (other << 8)) == 0
        || *(u8 *)(target + 0x20) == 0xFE || *(u8 *)(target + 0x20) == 0xFD) {
        *(s32 *)state->group_leader = index;
        *(s32 *)state->group_state = 1;
        nearest = state->nearest;
        *nearest = fast_vec_dist(object->position, state->aim.position);
        return 0;
    }
    if (*((int *)state->group_state) == 1) {
        if (index == other) {
            *(s32 *)state->group_state = 2;
            return 1;
        }
        distance = fast_vec_dist(object->position, state->aim.position);
        best = state->nearest;
        if (distance < *best) {
            *(s32 *)state->group_leader = index;
            *best = distance;
            return 0;
        }
    }
    if (*((int *)state->group_state) == 2 && *((int *)state->group_leader) == index)
        return 1;
    return 0;
}

/* Gives up the shared slot if this object is the one holding it. */
void grulch_release_slot(Moby *moby)
{
    SnapperVars *vars = (s32)moby->pvars;
    s32 *slot = vars->group_leader;

    if (*slot == ((s32)moby - g_moby_l17_pool) >> 8) {
        *slot = -1;
        *(s32 *)((s32)vars->group_state) = 0;
    }
}

/* Picks a random point on the object's path that is more than 3 units away from it. */
s32 grulch_pick_random_path_point(Moby *moby) {
    s32 point_index;
    s32 path = g_path_l17_table[((SnapperVars *)moby->pvars)->path];
    s32 point_count = *(s32 *)path;
    s32 attempts = 0;

    do {
        s32 offset;

        point_index = func_31B160(point_count);
        offset = (point_index << 4) + 0x10;
        if (func_2EF0B0((int)moby->position, path + offset) > 3.0f) {
            return point_index;
        }
    } while (++attempts < 5);
    return point_index;
}

/* Tells whether the way to the target is clear (1 if nothing blocks it). */
s32 grulch_is_target_reachable(Moby *moby) {
    SnapperVars *vars = (s32)moby->pvars;

    if (func_2DF570((int)moby->position, (int)vars->aim.position, 0, moby, 0) == 0)
        return 1;
    return g_aim_hit_result == (s32)vars->aim.moby;
}

/* func_L17_003E8A58 is defined in L17_003E8A58-fighter-g8.c. */

/* func_L17_00417DB0 is in L17_003C7C70-f7-g8.c. */

/* func_L17_0041E208 is defined in L17_0041E208-g8.c. */

/* func_L17_0041EAA8 is defined in L17_003C7C70-g8.c. */

typedef struct { unsigned char pad[0x464]; unsigned char flags[0]; } PickupFlags;
extern PickupFlags g_level_l17_save_state;
extern unsigned char g_moby_nibble_table[], g_grulch_reachable_flag, g_game_flag_table[];
extern int g_current_map_index SDATA(D_001A79F0);
typedef struct { unsigned char pad[0x20]; unsigned char state; unsigned char rest[0xDF]; } Entity;
extern Entity *entity_base_ptr __asm__("D_L17_001B2C1C") __attribute__((sda));
extern Entity *entity_base_gp SDATA(D_L17_001B2C1C);
extern float FastAddRotations(float,float), math_random_float_range(float,float), math_random_angle(void), math_random_signed_float_range(float,float);
extern int math_random_int_below(int);
extern void vec_build_spherical_offset(void *,float,float,float);
extern void *part_spawn_ground_effect(void *,int,unsigned,int,int,void *,float,float,float,int);
extern float vec_distance_xy(void *,void *);
extern void moby_set_flag_bit(void *,int),moby_set_state(void *,int,int),DeleteMoby(void *),value_set_entry_by_index(int,int);
extern int subtitle_request_voice_line(int,int);
/* Spins and sparkles an uncollected pickup; when the player comes within 1.5 units it bumps the
   pickup's saved count and triggers its linked entity, and when inactive it removes itself once
   that entity dies. */
void UpdateProximityPickup(Moby *moby)
{
    ProximityPickupVars *vars=moby->pvars;
    unsigned short id;
    unsigned char *position;
    int pass,sign,count;
    int bits;
    float size,ang,speed,scale;
    float vel[4] __attribute__((aligned(16)));
    float pos[4] __attribute__((aligned(16)));
    if (moby->state == 0) {
        id=(u16)moby->uid;
        if(g_level_l17_save_state.flags[(short)id]!=0) goto remove_self;
        {
            bits=g_moby_nibble_table[((short)id>>1)+(g_current_map_index<<10)];
            if(id&1) bits=(bits>>4)&7; else bits=bits&7;
            if (!bits) {
                position=moby->position;
                {
                    moby->rot[2]=FastAddRotations(moby->rot[2],0.087266474f);
                    pass=1;
                    do {
                        size=math_random_float_range(2.0f,5.0f);
                        sign=math_random_int_below(2); if(sign==0)--sign;
                        ang=math_random_angle();
                        speed=math_random_float_range(0.3490659f,1.5358899f);
                        scale=math_random_float_range(0.05f,0.1f);
                        vec_build_spherical_offset(vel,scale,ang,speed);
                        qcopy(pos,position);
                        pos[0]+=math_random_signed_float_range(0.0f,0.15f);
                        pos[1]+=math_random_signed_float_range(0.0f,0.15f);
                        pos[2]+=math_random_signed_float_range(0.0f,0.15f);
                        part_spawn_ground_effect(pos,3,0x208020ff,0,sign,vel,size*0.1f,size,0.006f,0);
                        part_spawn_ground_effect(pos,3,0x20ffffff,1,-sign,vel,size*0.03f,size*0.3f,0.006f,0);
                    } while(--pass>=0);
                    if(vec_distance_xy(position,g_hero.motion.pos)<1.5f) {
                        unsigned short pickupId;
                        unsigned char *counter;
                        g_grulch_reachable_flag=1;
                        pickupId=(u16)moby->uid;
                        if(pickupId&1) {
                            counter=(((short)pickupId>>1)+(g_current_map_index<<10))+g_moby_nibble_table;
                            if(((*counter>>4)&7)!=7)*counter+=16;
                        } else {
                            counter=(((short)pickupId>>1)+(g_current_map_index<<10))+g_moby_nibble_table;
                            if((*counter&7)!=7)++*counter;
                        }
                        if(vars->target_index!=-1) {
                            ((unsigned short *)moby)[0x1a]|=1;
                            moby->in_view=0;
                            moby_set_flag_bit(&entity_base_ptr[vars->target_index],1);
                            moby_set_state(moby,1,-1);
                        } else goto remove_self;
                    }
                    return;
                }
            }
        }
remove_self:
        DeleteMoby(moby);
        return;
    }
    if(vars->target_index!=-1) {
        int state;
        state=entity_base_gp[vars->target_index].state;
        if (state != 0xfe) {
            if(state!=0xfd)return;
        }
    }
    {
        value_set_entry_by_index(0x1292,0x78);
        count=g_game_flag_table[0x86]?1:2;
        if(g_game_flag_table[0x89])--count;
        if(count>0)subtitle_request_voice_line(0xa0f,0x66);else subtitle_request_voice_line(0xa10,0x67);
        DeleteMoby(moby);
    }
}

/* func_L17_0041F180 is defined in L17_collision.c. */

/* func_L17_0041F478 is defined in L17_003C7C70-link.c. */

/* func_L17_00420758 is defined in L17_collision.c. */

/* func_L17_00420A50 is defined in L17_00420A50-g8.c. */

/* func_L17_00420E08 is defined in L17_003C7C70-g8.c. */
