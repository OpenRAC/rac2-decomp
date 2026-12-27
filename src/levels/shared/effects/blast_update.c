#include "common.h"
#include "pvars/blast_shell.h"
#include "structs/blast_effect.h"
#include "structs/moby_blocks.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/vector.h"
#include "structs/hit_info.h"
#include "enums/item_id.h"
#include "vector_math.h"
#include "game/gameplay.h"
#include "game/collision.h"
#include "game/math.h"
#include "game/particles.h"
#include "game/save.h"
#include "structs/camera.h"
#include "game/moby.h"
#include "game/render.h"

typedef float BlastAlignedVec4[4] __attribute__((aligned(16)));
extern WeaponRow g_weapon_table_l00[] __attribute__((nosda));
extern CameraSystem g_camera_l00;
extern BlastPiece *g_blast_pool_2_l00;
extern int *g_blast_ripple_particles_2_l00[] MACRO_ADDR;
extern float g_blast_scroll_u __attribute__((sda));
extern float g_blast_scroll_v __attribute__((sda));
extern BlastRecord *g_blast_alloc_base MACRO_ADDR;
extern Moby *g_nearby_mobys_l00[];
extern void blast_spawn_burst_particles(void *,void *);
extern int coll_process_hit(void *, float, int, void *, int);
/* Updates the blast moby (class 3301). At the start it sets up the particle pool and throws a
   burst of particles. Then it hurts nearby enemies as the blast grows, fades out, and removes
   itself when its particles are gone. */
void blast_update_l00(Moby *object)
{
    BlastAlignedVec4 center, query, direction;
    struct { BlastAlignedVec4 point; char pad[8]; unsigned char type, flags; short id; int unused; int active; } hit;
    int allocation;
    int *timer;
    BlastShellVars *data = object->pvars;
    float scale;
    if (object->state && !save_is_record_value(object->oclass,data->entity_slot)) goto destroy;
    vec_transform_or_copy(object->position,object->position);
    switch (object->state) {
    case 0: {
        int i;
        char *mem;
        object->state=1;
        data->scale=0;
        data->timer=20;
        data->growth=2.0f/3.0f;
        data->alpha=127;
        data->flash=111;
        data->entity_slot=AcquireEntitySlot(object,0,&allocation);
        mem=level_get_slot_body(object->oclass,data->entity_slot);
        g_blast_alloc_base=mem;
        g_blast_pool_2_l00=(BlastPiece *)mem_align_up_sixteen((mem+0x50));
        g_blast_ripple_particles_2_l00[0]=(int *)mem_align_up_sixteen((g_blast_pool_2_l00+BLAST_PIECE_COUNT));
        i=0;
        do { g_blast_ripple_particles_2_l00[0][i]=0; i++; } while(i<144);
        for(i=0;i<BLAST_PIECE_COUNT;i++) g_blast_pool_2_l00[i].owner=0;
        g_blast_alloc_base->owner=0;
        qcopy(center,object->position);
        center[2]+=1.0f;
        part_spawn_trail_record(object,20,object->position,data,1.0f/6.0f);
        blast_spawn_burst_particles(object,object->position);
        qcopy(query,center);
        query[3]=2.0f;
        if(fast_bsphere_check(query,100.0f)!=-1) {
            g_camera_l00.shake[0].amplitude=0.45f;
            g_camera_l00.shake[0].frames=40;
            g_camera_l00.shake[0].frames_max=0;
        }
    }
    case 1: {
        int count;
        int i;
        data->flash-=5;
        if(data->flash<0) data->flash=0;
        data->scale+=data->growth;
        timer=&data->timer;
        scale=1.0f-IntToFloat(*timer)/IntToFloat(20);
        scale*=6.0f;
        count=coll_process_hit(object->position, scale+0.001f, 0, object, 0);
        for(i=0;i<count;i++) {
            if((moby_get_target_info(g_nearby_mobys_l00[i]) || (g_nearby_mobys_l00[i]->flags&0x4000)) && g_nearby_mobys_l00[i]!=g_hero.moby && g_nearby_mobys_l00[i]->oclass!=MOBY_CLASS_MINI_NUKE) {
                FastVecSub(direction,g_nearby_mobys_l00[i]->position,object->position);
                vec_scale_to_length(direction,direction,1.0f);
                vec_scale_to_length(&hit,&hit,1.0f);
                make_hit_descriptor(&hit, object, 0x830000, direction, (&g_weapon_table_l00[g_item_slot_to_record[ITEM_GRAVITY_BOMB]])->damage_more[0]);
                vec_copy(hit.point, direction);
                hit.flags=3; hit.type=5; hit.active=1;
                hit.point[3]=HIT_PUSH_MARK;
                hit.id=g_nearby_mobys_l00[i]->oclass;
                QueueMobyImpact(g_nearby_mobys_l00[i],&hit);
                StartAttachedEffect(g_nearby_mobys_l00[i],42,(int)object->parent);
            }
        }
        if(fast_dec_word_timer(timer)) {
            object->state=2;
            data->timer=40;
        }
        break;
    }
    case 2:
        data->scale+=data->growth;
        scale=IntToFloat(data->timer)*0.025f;
        if(fast_dec_word_timer(&data->timer)) {
            if(data->alpha) --data->alpha;
            else { data->alpha=0; object->state=6; }
        } else data->alpha=FloatToInt(IntToFloat(127)*scale);
        break;
    case 6:
        data->scale+=data->growth;
        if(!g_blast_alloc_base->piece_count) {
destroy:
            blast_reset();
            DeleteMoby(object); return;
        }
        break;
    }
    g_blast_scroll_v-=0.04f;
    if(g_blast_scroll_u < -8.0f) g_blast_scroll_u+=8.0f;
    if(g_blast_scroll_v < -8.0f) g_blast_scroll_v+=8.0f;
    effect_update_owner_records(object);
    gfx_register_overlay_draw_callback(blast_run_effect_frame,object);
}
