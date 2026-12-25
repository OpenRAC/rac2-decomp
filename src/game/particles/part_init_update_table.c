#include "structs/particle.h"

/*
 * KEPT: the func_ names are linker names that point 8 bytes into the function named beside each entry below
 * (config/boot/functions.tsv). Built with -frac2-frame-pointer-liveness and -frac2-no-static-chain-base, for retail's
 * order of the stores (docs/build/compiler-notes.md).
 */
extern void part_update_vector();
extern void part_dispatch_update();
extern void part_update_falling();
extern void part_update_fading_texture();
extern void part_update_fading_effect();
extern void part_update_noop_a();
extern void part_update_scaling();
extern void func_002BB058();
extern void UpdateCollidingEffectParticle();
extern void part_update_growing_fade();
extern void part_update_color_blend();
extern void part_update_fade_in_out();
extern void part_update_sparkle();
extern void part_update_firework();
extern void func_002BC510();
extern void part_update_flash();
extern void func_002BCA10();
extern void part_update_spark();
extern void part_update_falling_drop();
extern void part_update_noop_b();
extern void part_update_pulsing();
extern void func_002BD508();
extern void part_update_bouncing_fade();
extern void part_update_trailing_spark();
extern void part_update_fading_puff();
extern void part_update_source_following();
extern void UpdateCollidingParticle();
extern void part_update_target_following();
extern void part_update_color_ramp();
extern void part_update_glow_pulse();
extern void func_002BEBC8();
extern void func_002BEE78();
extern void part_update_tethered();
extern void func_002BF520();
extern void part_free_when_expired();
extern void part_update_smoke_wisp();
extern void part_update_falling_spark();
extern void part_update_orbiting_glow();
extern void part_update_smoothed_drift();
extern void func_002C00F8();
extern void func_002C0200();
extern void part_update_splitting_spark();
extern void func_002C0C78();
extern void part_update_fading_split_spark();
extern void func_002C14E0();
extern void part_update_color_packed();
extern void part_update_bounded_fade();
extern void part_update_spinning_spark();
extern void func_002C1DB8();
extern void func_002C1E58();
extern void part_update_streak_collision();
extern void part_update_spinning_fall();
extern void part_update_drifting_fade();
extern void part_update_size_tween();
extern void part_update_size_alpha_tween();
extern void part_update_trail_emitter();
extern void part_update_following_moby();
extern void part_update_growing_dim();
extern void func_002C29A8();
extern void part_update_burst_effect();
extern void part_update_view_anchored();
extern void part_update_size_fade();
extern void part_update_joint_following_glow();
extern void part_update_step_fade();
extern void func_002C38A8();
extern void part_update_bouncing_split();
extern void func_002C3B10();
extern void part_update_growing_step_fade();
extern void part_update_attached_spark_emitter();
extern void func_002C43D0();
extern void part_update_attached_rotating();
extern void part_step_fade_timer();
extern void func_002C47F0();
extern void part_update_spinning_frame();
extern void func_002C4B58();
extern void func_002C4D20();
extern void part_update_dragged_falling();
extern void part_update_color_and_timer();
extern void func_002C5070();
extern void UpdateOwnerOrbitingParticle();
extern void func_002C5408();
extern void part_update_shrinking_fade();
extern void part_update_burst_ember();
extern void part_update_split_spark_low_gravity();
extern void part_update_spark_emitting();
extern void func_002C64E0();
extern void part_update_spin_falling();
extern void part_update_keyframed();
extern void part_update_moby_following_emitter();
extern void func_002C6B80();
extern void part_update_spark_trail();
extern void func_002C7058();
extern void func_002C72A8();
extern void part_update_growing_falling();
extern void func_002C7628();
extern void part_update_slowing_fade_2();
extern void part_update_fading_drift_alt();
extern void part_update_size_changing();
extern void part_update_floating_dust();
extern void part_update_falling_drift();
extern void func_002C8350();
extern void part_update_falling_smoke();
extern void part_remove_expired();
extern void part_update_fading_spin();
extern void part_update_fading_falling();
extern void func_002C8888();
extern void part_update_drift();
extern void part_update_color_changing();
extern void part_update_swirling();
extern void func_002C90A0();
extern void (*g_particle_update_table[])();

/* Fills the table of particle update functions, one entry for each particle type. */
void part_init_update_table(void)
{
    g_particle_update_table[PARTICLE_FALLING] = part_update_falling;
    g_particle_update_table[PARTICLE_FADING_TEXTURE] = part_update_fading_texture;
    g_particle_update_table[PARTICLE_FADING_EFFECT] = part_update_fading_effect;
    g_particle_update_table[PARTICLE_NOOP_A] = part_update_noop_a;
    g_particle_update_table[PARTICLE_SCALING] = part_update_scaling;
    g_particle_update_table[PARTICLE_RISING_FADE] = func_002BB058; /* part_update_rising_fade */
    g_particle_update_table[PARTICLE_COLLIDING_EFFECT] = UpdateCollidingEffectParticle;
    g_particle_update_table[PARTICLE_GROWING_FADE] = part_update_growing_fade;
    g_particle_update_table[PARTICLE_COLOR_BLEND] = part_update_color_blend;
    g_particle_update_table[PARTICLE_FADE_IN_OUT] = part_update_fade_in_out;
    g_particle_update_table[PARTICLE_SPARKLE] = part_update_sparkle;
    g_particle_update_table[PARTICLE_FIREWORK] = part_update_firework;
    g_particle_update_table[PARTICLE_DRIFTING] = func_002BC510; /* part_update_drifting */
    g_particle_update_table[PARTICLE_FLASH] = part_update_flash;
    g_particle_update_table[PARTICLE_ANCHORED_FADE] = func_002BCA10; /* part_update_anchored_fade */
    g_particle_update_table[PARTICLE_SPARK] = part_update_spark;
    g_particle_update_table[PARTICLE_FALLING_DROP] = part_update_falling_drop;
    g_particle_update_table[PARTICLE_NOOP_B] = part_update_noop_b;
    g_particle_update_table[PARTICLE_PULSING] = part_update_pulsing;
    g_particle_update_table[PARTICLE_STREAK] = func_002BD508; /* part_update_streak */
    g_particle_update_table[PARTICLE_BOUNCING_FADE] = part_update_bouncing_fade;
    g_particle_update_table[PARTICLE_TRAILING_SPARK] = part_update_trailing_spark;
    g_particle_update_table[PARTICLE_VECTOR] = part_update_vector;
    g_particle_update_table[PARTICLE_FADING_PUFF] = part_update_fading_puff;
    g_particle_update_table[PARTICLE_SOURCE_FOLLOWING] = part_update_source_following;
    g_particle_update_table[PARTICLE_COLLIDING] = UpdateCollidingParticle;
    g_particle_update_table[PARTICLE_TARGET_FOLLOWING] = part_update_target_following;
    g_particle_update_table[PARTICLE_COLOR_RAMP] = part_update_color_ramp;
    g_particle_update_table[PARTICLE_GLOW_PULSE] = part_update_glow_pulse;
    g_particle_update_table[PARTICLE_JOINT_GLOW] = func_002BEBC8; /* part_update_joint_glow */
    g_particle_update_table[PARTICLE_LINKED_EFFECT] = func_002BEE78; /* UpdateLinkedEffectParticle */
    g_particle_update_table[PARTICLE_TETHERED] = part_update_tethered;
    g_particle_update_table[PARTICLE_FOLLOWING_GLOW] = func_002BF520; /* part_update_following_glow */
    g_particle_update_table[PARTICLE_EXPIRING] = part_free_when_expired;
    g_particle_update_table[PARTICLE_SMOKE_WISP] = part_update_smoke_wisp;
    g_particle_update_table[PARTICLE_FALLING_SPARK] = part_update_falling_spark;
    g_particle_update_table[PARTICLE_ORBITING_GLOW] = part_update_orbiting_glow;
    g_particle_update_table[PARTICLE_SMOOTHED_DRIFT] = part_update_smoothed_drift;
    g_particle_update_table[PARTICLE_FADING_DRIFT] = func_002C00F8; /* part_update_fading_drift */
    g_particle_update_table[PARTICLE_SOURCE_SHIMMER] = func_002C0200; /* part_update_source_shimmer */
    g_particle_update_table[PARTICLE_SPLITTING_SPARK] = part_update_splitting_spark;
    g_particle_update_table[PARTICLE_TIMER_UNLESS_PERMANENT] = func_002C0C78; /* part_update_timer_unless_permanent */
    g_particle_update_table[PARTICLE_FADING_SPLIT_SPARK] = part_update_fading_split_spark;
    g_particle_update_table[PARTICLE_SMOKE] = func_002C14E0; /* part_update_smoke */
    g_particle_update_table[PARTICLE_COLOR_PACKED] = part_update_color_packed;
    g_particle_update_table[PARTICLE_BOUNDED_FADE] = part_update_bounded_fade;
    g_particle_update_table[PARTICLE_SPINNING_SPARK] = part_update_spinning_spark;
    g_particle_update_table[PARTICLE_SLOWING_FADE] = func_002C1DB8; /* part_update_slowing_fade */
    g_particle_update_table[PARTICLE_COLOR_TWEEN] = func_002C1E58; /* part_update_color_tween */
    g_particle_update_table[PARTICLE_STREAK_COLLISION] = part_update_streak_collision;
    g_particle_update_table[PARTICLE_SPINNING_FALL] = part_update_spinning_fall;
    g_particle_update_table[PARTICLE_DRIFTING_FADE] = part_update_drifting_fade;
    g_particle_update_table[PARTICLE_SIZE_TWEEN] = part_update_size_tween;
    g_particle_update_table[PARTICLE_SIZE_ALPHA_TWEEN] = part_update_size_alpha_tween;
    g_particle_update_table[PARTICLE_TRAIL_EMITTER] = part_update_trail_emitter;
    g_particle_update_table[PARTICLE_FOLLOWING_MOBY] = part_update_following_moby;
    g_particle_update_table[PARTICLE_GROWING_DIM] = part_update_growing_dim;
    g_particle_update_table[PARTICLE_DRIFTING_SPARK] = func_002C29A8; /* part_update_drifting_spark */
    g_particle_update_table[PARTICLE_BURST_EFFECT] = part_update_burst_effect;
    g_particle_update_table[PARTICLE_VIEW_ANCHORED] = part_update_view_anchored;
    g_particle_update_table[PARTICLE_SIZE_FADE] = part_update_size_fade;
    g_particle_update_table[PARTICLE_JOINT_FOLLOWING_GLOW] = part_update_joint_following_glow;
    g_particle_update_table[PARTICLE_STEP_FADE] = part_update_step_fade;
    g_particle_update_table[PARTICLE_TIMER] = func_002C38A8; /* part_update_timer */
    g_particle_update_table[PARTICLE_BOUNCING_SPLIT] = part_update_bouncing_split;
    g_particle_update_table[PARTICLE_COLLIDING_SPARK] = func_002C3B10; /* UpdateCollidingSpark */
    g_particle_update_table[PARTICLE_GROWING_STEP_FADE] = part_update_growing_step_fade;
    g_particle_update_table[PARTICLE_ATTACHED_SPARK_EMITTER] = part_update_attached_spark_emitter;
    g_particle_update_table[PARTICLE_MOBY_JOINT_EFFECT] = func_002C43D0; /* part_update_moby_joint_effect */
    g_particle_update_table[PARTICLE_ATTACHED_ROTATING] = part_update_attached_rotating;
    g_particle_update_table[PARTICLE_STEP_FADE_TIMER] = part_step_fade_timer;
    g_particle_update_table[PARTICLE_ATTRACTED] = func_002C47F0; /* part_update_attracted */
    g_particle_update_table[PARTICLE_SPINNING_FRAME] = part_update_spinning_frame;
    g_particle_update_table[PARTICLE_FALLING_GROUND] = func_002C4B58; /* part_update_falling_ground */
    g_particle_update_table[PARTICLE_OWNER_FOLLOWING_SPARK] = func_002C4D20; /* UpdateOwnerFollowingSpark */
    g_particle_update_table[PARTICLE_DRAGGED_FALLING] = part_update_dragged_falling;
    g_particle_update_table[PARTICLE_COLOR_AND_TIMER] = part_update_color_and_timer;
    g_particle_update_table[PARTICLE_SCALED_COLOR] = func_002C5070; /* part_update_scaled_color */
    g_particle_update_table[PARTICLE_OWNER_ORBITING] = UpdateOwnerOrbitingParticle;
    g_particle_update_table[PARTICLE_ANCHORED_FADING] = func_002C5408; /* part_update_anchored_fading */
    g_particle_update_table[PARTICLE_SHRINKING_FADE] = part_update_shrinking_fade;
    g_particle_update_table[PARTICLE_BURST_EMBER] = part_update_burst_ember;
    g_particle_update_table[PARTICLE_SPLIT_SPARK_LOW_GRAVITY] = part_update_split_spark_low_gravity;
    g_particle_update_table[PARTICLE_SPARK_EMITTING] = part_update_spark_emitting;
    g_particle_update_table[PARTICLE_PULSING_2] = func_002C64E0; /* part_update_pulsing_2 */
    g_particle_update_table[PARTICLE_DISPATCHED] = part_dispatch_update;
    g_particle_update_table[PARTICLE_KEYFRAMED] = part_update_keyframed;
    g_particle_update_table[PARTICLE_MOBY_FOLLOWING_EMITTER] = part_update_moby_following_emitter;
    g_particle_update_table[PARTICLE_SPIN_FALLING] = part_update_spin_falling;
    g_particle_update_table[PARTICLE_MOBY_ATTACHED] = func_002C6B80; /* part_update_moby_attached */
    g_particle_update_table[PARTICLE_SPARK_TRAIL] = part_update_spark_trail;
    g_particle_update_table[PARTICLE_TRAIL] = func_002C7058; /* UpdateParticleTrail */
    g_particle_update_table[PARTICLE_DELAYED_SIZE_ALPHA] = func_002C72A8; /* part_update_delayed_size_alpha */
    g_particle_update_table[PARTICLE_DISPATCHED_93] = part_dispatch_update;
    g_particle_update_table[PARTICLE_GROWING_FALLING] = part_update_growing_falling;
    g_particle_update_table[PARTICLE_STRETCHED_STREAK] = func_002C7628; /* part_update_stretched_streak */
    g_particle_update_table[PARTICLE_SLOWING_FADE_2] = part_update_slowing_fade_2;
    g_particle_update_table[PARTICLE_FADING_DRIFT_ALT] = part_update_fading_drift_alt;
    g_particle_update_table[PARTICLE_SIZE_CHANGING] = part_update_size_changing;
    g_particle_update_table[PARTICLE_FLOATING_DUST] = part_update_floating_dust;
    g_particle_update_table[PARTICLE_FALLING_DRIFT] = part_update_falling_drift;
    g_particle_update_table[PARTICLE_ORBITING] = func_002C8350; /* part_update_orbiting */
    g_particle_update_table[PARTICLE_FALLING_SMOKE] = part_update_falling_smoke;
    g_particle_update_table[PARTICLE_EXPIRING_2] = part_remove_expired;
    g_particle_update_table[PARTICLE_FADING_SPIN] = part_update_fading_spin;
    g_particle_update_table[PARTICLE_FADING_FALLING] = part_update_fading_falling;
    g_particle_update_table[PARTICLE_FLYING] = func_002C8888; /* part_update_flying */
    g_particle_update_table[PARTICLE_DRIFT] = part_update_drift;
    g_particle_update_table[PARTICLE_COLOR_CHANGING] = part_update_color_changing;
    g_particle_update_table[PARTICLE_SWIRLING] = part_update_swirling;
    g_particle_update_table[PARTICLE_GROWING_FADING] = func_002C90A0; /* part_update_growing_fading */
}
