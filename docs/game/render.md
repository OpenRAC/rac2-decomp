# Rendering

How a frame is drawn. The code is in [`src/game/render/`](../../src/game/render/); a level has its own copy of most of it.
The order is the same as in RAC1, so the names are rac1-decomp's where the function is the same one.

The parts that loop over many objects are assembly from the original, for the VU0, the scratchpad and the VU1. See
[vu-microprograms.md](vu-microprograms.md).

## The packet

Everything that is drawn in a frame goes into one long list of DMA tags, the packet. `g_dma_packet_cursor` is where the
next part goes. There are two packets: one is sent while the CPU writes the other, so the picture is one frame late.

- `VU1_sendChain` ends the packet and sends it, `VU1_swapChain` takes the other one.
- `VU1_addGSregister` sets a register of the GS. The numbers for it are in
  [`structs/gs_packet.h`](../../include/structs/gs_packet.h): how a pixel mixes with the one behind it (`GS_BLEND_*`), which
  pixels are drawn (`GS_TEST_*`, `GS_DEPTH_*`), what a texture does past its edges (`GS_CLAMP_*`).
- `append_dma_tag` marks the end of a part. The DMA interrupts there, and `VU1_syncChain(part)` waits for it.

## A frame

[`RenderFrame`](../../src/game/render/render_frame.c) draws all of it. `g_draw_enable_mask` (`enum DrawMask`, [`structs/draw.h`](../../include/structs/draw.h)) says what:
cutscenes leave the HUD out, and the menu of a level draws the level behind it.

1. The view of the camera and what can be seen from here (`UpdateOcclusion`).
2. The sky (`draw_sky`). The picture is cleared only when there is none.
3. The ground (`DrawTfrag`), then large objects that never move (`DrawTies`).
4. What asked for the early list, the small plants and stones (`DrawShrubs`), a colour over the far part of the picture,
   what asked for the late list.
5. The mobys (`DrawMobys`). In a cutscene also the picture of one object for another one's texture.
6. What asked for the world list, lens flares, spots of light, all particles (`PartProc`), the overlay list, glowing
   pictures, the final list, the aim of the hero.
7. The black bars, the HUD, the box of the subtitles, the subtitles.
8. Colours over the screen: under water, fade to black (`g_screen_fade`), fade to white (`g_screen_flash_alpha`), stripes.

Then the CPU waits for part after part of the packet that is being drawn. As soon as the ground is drawn it works out the
light on it for the next frame, then the same for ties, shrubs and mobys. It must wait, as the VU1 still reads the old
values.

### Lists of things to draw

A moby that draws something of its own asks for it in its update, with a function and an argument. There is a list for
each place in the frame, and all are empty again after it:

| Register with | Drawn |
|---|---|
| `gfx_register_early_draw_callback` | after the ties, before the shrubs |
| the late list | after the shrubs, before the mobys |
| `gfx_register_world_draw_callback` | after the mobys, before the lens flares |
| `gfx_register_overlay_draw_callback` | after the particles |
| `gfx_register_final_draw_callback` | last thing of the level, at most four |

### Quads

Most effects are textured quads in the level: a [`WorldQuad`](../../include/structs/world_quad.h) with four corners, their
colours and places in the texture, and four registers of the GS. `draw_world_quad` puts it in the packet. About 150 files
draw their beams, rings, trails and shadows that way.
