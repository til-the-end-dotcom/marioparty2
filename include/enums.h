#ifndef _ENUMS_H_
#define _ENUMS_H_

enum CHARACTER_IMAGES {
    CHAR_NONE = -1,
    CHAR_NONE_2 = 0,
    CHAR_KOOPA_RED = 1,
    CHAR_KOOPA_GREEN = 2,
    CHAR_TOAD = 3,
    CHAR_BOWSER = 4,
    CHAR_BABY_BOWSER = 5,
    CHAR_GOOMBA = 6,
    CHAR_BOO = 7,
    CHAR_STEAMER = 8,
    CHAR_SKELETON_KEY = 9,
    CHAR_PICKER = 10,
    CHAR_MUSHROOM = 11,
    CHAR_GOLDEN_MUSHROOM = 12,
    CHAR_PLUNDER_CHEST = 13,
    CHAR_BOWSER_BOMB = 14,
    CHAR_DUELING_GLOVE = 15,
    CHAR_WARP_BLOCK = 16,
    CHAR_BOO_BELL = 17,
    CHAR_BOWSER_SUIT = 18,
    CHAR_MAGIC_LAMP = 19,
    CHAR_SKELETON_KEY_TRANS_BACKGROUND = 20,
    CHAR_PICKER_TRANS_BACKGROUND = 21,
    CHAR_WIGGLER = 22,
    CHAR_SUSHI = 23,
    CHAR_THWOMP = 24,
    CHAR_SNUFIT = 25,
    CHAR_BOWSER_WESTERN = 26,
    CHAR_BOWSER_PIRATE = 27,
    CHAR_SHY_GUY = 28,
    CHAR_BOB_OMB_BUDDY = 29,
    CHAR_BOWSER_SPACE = 30,
    CHAR_BABY_BOWSER_BANKER = 31, // in bowser land bank
    CHAR_BABY_BOWSER_SHOPKEEPER = 32, //in bowser land shop
    CHAR_METALLIC_BLOOPER = 33,
    CHAR_KAMEK = 34,
    CHAR_BOWSER_MYSTERY = 35,
    CHAR_BOWSER_HORROR = 36,
    CHAR_BOWSER_BOWSER = 37, //bowser land image
    CHAR_MR_I = 38,
    CHAR_WHOMP = 39,
    CHAR_BIG_BOO = 40,
    CHAR_BATTLE_T = 41,
};

// Items: GW_PLAYER.item
enum ITEMS {
    ITEM_NONE = -1,
    ITEM_MUSHROOM = 0,
    ITEM_SKELETON_KEY = 1,
    ITEM_PLUNDER_CHEST = 2,
    ITEM_BOWSER_BOMB = 3,
    ITEM_DUELING_GLOVE = 4,
    ITEM_WARP_BLOCK = 5,
    ITEM_GOLDEN_MUSHROOM = 6,
    ITEM_BOO_BELL = 7,
    ITEM_BOWSER_SUIT = 8,
    ITEM_MAGIC_LAMP = 9
};

// What a board does for the items: MBItemHookSet
enum MB_ITEM_HOOKS {
    MB_ITEM_HOOK_TERESA, // Boo comes and steals
    MB_ITEM_HOOK_MAJIN_LAMP, // the lamp is used
    MB_ITEM_HOOK_WARP_BLOCK, // the players change places
    MB_ITEM_HOOK_ROB_BOX, // the Plunder Chest is used
    MB_ITEM_HOOK_KSUIT_START, // the player becomes Bowser
    MB_ITEM_HOOK_KSUIT_END, // and turns back
    MB_ITEM_HOOK_EAT, // scene of an item that is eaten or put on
    MB_ITEM_HOOK_BELL, // scene of an item that is rung or thrown
    MB_ITEM_HOOK_MAJIN_LAMP_STAR, // the star is bought after the lamp
    MB_ITEM_HOOK_BOMB_GET, // the player gets the Bowser Bomb
    MB_ITEM_HOOK_KOOPA_START, // the turn of Bowser starts
    MB_ITEM_HOOK_KOOPA_WALK, // Bowser walks over a space
    MB_ITEM_HOOK_KOOPA_END, // the turn of Bowser ends
    MB_ITEM_HOOK_RANDOM_ITEM // never called
};

enum SPACE_TYPES {
    SPACE_NONE = 0,
    SPACE_BLUE = 1,
    SPACE_RED = 2,
    SPACE_UNK = 3,
    SPACE_HAPPENING = 4,
    SPACE_GREEN = SPACE_HAPPENING, //includes HAPPENING, CHANCE_TIME, ITEM, BANK, BATTLE, GAME_GUY
    SPACE_CHANCE_TIME = 5,
    SPACE_ITEM = 6,
    SPACE_BANK = 7,
    SPACE_START = 8,
    SPACE_BATTLE = 9,
    SPACE_UNK2 = 10,
    SPACE_UNK3 = 11,
    SPACE_BOWSER = 12,
    SPACE_ARROW = 13,
    SPACE_STAR = 14,
    SPACE_GAME_GUY = 15,
    SPACE_TYPES_TOTAL
};

#endif //_ENUMS_H_