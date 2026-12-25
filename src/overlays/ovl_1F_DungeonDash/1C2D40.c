/*
 * Dungeon Dash: the dungeon.
 * Objects: the way with its torches, blocks that go up and come down, blades that swing, pictures on models. Also the
 * white flash at the exit and the sounds that come from the side of a team.
 */
#include "common.h"
#include "types.h"
#include "overlays/ovl_1F.h"
#include "engine/mallocblock.h"
#include "game/audio.h"
#include "game/camera.h"
#include "game/data.h"
#include "game/hmfman.h"
#include "game/mgobj.h"
#include "game/mgplayer.h"
#include "game/sprite.h"
#include "game/util.h"
#include "game/wipe.h"
#include "math.h"
#include "game/board.h"
#include "game/effect.h"
#include "libfuncs.h"

// Sets up the lights, the stage, the blocks and the blades.
void dungeonDash_StageInit(omObjData *obj) {
    obj->func = dungeonDash_StageMain;
    HmfLightColorSet(0, 80, 80, 80);
    HmfLightColorSet(1, 128, 128, 128);
    HmfLightDirSet(1, -96.0f, 100.0f, 26.0f);
    Hu3DFogSet(950, 1000, 0, 0, 0);
    HmfSprInit(0x40);
    dungeonDash_RandomSeedSet(rand8());
    dungeonDash_StageCreate();
    dungeonDash_IsRunning = 1;
    dungeonDash_IsWaiting = 1;
    dungeonDash_IsSplitUsed = 0;
    dungeonDash_Flash = dungeonDash_ExitSoundState = 0;
    dungeonDash_IsCrusherReady = dungeonDash_IsBladeReady = 0;
}

// One step of the blocks and blades; starts them one after the other.
void dungeonDash_StageMain(omObjData *obj) {
    DashCrusher *crusher = dungeonDash_Crushers;
    u16 i;

    dungeonDash_CrusherMain();
    dungeonDash_BladeMain();
    if (dungeonDash_StageTimer1 < 80) {
        dungeonDash_StageTimer1++;
        if (dungeonDash_StageTimer1 == 80) {
            dungeonDash_IsRunning = 1;
            dungeonDash_IsWaiting = 0;
        }
    } else if (dungeonDash_StageTimer2 < 120) {
        for (i = 0; i < 5; i++, crusher++) {
            if (crusher->hold != 0 && crusher->active != 0) {
                crusher->hold = 0;
            }
        }
        dungeonDash_StageTimer2++;
    }
}

// Empty in the game.
void dungeonDash_StageUnused(void) {
}

// NO-EFFECT-REVIEW: longest is set and never used. The ROM keeps the first countdown in another register than it does without a
// comparison of that countdown here. What the original compared it with is not known. Tried without it: about 37,600 forms,
// none match. Mark accepted this one for the review.
void dungeonDash_SplitLineSet(s16 x) {
    s32 time;
    s32 longest;

    if (dungeonDash_IsSplitUsed != 0) {
        time = dungeonDash_SplitWait1;
        longest = MAX(time, dungeonDash_SplitWait2);
        if (time > 0) {
            if (WipeStatGet() == 0) {
                dungeonDash_SplitWait1--;
            }
        } else if (dungeonDash_SplitWait2 > 0) {
            dungeonDash_SplitWait2--;
        }
        SprPosSet(dungeonDash_StageSprites[2], 0, x, 120);
        if (x == 320 && dungeonDash_IsSplitHidden == 0) {
            SprAttrSet(dungeonDash_StageSprites[2], 0, HUSPR_ATTR_XLU | HUSPR_ATTR_DISPOFF);
            dungeonDash_IsSplitHidden = 1;
        } else if (x < 320 && dungeonDash_IsSplitShown == 0) {
            SprAttrReset(dungeonDash_StageSprites[2], 0, HUSPR_ATTR_DISPOFF);
            dungeonDash_IsSplitShown = 1;
        }
    }
}

// Whether the white flash at the exit runs.
s32 dungeonDash_FlashCheck(void) {
    return dungeonDash_Flash != FLASH_NONE;
}

// Lets the white flash go back.
s32 dungeonDash_FlashEnd(void) {
    if (dungeonDash_Flash == FLASH_FULL) {
        dungeonDash_Flash = FLASH_BACK;
    }
    return 1;
}

// Sound when a team reaches the exit, only once.
void dungeonDash_ExitSoundPlay(void) {
    if (dungeonDash_ExitSoundState == 0) {
        dungeonDash_ExitSoundState = 1;
        HuAudFXPlay(0x23F);
    }
}

// A random number below a limit.
u16 dungeonDash_Random(u16 range) {
    dungeonDash_RandomSeed = (dungeonDash_RandomSeed * 0x19971204 + 0x19760831) >> 16;
    if (range == 0) {
        return dungeonDash_RandomSeed;
    }
    return dungeonDash_RandomSeed % range;
}

// Changes the start of the random numbers.
void dungeonDash_RandomSeedSet(u8 seed) {
    dungeonDash_RandomSeed = seed + seed * dungeonDash_RandomSeed;
}

// A block starts by going up.
void dungeonDash_CrusherReset(DashCrusher *crusher) {
    // NO-EFFECT-REVIEW: never used. Only the size of the stack frame in the ROM asks for it; without it, 3 plain rewrites do not match either.
    // Mark accepted this one for the review.
    Vec unused;

    crusher->state = CRUSHER_UP;
    crusher->time = 15.0f;
}

// Puts a sound on the left or the right side.
void dungeonDash_SoundSidePlay(s16 seNo, f32 x) {
    if (seNo >= 0) {
        if (x > 0.0) {
            HuAudFXPanSet(seNo, 96);
        } else {
            HuAudFXPanSet(seNo, 32);
        }
    }
}

// Loads a sprite animation.
s32 dungeonDash_AnimLoad(s32 file) {
    s16 anim;
    void *data;

    data = DataRead(file);
    anim = SprAnimRead(data);
    DataClose(data);
    return anim & 0xFFFF;
}

// Adds the objects of the stage and loads the torches.
void dungeonDash_StageCreate(void) {
    HuSprBitmap *frame;

    dungeonDash_StageObjs[0] = MgFloorObjs[0] = omAddObj(2, 0, 0, -1, dungeonDash_FadeInit);
    omSetStatBit(dungeonDash_StageObjs[0], OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    dungeonDash_StageObjs[0]->work[0] = 1;
    dungeonDash_StageObjs[0]->work[1] = 0;
    dungeonDash_StageObjs[1] = MgFloorObjs[1] = omAddObj(3, 0, 0, -1, dungeonDash_FadeInit);
    omSetStatBit(dungeonDash_StageObjs[1], OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    dungeonDash_StageObjs[1]->work[0] = 2;
    dungeonDash_StageObjs[1]->work[1] = 1;
    dungeonDash_StageObjs[2] = MgFloorObjs[2] = omAddObj(4, 6, 0, -1, dungeonDash_DungeonInit);
    omSetStatBit(dungeonDash_StageObjs[2], OM_STAT_NO_PAUSE | OM_STAT_NO_ALL_PAUSE);
    dungeonDash_StageAnims[1] = dungeonDash_AnimLoad(0x2F000A);
    dungeonDash_StageAnims[2] = dungeonDash_AnimLoad(0x2F000F);
    frame = HuSprResTbl[dungeonDash_StageAnims[2]]->images;
    frame->centerX = frame->centerY = 0;
    frame->height = frame->width;
    dungeonDash_TeamZ[0] = dungeonDash_TeamZ[1] = 0.0;
}

// Loads the white picture over one half of the screen.
void dungeonDash_FadeInit(omObjData *obj) {
    u16 no;

    obj->func = dungeonDash_FadeMain;
    obj->trans.x = obj->trans.y = 0.0f;
    no = obj->work[1];
    dungeonDash_StageSprites[no] = SprCreate(1, 0);
    SprAnimSet(dungeonDash_StageSprites[no], 0, dungeonDash_StageAnims[2], 0);
    SprAttrSet(dungeonDash_StageSprites[no], 0, 0x103C);
    SprPrioSet(dungeonDash_StageSprites[no], 0, no - 16);
    SprPosSet(dungeonDash_StageSprites[no], 0, no * 160, 0);
    SprScaleSet(dungeonDash_StageSprites[no], 0, 5.0f, 7.5f);
    HuSprAlphaSet(dungeonDash_StageSprites[no], 0, 0x20);
}

// Makes the picture white near the exit.
void dungeonDash_FadeMain(omObjData *obj) {
    s32 no = obj->work[1];
    f32 *level = &dungeonDash_FadeLevel[0][no];
    f32 *step = &dungeonDash_FadeLevel[1][no];
    f32 f;

    if (dungeonDash_IsWaiting == 0 && dungeonDash_IsRunning != 0) {
        f = fabs(dungeonDash_TeamZ[no]) - 3450.0;
        if (f > 0.0) {
            f = sindf(f / 1150.0 * 90.0);
            *level = f * f * f * 128.0f;
            HuSprAlphaSet(dungeonDash_StageSprites[no], 0, (s32)*level);
        }
    } else if (dungeonDash_IsRunning == 0 && dungeonDash_Flash == FLASH_NONE) {
        if (*step == 0.0) {
            *step = 256.0 - *level;
        }
        *level += *step * 0.15;
        if (*level > 256.0) {
            *level = 256.0f;
        }
        if (dungeonDash_FadeLevel[0][0] >= 256.0 && dungeonDash_FadeLevel[0][1] >= 256.0) {
            if (++dungeonDash_FadeTimer > 30) {
                dungeonDash_Flash = FLASH_FULL;
            }
        }
        HuSprAlphaSet(dungeonDash_StageSprites[no], 0, (s32)*level);
        HuSprAlphaSet(dungeonDash_StageSprites[2], 0, 256.0 - (s32)*level);
    } else if (dungeonDash_Flash == FLASH_BACK) {
        if (*level > 0.0) {
            *level -= 38.4;
            if (*level < 0.0) {
                *level = 0.0f;
            }
            HuSprAlphaSet(dungeonDash_StageSprites[0], 0, (s32)*level);
            HuSprAlphaSet(dungeonDash_StageSprites[1], 0, (s32)*level);
        } else if (dungeonDash_Flash == FLASH_BACK) {
            SprAttrSet(dungeonDash_StageSprites[0], 0, HUSPR_ATTR_DISPOFF);
            SprAttrSet(dungeonDash_StageSprites[1], 0, HUSPR_ATTR_DISPOFF);
            SprAttrSet(dungeonDash_StageSprites[2], 0, HUSPR_ATTR_DISPOFF);
        }
    }
}

// Loads the way, the walls, the exit and the torches.
void dungeonDash_DungeonInit(omObjData *obj) {
    DashTorch *torch;
    u16 i;

    obj->func = dungeonDash_DungeonMain;
    obj->model[0] = ModelRead3(0x2F0000, 0x99);
    obj->model[1] = ModelRead3(0x2F0001, 0x9D);
    obj->model[2] = ModelRead3(0x2F0002, 0xBD);
    Hu3DModelPosSet(obj->model[2], 0.0f, 400.0f, 50.0f);
    obj->model[3] = ModelRead3(0x2F0003, 0xB9);
    dungeonDash_StageAnims[0] = dungeonDash_AnimLoad(0x2F000E);
    obj->model[4] = dungeonDash_PictureCreate(dungeonDash_ExitVtx, SprAnimGet(dungeonDash_StageAnims[0]), PICTURE_EXIT);
    Hu3DModelPosSet(obj->model[4], 0.0f, -20.0f, -4600.0f);
    Hu3DModelScaleSet(obj->model[4], 20.0f, 20.0f, 1.0f);
    obj->model[5] = ModelRead3(0x2F0008, 0x99);
    Hu3DModelPosSet(obj->model[5], 0.0f, 3.0f, -700.0f);
    Hu3DModelScaleSet(obj->model[5], 1.0f, 1.0f, 0.4f);
    dungeonDash_Torches = HuMemAllocTag(6 * sizeof(DashTorch), Hu3DMallocTag);
    torch = dungeonDash_Torches;
    memset(torch, 0, 6 * sizeof(DashTorch));
    dungeonDash_StageAnims[3] = dungeonDash_AnimLoad(0x2F0010);
    for (i = 0; i < 6; i++, torch++) {
        if (i == 0) {
            torch->model = dungeonDash_PictureCreate(dungeonDash_TorchVtx, SprAnimGet(dungeonDash_StageAnims[3]), PICTURE_TORCH);
        } else {
            torch->model = dungeonDash_PictureCopy(-1, dungeonDash_Torches->model);
        }
        torch->angle = (rand8() + rand8()) % 360;
        torch->scale = 5.0f;
        if (i & 1) {
            torch->rotY = -45.0f;
            torch->pos.x = 525.0f;
        } else {
            torch->rotY = 45.0f;
            torch->pos.x = -525.0f;
        }
        torch->pos.y = 425.0f;
        torch->pos.z = -550.0 - ((i + 2) / 2) * 1000.0;
        Hu3DModelPosSet(torch->model, torch->pos.x, torch->pos.y, torch->pos.z);
        Hu3DModelRotSet(torch->model, 0.0f, torch->rotY, 0.0f);
        Hu3DModelScaleSet(torch->model, torch->scale, torch->scale, 1.0f);
    }
    dungeonDash_CrusherCreate(2);
    dungeonDash_BladeCreate();
    dungeonDash_StageSprites[2] = SprCreate(1, 0);
    SprAnimSet(dungeonDash_StageSprites[2], 0, dungeonDash_StageAnims[1], 0);
    SprAttrSet(dungeonDash_StageSprites[2], 0, HUSPR_ATTR_XLU);
    SprScaleSet(dungeonDash_StageSprites[2], 0, 1.0f, 1.0f);
    SprPosSet(dungeonDash_StageSprites[2], 0, 160, 120);
    SprPrioSet(dungeonDash_StageSprites[2], 0, 0x7FF0);
    dungeonDash_IsSplitUsed = 1;
}

// Moves the torches, and hides the way when a team is outside.
void dungeonDash_DungeonMain(omObjData *obj) {
    DashTorch *torch = dungeonDash_Torches;
    s32 i;

    if (omPauseChk() + omAllPauseF == 0) {
        if (dungeonDash_IsRunning == 0 && dungeonDash_IsWaiting == 0 && dungeonDash_Flash != FLASH_NONE) {
            Hu3DModelAttrChange(obj->model[0], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            Hu3DModelAttrChange(obj->model[1], HU3D_ATTR_DISPOFF, 0);
            Hu3DModelAttrChange(obj->model[2], HU3D_ATTR_DISPOFF, 0);
            Hu3DModelAttrChange(obj->model[3], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            Hu3DModelAttrChange(obj->model[4], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            Hu3DModelAttrChange(obj->model[5], HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            for (i = 0; i < 6; i++, torch++) {
                Hu3DModelAttrChange(torch->model, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            }
            if (dungeonDash_ExitSoundState == 1) {
                if ((HmfModelData[obj->model[2]].pos.y -= 12.5) < -30.0) {
                    HmfModelData[obj->model[2]].pos.y = -30.0f;
                    dungeonDash_ExitSoundState = 2;
                    HuAudFXPlay(0x240);
                }
            }
        } else {
            dungeonDash_PictureFrameSet(obj->model[4], SprAnimGet(dungeonDash_StageAnims[0]), 0);
            for (i = 0; i < 6; i++, torch++) {
                torch->angle += 30;
                if (torch->angle >= 360) {
                    torch->angle -= 360;
                }
                torch->scale = sindf(torch->angle) * 0.3 + 5.0;
                Hu3DModelScaleSet(torch->model, torch->scale, torch->scale, 1.0f);
                if (i == 0) {
                    dungeonDash_PictureFrameSet(torch->model, SprAnimGet(dungeonDash_StageAnims[3]), 0);
                } else {
                    dungeonDash_PictureCopy(torch->model, dungeonDash_Torches->model);
                }
            }
        }
    }
}

// Tells the stage where a team is; 1 when it reached the exit.
s16 dungeonDash_TeamPosSet(u16 camera, f32 z) {
    if (camera >= 2) {
        return 0;
    }
    dungeonDash_TeamZ[camera] = z;
    dungeonDash_CrusherViewSet(camera, z);
    dungeonDash_BladeViewSet(camera, z);
    if (z <= -4600.0) {
        dungeonDash_IsRunning = 0;
        return 1;
    }
    return 0;
}

// Does nothing.
void dungeonDash_ObjWait(void) {
}

// Loads the blocks that come down.
void dungeonDash_CrusherCreate(u16 count) {
    DashCrusher *crusher;
    u16 i;

    dungeonDash_Crushers = HuMemAllocTag(5 * sizeof(DashCrusher), Hu3DMallocTag);
    crusher = dungeonDash_Crushers;
    memset(crusher, 0, 5 * sizeof(DashCrusher));
    if (count > 5) {
        count = 5;
    }
    for (i = 0; i < 5; i++, crusher++) {
        crusher->active = 0;
        if (i < count) {
            crusher->active = 1;
            dungeonDash_CrusherReset(crusher);
            crusher->hold = 1;
            crusher->pos.x = dungeonDash_CrusherX[i & 1];
            crusher->pos.y = 0.0f;
            crusher->pos.z = -3250.0f;
            if (i == 0) {
                crusher->model = ModelRead3(0x800BD, 0x99);
                crusher->shadowModel = ModelRead3(0x2F0005, 0x499);
            } else {
                crusher->model = Hu3DModelLink(dungeonDash_Crushers->model);
                crusher->shadowModel = Hu3DModelLink(dungeonDash_Crushers->shadowModel);
            }
            crusher->dustModel = ModelRead3(0xB, 0x499);
            Hu3DModelAttrChange(crusher->dustModel, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            Hu3DModelCameraSet(crusher->model, 3);
            Hu3DModelCameraSet(crusher->shadowModel, 3);
            HmfModelData[crusher->dustModel].motionSpeed = 1.0f;
        }
    }
    dungeonDash_IsCrusherReady = 1;
}

// One step of the blocks: down, up, hold and fall.
void dungeonDash_CrusherMain(void) {
    DashCrusher *crusher;
    u16 i;
    u16 j;
    f32 dist;
    f32 volume;

    s32 level;
    s32 seNo;

    if (dungeonDash_IsCrusherReady == 0) {
        return;
    }
    crusher = dungeonDash_Crushers;
    for (i = 0; i < 5; i++, crusher++) {
        if (crusher->active == 0) {
            continue;
        }
        switch (crusher->state) {
        case CRUSHER_DOWN:
            crusher->pos.y = 0.0f;
            if (crusher->time <= 0.0f) {
                crusher->time = 180.0f;
                crusher->state = CRUSHER_RISE;
            }
            if (crusher->hold == 0) {
                crusher->time -= 1.0f;
            }
            break;
        case CRUSHER_RISE:
            crusher->pos.y = 440.0f - crusher->time / 180.0f * 440.0f;
            if (crusher->time <= 0.0f) {
                crusher->time = 30.0f;
                crusher->state = CRUSHER_UP;
            }
            if (crusher->hold == 0) {
                crusher->time -= 1.0f;
            }
            break;
        case CRUSHER_UP:
            crusher->pos.y = 440.0f;
            if (crusher->time <= 0.0f) {
                crusher->time = 5.0f;
                crusher->state = CRUSHER_FALL;
            }
            if (crusher->hold == 0 && dungeonDash_IsRunning != 0) {
                crusher->time -= 1.0f;
            }
            break;
        case CRUSHER_FALL:
            crusher->pos.y = crusher->time / 5.0f * 440.0f;
            if (crusher->time <= 0.0f) {
                crusher->pos.y = 0.0f;
                crusher->time = 30.0f;
                crusher->state = CRUSHER_DOWN;
                for (j = 0; j < 2; j++) {
                    if (!(i & 1)) {
                        s16 mask = 1 << j;

                        if (HmfModelData[crusher->model].cameraMask & mask) {
                            dist = fabs(dungeonDash_TeamZ[j] + 200.0 - crusher->pos.z);
                            volume = 1.0 - dist / 2300.0;
                            if (volume > 1.0) {
                                volume = 1.0f;
                            } else if (volume < 0.0) {
                                volume = 0.0f;
                            }
                            level = volume * 57.0 + 70.0;
                            if (j == 0) {
                                seNo = HuAudFXPlayPlayerChecked(0x237, 6);
                            } else {
                                seNo = HuAudFXPlayPlayerChecked(0x237, 7);
                            }
                            if (seNo != -1) {
                                HuAudFXVolSet(seNo, level);
                                dungeonDash_SoundSidePlay(seNo, dungeonDash_CrusherX[j & 1]);
                            }
                        }
                    }
                }
                dungeonDash_MotionRestart(crusher->dustModel);
            }
            if (crusher->hold == 0) {
                crusher->time -= 1.0f;
            }
            break;
        }
        Hu3DModelPosSet(crusher->model, crusher->pos.x, crusher->pos.y, crusher->pos.z);
        Hu3DModelScaleSet(crusher->model, 2.0f, 2.0f, 1.0f);
        if (dungeonDash_Flash < FLASH_BACK) {
            Hu3DModelPosSet(crusher->shadowModel, crusher->pos.x, 20.0f, crusher->pos.z);
            volume = 1.0 - crusher->pos.y / 440.0f / 3.0;
            Hu3DModelScaleSet(crusher->shadowModel, volume * 2.0, 1.0f, volume);
        } else {
            Hu3DModelAttrChange(crusher->shadowModel, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        }
        Hu3DModelPosSet(crusher->dustModel, crusher->pos.x, 2.0f, crusher->pos.z);
        Hu3DModelScaleSet(crusher->dustModel, 3.0f, 3.0f, 3.0f);
        dungeonDash_MotionHideAtEnd(crusher->dustModel);
    }
}

// Hides blocks that are behind a camera.
void dungeonDash_CrusherViewSet(s32 camera, f32 z) {
    DashCrusher *crusher = dungeonDash_Crushers;
    u16 mask;
    u16 i;

    if (dungeonDash_IsCrusherReady != 0) {
        for (i = 0; i < 5; i++, crusher++) {
            if (crusher->active != 0 && dungeonDash_IsWaiting == 0) {
                if (crusher->pos.z > z + 200.0) {
                    mask = 1 << camera;
                    if (HmfModelData[crusher->model].cameraMask & mask) {
                        HmfModelData[crusher->model].cameraMask ^= mask;
                        HmfModelData[crusher->shadowModel].cameraMask ^= mask;
                    }
                } else {
                    mask = 1 << camera;
                    HmfModelData[crusher->model].cameraMask |= mask;
                    HmfModelData[crusher->shadowModel].cameraMask |= mask;
                }
            }
        }
    }
}

// Shows a model and starts its motion again when it is over.
void dungeonDash_MotionRestart(s16 model) {
    f32 time = Hu3DMotionTimeGet(model);

    if (time >= Hu3DModelMotionMaxTimeGet(model)) {
        if (HmfModelData[model].hmf->colorMotion != NULL) {
            HmfModelData[model].hmf->colorMotion->time = 0.0f;
        }
        Hu3DMotionTimeSet(model, 0.0f);
    }
    Hu3DModelAttrChange(model, HU3D_ATTR_DISPOFF, 0);
}

// Hides a model when its motion is over.
void dungeonDash_MotionHideAtEnd(s16 model) {
    f32 time;

    if (model != -1 && !(HmfModelData[model].attr & 4)) {
        time = Hu3DMotionTimeGet(model);
        if (time >= Hu3DModelMotionMaxTimeGet(model)) {
            Hu3DModelAttrChange(model, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        }
    }
}

// Loads the blades that swing.
void dungeonDash_BladeCreate(void) {
    f32 ofs[2];
    DashBlade *blade;
    u16 i;
    s16 bladeAnim;
    s16 shadowAnim;
    s16 flashAnim;

    dungeonDash_BladeAnim = bladeAnim = dungeonDash_AnimLoad(0x2F0011);
    dungeonDash_BladeShadowAnim = shadowAnim = dungeonDash_AnimLoad(0x2F0009);
    dungeonDash_BladeFlashAnim = flashAnim = dungeonDash_AnimLoad(0x2F0012);
    dungeonDash_Blades = HuMemAllocTag(2 * sizeof(DashBlade), Hu3DMallocTag);
    blade = dungeonDash_Blades;
    memset(blade, 0, 2 * sizeof(DashBlade));
    for (i = 0; i < 2; i++, blade++) {
        blade->active = 1;
        blade->wait = 60;
        if (i & 1) {
            blade->state = BLADE_TO_LEFT;
            blade->angle = 0.0f;
            blade->pos.x = 280.0f;
        } else {
            blade->state = BLADE_TO_RIGHT;
            blade->angle = 180.0f;
            blade->pos.x = -280.0f;
        }
        blade->pos.y = -200.0f;
        blade->pos.z = -2100.0f;
        if (i == 0) {
            blade->model = dungeonDash_PictureCreate(dungeonDash_BladeVtx, SprAnimGet(bladeAnim), PICTURE_BLADE);
            blade->shadowModel = dungeonDash_PictureCreate(dungeonDash_TorchVtx, SprAnimGet(shadowAnim), PICTURE_BLADE_SHADOW);
        } else {
            blade->model = dungeonDash_PictureCopy(-1, dungeonDash_Blades->model);
            blade->shadowModel = dungeonDash_PictureCopy(-1, dungeonDash_Blades->shadowModel);
        }
        Hu3DModelScaleSet(blade->model, 2.8f, 2.8f, 1.0f);
        Hu3DModelScaleSet(blade->shadowModel, 4.8f, 4.8f, 1.0f);
        Hu3DModelRotSet(blade->shadowModel, 270.0f, 0.0f, 0.0f);
        blade->flashModel = dungeonDash_PictureCreate(dungeonDash_BladeFlashVtx, SprAnimGet(flashAnim), PICTURE_BLADE_FLASH);
        Hu3DModelAttrChange(blade->flashModel, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        Hu3DModelScaleSet(blade->flashModel, 7.28f, 7.28f, 1.0f);
        ofs[0] = cosdf(blade->angle) * 220.00000000000003;
        ofs[1] = sindf(blade->angle) * 350.0;
        Hu3DModelPosSet(blade->model, blade->pos.x + ofs[0], blade->pos.y + ofs[1], blade->pos.z);
        Hu3DModelRotSet(blade->model, 90.0f, 0.0f, 0.0f);
    }
    dungeonDash_IsBladeReady = 1;
}

// One step of the blades.
void dungeonDash_BladeMain(void) {
    DashBlade *blade = dungeonDash_Blades;
    HuSprRes *bladeAnim;
    HuSprRes *shadowAnim;
    HuSprRes *flashAnim;
    Vec ofs;
    f32 scale = 4.8f;
    f32 dist;
    f32 volume;
    f32 stretch;
    s16 frame = 0;
    s16 seNo;
    u16 i;

    if (dungeonDash_IsBladeReady == 0) {
        return;
    }
    if (dungeonDash_BladeFrame++ >= 15) {
        dungeonDash_BladeFrame = 0;
    }
    bladeAnim = SprAnimGet(dungeonDash_BladeAnim);
    shadowAnim = SprAnimGet(dungeonDash_BladeShadowAnim);
    flashAnim = SprAnimGet(dungeonDash_BladeFlashAnim);
    for (i = 0; i < 2; i++, blade++) {
        if (blade->active == 0) {
            continue;
        }
        if (i == 0) {
            dungeonDash_PictureFrameSet(blade->model, bladeAnim, dungeonDash_BladeFrame);
            dungeonDash_PictureFrameSet(blade->shadowModel, shadowAnim, 0);
        } else {
            dungeonDash_PictureCopy(blade->model, dungeonDash_Blades->model);
            dungeonDash_PictureCopy(blade->shadowModel, dungeonDash_Blades->shadowModel);
        }
        if (blade->time < 16) {
            frame = blade->time;
        }
        dungeonDash_PictureFrameSet(blade->flashModel, flashAnim, frame);
        if (blade->wait > 0) {
            blade->wait--;
            continue;
        }
        ofs.x = cosdf(blade->angle) * 220.00000000000003;
        ofs.y = sindf(blade->angle) * 350.0;
        Hu3DModelPosSet(blade->model, blade->pos.x + ofs.x, blade->pos.y + ofs.y, blade->pos.z);
        ofs.z = blade->angle;
        if (blade->state == BLADE_TO_LEFT) {
            ofs.z += 180.0;
        }
        Hu3DModelRotSet(blade->model, 0.0f, 0.0f, ofs.z);
        switch (blade->state) {
        case BLADE_TO_LEFT:
            if (++blade->time >= 16) {
                Hu3DModelAttrChange(blade->flashModel, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            }
            blade->angle += 6.0;
            if (blade->angle >= 180.0) {
                if (dungeonDash_Flash == FLASH_NONE) {
                    Hu3DModelAttrChange(blade->flashModel, HU3D_ATTR_DISPOFF, 0);
                    Hu3DModelPosSet(blade->flashModel, blade->pos.x + ofs.x, blade->pos.y + 10.0, blade->pos.z);
                }
                blade->angle = 180.0f;
                blade->time = 0;
                blade->state++;
            }
            break;
        case BLADE_LEFT:
            if (++blade->time < 60 && dungeonDash_Flash == FLASH_NONE) {
                Hu3DModelAttrChange(blade->model, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                if (blade->time >= 16) {
                    Hu3DModelAttrChange(blade->flashModel, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                }
            } else {
                Hu3DModelAttrChange(blade->model, HU3D_ATTR_DISPOFF, 0);
                blade->state++;
                blade->time = 0;
                Hu3DModelAttrChange(blade->flashModel, HU3D_ATTR_DISPOFF, 0);
                Hu3DModelPosSet(blade->flashModel, blade->pos.x + ofs.x, blade->pos.y + 10.0, blade->pos.z);
                if (dungeonDash_IsRunning != 0) {
                    seNo = HuAudFXPlay(0x23E);
                    if (seNo >= 0) {
                        dungeonDash_SoundSidePlay(seNo, blade->pos.x);
                        dist = fabs(dungeonDash_TeamZ[i & 1] - blade->pos.z);
                        volume = 1.0 - dist / 2300.0;
                        if (volume < 0.0) {
                            volume = 0.0f;
                        } else if (volume > 1.0) {
                            volume = 1.0f;
                        }
                        HuAudFXVolSet(seNo, volume * 20.0f + 107.0f);
                    }
                }
            }
            break;
        case BLADE_TO_RIGHT:
            if (++blade->time >= 16) {
                Hu3DModelAttrChange(blade->flashModel, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            }
            blade->angle -= 6.0;
            if (blade->angle <= 0.0) {
                if (dungeonDash_Flash == FLASH_NONE) {
                    Hu3DModelAttrChange(blade->flashModel, HU3D_ATTR_DISPOFF, 0);
                    Hu3DModelPosSet(blade->flashModel, blade->pos.x + ofs.x, blade->pos.y + 10.0, blade->pos.z);
                }
                blade->angle = 0.0f;
                blade->time = 0;
                blade->state++;
            }
            break;
        case BLADE_RIGHT:
            if (++blade->time < 60 && dungeonDash_Flash == FLASH_NONE) {
                Hu3DModelAttrChange(blade->model, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                if (blade->time >= 16) {
                    Hu3DModelAttrChange(blade->flashModel, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
                }
            } else {
                Hu3DModelAttrChange(blade->model, HU3D_ATTR_DISPOFF, 0);
                blade->state = BLADE_TO_LEFT;
                blade->time = 0;
                Hu3DModelAttrChange(blade->flashModel, HU3D_ATTR_DISPOFF, 0);
                Hu3DModelPosSet(blade->flashModel, blade->pos.x + ofs.x, blade->pos.y + 10.0, blade->pos.z);
                if (dungeonDash_IsRunning != 0) {
                    seNo = HuAudFXPlay(0x23E);
                    if (seNo >= 0) {
                        dungeonDash_SoundSidePlay(seNo, blade->pos.x);
                        dist = fabs(dungeonDash_TeamZ[i & 1] - blade->pos.z);
                        volume = 1.0 - dist / 2300.0;
                        if (volume < 0.0) {
                            volume = 0.0f;
                        } else if (volume > 1.0) {
                            volume = 1.0f;
                        }
                        HuAudFXVolSet(seNo, volume * 20.0f + 107.0f);
                    }
                }
            }
            break;
        case BLADE_OFF:
            Hu3DModelAttrChange(blade->model, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
            break;
        }
        Hu3DModelPosSet(blade->shadowModel, blade->pos.x + ofs.x, 6.0f, blade->pos.z);
        if (blade->angle > 27.0 && blade->angle < 153.0 && dungeonDash_Flash == FLASH_NONE) {
            if (blade->angle > 27.0 && blade->angle < 37.0) {
                scale *= (blade->angle - 27.0) / 10.0;
            } else if (blade->angle < 153.0 && blade->angle > 143.0) {
                scale *= 1.0 - (blade->angle - 143.0) / 10.0;
            }
            Hu3DModelAttrChange(blade->shadowModel, HU3D_ATTR_DISPOFF, 0);
        } else {
            Hu3DModelAttrChange(blade->shadowModel, HU3D_ATTR_DISPOFF, HU3D_ATTR_DISPOFF);
        }
        stretch = fmod(blade->angle, 16.0);
        stretch = stretch / 16.0;
        stretch = sindf(stretch * 180.0) * 0.5;
        Hu3DModelScaleSet(blade->shadowModel, scale + stretch, scale + stretch, 0.5f);
    }
}

// Hides blades that are behind a camera.
void dungeonDash_BladeViewSet(s32 camera, f32 z) {
    DashBlade *blade = dungeonDash_Blades;
    u16 i;

    if (dungeonDash_IsBladeReady != 0) {
        for (i = 0; i < 2; i++, blade++) {
            if (blade->active != 0 && dungeonDash_IsWaiting == 0) {
                if (blade->pos.z > z + 400.0) {
                    HmfModelData[blade->model].cameraMask ^= 1 << camera;
                } else {
                    HmfModelData[blade->model].cameraMask |= 1 << camera;
                }
            }
        }
    }
}

// Makes a model that shows a picture.
s16 dungeonDash_PictureCreate(Vtx *vtx, HuSprRes *anim, s32 type) {
    HmfData *hmf;
    Gfx *start;
    Gfx *gfx;
    Vtx *src;
    Vtx *dst;
    s32 model;
    s32 size;
    s32 i;
    s32 j;

    start = gfx = HuMemAlloc(0x200);
    if (type == PICTURE_EXIT) {
        model = Hu3DDisplayListModelCreate(0, start, 4);
    } else {
        model = Hu3DDisplayListModelCreate(0x8C0, start, 4);
    }
    hmf = HmfModelData[model].hmf;
    if (type == PICTURE_EXIT) {
        hmf->objs->attr |= 0x70010000;
    } else if (type > PICTURE_BLADE) {
        if (type < PICTURE_BLADE_SHADOW) {
            hmf->objs->attr |= 0x71010000;
        } else {
            hmf->objs->attr |= 0x01010000;
        }
    } else {
        hmf->objs->attr |= 0x01010000;
    }
    HuMemFree(hmf->dispList);
    hmf->dispList = HuMemAllocTag(0x14, Hu3DMallocTag);
    for (i = 0; i < Hu3DBufNum; i++) {
        dst = hmf->vtxBuf[i] = HuMemAllocTag(10 * sizeof(Vtx), hmf->memTag);
        src = vtx;
        for (j = 0; j < 10; j++) {
            dst->v = src->v;
            src++;
            dst++;
        }
    }
    gSPDisplayList(gfx++, osVirtualToPhysical(dungeonDash_PictureDl));
    gDPPipeSync(gfx++);
    gDPSetCycleType(gfx++, G_CYC_1CYCLE);
    gDPPipeSync(gfx++);
    gSPClearGeometryMode(gfx++, G_CULL_BOTH | G_LIGHTING);
    if (type != PICTURE_BLADE) {
        gSPSetGeometryMode(gfx++, G_ZBUFFER | G_CULL_FRONT | G_TEXTURE_GEN_LINEAR);
    } else {
        gSPSetGeometryMode(gfx++, G_ZBUFFER | G_SHADE | G_CULL_FRONT | G_TEXTURE_GEN_LINEAR | G_SHADING_SMOOTH);
    }
    gDPSetColorDither(gfx++, G_CD_NOISE);
    gDPSetTexturePersp(gfx++, G_TP_NONE);
    gDPSetTextureFilter(gfx++, G_TF_BILERP);
    gDPSetTextureConvert(gfx++, G_TC_FILT);
    gDPSetAlphaDither(gfx++, G_AD_PATTERN);
    gDPSetAlphaCompare(gfx++, G_AC_THRESHOLD);
    gDPSetBlendColor(gfx++, 0x01, 0x01, 0x01, 0x01);
    gDPPipeSync(gfx++);
    switch (type) {
    case PICTURE_TORCH:
        gDPSetRenderMode(gfx++, G_RM_AA_ZB_XLU_SURF, G_RM_NOOP2);
        gDPSetCombineLERP(gfx++, 0, 0, 0, PRIMITIVE, TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, PRIMITIVE, TEXEL0, 0, PRIMITIVE, 0);
        gDPSetPrimColor(gfx++, 0, 0, 0xFF, 0xFF, 0xFF, 0x40);
        break;
    case PICTURE_SMOKE:
        gDPSetRenderMode(gfx++, G_RM_AA_ZB_XLU_SURF, G_RM_NOOP2);
        gDPSetCombineLERP(gfx++, 0, 0, 0, PRIMITIVE, TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, PRIMITIVE, TEXEL0, 0, PRIMITIVE, 0);
        gDPSetPrimColor(gfx++, 0, 0, 0x00, 0x00, 0x00, 0x80);
        break;
    case PICTURE_BLADE_SHADOW:
        gDPSetRenderMode(gfx++, G_RM_AA_ZB_XLU_SURF, G_RM_NOOP2);
        gDPSetCombineLERP(gfx++, 0, 0, 0, PRIMITIVE, TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, PRIMITIVE, TEXEL0, 0, PRIMITIVE, 0);
        gDPSetPrimColor(gfx++, 0, 0, 0xFF, 0x64, 0x00, 0x80);
        break;
    case PICTURE_BLADE_FLASH:
        gDPSetRenderMode(gfx++, G_RM_AA_ZB_XLU_SURF, G_RM_NOOP2);
        gDPSetCombineLERP(gfx++, 0, 0, 0, PRIMITIVE, TEXEL0, 0, PRIMITIVE, 0, 0, 0, 0, PRIMITIVE, TEXEL0, 0, PRIMITIVE, 0);
        gDPSetPrimColor(gfx++, 0, 0, 0xFF, 0x64, 0x00, 0xFF);
        break;
    default:
        gDPSetCombineLERP(gfx++, 0, 0, 0, TEXEL0, TEXEL0, 0, SHADE, 0, 0, 0, 0, TEXEL0, TEXEL0, 0, SHADE, 0);
        gDPSetRenderMode(gfx++, G_RM_ZB_XLU_SURF, G_RM_NOOP2);
        break;
    }
    if (anim->palColorNum >= 2) {
        gDPSetTextureLUT(gfx++, G_TT_RGBA16);
        gDPLoadTLUT_pal16(gfx++, 0, anim->palette);
        gDPLoadTextureBlock_4b(gfx++, 0x04000000, G_IM_FMT_CI, anim->images->width, anim->images->height, 0,
                               G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP,
                               G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        gDPPipeSync(gfx++);
    } else {
        gDPSetTexturePersp(gfx++, G_TP_NONE);
        gDPSetTextureLUT(gfx++, G_TT_NONE);
        gDPLoadTextureBlock_4b(gfx++, 0x04000000, G_IM_FMT_I, anim->images->width, anim->images->height, 0,
                               G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP,
                               G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
        gDPPipeSync(gfx++);
    }
    gSPVertex(gfx++, 0x01000000, 4, 0);
    gSP2Triangles(gfx++, 0, 1, 2, 0, 1, 3, 2, 0);
    gSPClearGeometryMode(gfx++, 0xFFFFFF);
    gSPSetGeometryMode(gfx++, G_ZBUFFER | G_SHADE | G_CULL_BACK | G_TEXTURE_GEN_LINEAR);
    gDPPipeSync(gfx++);
    gSPEndDisplayList(gfx++);
    size = (u32)gfx - (u32)start;
    hmf->dispList[0] = hmf->dispList[4] = HuMemAllocTag(size, hmf->memTag);
    bcopy(start, hmf->dispList[0], size);
    HuMemFree(start);
    for (i = 0; i < Hu3DBufNum; i++) {
        hmf->dispList[i + 1] = HuMemAllocTag(0x100, hmf->memTag);
    }
    return model;
}

// Sets the frame of a picture model.
void dungeonDash_PictureFrameSet(s16 modelId, HuSprRes *anim, s16 frame) {
    HmfModel *model = &HmfModelData[modelId];
    HmfData *hmf = model->hmf;
    Gfx **dispList = hmf->dispList;
    Gfx *gfx = dispList[Hu3DBufNo + 1];

    hmf->dispList[0] = gfx;
    gDPPipeSync(&gfx[0]);
    gSPSegment(&gfx[1], 0x04, osVirtualToPhysical(anim->images[frame].pixels));
    gSPSegment(&gfx[2], 0x01, osVirtualToPhysical(hmf->vtxBuf[0]));
    gSPDisplayList(&gfx[3], osVirtualToPhysical(hmf->dispList[4]));
    gDPPipeSync(&gfx[4]);
    gSPEndDisplayList(&gfx[5]);
}

// Makes a model that shares everything with a picture model.
s32 dungeonDash_PictureCopy(s32 modelId, s32 baseModel) {
    HmfData *hmf;
    HmfData *base;

    if (modelId == -1) {
        HmfModel *model = &HmfModelData[baseModel];

        modelId = Hu3DDisplayListModelCreate(model->attr, NULL, 4);
    }
    hmf = HmfModelData[modelId].hmf;
    base = HmfModelData[baseModel].hmf;
    hmf->objs->attr = base->objs->attr;
    hmf->dispList[0] = base->dispList[0];
    return modelId;
}

// Makes a copy of a picture model with its own frame, or sets the frame.
s32 dungeonDash_PictureCopyFrameSet(s32 modelId, s32 baseModel, HuSprRes *anim, s32 frame) {
    HmfData *hmf;
    HmfData *base;
    Gfx *gfx;
    s32 i;

    if (modelId == -1) {
        HmfModel *model = &HmfModelData[baseModel];

        modelId = Hu3DDisplayListModelCreate(model->attr, NULL, 4);
        hmf = HmfModelData[modelId].hmf;
        HuMemFree(hmf->dispList);
        hmf->dispList = HuMemAllocTag(0x10, Hu3DMallocTag);
        for (i = 0; i < 3; i++) {
            hmf->dispList[i + 1] = HuMemAllocTag(0x100, hmf->memTag);
        }
    }
    hmf = HmfModelData[modelId].hmf;
    base = HmfModelData[baseModel].hmf;
    hmf->objs->attr = base->objs->attr;
    hmf->dispList[0] = gfx = hmf->dispList[Hu3DBufNo + 1];
    gDPPipeSync(gfx++);
    gSPSegment(gfx++, 0x04, osVirtualToPhysical(anim->images[frame].pixels));
    gSPSegment(gfx++, 0x01, osVirtualToPhysical(base->vtxBuf[0]));
    gSPDisplayList(gfx++, osVirtualToPhysical(base->dispList[4]));
    gDPPipeSync(gfx++);
    gSPEndDisplayList(gfx++);
    return modelId;
}
