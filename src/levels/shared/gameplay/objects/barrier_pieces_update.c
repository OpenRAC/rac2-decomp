#include "common.h"
#include "structs/impact.h"
#include "units.h"
#include "enums/level.h"
#include "pvars/barrier_pieces.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/math.h"
#include "game/audio.h"
#include "vector_math.h"
#include "game/moby.h"
#include "structs/gameplay/barrier_pieces_update.h"

/* The list counts and heads are ordinary externs: they take $gp in a single-word load
 * and lui/lw elsewhere. The first scan's end is recomputed but the second scan keeps
 * `end` and `active` in locals, which keeps them out of the outer loop's invariants. */
extern int g_barrier_tie_group_count; /* 1a9018: list count */
extern u16 **g_barrier_tie_group_table; /* 1a9014 */
extern int g_barrier_shrub_group_count; /* 1a9020 */
extern u16 **g_barrier_shrub_group_table; /* 1a901c */
extern u8 *g_barrier_tie_matrix_table; /* 1b279c */
extern u8 *g_barrier_tie_table; /* 1b2794 */
extern u8 *g_barrier_shrub_table; /* 1b2678 */
extern s16 g_barrier_tie_class_ids[]; /* 2277c0 */
extern u8 *g_barrier_tie_records MACRO_ADDR; /* gp+37a4 */
extern int g_barrier_seen_class_count __attribute__((sda)); /* gp+1a08 */
extern int g_barrier_seen_classes[]; /* 2557d0 */
extern u8 g_spherical_world_center[] __attribute__((sda)); /* 1b1d90 */
extern u8 *g_barrier_moby_array_base; /* 1b211c */
extern int g_current_map_index;
extern void sway_start(void *),sway_update_decaying(void *),moby_toggle_linked_by_distance(void *);
extern void part_spray_height(void *), part_emit_column(void *,int);
extern void return_zero_any(void *,int);

typedef struct {
    /* 0x00 */ u8 pad_00[0x16];
    /* 0x16 */ u8 unk_16;
    /* 0x17 */ u8 pad_17[0x6];
    /* 0x1D */ u8 unk_1D;
    /* 0x1E */ u8 unk_1E;
} BarrierPiecesUpdateInst;

/* Per-frame update for moby class 3389: finds the nearby group of level pieces, spawns layered copies of it, swaps pieces for solid objects when they are hit, and cleans up at the end. */
void barrier_pieces_update(Moby *obj) {
    BarrierPiecesVars *ctl=obj->pvars;
    float matrix[12] __attribute__((aligned(16)));
    float rotation[4] __attribute__((aligned(16)));
    switch(obj->state) {
        case 0:
        {
            int i,known,layer,nearest,kind;
            u16 *list;
            float best,max,d,scale,offset;
            Moby *created;
            nearest=-1;
            best=9999.0f;
            max=0.0f;
            kind=-1;
            for(i=0;i<g_barrier_tie_group_count;i++) {
                for(list=g_barrier_tie_group_table[i]; list && ((s16)list[-1]>=0 || list==g_barrier_tie_group_table[i]); list++) {
                    int index,type;
                    u8 *entity,*inst;
                    index=*list&0x7fff;
                    entity=g_barrier_tie_matrix_table+index*64;
                    if(!entity) break;
                    inst=g_barrier_tie_records+index*32;
                    type=g_barrier_tie_class_ids[((BarrierPiecesUpdateInst *)inst)->unk_1D];
                    d=vec_distance_xy(entity+0x30,obj->position);
                    if(d<best) {
                        kind=type;
                        best=d;
                        nearest=i;
                    }
                }
            }
            if(nearest==-1 || best>2.0f) {
                DeleteMoby(obj);
                return;
            }
            ctl->nearest=nearest;
            ctl->kind=kind;
            euler_rotation_basis(obj->rot_rows,obj->rot);
            {
                u16 group=ctl->nearest;
                int count=g_barrier_shrub_group_count;
                ctl->group=group;
                if((s16)group>=count) ctl->group=-1;
            }
            for(known=0;known<g_barrier_seen_class_count;known++) if(g_barrier_seen_classes[known]==kind) break;
            if(known==g_barrier_seen_class_count) {
                g_barrier_seen_class_count=known+1;
                g_barrier_seen_classes[known]=kind;
            }
            for(list=g_barrier_tie_group_table[ctl->nearest];list && ((s16)list[-1]>=0 || list==g_barrier_tie_group_table[ctl->nearest]);list++) {
                int index,type;
                u8 *entity,*inst;
                index=*list&0x7fff;
                entity=g_barrier_tie_matrix_table+index*64;
                if(!entity) break;
                inst=g_barrier_tie_records+index*32;
                type=g_barrier_tie_class_ids[((BarrierPiecesUpdateInst *)inst)->unk_1D];
                if(type!=0xca4 && type!=0xca5 && type!=0xca7) {
                    d=fast_vec_dist(entity+0x30,g_spherical_world_center);
                    if(max<d) max=d;
                }
            }
            ctl->piece_count=FloatToInt((max-fast_vec_dist(obj->position,g_spherical_world_center)+4.5f)*0.25f);
            ctl->height=ctl->piece_count*4.0f;
            qcopy_nc(ctl,obj->rot_rows[2]);
            scale=1.0f;
            offset=0.0f;
            for(layer=0;layer<ctl->piece_count;layer++) {
                if(kind==0xc4c) created=CreateMoby(0xdcb);
                else created=CreateMoby(0xdcc);
                if(created) {
                    qcopy(created->position,obj->position);
                    qcopy(created->rot,obj->rot);
                    vec_copy(created->rot_rows, obj->rot_rows);
                    vec_copy(created->rot_rows[1], obj->rot_rows[1]);
                    vec_copy(created->rot_rows[2], obj->rot_rows[2]);
                    vec_add_transformed_point(obj,created->position,0.0f,0.0f,offset);
                    offset+=4.0f;
                    FastVecScale(created->rot_rows,created->rot_rows,scale);
                    FastVecScale(created->rot_rows[1],created->rot_rows[1],scale);
                    created->flags|=MOBY_OWN_MATRIX | MOBY_TAKES_HITS;
                    refresh_moby_spatial_bounds(created);
                    *(u8 **)((u8 *)ctl + (0x18+layer*4))=created;
                }
                scale*=1.08f;
            }
            BuildObjectAttachmentTransforms(obj,ctl->pad_0D0,90,-1,ctl->nearest,ctl->group,7,0);
            ctl->unk_11D=1;
            ctl->hits_left=50.0f;
            obj->update_dist=255;
            obj->state=1;
            break;
        }
        case 1:
        {
            int j,i,index,type,second,first,active;
            u16 *list;
            u8 *entity,*inst;
            Moby *created;
            u8 *scan, *rec;
            Impact *found;
            u8 *end;
            Impact *hit;
            hit=0;
            for(i=0;i<ctl->piece_count;i++) {
                if(!((ControllerPrefix *)ctl)->children[i]) continue;
                found=moby_get_hit(((ControllerPrefix *)ctl)->children[i],0x80000,0);
                if(!found) continue;
                hit=(unsigned char *)found;
                if(ctl->timer || !(hit->damage<ctl->hits_left)) continue;
                for(list=g_barrier_tie_group_table[ctl->nearest];list && ((s16)list[-1]>=0 || list==g_barrier_tie_group_table[ctl->nearest]);list++) {
                    index=*list&0x7fff;
                    entity=g_barrier_tie_matrix_table+index*64;
                    if(!entity) break;
                    inst=g_barrier_tie_records+index*32;
                    type=g_barrier_tie_class_ids[((BarrierPiecesUpdateInst *)inst)->unk_1D];
                    if(type!=0xc4a && type!=0xc4c && type!=0xc4f && type!=0xc50 && type!=0xf5f && type!=0xc55) continue;
                    if(fast_vec_dist(entity+0x30,((ControllerPrefix *)ctl)->children[i]+0x10)>2.0f) continue;
                    first=0xdc2;
                    second=0xdc3;
                    switch(type) {
                        case 0xc4c:
                        first=0xdc4;
                        second=0xdc5;
                        break;
                        case 0xc4f:
                        first=0xdc6;
                        second=0xdc7;
                        break;
                        case 0xc50:
                        second=first=0xdc8;
                        break;
                        case 0xc51:
                        second=first=0xdc9;
                        break;
                        case 0xc55:
                        second=first=0xdca;
                        break;
                        case 0xf5f:
                        second=first=0x1217;
                        break;
                        case 0xf61:
                        second=first=0x1218;
                        break;
                        case 0xf83:
                        second=first=0x1219;
                        break;
                        case 0xf84:
                        second=first=0x121a;
                        break;
                        case 0xf8a:
                        second=first=0x121b;
                        break;
                        case 0xf8b:
                        second=first=0x121c;
                        break;
                        case 0xf9a:
                        second=first=0x121d;
                        break;
                        case 0xf9b:
                        second=first=0x121e;
                        break;
                        case 0xfff:
                        second=first=0x121f;
                        break;
                        case 0x1000:
                        second=first=0x1220;
                        break;
                        case 0xffd:
                        second=first=0x1221;
                        break;
                        case 0xffe:
                        second=first=0x1222;
                        break;
                        case 0xf8d:
                        second=first=0x1223;
                        break;
                    }
                    created=0;
                    if(((ControllerPrefix *)ctl)->converted[i]) {
                        if(*(s16 *)((u8 *)(((ControllerPrefix *)ctl)->converted[i]) + 0xaa)!=second) {
                            created=CreateMoby(second);
                            if(!created) break;
                            DeleteMoby(((ControllerPrefix *)ctl)->converted[i]);
                            rec=ctl;
                            do {
                                if(!*(u8 *)((u8 *)rec + 0x11c) && ((ControllerPrefix *)ctl)->converted[i]==g_barrier_moby_array_base+*(s16 *)((u8 *)rec + 0x118)*256) *(s16 *)((u8 *)rec + 0x118)=((u8 *)created-g_barrier_moby_array_base)>>8;
                                rec+=0x50;
                            } while((int)rec<(int)((u8 *)ctl+0x1c20));
                            ((ControllerPrefix *)ctl)->converted[i]=created;
                        }
                    } else created=CreateMoby(first);
                    if(created) {
                        end=(u8 *)ctl+0x1c20;
                        active=1;
                        for(scan=ctl;(int)scan<(int)end;scan+=0x50) {
                            if(*(u8 *)((u8 *)scan + 0x11c)==active && *(s16 *)((u8 *)scan + 0x118)==index) {
                                *(u8 *)((u8 *)scan + 0x11c)=0;
                                *(s16 *)((u8 *)scan + 0x118)=((u8 *)created-g_barrier_moby_array_base)>>8;
                                break;
                            }
                        }
                        moby_init_child_from_parent(created,((ControllerPrefix *)ctl)->children[i]);
                        ((ControllerPrefix *)ctl)->converted[i]=created;
                        vec_copy(created->rot_rows, (entity));
                        vec_copy(created->rot_rows[1], entity+0x10);
                        vec_copy(created->rot_rows[2], entity+0x20);
                        created->flags|=MOBY_OWN_MATRIX;
                        ((BarrierPiecesUpdateInst *)inst)->unk_1E|=4;
                    }
                    break;
                }
            }
            if(fast_dec_word_timer(&ctl->timer) && hit) {
                ApproachValue(&ctl->hits_left,0.0f,hit->damage);
                if(ctl->hits_left==0.0f) {
                    obj->state=2;
                    break;
                }
                sway_start(obj);
                ctl->timer=40;
            }
            for(j=0;j<ctl->piece_count;j++) *(u8 *)((u8 *)(((ControllerPrefix *)ctl)->children[j]) + 0xa8)=255;
            sway_update_decaying(obj);
            if(ctl->is_moving) {
                qzero_nc(rotation);
                rotation[2]=PER_SEC(DEG(30));
                euler_rotation_basis(matrix,rotation);
                multiply_matrix3x3(obj->rot_rows,obj->rot_rows,matrix);
            }
            moby_toggle_linked_by_distance(obj);
            if(ctl->amplitude!=0.0f || ctl->is_moving) moby_update_attached_transforms(obj,ctl->pad_0D0);
            break;
        }
        case 2:
        {
            int i,j;
            u16 *list;
            u8 *inst;
            snd_start_in_slot(16,0,0);
            part_spray_height(obj);
            part_emit_column(obj,1);
            if(g_current_map_index==LEVEL_DOBBO_ORBIT) SpawnRandomKindAt(obj->position,0);
            else if(g_current_map_index==LEVEL_DAMOSEL_ORBIT) return_zero_any(obj->position,0);
            for(i=0;i<ctl->piece_count;i++) if(((ControllerPrefix *)ctl)->children[i]) DeleteMoby(((ControllerPrefix *)ctl)->children[i]);
            for(j=0;j<ctl->piece_count;j++) if(((ControllerPrefix *)ctl)->converted[j]) DeleteMoby(((ControllerPrefix *)ctl)->converted[j]);
            if(ctl->nearest>=0) {
                for(list=g_barrier_tie_group_table[ctl->nearest];list && ((s16)list[-1]>=0 || list==g_barrier_tie_group_table[ctl->nearest]);list++) {
                    inst=g_barrier_tie_table+(*list&0x7fff)*32;
                    if(!inst)break;
                    ((BarrierPiecesUpdateInst *)inst)->unk_1E|=4;
                }
            }
            if(ctl->group>=0) {
                for(list=g_barrier_shrub_group_table[ctl->group];list && ((s16)list[-1]>=0 || list==g_barrier_shrub_group_table[ctl->group]);list++) {
                    inst=g_barrier_shrub_table+(*list&0x7fff)*32;
                    if(!inst)break;
                    ((BarrierPiecesUpdateInst *)inst)->unk_16|=1;
                }
            }
            obj->state=3;
            break;
        }
    }
}
