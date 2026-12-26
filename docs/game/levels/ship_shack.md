# Ship Shack: Slim Cognito's (level 24)

The shop of Slim Cognito in space, where the player buys parts for the ship. Almost all of its code is shared.

The code is in [`src/levels/24_ship_shack/`](../../../src/levels/24_ship_shack) (5 files). What it shares with other levels is in [`src/levels/shared/`](../../../src/levels/shared). Where the facts come from is in [README.md](README.md).

## Objects of this level

| Class | Update | What it is | Placed |
|---|---|---|---|
| 4873 | [`interact_prompt_update`](../../../src/levels/24_ship_shack/interact_prompt_update.c) | Interaction prompt moby: when the player stands close and faces it, a button press starts the action. | 1 |

## Other files

| File | What is in it |
|---|---|
| [`hero_select_aim_target.c`](../../../src/levels/24_ship_shack/hero_select_aim_target.c) | Target selection: the nearest visible candidate in front of the player within the aim cone |
| [`hero_update_lock_on_tether.c`](../../../src/levels/24_ship_shack/hero_update_lock_on_tether.c) | Updates the lock-on tether: picks up to two targets, bends the chain of points from the hand toward them, and makes the glow spots and sparks |
| [`menu_build_owner_rows.c`](../../../src/levels/24_ship_shack/menu_build_owner_rows.c) | Fills the menu rows from the level list and selects the entry that matches the current owner |
| [`projectile_update_bouncing_sparks.c`](../../../src/levels/24_ship_shack/projectile_update_bouncing_sparks.c) | Moves a bouncing projectile one step, bursts it into sparks on a first floor hit, and bounces it off walls; Moves a projectile one step and bounces it off what it hits, using a stronger blast once it has bounced enough |
