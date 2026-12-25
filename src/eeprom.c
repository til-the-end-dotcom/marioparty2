#include "common.h"

INCLUDE_ASM("asm/nonmatchings/eeprom", GetEepType);

INCLUDE_ASM("asm/nonmatchings/eeprom", InitEeprom);

INCLUDE_ASM("asm/nonmatchings/eeprom", _WriteEeprom);

INCLUDE_ASM("asm/nonmatchings/eeprom", WriteEepromData);

INCLUDE_ASM("asm/nonmatchings/eeprom", _ReadEeprom);

INCLUDE_ASM("asm/nonmatchings/eeprom", ReadEepromData);

INCLUDE_ASM("asm/nonmatchings/eeprom", _DestroyEeprom);

INCLUDE_ASM("asm/nonmatchings/eeprom", DestroyEeprom);

INCLUDE_ASM("asm/nonmatchings/eeprom", GetSaveFileChecksum);
