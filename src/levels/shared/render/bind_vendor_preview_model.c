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
extern VendorState g_vendor_menu_state_l00;
extern PreviewPose g_preview_pose_table[];
extern unsigned char g_language_settings[] __attribute__((sda));
extern int menu_try_start_toc_entry(int, int);

/* Once the selected preview resource is loaded: binds it to the preview object and sets its pose. */
void BindVendorPreviewModel(void) {
    Moby *object;
    int selection;
    if (g_vendor_menu_state_l00.mode == 0) {
        if (!menu_try_start_toc_entry(g_vendor_menu_state_l00.rows.items[g_vendor_menu_state_l00.file_row].oclass, g_vendor_menu_state_l00.file)) return;
        object = g_vendor_menu_state_l00.models;
        g_vendor_menu_state_l00.file_wanted = 0;
        g_vendor_menu_state_l00.models_ready = 1;
        moby_init_instance(object, g_vendor_menu_state_l00.rows.items[g_vendor_menu_state_l00.file_row].oclass);
        if (!object->pclass) {
            g_vendor_menu_state_l00.file_wanted = 0;
            g_vendor_menu_state_l00.models_ready = 0;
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
        selection = g_vendor_menu_state_l00.rows.items[g_vendor_menu_state_l00.file_row].item;
        if (!g_weapon_table_l00[g_item_slot_to_record[selection]].level) {
            g_vendor_menu_state_l00.model_scale = g_preview_pose_table[selection].position.f[3];
            *(VecQuad *)g_vendor_menu_state_l00.model_pos = (VecQuad)g_preview_pose_table[selection].position.q;
            *(VecQuad *)object->rot = (VecQuad)g_preview_pose_table[selection].rotation.q;
        } else {
            g_vendor_menu_state_l00.model_scale = g_preview_pose_table[selection].alternate_position.f[3];
            *(VecQuad *)g_vendor_menu_state_l00.model_pos = (VecQuad)g_preview_pose_table[selection].alternate_position.q;
            *(VecQuad *)object->rot = (VecQuad)g_preview_pose_table[selection].alternate_rotation.q;
        }

    } else {
        if (g_vendor_menu_state_l00.mode != 1) return;
        if (!menu_try_start_toc_entry(g_vendor_menu_state_l00.rows.mods[g_vendor_menu_state_l00.file_row].oclass, g_vendor_menu_state_l00.file)) return;
        object = g_vendor_menu_state_l00.models;
        g_vendor_menu_state_l00.file_wanted = 0;
        g_vendor_menu_state_l00.models_ready = 1;
        moby_init_instance(object, g_vendor_menu_state_l00.rows.mods[g_vendor_menu_state_l00.file_row].oclass);
        if (!object->pclass) {
            g_vendor_menu_state_l00.file_wanted = 0;
            g_vendor_menu_state_l00.models_ready = 0;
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
        selection = g_vendor_menu_state_l00.rows.mods[g_vendor_menu_state_l00.file_row].item;
        if (!g_weapon_table_l00[g_item_slot_to_record[selection]].level) {
            g_vendor_menu_state_l00.model_scale = g_preview_pose_table[selection].position.f[3];
            *(VecQuad *)g_vendor_menu_state_l00.model_pos = (VecQuad)g_preview_pose_table[selection].position.q;
            *(VecQuad *)object->rot = (VecQuad)g_preview_pose_table[selection].rotation.q;
        } else {
            g_vendor_menu_state_l00.model_scale = g_preview_pose_table[selection].alternate_position.f[3];
            *(VecQuad *)g_vendor_menu_state_l00.model_pos = (VecQuad)g_preview_pose_table[selection].alternate_position.q;
            *(VecQuad *)object->rot = (VecQuad)g_preview_pose_table[selection].alternate_rotation.q;
        }

    }
    if (g_language_settings[1]) g_vendor_menu_state_l00.model_pos[2] -= 0.55f;
    g_vendor_menu_state_l00.unk_09C = 1;
    refresh_moby_spatial_bounds(object);
    if (g_vendor_menu_state_l00.buy_step == 0 && g_vendor_menu_state_l00.file_row == g_vendor_menu_state_l00.selected)
    g_vendor_menu_state_l00.change_step = 0;
}
