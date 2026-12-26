#ifndef DATA_TYPES_H
#define DATA_TYPES_H

/* The records src/data/ defines, as the functions that read them declare them. A pointer is
 * `void *` here: only its size matters to the data. Words128 stands for a 128-bit integer,
 * which this compiler has no number for. */

typedef struct {
    f32 x, y, z, w;
} QuadPoint;

typedef struct {
    s16 x;
    u16 f02;
    s16 f04;
    s16 f06;
    s16 f08;
    s16 f0A;
    s16 f0C;
    s16 h;
    s16 f10;
    u16 flags;
    s16 f14;
    s16 f16;
} MenuBox;

typedef struct {
    s32 xy[8][2];
} RadialPositions;

typedef struct {
    s32 ids[8];
} RadialLabels;

typedef struct {
    f32 ax, bx, ay, by;
} UiMapCoefficients;

typedef struct {
    s32 w[3];
} Ord3;

typedef struct {
    s32 colors[6];
} BurstColors;

typedef struct {
    u32 word[4];
} Words128 __attribute__((aligned(16)));

typedef union {
    Words128 bits;
    f32 f[4];
} UiVector;

typedef struct {
    f32 x, y, z;
} ControllerParamVector;

typedef struct {
    char *s[6];
} PriceSeparators;

typedef struct {
    f32 v[4];
} GravityTable;

typedef struct {
    u8 pad[6];
    s16 index;
    u8 tail[2];
} InputEntry;

typedef struct {
    u8 pad[6];
    s16 id;
    s16 tail;
} SelectionRow;

typedef struct {
    s16 v[5];
} SelectionEntry;

typedef struct {
    s16 text;
    s16 action;
    s32 value;
    s16 text2;
    u16 fadeTimer;
} ListEntry;

typedef struct {
    s32 v[8];
} CheatIdTable;

typedef struct {
    s32 v[7];
} CheatStringTable;

typedef struct {
    u8 bytes[16];
} MenuCorners;

typedef struct {
    s32 values[6];
} LanguageOffsets;

typedef struct {
    s32 left, top, right, bottom;
} PromptBounds;

typedef struct {
    u8 f0;
    u8 f1;
    u8 item;
    u8 cost;
} ShopEntry;

typedef struct {
    f32 u, v;
} EffectUV;

typedef struct {
    f32 f[4];
} EffectRow;

typedef struct {
    s32 value[5];
} ShopSlotValueTable;

typedef struct {
    s32 words[5];
} ShopCloseTable;

typedef struct {
    s32 ids[5];
} PreviewClasses;

typedef struct {
    f32 x, y;
} ScreenPoint;

typedef struct {
    s32 ids[2];
} OptionPair;

typedef struct {
    s32 ids[3];
} OptionTriple;

typedef struct {
    u32 lo;
    u32 hi;
} RadialWordPair;

typedef struct {
    u32 values[4];
} MenuColourQuad;

typedef struct {
    s32 v[4];
} GridMenuValues;

typedef struct {
    f32 x;
    f32 y;
} vec2;

typedef struct {
    f32 values[3];
} StageFloatTable;

typedef struct {
    s32 values[3];
} StageIntTable;

typedef struct {
    char tag[4];
} MpegPacketHeader;

typedef struct {
    s32 f0, f1, f2, f3, f4;
} QuadEntry;

typedef struct {
    s32 id;
    s32 value;
} MappingEntry;

typedef struct {
    s32 active;
    s32 timer;
    char pad08[0x18];
    s32 entryIndex;
    s32 unk24;
} SubtitleStateRecord;

typedef struct {
    u32 value;
    u8 pad[0x14];
    u32 id;
} WeaponMenuSlot;

typedef struct {
    s32 unk00;
    s32 unk04;
    u8 pad08[0x18];
    s32 unk20;
    s32 unk24;
    u8 pad28[0x3C];
    s32 key;
    u8 pad68[4];
    s32 unk6C;
    u8 pad70[0xC];
    s32 unk7C;
    u8 pad80[0x10];
} HudSlot;

typedef struct {
    f32 x0, y0, x1, y1, u0, v0, u1, v1;
} UiMapEndpoints;

typedef struct {
    char unknown[32];
    f32 scale[3];
} BlastEffect;

typedef struct {
    char pad00[0xE8];
    void *focus;
} MenuPage;

typedef struct {
    u8 pad0[0x20];
    s32 width;
    s32 height;
    u8 pad28[8];
    s32 flags;
    void *items;
    u8 pad38[8];
    s32 selected_entry;
} MenuDescriptor;

typedef struct {
    char reserved00[0x44];
    s32 state;
    char reserved48[0x8];
    s32 handle;
    s32 last;
    s32 current;
} MenuCursorObject;

typedef struct {
    char reserved00[0x44];
    s32 f44;
    s32 f48;
    s32 f4c;
    s32 f50;
    s32 f54;
    s32 f58;
} MenuFields;

typedef struct {
    s16 a, b, c, id, e;
} MenuGridEntry;

typedef struct {
    char pad[0x34];
    s32 f34;
    s32 f38;
    s32 f3C;
} PagePreview;

typedef struct {
    char reserved00[0x58];
    s32 value;
} MenuCounter;

typedef struct {
    char reserved00[0x34];
    s32 value;
    s32 reserved38;
    s32 motion;
} MenuSelection;

typedef struct {
    s16 id;
    s16 active;
    char pad[8];
} MenuSlot;

typedef struct {
    char pad0[0x3C];
    s32 w3C;
} PreviewDisplay;

typedef struct {
    char pad0[0x44];
    s32 f44;
    char pad48[8];
    s32 f50;
    s32 f54;
    s32 f58;
} MenuHighlightState;

typedef struct {
    s32 value;
    s32 id;
    s32 a;
    s32 b;
    s32 c;
} CheatListEntry;

typedef struct {
    char p00[0x12C];
    s32 f12c;
} SaveScreen_2;

typedef struct {
    s32 text_id;
    s32 unk04;
    void *data;
    s32 unk0C;
    s32 unk10;
} MenuEntry;

typedef struct {
    char header[0x40];
    MenuEntry entries[3];
} Menu;

typedef struct {
    u16 id, reserved, value;
    char rest[6];
} SourceEntry;

typedef union {
    Words128 q;
    f32 f[4];
    s32 i[4];
} Vec4;

typedef struct {
    char pad[0x28];
    s32 mul, max, far_int, near_int;
} FogRegs2P;

typedef struct {
    u8 u, v;
    s8 top, adv;
} FontGlyph;

typedef struct {
    s32 key;
    s32 value;
} LookupTableEntry;

typedef struct {
    s32 first, second, third;
    f32 scale;
} MapSpot;

typedef struct {
    s16 vertex, uv;
} FaceCorner;

typedef struct {
    FaceCorner corner[4];
} QuadFace;

typedef struct {
    s16 f0;
    s16 text;
    s16 f4;
} TextEntry;

typedef struct {
    s32 value, displayChoice, selectionMask, requiredBits, unused;
} PreviewChoice;

typedef struct {
    s32 classId;
    void *update;
    void *aux;
} ClassDispatchRecord;

typedef struct {
    s32 (*entry[5])(char *, char *);
} Dispatch70838;

typedef struct {
    s32 v[12];
} Blob;



typedef struct {
    s32 x, y;
} TextOffset;

typedef struct {
    s32 x,y;
} MenuIntegerPair;

typedef struct {
    void *slot[6];
    s32 flag;
} SlotTable;


typedef struct {
    s32 key;
    s32 values[3];
} Func_002F7320Row;

typedef struct {
    s32 value[36];
} Table36_7738;

typedef struct {
    s32 value[38];
} Table38_7738;

typedef struct {
    s32 value[13];
} Table13_7738;

typedef struct {
    s16 key;
    u8 a;
    u8 b;
} TableEntry;

typedef struct {
    f32 scale[5];
} PlayerDamageScale;

typedef struct {
    s32 w[9];
} EffectBufferRecord;

typedef struct {
    u32 items[5];
} NativeTable20;

typedef struct {
    s32 x[4];
} IndexMap;

typedef struct {
    u32 word[4];
} PanelColors;

typedef struct {
    s32 words[2];
} Pair;

typedef struct {
    s32 color[4];
} ParticleUpdateColors;

typedef struct {
    s32 index[2];
} JointPair;

typedef struct {
    s32 color[6];
} EffectPalette;

typedef struct {
    s32 v[6];
} EffectSix;

typedef union {
    Words128 q;
    f32 v[4];
} Vector;

typedef struct {
    s32 x, y, z;
} EffectAngles;

typedef struct {
    s32 c[5];
} Colors;

typedef struct {
    s32 a, b, c;
} AimConfig;

typedef struct {
    void *p[2];
} SeekerInfoPair;

typedef struct {
    s32 index[8];
} GroundProbeOrder;

typedef struct {
    u32 words[5];
} AimQueryConfig;

typedef struct {
    u32 values[6];
} BurstColors_2;

typedef struct {
    f32 r, g, b;
} Color;

typedef union {
    u32 value;
    u8 bytes[4];
} StripColor;

typedef struct {
    u32 color[2];
} EffectPalette_2;

typedef union {
    Words128 q;
    f32 f[4];
} Vec;

typedef struct {
    s32 ignored[3];
} CollisionShape;

typedef union {
    Words128 quad;
    f32 f[4];
} Vector_2;

typedef struct {
    s32 a, b;
} PAIR8;

typedef struct {
    f32 values[5];
} BlendPrefix;

typedef struct {
    s32 w[11];
} Rec2C;

typedef struct {
    u8 row;
    u8 col;
    s16 weight;
} WeightTap;

typedef struct {
    Vec rotation, position, alternate_rotation, alternate_position;
} PreviewPose;

typedef struct {
    s32 key;
    u32 color;
} MenuColor;

typedef struct {
    s16 selected[4];
    s32 colors[4][4];
    f32 rate;
    void *vertices;
    s16 (*indices)[8];
    f32 (*uv)[2];
    s16 count;
    s16 unknown5a;
    f32 scroll;
} TrailTemplate;

typedef struct {
    u8 b[0x10];
} TargetRecord;

typedef struct {
    u8 b0,b1,b2,b3;
    u16 s4,s6,s8,s10,s12;
    u8 e,f;
} RumbleWave;

typedef f32 RenderVec5BD8[4]__attribute__((aligned(16)));

typedef struct {
    char pad[0x20];
    f32 x, y, z;
} BurstLight;

typedef union {
    Words128 word;
    f32 v[4];
} Vector_3;

typedef struct {
    s16 id, animation;
    f32 scale;
} StartupEntry;

typedef struct {
    StartupEntry entries[13];
} StartupTable;

typedef struct {
    Words128 q[5];
} V1306Packet;

typedef struct {
    Vec4 v;
    char rest[0x40];
} EffectTemplate;


typedef struct {
    s32 items[21];
} SoundIndexTable;

typedef struct {
    s32 x;
    s32 y;
} MenuLabelOffset;

typedef struct {
    f32 a, b;
} Pair_2;

typedef struct {
    f32 offset[4];
    u8 colors[16];
    f32 radius[3], intensity, falloff;
    s32 value34, value38;
    u8 options[4];
    u16 timers[4];
    u8 flags48, flags49;
} BurstFlashTemplate;

typedef struct {
    u8 bytes[24];
} SweepRecord;

typedef struct {
    f32 x,y;
} MenuFloatPair;

typedef struct {
    f32 f[2];
} L02Pair2;

typedef struct {
    s32 a;
    s32 b;
} L02Pair;

typedef struct {
    s32 lo;
    s32 hi;
} L02Range_C4ED8;

typedef struct {
    f32 a;
    f32 b;
} L02Pair_C4ED8;

typedef struct {
    s32 type;
    s32 first;
    s32 second;
    s32 flag;
} PathEntry;

typedef struct {
    Words128 v;
} FollowerColorVector;

typedef struct {
    s32 a,b,c,d,alpha;
} WaterAlphaState;

typedef struct {
    s16 vertex, texture;
} SpriteIndex;

typedef struct {
    s32 object_class, screen_range;
    f32 world_range;
} TargetRule;

typedef struct {
    void *colorRange;
    void *sizeRange;
    s16 *frameRange;
    s32 reserved;
    s32 frameCount;
    f32 speed;
} ParticleSettings;

typedef struct {
    L02Pair r[2];
} L02Ranges_CF1B8;

typedef struct {
    char x[10];
} Sequence;

typedef struct {
    f32 x,y,z,w;
} RenderVec;

typedef union {
    u8 b[0x48];
    s32 i[0x12];
    f32 f[0x12];
} Params;

typedef struct {
    Words128 v[3];
} HoverbikeAxes;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} SkyShellHeights;

typedef struct {
    void *colours;
    void *sizes;
    void *lifetimes;
    s32 kind;
    s32 count;
    f32 acceleration;
} EffectParameters24;

typedef struct {
    u32 colour, field04, field08;
    u16 lifetime, reserved;
} EffectParameters16;

typedef struct {
    u32 v[6];
} HomingUpdateColors;

typedef struct {
    s32 v[5];
} B1202Five;

typedef struct {
    s32 values[5];
} TrailParticleTypes;

typedef struct {
    f32 values[10];
} TrailParticleSizes;

typedef struct {
    s32 v[9];
} InitValues;

typedef struct {
    Words128 rotation;
    f32 pad[2];
    f32 fov;
    f32 unused;
} CameraPreset;

typedef struct {
    s32 v[2];
} ParticleColors99268;

typedef struct {
    s32 *colors;
    s16 *sizes;
    s16 *range;
    s32 unknown0C;
    s32 lifetime;
    f32 jitter;
} ParticleSettings_2;

typedef struct {
    f32 acceleration, deceleration, speed;
} MotionSettings_L13;

typedef struct {
    Words128 rows[3];
} Triangle;

typedef struct {
    void * colours;
    void * sizes;
    void * frames;
    s32 kind;
    s32 count;
    f32 acceleration;
} ParticleSettings_3;

typedef struct {
    u8 pad000[0x100];
    f32 f100;
    f32 f104;
} PadStateRecord;

typedef struct {
    char pad[0x10C];
    f32 axis;
    char pad110[8];
    f32 negative, positive;
    char pad120[0x80];
    s32 buttons;
} PlayerControl;

typedef struct {
    u64 pad0[2];
    u64 frame1;
    u64 pad18;
    u64 frame2;
    u64 pad28;
    u64 zbuf1;
    u64 pad38;
    u64 zbuf2;
    u64 pad48;
    u64 xyoffset1;
    u64 pad58;
    u64 xyoffset2;
    u64 pad68;
    u64 scissor1;
    u64 pad78;
    u64 scissor2;
} GsDrawEnvRegs;

typedef struct {
    char pad0[0x12];
    u8 cur;
} Level;

typedef struct {
    char pad[10];
    u8 index;
} LoaderSelection;

typedef struct {
    u8 pad[3];
    u8 active;
} OwnerFlagView;

typedef struct {
    s32 color;
    s32 color2;
    s32 altColor;
    s32 altColor2;
    f32 x[2];
    f32 y[2];
    f32 z[2];
    f32 radialDiv;
    f32 verticalDiv;
    s32 count;
    f32 height;
    f32 radialSpeed;
    f32 verticalSpeed;
    f32 outer;
    f32 inner;
    f32 velW;
    f32 accW;
} ParticleConfig;

typedef struct {
    f32 v[10];
} L02_Table10;

typedef struct {
    f32 uv[8];
} EffectUV_2;

typedef struct {
    u32 word[5];
} EffectPalette_3;

typedef struct {
    Vector_2 vertex[4];
} EffectQuad;

typedef struct {
    s32 i[2];
} SparkColours;

typedef struct {
    u8 b[4];
} SparkKinds;

typedef struct {
    u8 b[2];
} BeamLayers;

typedef struct {
    u32 rgba[2];
} BeamColours;

typedef struct {
    f32 point[3][4][4];
} StripGeometry;

typedef struct {
    ScreenPoint p[2];
} WaveRates;

typedef f32 Vector_4[4];

typedef struct {
    f32 position[4];
    s32 frame;
    f32 radius;
    f32 shake;
    s32 pad1C;
} TaboraEffectEntry;

typedef union {
    u16 h;
    s32 w;
} U16S32;

typedef union {
    f32 f[4];
    Words128 q;
} TurretVec;

typedef struct {
    f32 x,y,z;
} FadeColor;

typedef struct {
    u8 b[8];
} P1078;

typedef struct {
    char pad[0x20];
    f32 scale[3];
} BurstSphere;

typedef union {
    Words128 q;
    struct {
    f32 x, y, z, w;
} f;
} V;

typedef struct {
    s16 vertex;
    s16 uv;
    s16 pad;
} L12Corner;

typedef struct {
    Words128 row[4];
} Matrix64;

typedef struct {
    Words128 v[4];
} PrisonMatrix;

typedef struct {
    s32 x, y;
    f32 z;
} Record_2;

typedef struct {
    s16 position,uv,color;
} GornCorner;

typedef struct {
    s16 row[8][4];
} RowTablePrefix;

typedef struct {
    f32 lowAcceleration, highAcceleration, lowSpeed, highSpeed, deceleration;
} SteeringRateSettings;

typedef struct {
    s32 *colorRange;
    s16 *sizeRange;
    s16 *frameRange;
    u32 unknown0C;
    s32 frameCount;
    f32 speed;
} ParticleSettings_4;

typedef struct {
    f32 value[16];
} InitValues_2;

typedef struct {
    f32 position[4];
    s32 time;
    f32 scale;
    s32 cameraRelative;
    f32 shake;
} ExplosionSpot;

typedef struct {
    s32 id, offsets[2], size;
} WaterHeaderSlot;

typedef struct {
    s32 v[3];
} L23Table3;

typedef struct {
    s16 a;
    s16 b;
} L23Corner;

typedef struct {
    s32 action[4];
} ActionChoices;

typedef struct {
    char b[0xC];
} Cfg12;

/* One of the 40 items attached to the hero: its rotation and its position, each with its speed
 * and its target. */
typedef struct {
    u8 pad00;
    u8 attached;
    u8 pad02[0x1E];
    f32 saved_pose[4];
    u8 pad30[0x10];
    f32 rot[4];
    f32 rot_vel[4];
    f32 rot_target[4];
    f32 pos[4];
    f32 pos_vel[4];
    f32 pos_target[4];
    s32 fA0;
    f32 fA4;
    f32 fA8;
    f32 fAC;
} HeroItemAttach;

typedef struct {
    u8 pad00[0x10];
    s32 mul;
    s32 far_int;
    s32 near_int;
    u8 pad1C[0x44];
    f32 constants[3][4];
    u8 pad90[0x10];
    s32 x;
    s32 y;
    u8 padA8[8];
} FogPacket;

/* A menu page: the rectangle of each panel, the page the back button opens, the panel taking
 * input and the panels. */
typedef struct {
    s32 bounds[14][4];
    void *back;
    s32 fE4;
    void *focus;
    void *panels[14];
    s32 f124;
    s32 pending_focus;
    s32 f12C;
} MenuPageData;

/* A panel of a menu page. The words from 0x34 are each kind's own: a text or the rows of a
 * list, the selected row, a timer. Four lengths are used. */
typedef struct {
    void *handlers[4];
    s32 flags;
    s32 pad14;
    s32 x, y, width, height;
    s32 pad28[2];
    s32 mode;
} MenuPanelHead;

typedef struct {
    MenuPanelHead head;
    s32 own[7];
} MenuPanel50;

typedef struct {
    MenuPanelHead head;
    s32 own[8];
} MenuPanel54;

typedef struct {
    MenuPanelHead head;
    s32 own[9];
} MenuPanel58;

typedef struct {
    MenuPanelHead head;
    s32 own[13];
} MenuPanel68;

typedef struct {
    s16 text_id;
    s16 enabled;
    s32 action;
    s16 secondary_text_id;
    s16 fade_timer;
} MenuRow;

/* The save page, the page after it and their panels: own[3] of the first panel is the cursor
 * D_0025E9E0. */
typedef struct {
    MenuPageData page;
    MenuPanel50 slots;
    MenuPanel58 list;
    MenuPageData page_2;
    MenuPanel58 list_2;
} SaveScreens;

/* The rows of the unlock menu, their panels, and the five pages the rows open, each before its
 * panels and their lists. own[0] of panels_120[1] is the text D_0025ED8C. */
typedef struct {
    MenuRow rows[10];
    MenuPanel58 panel_078;
    MenuPanel50 panel_0D0;
    MenuPanel68 panels_120[2];
    MenuPageData page_1F0;
    MenuPanel58 panels_320[2];
    MenuPanel68 panel_3D0;
    MenuRow rows_438[31];
    s32 pad5AC;
    s32 texts_5B0[60];
    MenuPanel58 panels_6A0[2];
    MenuPageData page_750;
    MenuPanel58 panel_880;
    MenuPanel54 panel_8D8;
    s32 rows_92C;
    MenuPanel68 panel_930;
    MenuPageData page_998;
    MenuPanel68 panel_AC8;
    MenuPanel58 panel_B30;
    MenuPanel50 panel_B88;
    s32 texts_BD8[30];
    MenuPanel58 panel_C50;
    MenuPageData page_CA8;
    MenuPanel58 panel_DD8;
    MenuPanel50 panel_E30;
    MenuPanel68 panel_E80;
    MenuPanel50 panel_EE8;
    MenuPageData page_F38;
    MenuPanel58 panel_1068;
} UnlockMenu;

#endif /* DATA_TYPES_H */
