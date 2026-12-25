#ifndef _GAME_SYSFLAG_H
#define _GAME_SYSFLAG_H

// Flags of the game for _CheckFlag, _SetFlag and _ClearFlag.
// Flags 0 to 0x3F belong to the whole game, flags from 0x40 on to the board game that is being played.
// Numbers that are missing here have no name yet.
enum SYSTEM_FLAGS {
    FLAG_BOARD_SAVED = 0, // the board game that is played has a save: it is loaded at the start and given up at the end
    FLAG_BOWSER_LAND_OPEN = 1, // the sixth board can be chosen
    FLAG_STEREO = 2, // the sound is stereo, not mono
    FLAG_DICE_SLOW = 3, // the next dice block only has the numbers 1 to 3, set when a curse ends
    FLAG_DICE_NONE = 4, // the next dice block shows no numbers, set while the Warp Block picks a player
    FLAG_WESTERN_LAND_CLEAR = 5, // a game on this board was played to the end
    FLAG_PIRATE_LAND_CLEAR = 6,
    FLAG_HORROR_LAND_CLEAR = 7,
    FLAG_SPACE_LAND_CLEAR = 8,
    FLAG_MYSTERY_LAND_CLEAR = 9,
    FLAG_BOWSER_LAND_CLEAR = 0xA,
    FLAG_CREDITS_SEEN = 0xB, // opens more choices in the option room
    FLAG_COASTER = 0xC, // the Mini-Game Coaster is being played: one human player, who has to win
    FLAG_STADIUM = 0xD, // the Mini-Game Stadium is being played: coins only, no stars
    FLAG_COASTER_LAST_GAME = 0xE, // the duel at the end of the hard course
    FLAG_COASTER_EASY_CLEAR = 0xF,
    FLAG_COASTER_NORMAL_CLEAR = 0x10, // item minigames are for sale and the hard course is open
    FLAG_COASTER_HARD_CLEAR = 0x11, // battle minigames are for sale
    FLAG_BOARD_EXIT = 0x12, // the board is left for a screen that does not come back to it; set, but never read
    FLAG_MG_FREE = 0x13, // a minigame that was started from Mini-Game Land, without a board
    FLAG_OPTION_EXTRA_SEEN = 0x14, // the additions to the option room have been explained
    FLAG_PRACTICE = 0x15, // practice of a minigame, from its introduction
    FLAG_COASTER_WON = 0x16, // the last minigame of the coaster was won
    FLAG_BOARD_GAME = 0x17, // a normal game on one of the boards
    FLAG_MG_LAND_SEEN = 0x18, // Mini-Game Land has been visited
    FLAG_DEBUG_MENU = 0x19, // the game was started from the debug menu
    FLAG_ENDING_REPLAY = 0x1A, // the ending was started from the option room
    FLAG_SHOP_BATTLE_TOLD = 0x1B, // the shop has told about the battle minigames
    FLAG_SHOP_ITEM_TOLD = 0x1C, // the shop has told about the item minigames
    FLAG_BOARD_SAVE_EXISTS = 0x40, // there is a save of a board game to go on with
    FLAG_BOARD_LOADED = 0x41, // the board was just loaded from the save
    FLAG_LAST_TURNS = 0x42, // the last five turns, in which blue and red spaces count double
    FLAG_STAR_MOVES = 0x43, // the star of the board moves to another space after someone got it
    FLAG_STAR_ROUND_DONE = 0x44, // the star has been on all seven spaces once
    FLAG_KOOPA_CHANCE_TIME = 0x45, // the Chance Time comes from the event of the last five turns
    FLAG_STAR_TAKEN = 0x4D, // a star was just handed out, so the board picks the next space
    FLAG_BONUS_STARS = 0x4E // the result of the board has bonus stars
};

#endif
