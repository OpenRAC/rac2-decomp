#ifndef ENUMS_BOT_COMMAND_H
#define ENUMS_BOT_COMMAND_H

/* What Clank tells the bots to do (Hero.bot_command). It is picked on the radial menu. */
enum BotCommand {
    BOT_COMMAND_NONE = 0,
    BOT_COMMAND_FOLLOW = 1,
    BOT_COMMAND_STAY = 2,
    BOT_COMMAND_ATTACK = 3, /* Gadgebots only, as is the next one */
    BOT_COMMAND_WORK = 4, /* go into a machine */
    BOT_COMMAND_HAMMER = 5, /* MOBY_CLASS_BOT */
    BOT_COMMAND_BRIDGE = 6, /* Bridgebots */
    BOT_COMMAND_LIFT = 7, /* MOBY_CLASS_BOT_2 */
    BOT_COMMAND_REFUSE = 8 /* the bots turn to the hero; Gadgebots follow again */
};

#endif /* ENUMS_BOT_COMMAND_H */
