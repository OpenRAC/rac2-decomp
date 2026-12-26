/* PrepareVendorSelectionPreview_pal, the PAL copy of PrepareVendorSelectionPreview (src/game/gameplay/prepare_vendor_selection_preview.c): the same C,
 * where text 0x3188 becomes 0x109C, the part mask is tested in place, and the part preview's camera
 * x and z depend on g_display_mode_flag (-22.0f/2.25f when set, -19.0f/3.0f otherwise). */
#include "common.h"
#include "units.h"
#include "structs/moby.h"
#include "game/text.h"
#include "game/ui.h"
#include "game/math.h"
#include "vector_math.h"
#include "game/render.h"
#include "game/moby.h"
#include "game/gameplay.h"
#include "structs/camera.h"
#include "globals/weapon_entry_data.h"
#include "globals/preview_classes.h"
#include "structs/vendor.h"
#include "globals/cutscene_scratch_state.h"
#include "structs/weapon_row.h"
#include "globals/hero_moby_default.h"

typedef struct PreviewMoby PreviewMoby;
typedef struct {
    char pad[0x10]; unsigned char frames, unused11, unused12, triggers;
    char pad14[8]; unsigned int data[1];
} PreviewAnimation;
struct PreviewMoby {
    char pad00[0x20];
    unsigned char state, unk21, unk22, unk23;
    MobyClass *pclass;
    int unk28;
    float scale;
    unsigned char opacity, render; unsigned short drawMask;
    unsigned short flags;
    char pad36[0xA];
    unsigned char frame, frame2, anim, anim2;
    char pad44[0x14];
    int animData, animData2;
    char pad60[2]; unsigned char unk62, unk63;
    char pad64[0x14];
    unsigned int color;
    short unk7c;
    char pad7e[0x1A];
    int unk98;
    char pad9c[0xE];
    short classId;
    char padac[0x44];
    int rotX, rotY;
    float rotZ;
    char padfc[4];
};
extern VendorState g_vendor_menu_state;
extern PreviewClasses g_preview_classes;
extern int g_iop_block_table[] MACRO_ADDR;
extern int g_shop_armor_text_ids[] SDATA(D_001AD250);
extern int g_vendor_ammo_string_ids[] MACRO_ADDR;
extern const int g_equipment_bits[] MACRO_ADDR;
extern short g_robot_part_ids_a[] MACRO_ADDR, g_robot_part_ids_b[] MACRO_ADDR, g_robot_part_ids_c[] MACRO_ADDR, g_robot_part_ids_d[] MACRO_ADDR, g_robot_part_ids_e[] MACRO_ADDR, g_robot_part_ids_f[] MACRO_ADDR, g_robot_part_ids_g[] MACRO_ADDR, g_robot_part_ids_h[] MACRO_ADDR;
extern float g_cutscene_scratch_a[] MACRO_ADDR;
extern CutsceneScratchState g_cutscene_scratch_state[];
extern float g_preview_float_params[] MACRO_ADDR;
extern char g_shop_preview_position[] SDATA(D_001AD1D0);
extern unsigned char g_display_mode_flag;
extern CameraSystem g_active_camera;
extern HeroMobyDefault g_hero_moby_default;
extern u8 g_item_slot_to_record[];
extern void shop_clear_preview(void);
extern void tex_load_level_pack_pal(void *), LoadDiscTableTexture_pal(int);
extern void moby_init_instance_pal(void *, int);
extern short snd_pump_music_and_disc_read_pal(int);
extern void load_start_disc_entry_by_id(int, int);

typedef char PreviewMobySize[(sizeof(PreviewMoby) == 0x100) ? 1 : -1];
typedef char PreviewStateSize[(sizeof(VendorState) == 0x760) ? 1 : -1];

void PrepareVendorSelectionPreview_pal(void)
{
    PreviewClasses classes;
    int parts[20] __attribute__((aligned(16)));
    WeaponEntryData info;

    PreviewMoby *moby;
    int mode;
    float facing;
    if (g_vendor_menu_state.file_wanted) shop_clear_preview();
    mode = g_vendor_menu_state.mode;
    moby = g_vendor_menu_state.models;
    g_vendor_menu_state.model_count = 1;
    if (mode == 3) {
        g_vendor_menu_state.model_count = 0;
        classes = g_preview_classes;
        if (g_vendor_menu_state.rows.armor[g_vendor_menu_state.selected].armor == 0) {
            shop_set_message_text(((char *)GetLocalizedString(0x109c)));
        } else {
            if (g_iop_block_table[0] != g_vendor_menu_state.rows.armor[g_vendor_menu_state.selected].armor)
                tex_load_level_pack_pal((void *)g_vendor_menu_state.rows.armor[g_vendor_menu_state.selected].armor);
            shop_set_message_text(((char *)GetLocalizedString(g_shop_armor_text_ids[g_vendor_menu_state.rows.armor[g_vendor_menu_state.selected].armor])));
        }
        facing = FastAddRotations(fast_arc_tan(g_active_camera.matrix[0][0], g_active_camera.matrix[0][1]), DEG(100));
        while (classes.ids[g_vendor_menu_state.model_count] >= 0) {
            moby = &g_vendor_menu_state.models[g_vendor_menu_state.model_count];
            moby_init_instance_pal(moby, classes.ids[g_vendor_menu_state.model_count]);
            gfx_pack_render_command_fields(moby, 0x202020, 14, 14, 0);
            moby->color = 0x80808080;
            moby->drawMask = 64;
            moby->render = 1;
            moby->flags = 0x2010;
            moby->opacity = 0;
            moby->unk23 = 0;
            moby->state = 0;
            moby->unk98 = 0;
            moby->rotX = 0; moby->rotY = 0; moby->rotZ = 0;
            moby->unk62 = 255;
            refresh_moby_spatial_bounds(moby);
            moby->anim = 0; moby->anim2 = 0;
            update_moby_animation_state(moby);
            if (g_iop_block_table[0]) moby->rotZ = facing;
            if (g_iop_block_table[0] == 4 && moby->classId == 0x50A) moby->flags |= 1;
            if (g_iop_block_table[0] >= 3 && moby->classId == 0xA73) moby->flags |= 1;
            g_vendor_menu_state.model_count++;
        }
        FastMemSet(g_cutscene_scratch_a, 0, 0x40);
        AttachManipulator(g_vendor_menu_state.models, 24, g_cutscene_scratch_a);
        g_cutscene_scratch_a[10] = g_preview_float_params[0];
        g_cutscene_scratch_a[9] = g_cutscene_scratch_a[8] = g_preview_float_params[0] * 0.97f;
        if (g_iop_block_table[0] < 3) {
            int i;
            FastMemSet(g_cutscene_scratch_state, 0, 0x40);
            FastMemSet(&g_cutscene_scratch_state[1], 0, 0x40);
            for (i = 0; i < 2; i++) {
                CutsceneScratchState *transform = &g_cutscene_scratch_state[i];
                AttachManipulator(g_vendor_menu_state.models, i + 22, transform);
                transform->unk_000[8] = 0.01f;
                transform->unk_000[9] = 0.01f;
                transform->unk_000[10] = 0.01f;
            }
        }
        {
            PreviewMoby *moby = g_vendor_menu_state.models;
            MobyClass *pc = moby->pclass;
            PreviewAnimation *anim = pc->seqs[moby->anim];
            if (anim->data[0] & 0xF0000000) {
                evaluate_moby_anim_pose((char *)&anim->data[anim->frames] + anim->triggers * 4,
                             anim->data[moby->frame], g_vendor_menu_state.anim_buffers[0], pc->joint_count);
                moby->animData = g_vendor_menu_state.anim_buffers[0];
            }
            {
                MobyClass *pc2 = moby->pclass;
                PreviewAnimation *anim2 = pc2->seqs[moby->anim2];
                if (anim2->data[0] & 0xF0000000) {
                    evaluate_moby_anim_pose((char *)&anim2->data[anim2->frames] + anim2->triggers * 4,
                                 anim2->data[moby->frame2], g_vendor_menu_state.anim_buffers[1], pc2->joint_count);
                    moby->animData2 = g_vendor_menu_state.anim_buffers[1];
                }
            }
        }
        do {
            g_vendor_menu_state.model_pos[0] = -9.0f; g_vendor_menu_state.model_pos[1] = 4.5f; g_vendor_menu_state.model_pos[2] = -1.0f;
            g_vendor_menu_state.model_scale = 3.5f; g_vendor_menu_state.models_ready = 1;
            g_vendor_menu_state.unk_09C = 0; g_vendor_menu_state.file_wanted = 0; g_vendor_menu_state.change_step = 0;
        } while (0);
    } else if (mode == 2) {
        int index = g_vendor_menu_state.selected;
        int kind;
        int value;
        int armor;
        g_vendor_menu_state.model_count = 10;
        g_vendor_menu_state.ship_look = (g_equipment_bits[0] & ~g_vendor_menu_state.rows.ship_parts[index].mask) | g_vendor_menu_state.rows.ship_parts[index].bits;
        parts[0] = g_robot_part_ids_a[g_vendor_menu_state.ship_look & 3] << 16;
        if (g_vendor_menu_state.rows.ship_parts[index].mask == 3) parts[0] |= 0x80000000;
        parts[1] = g_robot_part_ids_b[(g_vendor_menu_state.ship_look & 12) >> 2] << 16;
        parts[2] = parts[1] | 0x8000;
        if (g_vendor_menu_state.rows.ship_parts[index].mask == 12) { parts[1] |= 0x80000000; parts[2] |= 0x80000000; }
        parts[3] = g_robot_part_ids_g[(g_vendor_menu_state.ship_look & 0xC00) >> 10] << 16;
        parts[4] = parts[3] | 0x8000;
        if (g_vendor_menu_state.rows.ship_parts[index].mask == 0xC00) { parts[3] |= 0x80000000; parts[4] |= 0x80000000; }
        parts[5] = g_robot_part_ids_c[(g_vendor_menu_state.ship_look & 0x30) >> 4] << 16;
        if (g_vendor_menu_state.rows.ship_parts[index].mask == 0x30) parts[5] |= 0x80000000;
        parts[6] = g_robot_part_ids_d[(g_vendor_menu_state.ship_look & 0x40) >> 6] << 16;
        parts[7] = parts[6] | 0x8000;
        if (g_vendor_menu_state.rows.ship_parts[index].mask == 0x40) { parts[6] |= 0x80000000; parts[7] |= 0x80000000; }
        parts[8] = g_robot_part_ids_f[(g_vendor_menu_state.ship_look & 0x200) >> 9] << 16;
        parts[9] = parts[8] | 0x8000;
        if (g_vendor_menu_state.rows.ship_parts[index].mask == 0x200) { parts[8] |= 0x80000000; parts[9] |= 0x80000000; }
        kind = (g_vendor_menu_state.ship_look & 0x180) >> 7;
        if (kind) {
            int n = g_vendor_menu_state.model_count;
            parts[n] = parts[n + 1] = g_robot_part_ids_e[kind] << 16;
            parts[n + 1] |= 0x8000;
            if (g_vendor_menu_state.rows.ship_parts[index].mask == 0x180) {
                parts[n] |= 0x80000000;
                parts[n + 1] |= 0x80000000;
            }
            g_vendor_menu_state.model_count += 2;
        }
        parts[g_vendor_menu_state.model_count] = g_robot_part_ids_h[(g_vendor_menu_state.ship_look & 0xC000) >> 14] << 16;
        if (g_vendor_menu_state.rows.ship_parts[index].mask == 0xC000) parts[g_vendor_menu_state.model_count] |= 0x80000000;
        g_vendor_menu_state.model_count++;
        if (g_vendor_menu_state.ship_look & 0x1000) {
            parts[g_vendor_menu_state.model_count] = 0x10E20000;
            if (g_vendor_menu_state.rows.ship_parts[index].mask == 0x1000) parts[g_vendor_menu_state.model_count] = 0x90E20000;
            g_vendor_menu_state.model_count++;
        }
        if (g_vendor_menu_state.ship_look & 0x2000) {
            parts[g_vendor_menu_state.model_count] = 0x10E40000;
            if (g_vendor_menu_state.rows.ship_parts[index].mask == 0x2000) parts[g_vendor_menu_state.model_count] = 0x90E40000;
            g_vendor_menu_state.model_count++;
        }
        parts[g_vendor_menu_state.model_count++] = 0x10E30000;
        g_vendor_menu_state.unk_0A4 = 0;
        value = g_vendor_menu_state.rows.ship_parts[index].mask;
        if (value == 0xC00 || value == 0x200 || value == 12 || value == 3 || value == 0x40) {
            g_vendor_menu_state.ship_goal_turn[0] = 0.346f; g_vendor_menu_state.ship_goal_turn[1] = 0.3227f; g_vendor_menu_state.ship_goal_turn[2] = -0.7141964f;
        } else if (value == 0x30 || value == 0x2000) {
            g_vendor_menu_state.ship_goal_turn[0] = 0.0225f; g_vendor_menu_state.ship_goal_turn[1] = 0.0239f; g_vendor_menu_state.ship_goal_turn[2] = fast_subtract_rotations(-3.0301f, (PI / 2));
        } else if (value == 0x1000 || value == 0x180) {
            g_vendor_menu_state.ship_goal_turn[0] = -0.587f; g_vendor_menu_state.ship_goal_turn[1] = 0.165f; g_vendor_menu_state.ship_goal_turn[2] = 0.4842037f;
        } else if (value == 0x1F0000) {
            g_vendor_menu_state.ship_goal_turn[0] = (index & 1) ? 0.533f : 0.566f;
            g_vendor_menu_state.ship_goal_turn[1] = (index & 1) ? 0.3203f : 0.165f;
            g_vendor_menu_state.ship_goal_turn[2] = (index & 1) ? -0.9008964f : -0.13629639f;
        } else if (value == 0xC000) {
            g_vendor_menu_state.ship_goal_turn[0] = -0.5f; g_vendor_menu_state.ship_goal_turn[1] = -0.4f; g_vendor_menu_state.ship_goal_turn[2] = fast_subtract_rotations(-2.1f, (PI / 2));
        } else {
            g_vendor_menu_state.ship_goal_turn[0] = 0; g_vendor_menu_state.ship_goal_turn[1] = 0; g_vendor_menu_state.ship_goal_turn[2] = -(PI / 2);
        }
        {
            int i;
            int n = 0;
            g_vendor_menu_state.chosen_models[1] = g_vendor_menu_state.chosen_models[0] = -1;
            for (i = 0; i < g_vendor_menu_state.model_count; i++) {
                PreviewMoby *moby = &g_vendor_menu_state.models[i];
                moby_init_instance_pal(moby, (unsigned short)((unsigned)parts[i] >> 16) & 0x7FFF);
                gfx_pack_render_command_fields(moby, 0x202020, 14, 14, 0);
                if ((unsigned)parts[i] & 0x80000000) g_vendor_menu_state.chosen_models[n++] = i;
                moby->drawMask = 0x100;
                moby->render = 1;
                moby->color = 0x80808080;
                moby->opacity = 0;
                moby->flags = (unsigned short)parts[i] | 0x2010;
                moby->unk23 = 255;
                moby->state = 0;
                moby->unk98 = 0;
                moby->scale = 1.0f;
                g_vendor_menu_state.model_scale = 1.0f;
                if (g_display_mode_flag)
                    g_vendor_menu_state.model_pos[0] = -22.0f;
                else
                    g_vendor_menu_state.model_pos[0] = -19.0f;
                g_vendor_menu_state.model_pos[1] = -2.0f;
                if (g_display_mode_flag)
                    g_vendor_menu_state.model_pos[2] = 2.25f;
                else
                    g_vendor_menu_state.model_pos[2] = 3.0f;
                moby->rotX = 0; moby->rotY = 0; moby->rotZ = -(PI / 2);
                refresh_moby_spatial_bounds(moby);
            }
        }
        g_vendor_menu_state.models_ready = 1; g_vendor_menu_state.unk_09C = 0; g_vendor_menu_state.file_wanted = 0; g_vendor_menu_state.change_step = 0;
        shop_set_message_text(((char *)GetLocalizedString(g_vendor_menu_state.rows.ship_parts[g_vendor_menu_state.selected].text)));
        armor = ((unsigned)g_vendor_menu_state.ship_look >> 16) & 0x1F;
        if (g_hero_moby_default.audio != armor) LoadDiscTableTexture_pal(armor);
    } else if (mode == 0) {
        g_vendor_menu_state.unk_750 = 0;
        if (g_vendor_menu_state.rows.items[g_vendor_menu_state.selected].is_ammo == 1) {
            moby_init_instance_pal(moby, 0xCDB);
            gfx_pack_render_command_fields(moby, 0x202020, 14, 14, 0);
            moby->drawMask = 64; moby->color = 0x80808080; moby->flags = 0x2010;
            moby->render = 1; moby->opacity = 0; moby->unk23 = 0; moby->state = 0; moby->unk98 = 0; moby->unk7c = 1;
            g_vendor_menu_state.model_scale = 3.5f;
            qcopy(g_vendor_menu_state.model_pos, g_shop_preview_position);
            if (g_display_mode_flag) g_vendor_menu_state.model_pos[2] -= 0.55f;
            moby->rotX = 0; moby->rotY = 0; moby->rotZ = 0;
            g_vendor_menu_state.unk_09C = 0;
            refresh_moby_spatial_bounds(moby);
            g_vendor_menu_state.models_ready = 1; g_vendor_menu_state.file_wanted = 0;
            g_vendor_menu_state.change_step = 0;
        } else {
            if (g_vendor_menu_state.rows.items[g_vendor_menu_state.selected].is_upgrade) {
                int special = 0;
                switch (g_vendor_menu_state.rows.items[g_vendor_menu_state.selected].item) {
                case 12: case 14: case 17: case 18: case 53: special = 1;
                }
                help_copy_record_at_depth(&info, g_vendor_menu_state.rows.items[g_vendor_menu_state.selected].item, special ? 1 : 2);
                shop_set_message_text(((char *)GetLocalizedString(info.text)));
            } else {
                shop_set_message_text(((char *)GetLocalizedString((g_item_slot_to_record[g_vendor_menu_state.rows.items[g_vendor_menu_state.selected].item] + ((WeaponEntryData *)&g_weapon_table))->text)));
            }
            snd_pump_music_and_disc_read_pal(1);
            load_start_disc_entry_by_id(g_vendor_menu_state.rows.items[g_vendor_menu_state.selected].oclass, g_vendor_menu_state.file);
            g_vendor_menu_state.file_wanted = 1; g_vendor_menu_state.file_row = g_vendor_menu_state.selected; g_vendor_menu_state.models_ready = 0;
        }
    } else if (mode == 1) {
        if (g_vendor_menu_state.row_count) {
            shop_set_message_text(((char *)GetLocalizedString(g_vendor_ammo_string_ids[g_vendor_menu_state.rows.mods[g_vendor_menu_state.selected].mod])));
            snd_pump_music_and_disc_read_pal(1);
            load_start_disc_entry_by_id(g_vendor_menu_state.rows.mods[g_vendor_menu_state.selected].oclass, g_vendor_menu_state.file);
            g_vendor_menu_state.file_wanted = 1; g_vendor_menu_state.file_row = g_vendor_menu_state.selected; g_vendor_menu_state.models_ready = 0;
        }
    } else {
        g_vendor_menu_state.file_wanted = 0; g_vendor_menu_state.models_ready = 0;
    }
}
