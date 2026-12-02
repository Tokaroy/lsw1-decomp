#include "game/levels.h"

#include "game/gamemenu.h"

struct NUCREDITENTRY_s {
    char *text;
    f32 x;
    f32 time;
    f32 scale;
    u8 red, green, blue;
    u8 style;
    u8 type;
};

extern s32 fn_800CC764(s32);
extern char *lbl_803DF67C[], *lbl_803DF680[], *lbl_803DF684[];
extern f32 lbl_80409920, lbl_8040A750, lbl_8040B0E4;
extern u8 lbl_8040B060[];

void fn_8010C570(struct NUCREDITENTRY_s *entry, f32 elapsed)
{
    s32 alpha = (s32)(lbl_8040B0E4 * 128.0f);

    if (lbl_8040B060[0] == 0) {
        f32 position = lbl_8040A750 * (elapsed / lbl_80409920);

        for (; entry->text; entry++) {
            f32 time = entry->time;
            if (position >= time && position <= time + 2.2f) {
                fn_8007B298(entry->text, entry->x, -1.0f - (time - position), 1.0f, entry->scale, entry->scale, entry->scale, entry->style,
             entry->red, entry->green, entry->blue, ((u32)(entry->type - 2) <= 1) ? 0.825f : 1.65f, 1, 0, 0, alpha);
            }
        }
    } else {
        f32 a = (f32)alpha;
        s32 firstAlpha = !fn_800CC764(0) ? (s32)(a * 0.25f) : (s32)a;
        fn_8007B298(lbl_803DF67C[0], 0.0f, 0.25f, 1.0f, 0.7f, 0.7f, 0.7f, 0,
                     255, 191, 0, 1.7f, 1, 0, 0, firstAlpha);
        a = (f32)alpha;
        fn_8007B298(lbl_803DF680[0], 0.0f, 0.0f, 1.0f, 0.7f, 0.7f, 0.7f, 0,
                     255, 191, 0, 1.7f, 1, 0, 0, (s32)(!fn_800CC764(1) ? a * 0.25f : a));
        a = (f32)alpha;
        fn_8007B298(lbl_803DF684[0], 0.0f, -0.25f, 1.0f, 0.7f, 0.7f, 0.7f, 0,
                     255, 191, 0, 1.7f, 1, 0, 0, !fn_800CC764(2) ? (s32)(a * 0.25f) : (s32)a);
    }
}

extern struct lbl_80409410_s *lbl_80409410;
extern void CreditBufferAlloc(void **, void **);
extern void fn_800B9B6C(void);
extern s32 lbl_804093B4;
extern f32 lbl_8040B0E0, lbl_8040B0E4, lbl_8040B0E8;

void fn_8010C8C8(void)
{
    struct lbl_80409410_s *level = lbl_80409410;

    CreditBufferAlloc(&level->creditBuffer, &level->creditBufferEnd);
    if (lbl_804093B4 != 0x7A)
        fn_800B9B6C();
    lbl_8040B0E4 = 1.0f;
    lbl_8040B0E0 = 0.0f;
    lbl_8040B0E8 = 0.0f;
}

/* Retail .rodata between this TU's pool and fn_8010C920's: the next TU's start
 * (VuMath.h copy) and its unreferenced demo movie names (rodata_layout.py placeholders). */
static const u32 unk_801AA31C[1] __attribute__((section(".rodata"))) = { 0 };
static const char unk_801AA320[] = "../nu2api.legogc/numath/ngc/VuMath.h";
static const char unk_801AA348[] = "VuMtxInitRot NOT fully implemented!";
static const char unk_801AA36C[] = "PC Demo Outro";
static const char unk_801AA37C[] = "demooutro";
static const char unk_801AA388[] = "PC Demo Intro";
static const char unk_801AA398[] = "demointro";

extern void fn_800A1BD4(void);
extern void fn_800B9974(f32 *);
extern f32 NuRndrHackWaterLevel[];
extern s32 lbl_80408FE0;
extern u8 lbl_8040B02C[], lbl_8040B02D[];
extern s32 lbl_8040B24C;
extern f32 lbl_80408E98, lbl_80408E9C;

struct NUPADSTATE_s {
    u8 pad0[8];
    u32 flags8;
    u8 padC[0x50];
};

extern struct NUPADSTATE_s lbl_803D9A58[];

s32 fn_8010C920(void)
{
    s32 applied;
    s32 active;

    fn_800A1BD4();
    applied = 0;
    if (NuRndrHackWaterLevel[0] >= 0.2f) {
        active = 0;
        if (lbl_803D9A58[0].flags8 & 0x10) {
            active = 1;
            if (lbl_80409410 && lbl_80409410->unk198 == 0x7C && !lbl_80408FE0)
                lbl_8040B02C[0] = 1;
        } else if (lbl_803D9A58[1].flags8 & 0x10) {
            active = 1;
            if (lbl_80409410 && lbl_80409410->unk198 == 0x7C && !lbl_80408FE0)
                lbl_8040B02D[0] = 1;
        }
        if (active) {
            applied = 1;
            lbl_8040B24C = applied;
        }
    }
    lbl_80408E9C = lbl_80408E98;
    fn_800B9974(NuRndrHackWaterLevel);
    return applied;
}

extern void NuStrCpy(char *, const char *);
extern void NuStrCat(char *, const char *);
extern void fn_80044D20(void);
extern void fn_80044D4C(void);
extern void fn_800B9928(f32 *, f32);
extern void fn_800A1C70(s32);
extern s32 fn_8004901C(s32, const char *, ...);

struct NUMOVIEENTRY_s {
    const char *name;
    u32 unk4;
};

extern struct NUMOVIEENTRY_s lbl_801DEC2C[];
extern s32 lbl_804086E8;
extern char lbl_803E04F0[];
extern const char lbl_801AA3A8[], lbl_801AA3B0[], lbl_801AA3B8[];
extern const f32 lbl_801AA3C0[];

void fn_8010CA18(s32 movie, void **buffer, void **bufferEnd)
{
    void *end;
    s32 offset = movie * sizeof(struct NUMOVIEENTRY_s);

    lbl_8040B24C = 0;
    if (((struct NUMOVIEENTRY_s *)(offset + (u8 *)lbl_801DEC2C))->name) {
        NuStrCpy(lbl_803E04F0, lbl_801AA3A8);
        NuStrCat(lbl_803E04F0, lbl_801AA3B0);
        NuStrCat(lbl_803E04F0, ((struct NUMOVIEENTRY_s *)(offset + (u8 *)lbl_801DEC2C))->name);
        NuStrCat(lbl_803E04F0, lbl_801AA3B8);
    }
    if (lbl_804086E8 == 0) {
        fn_80044D20();
        fn_80044D4C();
    }
    fn_800B9928(NuRndrHackWaterLevel, lbl_801AA3C0[0]);
    if (((struct NUMOVIEENTRY_s *)(offset + (u8 *)lbl_801DEC2C))->name && buffer && bufferEnd) {
        end = *bufferEnd;
        fn_8004901C(2, lbl_803E04F0, 3, 4, 0, 7, fn_8010C920, 0xA, 0, 8, buffer, &end, 1);
    }
    fn_800A1C70(2);
}

extern struct NULEVELINFO_s *lbl_8040B250;
extern s32 NuStrICmp(char *, char *);
struct fn_800CCA80_area {
    u8 pad0[4];
    u32 flags;
    u8 pad8[4];
    char *unkC;
    u8 pad10[0x34];
    s8 key;
    s8 chapter;
    u8 pad46[0xA8 - 0x46];
};
extern struct fn_800CCA80_area lbl_801D68E0[];

void fn_8010CCA0(const u8 *text)
{
    char name[128];
    char *buffer;
    s32 length;
    u8 character;
    u8 *entryNameSlot;
    u8 *table;
    s32 level;
    s32 limit;

    if (*text == '"') {
        ++text;
        length = 0;
        /* Keep the initial scan as an indexed load before setting up buffer. */
        asm("" : "+r"(length) : "r"(text));
        character = text[length];
        asm volatile("" : : "r"(character) : "r10");
        buffer = name;
        if (character != '"') {
        scan:
            if ((u32)(character - 'a') <= 'z' - 'a' ||
                (u32)(character - 'A') <= 'Z' - 'A' ||
                (u32)(character - '0') <= '9' - '0' || character == '_') {
                buffer[length] = text[length];
                ++length;
                /* Keep the signed comparison against 127 in ProDG. */
                if (length < (limit = 127)) {
                    character = text[length];
                    if (character != '"')
                        goto scan;
                }
            }
        }
        buffer[length] = '\0';
        if (length > 0) {
            level = 0;
            table = (u8 *)&lbl_801D68E0;
            entryNameSlot = table + (u32)&((struct fn_800CCA80_area *)0)->unkC;
            do {
                char *entryName = *(char **)entryNameSlot;
                entryNameSlot += sizeof(lbl_801D68E0[0]);
                if (NuStrICmp(entryName, name) == 0) {
                    lbl_8040B250->unk46 = level;
                    return;
                }
                ++level;
            } while (level < 127);
        }
    }
}

extern s32 sprintf(char *, const char *, ...);
extern s32 NuFileLoadBuffer(char *name, void *buffer, s32 size);
extern const char lbl_801AA44C[], lbl_801AA468[];
extern char lbl_803ED4E0[];

void LoadLevelConfigFile(struct lbl_80409410_s *level)
{
    char path[128];
    s32 size;

    if (level->unk1A8->flags & 0x4000) {
        NuStrCpy(path, lbl_801AA44C);
    } else {
        sprintf(path, lbl_801AA468, (char *)&level->pad0[0x80]);
    }

    size = NuFileLoadBuffer(path, lbl_803ED4E0, 0x10000);
    level->configSize = size;
    if (size > 0) {
        lbl_803ED4E0[size] = '\0';
    }
}

extern s32 NuAToI(char *);
extern s32 lbl_8040B258;
extern char lbl_801DC9F4[];
extern char str_GameVar_COINTOTAL[], str_GameVar_LEVEL[], str_GameVar_NOSOUND[];

s32 fn_8011A83C(s32 *argc, char ***argv)
{
    lbl_8040B258 = 0;
    if (NuStrICmp(**argv, str_GameVar_COINTOTAL) == 0) {
        ++*argv;
        if (--*argc != 0) {
            s32 total = lbl_8040B258 = NuAToI(**argv);

            if (total < 0)
                total = 0;
            if (total > 1000000000)
                total = 1000000000;
            lbl_8040B258 = total;
        }
    } else if (NuStrICmp(**argv, str_GameVar_LEVEL) == 0) {
        ++*argv;
        if (--*argc != 0)
            NuStrCpy(lbl_801DC9F4, **argv);
    } else if (NuStrICmp(**argv, str_GameVar_NOSOUND) == 0) {
        lbl_804086E8 = 1;
    } else {
        return 0;
    }
    return 1;
}

extern char *NuStrIStr(char *, char *);
extern s32 NuStrLen(char *);
extern s32 PauseMenu_HandleEntry1(char *);
extern void fn_8006DAC8(void *, s32);
extern void fn_8006DB64(void *);
extern char lbl_801ABDEC[];
extern char lbl_801ABDFC[];

s32 ConfigureSfxRemove(u8 *arg0, char *text)
{
    char openTag[64];
    char closeTag[64];
    char token[64];
    char *p;
    char *nextStart;
    char *end;
    char saved;
    s32 len;
    s32 id;

    if (text == NULL)
        return 0;

    NuStrCpy(openTag, lbl_801ABDEC);
    NuStrCpy(closeTag, lbl_801ABDFC);
    fn_8006DB64(arg0 + 0x1D9C);

loop:
    text = NuStrIStr(text, openTag);
    if (text != NULL) {
        p = text + NuStrLen(openTag);
        nextStart = NuStrIStr(p, openTag);
        end = NuStrIStr(p, closeTag);
        if (end != NULL && (nextStart == NULL || nextStart >= end)) {
            saved = *end;
            *end = 0;
            while (*p != 0) {
                while (*p == '\t' || *p == '\n' || *p == '\r' || *p == ' ')
                    p++;
                len = 0;
                while (((*p >= 'a' && *p <= 'z') || (*p >= 'A' && *p <= 'Z') ||
                        (*p >= '0' && *p <= '9') || *p == '_' || *p == '-') &&
                       len < 63) {
                    token[len++] = *p++;
                }
                token[len] = 0;
                id = PauseMenu_HandleEntry1(token);
                if (id != -1)
                    fn_8006DAC8(arg0 + 0x1D9C, id);
            }
            *end = saved;
            text = end + NuStrLen(closeTag);
        } else {
            text = text + NuStrLen(openTag);
        }
        goto loop;
    }
    return 1;
}

typedef union variptr_u {
    void *voidptr;
    s32 intaddr;
} VARIPTR;

struct char_cfg_entry_s {
    u8 pad0[8];
    char *dir;
    char *name;
    void *unk10;
    u8 pad14[0x34];
};

struct lbl_80408DF0_s {
    u8 pad0[0x1C];
    s16 *unk1C;
};

extern s32 fn_800092F0(char *, VARIPTR *, VARIPTR, s32);
extern s32 fn_80009324(s32, char *);
extern s32 fn_80009408(s32, s32, void **, s32 *);
extern void fn_80114AE8(s32, char *, s32 *, s8 *, void *, s32, void *, s32);
extern struct char_cfg_entry_s lbl_801D2DD0[];
extern struct lbl_80408DF0_s *lbl_80408DF0;
extern s32 lbl_80408E88;
extern s32 lbl_80408F6C;
extern s8 lbl_80408F70;
extern VARIPTR lbl_80408F8C;
extern char str_Extension_Txt[];
extern char str_Path_CharsDir[];
extern char str_Path_CharsTxtFpk[];
extern char str_Path_Quote[];

void ConfigureAllCharacters(s32 arg0)
{
    char path[256];
    void *fileData;
    s32 fileSize;
    s32 fpk;
    s32 i;
    struct char_cfg_entry_s *entry;

    if (arg0 != 0) {
        if (lbl_80408E88 != 0) {
            fpk = lbl_80408E88;
        } else {
            VARIPTR bufStart;
            VARIPTR bufEnd;
            bufEnd = lbl_80408F8C;
            bufStart.intaddr = bufEnd.intaddr - 0x100000;
            fpk = fn_800092F0(str_Path_CharsTxtFpk, &bufStart, bufEnd, 4);
        }
    } else {
        fpk = 0;
    }

    entry = lbl_801D2DD0;
    for (i = 0; i < 0x85; i++, entry++) {
        if (arg0 != 0 || lbl_80408DF0->unk1C[i] != -1) {
            NuStrCpy(path, str_Path_CharsDir);
            NuStrCat(path, entry->dir);
            NuStrCat(path, str_Path_Quote);
            NuStrCat(path, entry->name);
            NuStrCat(path, str_Extension_Txt);
            if (fpk != 0) {
                s32 handle = fn_80009324(fpk, path);
                if (handle != 0) {
                    if (fn_80009408(fpk, handle, &fileData, &fileSize) != 0) {
                        fn_80114AE8(i, NULL, &lbl_80408F6C, &lbl_80408F70, entry->unk10, 1, fileData, fileSize);
                    }
                }
            } else if (arg0 != 0) {
                fn_80114AE8(i, path, &lbl_80408F6C, &lbl_80408F70, entry->unk10, 1, NULL, 0);
            } else {
                fn_80114AE8(i, path, NULL, NULL, entry->unk10, 0, NULL, 0);
            }
        }
    }
}
