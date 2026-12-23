#include "common.h"
#include "game/mgplayer.h"
#include "types.h"

extern void *D_8010A8CC_24E1DC_ShyGuySays;
void func_8010372C_24703C_ShyGuySays(u16);
void func_80102A04_246314_ShyGuySays(omObjData *);
extern s16 D_8010A588_24DE98_ShyGuySays;
extern s16 D_8010A58A_24DE9A_ShyGuySays;
extern s16 D_8010A58C_24DE9C_ShyGuySays;
extern s32 D_8010A57C_24DE8C_ShyGuySays;
extern s32 D_8010A584_24DE94_ShyGuySays;
extern s16 D_8010A87A_24E18A_ShyGuySays;
extern s16 D_8010A87C_24E18C_ShyGuySays;
extern s16 D_8010A87E_24E18E_ShyGuySays;
extern s32 D_8010A880_24E190_ShyGuySays;
f64 func_800B0D98_B1998(f64, f64);
extern omObjData *D_8010A578_24DE88_ShyGuySays;
extern const s16 D_8010A200_24DB10_ShyGuySays[];
void func_801031AC_246ABC_ShyGuySays(void);

const s16 D_8010A200_24DB10_ShyGuySays[] = {0x8272, 0x8273, 0x8260, 0x8271, 0x8273, 0};

f32 func_801038B8_2471C8_ShyGuySays(f32 x, f32 z);
s32 func_80106258_249B68_ShyGuySays(s32 arg0);
extern s32 D_80109DC4_24D6D4_ShyGuySays;
void func_80102BE4_2464F4_ShyGuySays(void);
extern s16 D_80109DC6_24D6D6_ShyGuySays[];

void func_8010369C_246FAC_ShyGuySays(void);
void func_80106250_249B60_ShyGuySays(void);

void func_80102800_246110_ShyGuySays(void) {
    s16 camIndex;

    func_8002D4D0_2E0D0(50);
    omInitObjMan(50, 0);
    func_80079128_79D28();
    func_80020D20_21920(0x40);
    omSetStatBit(omAddObj(0x7FDA, 0, 0, -1, func_80079E60_7AA60), 0xA0);
    func_80026DAC_279AC(0, 0xFF, 0xFF, 0xFF);
    func_80026DAC_279AC(1, 0xFF, 0xFF, 0xFF);
    func_80026E00_27A00(1, -56.0f, 50.0f, 56.0f);
    func_80018E30_19A30(1);
    camIndex = func_80018E78_19A78();
    ScissorSet(camIndex, 0.0f, 0.0f, 320.0f, 240.0f);
    ViewportSet(camIndex, 640.0f, 480.0f, 511.0f, 640.0f, 480.0f, 511.0f);
    func_800202DC_20EDC(0, 30.0f, 80.0f, 4000.0f);
    func_801031AC_246ABC_ShyGuySays();
    func_8010372C_24703C_ShyGuySays(rand16());
    D_800FC87A_FD47A = 0;
    D_800F8FE0_F9BE0 = 0;
    D_800FA606_FB206 = 0;
    D_8010A588_24DE98_ShyGuySays = 0;
    D_8010A58A_24DE9A_ShyGuySays = 0;
    D_8010A58C_24DE9C_ShyGuySays = 0;
    D_8010A57C_24DE8C_ShyGuySays = 0;
    D_8010A584_24DE94_ShyGuySays = 0;
    D_8010A87A_24E18A_ShyGuySays = 0;
    D_8010A87C_24E18C_ShyGuySays = 0;
    D_8010A87E_24E18E_ShyGuySays = 0;
    D_8010A880_24E190_ShyGuySays = 0;
    D_8010A578_24DE88_ShyGuySays = omAddObj(32, 0, 0, -1, func_80102A04_246314_ShyGuySays);
    func_8007273C_7333C(D_8010A200_24DB10_ShyGuySays, 1);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_80102A04_246314_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_80102AFC_24640C_ShyGuySays);

void func_80102BE4_2464F4_ShyGuySays(void) {
    func_8010369C_246FAC_ShyGuySays();
    func_80106250_249B60_ShyGuySays();
    func_80079464_7A064();
    omOvlReturnEx(1);
}

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", D_8010A20C_24DB1C_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_80102C18_246528_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_80102F7C_24688C_ShyGuySays);

void func_80103104_246A14_ShyGuySays(omObjData *obj) {
    if (D_80109DC4_24D6D4_ShyGuySays != 0) {
        if (D_80109DC4_24D6D4_ShyGuySays == 1) {
            obj->func = (void (*)(omObjData *))func_80102BE4_2464F4_ShyGuySays;
        }
        D_80109DC4_24D6D4_ShyGuySays--;
        return;
    }
    if (D_801011FC_101DFC == 1 && func_8008F618_90218() == 0) {
        D_80109DC4_24D6D4_ShyGuySays = 20;
        InitFadeOut(0, D_80109DC6_24D6D6_ShyGuySays[0]);
        func_800794A8_7A0A8(D_80109DC6_24D6D6_ShyGuySays[0]);
        func_80079614_7A214(D_80109DC6_24D6D6_ShyGuySays[0]);
    }
}

void func_801031AC_246ABC_ShyGuySays(void) {
    D_800FD474_FE074.x = -14.5f;
    D_800FD474_FE074.y = 0.0f;
    D_800FD474_FE074.z = 0.0f;
    D_8010274C_10334C.x = 0.0f;
    D_8010274C_10334C.y = 241.2f;
    D_8010274C_10334C.z = 0.2f;
    D_800FA610_FB210 = 1069.0f;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_80103218_246B28_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_801033E0_246CF0_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_80103448_246D58_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_801034C0_246DD0_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_8010361C_246F2C_ShyGuySays);

void func_8010369C_246FAC_ShyGuySays(void) {
    HuMemMemoryFreePerm(D_8010A8CC_24E1DC_ShyGuySays);
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_801036BC_246FCC_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_8010372C_24703C_ShyGuySays);

f32 func_80103750_247060_ShyGuySays(f32 target, f32 current, f32 speed) {
    f32 diff;

    if (target >= 360.0) {
        target -= 360.0;
    } else if (target < 0.0) {
        target += 360.0;
    }
    if (current >= 360.0) {
        current -= 360.0;
    } else if (current < 0.0) {
        current += 360.0;
    }
    diff = func_800B0D98_B1998(target - current + 360.0, 360.0);
    if (diff < 180.0) {
        return (diff <= speed) ? diff : speed;
    }
    return !(360.0 - diff <= speed) ? -speed : -(360.0 - diff);
}

f32 func_801038B8_2471C8_ShyGuySays(f32 x, f32 z) {
    f32 angle = func_800B75A8_B81A8(x, z);

    if (angle > 360.0) {
        angle -= 360.0;
    } else if (angle < 0.0) {
        angle += 360.0;
    }
    return angle;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_80103930_247240_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_80103A3C_24734C_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_80103AB4_2473C4_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_80103B28_247438_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_80103BC0_2474D0_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_80103C2C_24753C_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_80103CC4_2475D4_ShyGuySays);

s32 func_80103EB0_2477C0_ShyGuySays(s16 model, char *name) {
    HmfData *hmf = D_800FC834_FD434[model].hmf;
    s16 id = func_8001F4AC_200AC(name);
    s16 i;

    for (i = 0; i < hmf->unk10; i++) {
        if (hmf->unk60[i].unk26 == id && func_800B0FD0_B1BD0(hmf->unk60[i].unk00, (char *)&name) != 0) {
            break;
        }
    }
    if (i == hmf->unk10) {
        osSyncPrintf("Hmf %d > Can't find ObjName %s\n", model, name);
        return -1;
    }
    return i;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_80103FC0_2478D0_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_801040CC_2479DC_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_80104564_247E74_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_80104990_2482A0_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_80104D00_248610_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_80104FF4_248904_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_80105154_248A64_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_80105278_248B88_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_80105348_248C58_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_801053C8_248CD8_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_801054AC_248DBC_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_801055D0_248EE0_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_8010568C_248F9C_ShyGuySays);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", D_8010A378_24DC88_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_80105740_249050_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_80105844_249154_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_80105908_249218_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_80105974_249284_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_80105A2C_24933C_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_80105B10_249420_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_80105B70_249480_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_80105E50_249760_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_80106130_249A40_ShyGuySays);

void func_80106250_249B60_ShyGuySays(void) {
}

s32 func_80106258_249B68_ShyGuySays(s32 arg0) {
    s16 temp_s1;
    void *temp_v0;

    temp_v0 = DataRead(arg0);
    temp_s1 = SprAnimRead(temp_v0);
    DataClose(temp_v0);
    return temp_s1 & 0xFFFF;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_8010629C_249BAC_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_801063B4_249CC4_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_801064B0_249DC0_ShyGuySays);

INCLUDE_RODATA("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", D_8010A3C8_24DCD8_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_80106690_249FA0_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_80106A94_24A3A4_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_8010794C_24B25C_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_801081B8_24BAC8_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_80108310_24BC20_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_80108340_24BC50_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_801083B4_24BCC4_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_80108430_24BD40_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_80108828_24C138_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_801088EC_24C1FC_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_801089A8_24C2B8_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_80108A78_24C388_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_80108DCC_24C6DC_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_80108FD4_24C8E4_ShyGuySays);

f32 func_80109170_24CA80_ShyGuySays(Vec *v, Vec *out) {
    f32 len;
    f32 inv;

    len = v->x * v->x + v->y * v->y + v->z * v->z;
    len = sqrtf(len);
    if (len != 0.0) {
        inv = 1.0f / len;
        out->x = inv * v->x;
        out->y = inv * v->y;
        out->z = inv * v->z;
    } else {
        out->x = out->y = out->z = 0.0f;
    }
    return len;
}

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_8010924C_24CB5C_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_80109280_24CB90_ShyGuySays);

INCLUDE_ASM("asm/nonmatchings/overlays/ovl_31_ShyGuySays/246110", func_801092C8_24CBD8_ShyGuySays);

s32 func_801099BC_24D2CC_ShyGuySays(HuSprite_Unk84_Struct *anim, HmfData *hmf, f32 scale, u16 x, u16 y) {
    Vtx *verts;
    Vtx *vtx;
    Vtx *dst;
    Vtx *src;
    s32 tmem;
    s32 w;
    s32 h;
    s32 width;
    s32 height;
    s32 size;
    s32 num;
    s32 rows;
    s32 step;
    s32 vtxNum;
    s32 i;
    s32 j;

    if (anim->unk1A >= 2) {
        tmem = 0x800;
    } else {
        tmem = 0x1000;
    }
    w = (u16)anim->unk14;
    h = (u16)anim->unk16;
    width = w * 20.0 * scale;
    height = h * 20.0 * scale;
    if (anim->unk18 == 4) {
        size = ((w + 1) & 0xFFFE) * h * 4;
    } else {
        size = w * h * anim->unk18;
    }
    size /= 8;
    num = size / tmem;
    rows = h / num;
    step = height / num;
    vtxNum = num * 4;
    verts = vtx = HuMemMemoryAllocPerm(vtxNum * sizeof(Vtx));
    func_800B0EF0_B1AF0(verts, 0, vtxNum * sizeof(Vtx));
    for (i = 0; i < num; i++, vtx += 4) {
        vtx[0].v.ob[0] = (s32)(width * 0.5);
        vtx[0].v.ob[1] = (s32)(height * 0.5 - step * i);
        vtx[0].v.tc[0] = (w - 1) * 64;
        vtx[0].v.tc[1] = 0;
        vtx[1].v.ob[0] = (s32)(width * 0.5);
        vtx[1].v.ob[1] = (s32)(height * 0.5 - step * (i + 1));
        vtx[1].v.tc[0] = (w - 1) * 64;
        vtx[1].v.tc[1] = (rows - 1) * 64;
        vtx[2].v.ob[0] = (s32) - (width * 0.5);
        vtx[2].v.ob[1] = (s32)(height * 0.5 - step * i);
        vtx[2].v.tc[0] = 0;
        vtx[2].v.tc[1] = 0;
        vtx[3].v.ob[0] = (s32) - (width * 0.5);
        vtx[3].v.ob[1] = (s32)(height * 0.5 - step * (i + 1));
        vtx[3].v.tc[0] = 0;
        vtx[3].v.tc[1] = (rows - 1) * 64;
        for (j = 0; j < 4; j++) {
            vtx[j].v.ob[0] += x;
            vtx[j].v.ob[1] += y;
            vtx[j].v.ob[2] = 0;
            vtx[j].v.flag = 0;
            vtx[j].v.cn[3] = 0xFF;
            vtx[j].v.cn[0] = vtx[j].v.cn[1] = vtx[j].v.cn[2] = 0;
        }
    }
    vtx = verts;
    for (i = 0; i < D_800FDBCA_FE7CA; i++) {
        hmf->unk44[i] = func_80027154_27D54(vtxNum * sizeof(Vtx), hmf->unk0E);
        dst = hmf->unk44[i];
        src = vtx;
        for (j = 0; j < vtxNum; j++) {
            (dst++)->v = (src++)->v;
        }
    }
    HuMemMemoryFreePerm(verts);
    return num;
}
