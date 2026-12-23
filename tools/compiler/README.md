# The game's C compiler

The retail code was built with GNU EE-GCC 2.9-ee-991111b. `build.sh` rebuilds its `cpp`,
`cc1` and `as` from the public source archive:

- `patches/`: Lombyte's `sce-991111b` stack (MIT, github.com/mateuszklysz/Lombyte) and the
  project's opt-in `0057` and `0058` extensions, applied in
  the order `build.sh` lists, with two pinned versions: `0034`, which Lombyte has since
  retired, and the earlier `0020` (Lombyte c260794). `0001` is applied and then reversed: the
  retail saves registers in 8-byte slots.
- `transformers/`: the source edits measured for this game, each a script carrying its exact
  replacement text, in the order `build.sh` runs them. `u3_frame_order_on.py` and
  `u4_mtc1_helper.py` are two earlier steps the later ones build on.
  `restrict_mtc1_exemption.py` keeps gas's two measured `mtc1` hazard-nop exemptions only for
  an `mtc1` appended to a forgotten history (`prev_insn_valid` clear: a section start, so with
  -ffunction-sections in practice a function start), not one behind an unconditional branch,
  after which gas empties its history slots without forgetting it;
  `tests/test_mtc1_exemption.py`.
  `r5900_mfc1_interlock.py` drops gas's coprocessor-load `nop` after `mfc1` on the R5900,
  which interlocks it. `tidy_condjump_fallthru.py` lets flow delete a conditional jump to the
  next block, as GCC 2.95 does. `zero_ti_store_barrier.py` adds the opt-in
  `-frac2-zero-ti-barrier` model of the inferred quadword-clear macro
  (docs/build/compiler-notes.md); default compilation retains ordinary scheduling.
  `ti_one_gpr.py` makes reload count a TImode value as one general register on the R5900,
  as `HARD_REGNO_NREGS` already does, so quadword reloads (a `por` zero for `sq`) take
  single spill registers as retail's do; it is unconditional (docs/build/compiler-notes.md).
  `reload_reg_used_guard.py` puts back the archive's test that keeps reload from inheriting
  a value into a register a pseudo of the insn holds, which patch 0047 drops; it is
  unconditional. It snapshots the non-spill exclusions before reloads add their own marks,
  so self-inheritance reaches the existing lifetime checks (docs/build/compiler-notes.md).
  `count_asm_words.py` counts copy words and inserted loop nops, including nops before an
  already-visited branch. It also counts an unannounced external SI load/address as its
  two emitted words, preserving the scheduler's lengths and the explicit GP/PIC/buffering
  exclusions. `pad_div_erratum_nops.py` counts a known non-PIC relaxation
  alternative once when measuring the code-label distance. Both have authored output
  controls; neither changes compiler-authored operations or selects individual functions.
  `gcse_store_kills_loads.py` gives gcse GCC 2.95.3's memory model, where every store kills
  every load, in place of this tree's alias-analysis queries; it is unconditional too.
  `la_funcref_weight.py` adds the opt-in `-frac2-la-funcref-weight`: local-alloc counts one
  more reference for a quantity set from a function's address (a per-unit model, not retail's
  global rule; docs/build/compiler-notes.md); `tests/test_la_funcref_weight.py`.
  `fix_scratch_reuse.py` adds the opt-in `-frac2-fix-scratch-reuse`: a float-to-int truncation
  reuses the previous truncation's (never emitted) integer scratch in reload
  (docs/build/compiler-notes.md); `tests/test_fix_scratch_reuse.py`.
  `sched_defer_const.py` and `sched_global_yield.py` add the opt-in
  `-frac2-sched-defer-const` and `-frac2-sched-global-yield` sched1 rules (per-unit models;
  docs/build/compiler-notes.md); `tests/test_sched_defer_const.py`, `tests/test_sched_global_yield.py`.
  `sched_store_clobbered_first.py` adds the opt-in `-frac2-sched-store-clobbered-first` sched2
  rule (per-unit model; docs/build/compiler-notes.md); `tests/test_sched_store_clobbered_first.py`.
  `sched_clear_holds_store.py` adds the opt-in `-frac2-sched-clear-holds-store` sched1 rule
  (per-unit model; docs/build/compiler-notes.md); `tests/test_sched_clear_holds_store.py`.
  `sched_call_addr_float.py` and `la_float_vars_last.py` add the opt-in
  `-frac2-sched-call-addr-float` and `-frac2-la-float-vars-last` (per-unit models;
  docs/build/compiler-notes.md); `tests/test_sched_call_addr_float.py`, `tests/test_la_float_vars_last.py`.
  `reload_rotation.py` adds the opt-in `-frac2-reload-lone-class-no-rotate` and
  `-frac2-reload-reuse-pseudo-reg` (per-unit models; docs/build/compiler-notes.md);
  `tests/test_reload_rotation.py`.
  `cse_arg_rules.py` adds three opt-in cse/reload_cse switches (per-unit models;
  docs/build/compiler-notes.md); `tests/test_cse_arg_rules.py`.
  `sched2_barrier_hold.py` adds the opt-in `-frac2-sched2-barrier-hold` (per-unit model;
  docs/build/compiler-notes.md); `tests/test_sched2_barrier_hold.py`.
  `l06_rules.py` adds four opt-in PRE/cse/sched2 switches for one Notak function (per-unit
  models; docs/build/compiler-notes.md); `tests/test_l06_rules.py`.
  `d1e8_rules.py` and `d4948_rules.py` add two opt-in switches each (per-unit models;
  docs/build/compiler-notes.md); `tests/test_d1e8_rules.py`, `tests/test_d4948_rules.py`.
  `l00_rules.py` adds three opt-in gcse/loop/cse switches for the L00 ring twins (per-unit
  models; docs/build/compiler-notes.md); `tests/test_l00_rules.py`.
  `b44c0_rules.py`, `d59c8_rules.py` and `d78f0_rules.py` add opt-in gcse/reorg/sched/emit-rtl
  switches for three boot functions (per-unit models; docs/build/compiler-notes.md); tests
  `tests/test_b44c0_rules.py`, `tests/test_d59c8_rules.py`, `tests/test_d78f0_rules.py`.
  `la_fp_const_first.py` adds the opt-in `-frac2-la-fp-const-first` (per-unit model;
  docs/build/compiler-notes.md); `tests/test_la_fp_const_first.py`.
  `gcse_hash_fp_112.py` adds the opt-in `-frac2-gcse-hash-fp-112` (per-unit model;
  docs/build/compiler-notes.md); `tests/test_gcse_hash_fp_112.py`.
  `l04_ad28_rules.py` adds four opt-in global-alloc and sched2 switches (per-unit model;
  docs/build/compiler-notes.md); `tests/test_l04_ad28_rules.py`.
  `cea0_rules.py` adds eleven opt-in switches for func_0034CEA0 (per-unit model;
  docs/build/compiler-notes.md); `tests/test_cea0_rules.py`.
  `cc6b0_rules.py` adds four opt-in switches for func_002CC6B0 (per-unit model;
  docs/build/compiler-notes.md); `tests/test_cc6b0_rules.py`.
  `l04_17308_rules.py` adds eleven opt-in switches for func_L04_00417308 (per-unit model;
  docs/build/compiler-notes.md); `tests/test_l04_17308_rules.py`.
  `l17_rules.py` adds nine opt-in switches for func_L17_003E8A58 (per-unit model;
  docs/build/compiler-notes.md); `tests/test_l17_rules.py`.
  `l05_42b2c0_rules.py` adds eight opt-in switches for func_L05_0042B2C0: seven loop, cse and
  scheduler rules and `-frac2-sched1-order`, an instruction-order hint read from
  `#pragma rac2_sched1_order` (a fakematch mechanism, not a compiler model;
  docs/build/compiler-notes.md); `tests/test_l05_42b2c0_rules.py`.
  `trap_delay_barrier.py` ends reorg's backward delay-slot search at a division guard
  (`trap_if`), as at a jump, as retail's compiler does; it is unconditional too.
  `swap_branch_slots.py` adds the opt-in assembler option `--r5900-swap-branch-slots`: gas
  fills a reorder-mode delay slot from the previous instruction, as the GNU as that built the
  SDK libraries does (this tree's swap guard reads `&&` for `&` and never swaps). SDK units
  pass it as `-Wa,--r5900-swap-branch-slots` (docs/build/compiler-notes.md).
  `inline_li_d.py` makes gas build every `li.d` into a 64-bit general register inline
  (load_register's dli form) instead of pooling the values that lack a zero 16-bit chunk in
  each half in `.lit8`, as the game's own code does; this is the default. The SDK objects
  pool, so `tools/build.py` passes the opt-out `--r5900-pool-li-d` to every `sdk`-profile unit
  (docs/build/compiler-notes.md).
  `convert_frag_memmove.py` makes md_convert_frag slide the chosen macro variant with
  memmove: the absolute form of a base-register load (12 bytes) overlaps the `$gp` form it
  replaces (8 bytes), and a host memcpy that copies backwards lost its `lui`
  (func_00117278; docs/build/compiler-notes.md, "Overlapping variants in md_convert_frag").
  `no_recombine_givs.py` drops strength_reduce's call to `recombine_givs` (loop.c), as the
  gcc-2.95 release branch did, so address givs stay on the giv combine_givs chose, as in
  retail; it is unconditional too. `no_extra_increment_givs.py` adds the opt-in
  `-frac2-no-extra-increment-givs`, the other half of that release-branch change.
  `gcse_unsplit_edges.py` and `keep_block_order.py` add the opt-in
  `-frac2-gcse-unsplit-edges` and `-frac2-keep-block-order`, which leave out two
  Cygnus-local pieces of this tree that GCC 2.95 does not have.

Patch `0057` adds the opt-in `-mastra-split-trunc-slot` switch. It splits the
two-word `truncdisi2` pattern after reload, before delay-slot scheduling, so
the sign-extension can occupy a return slot. The default compiler output is
unchanged. Use the switch only on a dedicated C file in `config/cflags.txt`;
`src/core/mpeg/mpeg_peek_top_bits64.c` is the measured witness.

Patch `0058` adds the opt-in `-mastra-quad-saves` switch. It widens every GPR save slot to
TImode, so the prologue and the epilogue emit `sq`/`lq` as the two measured `src/core` units
are saved, and it keeps the released descending save order for those units (the default profile
keeps the ascending order measured for the 8-byte slots). Without the switch the output is
unchanged. Use it only on a dedicated C file in `config/cflags.txt`; `src/core/libc/vfprintf_stream.c`,
`src/core/libc/malloc.c` and `src/core/libc/sbrk_reentrant.c` are the measured witnesses.

The clear model is enabled per file in `config/cflags.txt`, currently for
`src/levels/shared/gameplay/objects/hypnomatic_update.c`. It is a measured heuristic, including for
nonzero-displacement stores, not proof of a recovered original macro. Qualify
every function in a unit before enabling it there. `-fno-rac2-zero-ti-barrier`
disables it again. `build.sh` runs `tests/test_zero_ti_store.py` against the newly
built tools: selector boundaries, isolated/shared/offset clears, calls, branches
and the default/disabled controls. The host selector tests also run in ordinary
CI; the EE output tests require the public-built compiler, never game data.

The separate `fold_zero_ti_store.py` pass folds a materialized zero only when
the store address is a register with no displacement. Offset stores keep their
`por` producer and register-source `sq`, as measured in the retained vector
helpers. This address rule applies in every scheduling profile; it does not
enable `-frac2-zero-ti-barrier` for additional files. Authored positive and
negative offset controls verify it alongside the zero-displacement controls.

`-frac2-gcse-unsplit-edges` lets gcse's block LCM run on the unsplit flow graph: this tree's
`gcse_main` first splits each critical edge that needs no new jump (Cygnus, 1998), so a
hoisted `%hi` gets a block of its own in front of a label reached only by jumps; GCC 2.95's
does not split, and its PRE inserts at the end of a block. `-frac2-keep-block-order` skips
`cygnus_merge_blocks` (Cygnus, 1998), which moves a block reached only by a jump up behind
its predecessor after the early jump passes; GCC 2.95 has no such pass. A switch whose
default is its last case keeps its `b default` and the default body last with it. Both are
inferred from retail's code, so both are off by default and enabled per file in
`config/cflags.txt`: the gcse switch for `src/levels/02_maktar_nebula/widget_submit_effects.c`
and `src/game/ui/menus/menu_draw_page_style_a.c`, the block-order switch for `src/levels/shared/enemies/receiver_bot_start_sequence.c`,
and both for `src/levels/02_maktar_nebula/actor_advance_cycle_timer.c`. `build.sh` runs
`tests/test_gcse_unsplit_edges.py` and `tests/test_keep_block_order.py` against the newly
built tools: each transformer's insertion points, the case each switch changes, controls
that keep ordinary output, and the default/disabled equality.

`qcopy_pattern.py` adds `-frac2-qcopy`, enabled only for qualified files in
`config/cflags.txt`. It lowers an aligned TImode memory assignment to a grouped
`lq`/`sq` pair with register addresses and a declared `$v0` scratch. Sources
remain ordinary C assignments. The default keeps normal displacement addressing;
`-fno-rac2-qcopy` restores that default. Memory flags and alias sets are retained,
explicitly unaligned accesses take the ordinary path, and no memory barrier is
added. Scalar transfers and zero stores are not selected by this pattern.
Qualify every function in an opted-in unit; address formation alone does not
settle allocation or scheduling. The recipe requires the authored copy controls
and RTL-contract tests, including volatile accesses and integer/FPU branches.

`qcopy_barrier.py` adds `-frac2-qcopy-barrier`, which matters only together with
`-frac2-qcopy` and is enabled only for qualified files in `config/cflags.txt`. Both
schedulers then give the grouped copy the dependences, cost and unit of a volatile asm,
through the block `-frac2-zero-ti-barrier` uses for the clear, so independent instructions
stay on their side of the copy, as they do around retail's copy, most likely an inline-asm
macro. Instructions, operands, register-allocation inputs and memory flags are unchanged,
and `-fno-rac2-qcopy-barrier` disables it again. Without the switch no object of `src/`
changes; forced on in the eight `-frac2-qcopy` units, it changes none of their objects.
Twelve functions (59 places) are the measured witnesses, each a unit of its own with both
switches (docs/build/compiler-notes.md). It models only the schedulers' view of such an asm:
jump2, for one, still deletes a redundant register move across the copy, which a volatile
asm keeps. `tests/test_qcopy_barrier.py` covers the selector, the default/disabled
equality, and authored copies among neighbours, calls, branches and volatile accesses.

`zero_ti_por.py` adds `-frac2-zero-ti-por`, enabled only for qualified files in
`config/cflags.txt`. `rac2_fold_zero_ti_store` then leaves a quadword zero store to `0($sp)`
alone: the zero keeps its `por $rX,$zero,$zero` and the store its register source, as plain C
compiles without the fold, while a store through any other register still folds to `sq $zero`.
Retail clears 396 quadwords with `sq $zero,0(reg)` (263 functions), which the fold models, but
it also stores a `por`-materialised zero at displacement 0 183 times in 153 functions, always to
`0($sp)` and never through another register; 82 of the `sq $zero` stores are to `0($sp)` too,
so the address alone does not decide it and a unit says that its stack clears are plain C.
`-fno-rac2-zero-ti-por` disables it again. Without the switch no object of `src/` changes;
forced on everywhere, it changes only the four units whose functions retail clears `0($sp)`
with `sq $zero`. Five functions are the measured witnesses, each a unit of its own
(docs/build/compiler-notes.md). `tests/test_zero_ti_por.py` covers the transformer's anchors, the
default/disabled equality, and authored zero stores to the stack, through pointers, to a global
and in loops, a function with both kinds, nonzero displacements, shared and live zeros and the
function-value fold.

`hazard_labels.py` adds `-frac2-hazard-labels`, enabled only for qualified files in
`config/cflags.txt`. cc1 then writes `.set rac2_hazard_labels` at the top of its output, and
gas keeps a code label in front of the coprocessor hazard `nop` it inserts after the label
(an FPU compare before its `bc1f`/`bc1t`, an `mtc1` before a reader of the register), where
GNU `as` moves the label behind the nop. Retail has the label on the nop at all 198 such
branch targets, and SN ProDG 2.0's `Ps2EeAs` keeps it there for forward, backward, `j` and
`.word` references alike (docs/build/compiler-notes.md). Without the switch neither program's
output changes. `src/levels/18_damosel/extermibot_update_hits.c` and `src/levels/shared/math/math_store_clamped_complement.c`
are the measured witnesses; forcing the switch on every unit changes only the `.mdebug` of
one `-g` unit. `tests/test_hazard_labels.py` covers the fixed cases and the controls.

`no_annulled_wide_stores.py` adds `-frac2-no-annulled-wide-stores`, enabled only for qualified
files in `config/cflags.txt`. When reorg fills the delay slot of a conditional branch from the
branch's target (`fill_slots_from_thread`, `steal_delay_list_from_target` in `reorg.c`), a store
wider than 32 bits (`sd`, `sq`) no longer goes into the annulled slot of a branch-likely, and
the search of that thread stops at it. `optimize_skip`, which annuls the one instruction a branch
skips, is unchanged. In retail's compiled code the annulled slots hold 2,895 stores and none is
wider than 32 bits, while the other slots hold 547 `sq` and 497 `sd` (docs/build/compiler-notes.md).
Without the switch the output is unchanged, and forcing it on every other game-compiler unit
of `src/` changes no object. `src/levels/23_damosel_orbit/shot_update_hit_check.c` (with
`-frac2-qcopy`) and `src/levels/shared/moby/groups/spinning_parts_group_update.c` (with `-frac2-zero-ti-barrier`)
are the measured witnesses. `tests/test_no_annulled_wide_stores.py` covers both paths and the
controls.

Patch `0052` also preserves the original sign-extending expansion for the isolated
64-bit sign bit and a sign bit followed by a contiguous low run of at least 32
ones. Positive contiguous runs wider than 32 bits, with zero bits at both ends,
use the existing shift-based mask expansion. This includes
`0x0FFFFFFFFFFFFFFE`: three instructions instead of seven. Runs of 32 bits or
fewer retain their previous expansion, including the 20-bit shifted mask used
by already-matched C. Regression controls exercise every shifted long-run
interval, neighboring masks, holes and four destination registers.

Some SDK objects use the zero-extending seed for the isolated sign bit instead.
Patch `0059` adds `--r5900-sign-bit=unsigned` for those measured cases;
`--r5900-sign-bit=signed` explicitly restores the default. Only the isolated
64-bit sign-bit constant changes, from `addiu -1; dsll32 31` to
`ori 0x8000; dsll32 16`. Other constants keep their previous encoding.

Patch `0061` adds the separate opt-in `--r5900-unsigned32-mask=sn` profile.
For the positive 64-bit value `0x00000000ffffffff`, SN's constant loader uses
`addiu -1; dsrl32 0`; the default GNU profile uses `lui 0xffff; dsrl32 0`.
Both produce the same value in two instructions. The option selects only that
seed when loading a 64-bit constant on the R5900. `--r5900-unsigned32-mask=gnu`
explicitly restores the unchanged default; SDK objects are not opted in.

The choice follows [RAC1's public assembler model](https://github.com/OpenRAC/rac1-decomp/blob/1d8228cc0c81da7bc2bdc3e77479ee050e0ef434/tools/ps2eeas_dli.py)
and an independent authored SN assembly control. It does not rewrite compiler
instructions or depend on a function/address. The `test_dli_masks.py` controls
cover three spellings of the positive mask, its neighbors, negative and wider
masks, five registers plus a zero-register selector control, unchanged
word/address macros, option rejection and
composition with the isolated sign-bit profile. Use standard per-file
`-Wa,--r5900-unsigned32-mask=sn` flags and qualify each complete unit and release.

Patch `0062` adds the opt-in `--r5900-la-addend=sn` profile. SN's assembler
builds `la sym+addend` (nonzero addend) as the absolute `lui; addiu` pair even
when the symbol is gp-relative; the bare symbol keeps the single `$gp` addiu.
Loads and stores are not changed (SN's own load/store half would change 17
matched units). `--r5900-la-addend=gnu` restores the default GNU `$gp` form.
`tests/test_la_addend.py` covers both profiles, unchanged loads/stores and
option rejection. Pass it as `-Wa,--r5900-la-addend=sn`.

Pass assembler options per file through standard `-Wa,` syntax in
`config/cflags.txt`, for example:

```text
src/core/libgcc/muldf3.c	sdk -O2 -G2 -ffunction-sections -Wa,--r5900-sign-bit=unsigned
```

Both compiler profiles stop at assembly, so `tools/build.py` separates these
arguments and forwards them to the assembler explicitly. The complete flag
string and assembler binary remain part of the object-cache key. Empty options
are rejected, and the tests exercise actual argument transport for both
frontends, default/explicit profiles, invalid values and unchanged controls.

`no_null_pointer_checks.py` adds `-frac2-no-null-pointer-checks`: the two Cygnus
`delete_null_pointer_checks` calls in rest_of_compilation are skipped, as GCC 2.95 has neither.
With `-frac2-keep-block-order` no block count runs before cse, so a call that ends a block whose
label cse later threads away leaves no `(use (const_int 0))` behind to move through the merged
block (func_L20_002CD928 case 0x7C). It is off by default, enabled per unit in
`config/cflags.txt`, and `-fno-rac2-no-null-pointer-checks` disables it;
`tests/test_no_null_pointer_checks.py` covers the anchors, the default/disabled equality and an
authored check the pass deletes.

`narrow_saves_below.py` adds `-frac2-narrow-saves-below`: with `-mastra-quad-saves`, the GPR
saves at the slot's full width take the upper slots and the saves narrowed by the stock
`register_precision` attribute the lower ones, so `sd $ra` sits below `sq $s0`
(func_L01_00324550, func_L08_00389B68). A frame with one save width is unchanged, and without
`-mastra-quad-saves` the option does nothing. It is off by default, enabled per unit in
`config/cflags.txt`, and `-fno-rac2-narrow-saves-below` disables it;
`tests/test_narrow_saves_below.py` covers the anchors, the default/disabled equality, a
mixed-width frame and a one-width control.

`keep_block_zero_copy.py` adds `-frac2-keep-block-zero-copy`: cse keeps a copy from one
pseudo to another whose value is known to be 0 when the source is set earlier in the same
basic block, instead of folding it to `move $rd,$0` (func_002F7320: `daddu $a3,$t1,$zero`).
A zero learnt in an earlier block is folded as before. It is off by default, enabled per unit
in `config/cflags.txt`, and `-fno-rac2-keep-block-zero-copy` disables it;
`tests/test_keep_block_zero_copy.py` covers the anchors, the default/disabled equality, the
kept copy and a control across a call.

`sticky_volatile_refs.py` adds `-frac2-sticky-volatile-refs`: mark_referenced_resources
(resource.c) keeps `volatil` set at later MEMs and asm operands, as GCC 2.95's `|=` does,
instead of the EE tree's `=`. reorg's forward delay-slot search then stops at a volatile asm
(func_L00_002A9460: the `%lo(D_00189E20)` addiu fills the second call's slot). It is off by
default, enabled per unit in `config/cflags.txt`, and `-fno-rac2-sticky-volatile-refs`
disables it; `tests/test_sticky_volatile_refs.py` covers the anchors, the default/disabled
equality, the stopped search and a control without the asm.

`sticky_volatile_sets.py` gives mark_set_resources (resource.c) the other half of the same GCC
2.95 change (Mark Mitchell, 6 May 1999), and it is the default: `volatil` and `unch_memory`
stay set at later stored MEMs (`|=`) instead of the EE tree's `=`. reorg's backward delay-slot
search from a call then stops at a volatile store even when a plain store lies between it and
earlier insns (func_L00_002A3B88, func_00131DE8: retail leaves the `jal` slot empty). With it,
no matched function of `src/` changes. `-fno-rac2-sticky-volatile-sets` restores the EE
tree's assignment per unit in `config/cflags.txt` (no unit needs it);
`tests/test_sticky_volatile_sets.py` covers the anchors, the default, the explicit opt-out,
that `-frac2-sticky-volatile-refs` alone does not empty the slot, and three controls.

`frame_pointer_liveness.py` adds `-frac2-frame-pointer-liveness`: GCC 2.95's frame-pointer
liveness after reload (John Wehle, 2 June 1999). flow.c's mark_regs_live_at_end, insn_dead_p,
mark_set_1 and mark_used_regs and haifa-sched.c's attach_deaths treat the frame pointers as
always live only before reload or when the function needs a frame pointer, so an ordinary value
in `$fp` gets deaths and reorg can fill a branch slot that sets `$fp` without annulling it
(func_L07_0040EC08, func_L04_00414698: `bne` for `bnel`). It is off by default, enabled per unit
in `config/cflags.txt`, and `-fno-rac2-frame-pointer-liveness` disables it;
`tests/test_frame_pointer_liveness.py` covers the anchors, the default/disabled equality, the
un-annulled slot and controls with `$fp` live at the exit, without `$fp` and with a frame pointer.

`no_static_chain_base.py` adds `-frac2-no-static-chain-base`: alias.c's init_alias_analysis no
longer seeds the static-chain register (`$v0`) or the struct-value register (none on MIPS) with a
base address, as GCC 2.95.3 and later do (Richard Henderson, 22 August 2000). A seeded `$v0` set
from another register after reload has no known base, so sched2 makes every store through it
depend on the prologue's saves; unseeded, it takes the base of its first set, as `$v1` does, and
retail's late saves follow (func_002BA0E0, with `-frac2-frame-pointer-liveness`). In a GNU C
nested function, where `$v0` arrives holding the parent's frame address, neither GCC version is
safe: the 2.95 seed (the default) makes the chain a stack reference that cannot alias an
argument, and without it (2.95.3) a later set of `$v0` in the nested function, such as returning a
local's address, gives every use of the chain that set's stack base. Either way a store through
the chain can pass a store through a pointer argument to the same variable. So the option goes one
step past 2.95.3 for nested functions only: with `current_function_needs_context` it marks the
chain register as seen, so it gets no base at all. It is off by default, enabled per unit in
`config/cflags.txt`, and `-fno-rac2-no-static-chain-base` disables it;
`tests/test_no_static_chain_base.py` covers the anchors, the default/disabled equality, the moved
saves, the store order in two nested functions (both swapped by one GCC version) and controls: a
table too short for saves, a base returned by a call, a nested function's exact output.

`no_extra_increment_givs.py` adds `-frac2-no-extra-increment-givs`: strength_reduce (loop.c)
no longer turns the extra increments of a biv into givs. A cursor advanced several times per
iteration (`*p++ = a; *p++ = b;`) then keeps every increment, store and add in turn, instead of
being split into reduced pointers stepped once per iteration. The FSF disabled this conversion for
the gcc-2.95 release in the same change that disabled giv recombination (Jeffrey A Law,
10 June 1999: "Disable biv->giv translations and giv recombination.  For the release branch
only."); every 2.95.x release ships it as `if (0 && n_extra_increment && ! loop_has_volatile)`.
`no_recombine_givs.py` takes the other half unconditionally. Retail keeps the increments in all
seven loops of func_00284268, which with the option matches without the volatile view it needed
before. The option does not edit check_dbra_loop, which also tests `loop_has_volatile`, but a
loop counter incremented more than once now reaches it with all its increments, so such a loop
counts up as written instead of being reversed (2.95 never converts). Forced on in every other game
unit, it changes no object. It is off by default, enabled per unit in `config/cflags.txt`, and
`-fno-rac2-no-extra-increment-givs` disables it;
`tests/test_no_extra_increment_givs.py` covers the anchors, the default/disabled equality, a
pointer cursor and an index cursor that keep their increments, the twice-incremented counter
and controls: one increment, a volatile read, conditional increments and a reversed loop.

`wide_saves_below.py` adds `-frac2-wide-saves-below`. Without `-mastra-quad-saves`, a saved GPR
whose save is wider than the 8-byte slot (a register the function writes in TImode, which
save_restore_insns saves with `sq`) then takes a 16-byte slot at the bottom of the GPR save
area. The other GPRs keep 8-byte slots above it in register order, and compute_frame_size grows
to match (func_L02_00411D18: `sq $s2,0x620` below `sd $s0,0x630`, frame 0x690). Stock cc1
puts that `sq` in an 8-byte slot, where it overwrites the neighbouring save. The layout comes
from that one witness; the order of two or more wide saves is not evidenced. The mask is taken
while reload runs, from the renumbered insns and `reg_renumber`, and kept for the function, so
the arg-pointer offsets agree with the final frame. A save the prologue then finds wider than
its slot is an error. The widened save mode carries over to later functions of a unit, so the
witness has a file of its own. With `-mastra-quad-saves` the option does nothing. It is off by
default, enabled per unit in `config/cflags.txt`, and `-fno-rac2-wide-saves-below` disables it;
`tests/test_wide_saves_below.py` covers the anchors, the default/disabled equality, one and two
wide saves, stack arguments, a unit-wide carried mode, the quad-save profiles and a control
(docs/build/compiler-notes.md).

`mult_add_no_flatten.py` adds `-frac2-mult-add-no-flatten`: expand_mult_add (expmed.c), which
builds a reduced giv's start for loop.c, folds its `b*m + a` tree with flag_schedule_insns
clear, so the CYGNUS LOCAL reduce_expression_tree_depth (fold-const.c) does not flatten it
there. func_L20_0039F968's source cursor then starts as retail's `x*16 + (i*400 + (D-16))`,
not `(x*16 + i*400) + (D-16)`; FSF 2.95.2 (SN v2.73a) gives the same shape. Forced on in every
game unit, nothing else changes. It is off by default, enabled per unit in `config/cflags.txt`,
and `-fno-rac2-mult-add-no-flatten` disables it; `tests/test_mult_add_no_flatten.py` covers the
anchors, the default/disabled equality, the kept grouping and a control (docs/build/compiler-notes.md).

`keep_float_pun_source.py` adds `-frac2-keep-float-pun-source`. `f32 f; *(s32 *)&f = K;` reaches
cse2 as a set of an integer pseudo g and `(set (subreg:SI (reg:SF f) 0) (reg:SI g))`. With the
option cse_insn leaves that insn's source alone (no constant, no older register with the same
value), and combinable_i3pat refuses it as I3 unless f has a single use, which folds to `li.s` as
before. An f read twice then keeps `lui`/`ori` in a GPR that crosses no call, one `mtc1` into a
saved FPR and a `mov.s` per read, as retail has at every such site. Without it f reads
twice lose g: `li.s` hoisted to the block start, or sched1 splits the SUBREG store and f sits in a
saved GPR with an `mtc1` per read, or, if the reads win FP_REGS, reload drops the `ori` and the
default compiler emits wrong code (a known issue of the EE 2.9 base, also in the SDK compiler).
The rule is inferred from retail: no GCC release has it
(docs/build/compiler-notes.md). It is off by default, enabled per unit in `config/cflags.txt`, and
`-fno-rac2-keep-float-pun-source` disables it; `tests/test_keep_float_pun_source.py` covers the
anchors, the default/disabled equality, the set after the previous call, the one move, the
older-register case, the default's lost `ori` (three reads, reads in a loop, reads across a
branch) against the option's `ori` before `mtc1`, and controls.

Most opt-in switches anchor their `toplev.c` definition and option-table entry and their
`flags.h` declaration on an earlier switch's lines, so `build.sh` runs them in a fixed order and
the `toplev.c` and `flags.h` sums describe the source with all of them applied in that order. Three
pairs share an anchor and run in this order: `frame_pointer_liveness.py`, then
`wide_saves_below.py` (both on the `-frac2-sticky-volatile-refs` lines, so after
`sticky_volatile_refs.py`), `mult_add_no_flatten.py`, then `no_static_chain_base.py` (both on
the `-frac2-wide-saves-below` lines, so after `wide_saves_below.py`), and
`keep_float_pun_source.py`, then `no_extra_increment_givs.py` (both on the
`-frac2-no-static-chain-base` lines, so after `no_static_chain_base.py`). Each inserts right after
its anchor, so swapping the two of a pair changes the sums but not the compiler.
`sticky_volatile_sets.py` anchors on the `-frac2-no-static-chain-base` lines too and runs
after `no_extra_increment_givs.py`. `resource.c` is changed by `sticky_volatile_refs.py`
(mark_referenced_resources) and `sticky_volatile_sets.py` (mark_set_resources) at separate
anchors, and its sum describes both.
`keep_float_pun_source.py` also changes `cse.c`, after `keep_block_zero_copy.py`, and `combine.c`.
`no_extra_increment_givs.py` also changes `loop.c`: its strength_reduce guard is at another place
than `no_recombine_givs.py`'s edit, and the `loop.c` sum describes both.

`build.sh` stops unless `mips.c`, `mips.h`, `mips.md`, `toplev.c`, `flags.h`,
`haifa-sched.c`, `gcse.c`, `flow.c`, `reorg.c`, `reload1.c`, `loop.c`, `cse.c`, `combine.c`, `resource.c`, `expmed.c`, `alias.c` and `tc-mips.c` hash as it
lists. The binaries' own hashes depend on the build host and path, so check a compiler by its
output: `tools/build.py` compiles every matched function to the retail bytes.
