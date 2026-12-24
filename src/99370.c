/* libleo (64DD disk drive): finds the place and the zone of a block on the disk. */
#include "ultra64.h"
#include "PR/leo_internal.h"

extern const u16 LEOZONE_OUTERCYL_TBL[]; // first cylinder of each physical zone
extern const u16 leoZoneEndCylTbl[]; // last cylinder of each physical zone of the other side

/* finds the place of a block on the disk */
u32 leoLba_to_phys(u32 lba) {
    u16 cylinder;
    u16 offset;
    u32 zone;
    u32 physZone;
    u16 defectsLeft;
    u16 firstLba;
    u16 defect;
    u16 defectCylinder;

    LEOtgt_param.blocks = 2 - (lba & 1);
    if ((lba & 3) != 0 && (lba & 3) != 3) {
        LEOtgt_param.startBlock = 1;
    } else {
        LEOtgt_param.startBlock = 0;
    }
    zone = leoLba_to_vzone(lba);
    physZone = LEOVZONE_PZONEHD_TBL[LEOdisk_type][zone];
    LEOtgt_param.zone = physZone;
    LEOtgt_param.head = 0;
    if (LEOtgt_param.zone >= 8) {
        LEOtgt_param.zone -= 7;
        LEOtgt_param.head = 1;
    }
    cylinder = LEOZONE_OUTERCYL_TBL[physZone];
    if (zone != 0) {
        firstLba = LEOVZONE_TBL[LEOdisk_type][zone - 1];
    } else {
        firstLba = 0;
    }
    offset = (lba - firstLba) >> 1;
    if (LEOtgt_param.head != 0) {
        LEOtgt_param.cylinder = cylinder - offset;
        cylinder = leoZoneEndCylTbl[LEOtgt_param.zone - 1];
    } else {
        LEOtgt_param.cylinder = cylinder + offset;
    }

    /* skip the defective cylinders before it */
    if (physZone != 0) {
        defect = LEO_sys_data.defectEnd[physZone - 1];
    } else {
        defect = 0;
    }
    defectsLeft = *(LEO_sys_data.defectEnd + physZone) - defect;
    while (defectsLeft != 0) {
        defectCylinder = LEO_sys_data.defects[defect] + cylinder;
        if (LEOtgt_param.cylinder < defectCylinder) {
            break;
        }
        LEOtgt_param.cylinder++;
        defect++;
        defectsLeft--;
    }

    LEOtgt_param.sectorBytes = LEOBYTE_TBL1[LEOtgt_param.zone];
    LEOtgt_param.blockBytes = LEOBYTE_TBL2[LEOtgt_param.zone];
    if (LEO_country_code == LEO_COUNTRY_NONE && lba < 12) {
        LEOtgt_param.sectorBytes = 0xC0;
        LEOtgt_param.blockBytes = 0x3FC0;
    }
    return 0;
}

/* finds the zone of a block */
u16 leoLba_to_vzone(u32 lba) {
    const u16 *lastLba;
    u16 zone;

    lastLba = LEOVZONE_TBL[LEOdisk_type];
    for (zone = 0; zone < 16; zone++) {
        if (lba < *lastLba) {
            return zone;
        }
        lastLba++;
    }
    return 0xFF;
}
