# VU microprograms in the retail boot — measured

**Measured 2026-10-03** on the pinned USA v1.01 boot (`SCUS_972.68`), then re-checked
on the 6 August, 7 September and 9 September 2003 prototype discs. Everything below
was read with our own ELF reader; no game bytes appear here and no download location
is given.

The overlay convention itself is documented by the community project
**re-rac/rerac** (`docs/formats/vu_microprograms.md`, ISC) for RAC1. Their renderer
attributions are a **lead to verify**, never evidence — the same rule as
community-engine-reference.md. Section 4 separates what is measured here from what is
not.

The `.DVP.ovly*` tables are in the boot's section table; this page adds the payload layer they describe.

## 1. What the boot carries

The VU code area is the start of the first load (EE `0x00100080`). Four sections
describe it:

| Section | Size (bytes) | Content |
| --- | ---: | --- |
| `.DVP.overlay..*`, 50 sections | 85 720 total | **all zero** — placeholder sections emitted by the SN DVP overlay tooling |
| `.DVP.ovlystrtab` | 1 640 | the 50 section names, NUL-separated |
| `.DVP.ovlytab` | 600 | 50 records of 12 bytes |
| `.vutext` | 86 368 (0x15160) | **the payload** — 68 487 non-zero bytes |

Manually measured, the `.DVP.ovlytab` record is:

    { u32 name_offset_in_strtab; u32 ee_address; u32 vu1_address; }

Every `ee_address` lands inside `.vutext`; on the records sampled, the name's first
field equals `vu1_address` (entries 0–1 map `0x0`/`0x800`, the first two chunks of
program 104691, whose names read `0x0`/`0x800`).

Section name:

    .DVP.overlay..<vu_offset>.<program_id>.<line>.<chunk>

Grouping by `program_id` gives **50 chunks in 13 programs**. `vu_offset = chunk × 0x800`
on every chunk of every program **except** the VU0 patch `28259`, whose two chunks carry
`0xc80` and `0x0000` — consistent with VU0's smaller micro memory.

| program_id | chunks | starts at | loaded by (measured, USA v1.01) | what it draws |
| ---: | ---: | --- | --- | --- |
| 104691 | 2 | 0x100080 | `DrawMobysSetup` | VU0, helps with the mobys |
| 436083 | 1 | 0x100AE0 | `RenderFrame`, `LoadLevelData` | VU0, for the whole frame |
| 221571 | 1 | 0x101140 | `PartProc` | particles |
| 56467 | 2 | 0x101850 | `gfx_init_render_setup_state` | shrubs, first list |
| 912339 | 3 | 0x1023D0 | `gfx_init_render_setup_state` | shrubs, second list |
| 55907 | 8 | 0x103660 | `TfragProc` | the ground (tfrags), main |
| 903379 | 4 | 0x107110 | `TfragProc` | tfrags, second list |
| 13507 | 5 | 0x108F10 | `TieProc` | ties |
| 224979 | 8 | 0x10AFF0 | `emit_tie_lod_morph_packets` | ties that change between two levels of detail |
| 28259 | 2 | 0x10E9E0 | `InitOnce` | VU0 patch |
| 57843 | 3 | 0x10ED20 | `font_queue_vu_state` | sprites, text |
| 13859 | 6 | 0x10FFB0 | `DrawMobysSetup`, `RenderFrame`, the water of Oozla | mobys |
| **56883** | 5 | 0x1129B0 | **nothing** | not used; its chunks have the shape of 13859's |

## 2. Frozen from the first prototype to the shipped game

    sha256(.vutext)   = 14ed9dd0fac6d101c6832c48d69a337e62c687ba99e2773cfd2cd8c89af8c5c2
    sha256(.DVP.ovlytab) = 459622a6f64ed373bba93fe1561e60d92ab290383b8e2d18e63bd088a5944c56

Both hashes are **identical on the 6 August, 7 September and 9 September 2003 discs and
on USA v1.01**. The VU microcode and its upload table were frozen from the earliest
prototype we hold to the shipped game; the `.DVP.overlay..*` placeholder sections were
already known to be identical across the four (85 720 bytes, same hash).

## 3. Cross-game comparison (measured against a RAC1 boot)

The RAC1 boot we hold carries the same convention with **43 chunks in 12 programs**.
Chunk-for-chunk comparison between that boot and this game:

- all 12 RAC1 program IDs are present; **56883 is new**;
- program 13507 grows by one chunk (4 → 5) and 224979 by one (7 → 8); the others keep
  their chunk count;
- **21 of the 49 comparable chunks are byte-identical** — including **all 8 chunks of
  the tfrag program 55907**, both VU0-patch chunks (28259), all 3 of 912339, 3 of 4 of
  903379, 2 of 3 of 57843, 1 of 2 of 104691; none of 13507, 13859, 221571, 224979,
  436083 (none of the matches is a run of zeros — checked by byte density);
- the `<line>` field is identical between the two games for every program whose chunks
  did not change (e.g. 55907: 24, 306, 577, 866, 1145, 1416, 1686, 1956 on both sides)
  and shifted for the edited ones (13507, 13859, 224979) — measured evidence that the
  field is the **microcode source line**, and that exactly three programs were edited
  between the two games.

Consequence to keep: a byte-identical chunk means the community analysis of that
program applies to this game verbatim; it does **not** name anything here by itself
(repository rule: a name follows the code, never another port's name).

## 4. Measured vs lead — and open threads

Measured here: the section layout, the `ovlytab` record semantics, the name fields
(including the line-field evidence of §3), the 13 programs and their chunk counts, the
frozen hashes of §2, and the chunk-level RAC1 comparison of §3.

Measured in December 2026: who loads each program (the table in §1). All 27 levels and the executable were searched
for code that builds the address of a program, or of its size 16 bytes before some of them. Twelve programs are found in
every level or in the executable, and their users agree with the roles that the community gives them for RAC1.

**Nothing builds an address inside program 56883**, in no level and not in the executable. A running game (Aranos) had no
pointer to it in its memory either. So it is a program that was left in and is not used. It stands behind the program of
the mobys, and its chunks start at nearly the same source lines, so it may be another version of that one (assumed).

Open: the roles come from RAC1 and from the names of the loading functions. No microcode was read.

## 5. References for a future renderer study

These references explain hardware and related renderers; they do not establish
any RAC2 program's role, original source, or matching C. Reviewed 9 October 2026.

| Reference | Useful scope | Limit |
| --- | --- | --- |
| [Sony VU manual, version 6.0 (April 2002)](https://manuals.plus/m/a858ef55cd2638accdfca612d5359eb6e48a48c7fd6792b18080d866e610fde5) and [PS2Docs index](https://github.com/ninjadynamics/PS2Docs) | VU micro/macro modes, upper/lower instructions, pipelines; companion EE manuals cover DMA and VIF | Consult the actual edition and errata. Mirrors are references, not toolchain qualification. |
| [R5900 opcode tables](https://github.com/wasaylor/r5900-opcodes) | Cross-check EE encodings; CPU, COP1 and EE-specific tables are separate | `opcodes-cpu` alone is not a complete EE or VU decoder. |
| [PCSX2 VU notes](https://pcsx2.net/blog/2009/ps2-vu-vector-unit-documentation-part-1/) | Observed VI branch delays and floating-point edge cases | Historical emulator research includes unresolved cases; compare current implementations and measured behaviour. |
| [Govanify's rendering example](https://govanify.com/post/im-path-three-ps2/) | Trace EE setup, VIF uploads, VU calculations and GIF output together | A teaching example, not Ratchet's renderer. |
| [OpenGOAL Tfrag porting notes](https://opengoal.dev/docs/porting-info/drawable_and_tfrag/porting_tfrag/) and [geometry overview](https://opengoal.dev/docs/porting-info/drawable_and_tfrag/) | DMA buckets, visibility, geometry trees, colour interpolation and VU packet generation | Jak's layouts, addresses and algorithms remain comparison hypotheses for RAC2. |
| [Jak 1 background](https://opengoal.dev/docs/source-docs/jak1/packages/engine/gfx/background/) and [Jak 2 background](https://opengoal.dev/docs/source-docs/jak2/packages/engine/gfx/background/) | Named `tfrag`, `tie`, `shrub` structures and renderer entry points | Distinguish recovered code from additions explicitly made for the PC port. |

The historical connection is real but narrower than engine identity:
[Ted Price's postmortem](https://www.gamedeveloper.com/game-platforms/postmortem-insomniac-games-i-ratchet-clank-i-),
published in June 2003, describes borrowing Naughty Dog background-rendering
code during development of the **first** Ratchet & Clank, including smooth LOD
transitions and instanced objects. It does not date the first reuse to 2003 or
prove any particular Jak/RAC2 function identical.

[OpenGOAL](https://github.com/open-goal/jak-project#methodology) is a detailed
comparative reference, not a drop-in Ratchet decompiler: its decompiler targets
original GOAL compiler output. Its [x86 porting notes](https://opengoal.dev/docs/porting-info/porting_to_x86/)
also distinguish GIF paths: VU1 `XGKICK` feeds PATH 1, VIF1 `DIRECT` feeds PATH 2,
and EE/GIF DMA feeds PATH 3. Sending code/data through VIF1 does not make the
following `XGKICK` a PATH 2 transfer.

### Suggested bounded study, not a new matching task

Program **55907** is a useful first comparison because all eight chunks already
match the measured RAC1 counterpart (§3). Its `tfrag` role remains a hypothesis:

1. Locate its actual RAC2 upload and invocation; distinguish EE payload addresses
   from VU micro-memory destinations and execution entry points.
2. Recover the associated DMA/VIF inputs, VU data layout and GIF output, preserving
   chunk boundaries, instruction scheduling and relevant numeric behaviour.
3. Compare those observations with Jak's Tfrag pipeline; retain differing layouts,
   constants, visibility rules and callees rather than inferring equivalence.
4. Record confirmed roles and counterexamples before renaming anything. Use the
   campaign register and shared reservations
   if this later becomes function work; this reference section starts no trial.

VU microcode reconstruction or a behaviourally equivalent PC implementation is
separate from exact EE C credit. These resources do not add VU instruction support
to the qualified C compiler, change the progress denominator, or resolve unrelated
SDK register-allocation and return-delay-slot mismatches.
