#ifndef _GAME_MGNO_H
#define _GAME_MGNO_H

// Kinds of minigames: MgInfo.type
enum MINIGAME_TYPES {
    MG_TYPE_4P, // everyone for themselves
    MG_TYPE_1VS3, // one against three
    MG_TYPE_2VS2, // two against two
    MG_TYPE_BATTLE, // battle for the coins in the pot
    MG_TYPE_ITEM, // one player for an item
    MG_TYPE_DUEL, // two players
    MG_TYPE_CHANCE_TIME, // not a minigame: Chance Time
    MG_TYPE_BOARD_DUEL // the duel of one of the boards
};

// Numbers of the minigames in the list mgInfoTbl. GwSystem.chosenMinigameIndex is one higher,
// so that 0 means none. The unused numbers have no overlay.
enum MINIGAMES {
    MG_BOWSER_SLOTS,
    MG_ROLL_OUT_THE_BARRELS,
    MG_COFFIN_CONGESTION,
    MG_HAMMER_SLAMMER,
    MG_GIVE_ME_A_BRAKE,
    MG_MALLET_GO_ROUND,
    MG_GRAB_BAG,
    MG_BUMPER_BALLOON_CARS,
    MG_RAKIN_EM_IN,
    MG_UNUSED_9,
    MG_DAY_AT_THE_RACES,
    MG_FACE_LIFT,
    MG_CRAZY_CUTTERS,
    MG_HOT_BOB_OMB,
    MG_BOWL_OVER,
    MG_RAINBOW_RUN,
    MG_CRANE_GAME,
    MG_MOVE_TO_THE_MUSIC,
    MG_BOB_OMB_BARRAGE,
    MG_LOOK_AWAY,
    MG_SHOCK_DROP_OR_ROLL,
    MG_LIGHTS_OUT,
    MG_FILET_RELAY,
    MG_ARCHERIVAL,
    MG_UNUSED_24,
    MG_TOAD_BANDSTAND,
    MG_BOBSLED_RUN,
    MG_HANDCAR_HAVOC,
    MG_UNUSED_28,
    MG_BALLOON_BURST,
    MG_SKY_PILOTS,
    MG_SPEED_HOCKEY,
    MG_CAKE_FACTORY,
    MG_UNUSED_33,
    MG_DUNGEON_DASH,
    MG_MAGNET_CARTA,
    MG_LAVA_TILE_ISLE,
    MG_HOT_ROPE_JUMP,
    MG_SHELL_SHOCKED,
    MG_TOAD_IN_THE_BOX,
    MG_MECHA_MARATHON,
    MG_ROLL_CALL,
    MG_ABANDON_SHIP,
    MG_PLATFORM_PERIL,
    MG_TOTEM_POLE_POUND,
    MG_BUMPER_BALLS,
    MG_UNUSED_46,
    MG_BOMBS_AWAY,
    MG_TIPSY_TOURNEY,
    MG_HONEYCOMB_HAVOC,
    MG_HEXAGON_HEAT,
    MG_SKATEBOARD_SCAMPER,
    MG_SLOT_CAR_DERBY,
    MG_SHY_GUY_SAYS,
    MG_SNEAK_N_SNORE,
    MG_UNUSED_55,
    MG_DRIVERS_ED,
    MG_CHANCE_TIME,
    MG_DESERT_DUEL,
    MG_PIRATE_DUEL,
    MG_HORROR_DUEL,
    MG_SPACE_DUEL,
    MG_MYSTERY_DUEL,
    MG_BOWSER_DUEL,
    MG_BOWSERS_BIG_BLAST,
    MG_LOONEY_LUMBERJACKS,
    MG_TORPEDO_TARGETS,
    MG_DESTRUCTION_DUET,
    MG_DIZZY_DANCING,
    MG_TILE_DRIVER,
    MG_QUICKSAND_CACHE,
    MG_DEEP_SEA_SALVAGE
};

#endif
