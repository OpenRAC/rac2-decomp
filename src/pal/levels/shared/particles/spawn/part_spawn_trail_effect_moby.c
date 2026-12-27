/* part_spawn_trail_effect_moby_pal, the PAL copy of part_spawn_trail_effect_moby: the same C with the 270-frame count
   becomes 225. */
#include "common.h"
#include "moby_classes.h"
#include "pvars/projectile3.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/moby.h"


typedef struct SpawnHeader {
    u8 unknown000[0x20];
    u8 mode;
    u8 unknown021[11];
    f32 rate;
    u8 flags, unknown031;
    u16 kind;
} SpawnHeader;


/* Creates a projectile trail moby with the given position, velocity and settings (PAL: 225 frames). */
char *part_spawn_trail_effect_moby_pal(VecQuad *position, VecQuad *velocity, VecQuad *target, unsigned char count_min,
                        unsigned char count_max, unsigned char interval, float damage, float unk_param, float approach_rate) {
    Moby *moby;
    Projectile3Vars *vars;
    Moby *header;

    moby = CreateMoby(MOBY_CLASS_PROJECTILE_2);
    if (moby != 0) {
        qcopy(moby->position, position);
        header = moby;
        header->scale = 0.015f;
        header->draw_dist = 0xFF;
        header->update_dist = 0xFF;
        header->state = 0;
        vars = moby->pvars;
        qcopy(vars, velocity);
        qcopy(vars->trail_points, target);
        vars->life = 0xE1;
        vars->count_min = count_min;
        vars->count_max = count_max;
        vars->interval = interval;
        vars->unk_68 = unk_param;
        vars->damage = damage;
        vars->approach_rate = approach_rate;
        refresh_moby_spatial_bounds(moby);
    }
    return moby;
}
