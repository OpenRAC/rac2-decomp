#include "common.h"
#include "structs/weapon_row.h"
#include "structs/moby.h"
#include "structs/vector.h"
#include "game/moby.h"
#include "game/render.h"
#include "game/ui.h"
#include "structs/vendor.h"

/* Partial layouts measured from the resource and pose accesses. */
typedef struct { Vec4 rotation, position, alternate_rotation, alternate_position; } PreviewPose;
extern VendorState g_level_vendor_state;
extern PreviewPose g_preview_pose_table[];
extern unsigned char g_language_settings[] __attribute__((sda));
extern int menu_try_start_toc_entry(int, int);

/* Once the selected preview resource is loaded: binds it to the preview object and sets its pose. */
void BindVendorPreviewModel(void) {
    Moby *object;
    int selection;
    if (g_level_vendor_state.mode == 0) {
        if (!menu_try_start_toc_entry(g_level_vendor_state.rows.items[g_level_vendor_state.file_row].oclass, g_level_vendor_state.file)) return;
        object = g_level_vendor_state.models;
        g_level_vendor_state.file_wanted = 0;
        g_level_vendor_state.models_ready = 1;
        moby_init_instance(object, g_level_vendor_state.rows.items[g_level_vendor_state.file_row].oclass);
        if (!object->pclass) {
            g_level_vendor_state.file_wanted = 0;
            g_level_vendor_state.models_ready = 0;
            return;
        }
        gfx_pack_render_command_fields(object, 0x202020, 14, 14, 0);
        object->draw_dist = 64;
        object->flags = 0x2010;
        object->in_view = 1;
        object->update_dist = 0;
        object->alpha = 0;
        object->state = 0;
        if (object->pclass->seq_count > 1) {
            object->seq = 1;
            object->next_seq = 1;
            update_moby_animation_state(object);
        }
        selection = g_level_vendor_state.rows.items[g_level_vendor_state.file_row].item;
        if (!g_weapon_l00_table[g_item_slot_to_record[selection]].level) {
            g_level_vendor_state.model_scale = g_preview_pose_table[selection].position.f[3];
            *(VecQuad *)g_level_vendor_state.model_pos = (VecQuad)g_preview_pose_table[selection].position.q;
            *(VecQuad *)object->rot = (VecQuad)g_preview_pose_table[selection].rotation.q;
        } else {
            g_level_vendor_state.model_scale = g_preview_pose_table[selection].alternate_position.f[3];
            *(VecQuad *)g_level_vendor_state.model_pos = (VecQuad)g_preview_pose_table[selection].alternate_position.q;
            *(VecQuad *)object->rot = (VecQuad)g_preview_pose_table[selection].alternate_rotation.q;
        }

    } else {
        if (g_level_vendor_state.mode != 1) return;
        if (!menu_try_start_toc_entry(g_level_vendor_state.rows.mods[g_level_vendor_state.file_row].oclass, g_level_vendor_state.file)) return;
        object = g_level_vendor_state.models;
        g_level_vendor_state.file_wanted = 0;
        g_level_vendor_state.models_ready = 1;
        moby_init_instance(object, g_level_vendor_state.rows.mods[g_level_vendor_state.file_row].oclass);
        if (!object->pclass) {
            g_level_vendor_state.file_wanted = 0;
            g_level_vendor_state.models_ready = 0;
            return;
        }
        gfx_pack_render_command_fields(object, 0x202020, 14, 14, 0);
        object->draw_dist = 64;
        object->flags = 0x2010;
        object->in_view = 1;
        object->update_dist = 0;
        object->alpha = 0;
        object->state = 0;
        if (object->pclass->seq_count > 1) {
            object->seq = 1;
            object->next_seq = 1;
            update_moby_animation_state(object);
        }
        selection = g_level_vendor_state.rows.mods[g_level_vendor_state.file_row].item;
        if (!g_weapon_l00_table[g_item_slot_to_record[selection]].level) {
            g_level_vendor_state.model_scale = g_preview_pose_table[selection].position.f[3];
            *(VecQuad *)g_level_vendor_state.model_pos = (VecQuad)g_preview_pose_table[selection].position.q;
            *(VecQuad *)object->rot = (VecQuad)g_preview_pose_table[selection].rotation.q;
        } else {
            g_level_vendor_state.model_scale = g_preview_pose_table[selection].alternate_position.f[3];
            *(VecQuad *)g_level_vendor_state.model_pos = (VecQuad)g_preview_pose_table[selection].alternate_position.q;
            *(VecQuad *)object->rot = (VecQuad)g_preview_pose_table[selection].alternate_rotation.q;
        }

    }
    if (g_language_settings[1]) g_level_vendor_state.model_pos[2] -= 0.55f;
    g_level_vendor_state.unk_09C = 1;
    refresh_moby_spatial_bounds(object);
    if (g_level_vendor_state.buy_step == 0 && g_level_vendor_state.file_row == g_level_vendor_state.selected)
    g_level_vendor_state.change_step = 0;
}
