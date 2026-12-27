#include "common.h"
#include "structs/impact.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/moby.h"
#include "game/render.h"
#include "pvars/spawner3098.h"

extern float moby_update_aim_target_strength_pal(char *, void *);
extern void moby_init_launched_object_pal(char *, char *, int, int, int, float);
extern void anim_start_blended_pal(char *, int, int, int);
extern void SetDeathBits_pal(char *, int, int);
extern void gfx_start_color_fade_pal(char *, char *);
extern void gfx_update_color_fade_pal(char *, char *);

/* One step of an object that can be hit: it takes damage from what touches it, and when its health runs out it switches to its defeated state and plays that animation. */
void destructible_update_pal(Moby *self, char *vars_in)
{
    Spawner3098Vars *vars = vars_in;
    Impact *attacker;
    struct { VecQuad in; float out[4]; } aim;
    float health;
    float hitAmount;

    if (self->state == 4)
        return;
    attacker = moby_get_hit(self, 0xC30000, 0);
    hitAmount = moby_update_aim_target_strength_pal(self, attacker);
    if (0.0f < hitAmount) {
        health = vars->info.health - attacker->damage;
        vars->info.health = health;
        if (0.0f < health) {
            vars->knock.speed = 0.16000001f;
            vars->knock.rise_speed = 0.14000002f;
            aim.in = *(VecQuad *)attacker->push;
            vec_resolve_direction((char *)&aim.in, (char *)aim.out, &vars->knock.speed, &vars->knock.rise_speed);
            moby_init_launched_object_pal(self, vars->knock.velocity, 3, 1, 0, aim.out[0]);
            if (1.0f <= hitAmount) {
                vars->fade.color[0] = 0x78;
                self->state = 3;
                anim_start_blended_pal(self, 2, 0, 0);
            } else {
                vars->fade.color[0] = 0x78;
            }
        } else {
            self->flags &= ~MOBY_IS_TARGET;
            vars->fade.color[0] = 0xFA;
            self->state = 4;
            vars->knock.speed = 0.22000001f;
            vars->knock.rise_speed = 0.14000002f;
            aim.in = *(VecQuad *)attacker->push;
            vec_resolve_direction((char *)&aim.in, (char *)(aim.out + 1), &vars->knock.speed, &vars->knock.rise_speed);
            moby_init_launched_object_pal(self, vars->knock.velocity, 3, 1, 0, aim.out[1]);
            vars->knock.top_anim_time = 5.0f;
            vars->knock.land_anim_time = 10.0f;
            if (self->next_seq != 3)
                anim_start_blended_pal(self, 3, 0, 0);
            SetDeathBits_pal(self, 0, 3);
        }
        gfx_start_color_fade_pal(self, (u8 *)vars + 0x50);
    }
    self->hit_slot = MOBY_NO_HIT;
    gfx_update_color_fade_pal(self, (u8 *)vars + 0x50);
}
