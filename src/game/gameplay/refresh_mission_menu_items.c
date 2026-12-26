#include "common.h"
#include "structs/ui.h"
#include "structs/pad.h"
#include "game/gameplay.h"

/* Update the four-mission selection menu and return a completed selection.
 * The four table entries are also read by RefreshMissionMenuItems's bounded loop. */
extern int g_mission_menu_depth __attribute__((sda)), g_mission_select_enabled __attribute__((sda)), g_mission_menu_result __attribute__((sda));
extern int g_mission_menu_flag __attribute__((sda));
extern int g_mission_menu_ids[4] __attribute__((sda));
extern int g_notice_owner MACRO_ADDR;
extern UiState *g_ui MACRO_ADDR;
extern char *D_001A8CFC_gp SDATA(D_001A8CFC);
typedef struct { char pad[0x1C0]; int flags; int pad2[2]; int state; } MenuInput;
extern void menu_update_mission_select_enable(void), RefreshMissionMenuItems(void);
extern void circle_menu_position_label(void *), circle_menu_set_enabled(void *, int), circle_menu_set_selection(void *, int);
extern int direction_list_update(void *, void *);
extern void direction_list_reset(void *);
extern void circle_menu_set_entry_mode(char *, int, int);

/* Mission record table entry (0x28 bytes). */
typedef struct {
    unsigned short id;           /* +0x00 */
    short pad02;
    int next;                    /* +0x04 */
    int pad08[4];
    int state;                   /* +0x18 */
    short count;                 /* +0x1C */
    short pad1E;
    int level;                   /* +0x20, read through the short item id */
    int flag;                    /* +0x24 */
} MissionRecord;

/* Item of the mission selection menu (0x18 bytes); g_mission_menu_items is the item
 * array menu_update_mission_select_enable hands to the menu at g_ui + 0x3F138. */
typedef struct {
    int first;                   /* +0x00 */
    int second;                  /* +0x04 */
    int color;                   /* +0x08 */
    float angle;                 /* +0x0C */
    short id;                    /* +0x10 */
    short pad12;
    int text;                    /* +0x14 */
} MissionMenuItem;

extern MissionRecord g_mission_records[];
extern MissionMenuItem g_mission_menu_items[];

/* Refresh the four mission menu items from the mission IDs in g_mission_menu_ids:
 * a known mission's item gets its count, id and color and is passed to
 * circle_menu_set_entry_mode with 0, an unknown one with 2. */
void RefreshMissionMenuItems(void) {
    int i;
    int *ids;
    if (g_ui != 0) {
        ids = g_mission_menu_ids;
        for (i = 0; i < 4; i++) {
            int idx = table_find_last_used_entry(ids[i]);
            if (idx >= 0) {
                g_mission_menu_items[i].second = g_mission_records[idx].count;
                g_mission_menu_items[i].id = g_mission_records[idx].level;
                g_mission_menu_items[i].color = g_mission_records[idx].flag >= 1 ? 0x6029A1FF : 0x60F0F0B0;
                circle_menu_set_entry_mode(&g_ui->circle_menu, i, 0);
            } else {
                circle_menu_set_entry_mode(&g_ui->circle_menu, i, 2);
            }
        }
    }
}
/* Runs the four-way mission selection menu for one frame: it is shown while pad button bit 0x10
   is held, and releasing the button picks the direction under the stick or d-pad. Returns that
   index (0 to 3, or -1 for an unknown mission) on release and -1 otherwise. With no level data
   loaded it counts down the menu depth and returns 0. */
int UpdateMissionSelectionMenu(void) {
 int selection, released;
 if (g_mission_menu_depth == 0) return -1;
 if (g_notice_owner != 0) return -1;
 if (D_001A8CFC_gp != 0) {
  menu_update_mission_select_enable();
  {
   int show_menu = 0;
   switch (g_mission_select_enabled) {
    case 0: return -1;
    case 1:
     released = 0;
     RefreshMissionMenuItems();
     if (g_pad_state.held_unmasked & PAD_TRIANGLE) {
      g_mission_menu_flag = 1;
      g_pad_state.mode = 2;
     } else if (g_mission_menu_flag != 0) {
      g_mission_menu_flag = 0;
      released = 1;
     }
     circle_menu_position_label(&g_ui->circle_menu);
     show_menu = g_mission_menu_flag;
     break;
    default: released = 0; break;
   }
   circle_menu_set_enabled(&g_ui->circle_menu, show_menu);
  }
  selection = direction_list_update(&g_ui->direction_list, (MenuInput *)&g_pad_state);
  if (selection >= 0 && table_find_last_used_entry(g_mission_menu_ids[selection]) < 0) selection = -1;
  if (released) {
   direction_list_reset(D_001A8CFC_gp + 0x3C950);
   if (g_mission_menu_result < 0) g_mission_menu_result = selection;
  }
  circle_menu_set_selection(&g_ui->circle_menu, selection);
  return released ? selection : -1;
 }
 g_mission_menu_depth--;
 if (g_mission_menu_depth < 0) g_mission_menu_depth = 0;
 return 0;
}
