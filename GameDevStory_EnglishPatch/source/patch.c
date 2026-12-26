/*
 * Apply_English_Patch - English translation patch for a 1996 VB4 freeware game
 * (game name, file names and checksums come from patch_data.h, made by gen_patch_data.py)
 *
 * Put this program in the game folder (next to the game EXE) and run it.
 *  - checks the game EXE is the expected original (size + CRC32) before touching anything
 *  - keeps the Japanese original as a backup copy
 *  - writes the patched file to a temp file first, then swaps it in
 *  - run it again on a patched game to restore the Japanese original from the backup
 *
 * Windows build : i686-w64-mingw32-gcc -O2 -mwindows -static -o Apply_English_Patch.exe patch.c
 * Linux test    : gcc -O2 -o patch_test patch.c        (usage: patch_test <game dir> [restore])
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "patch_data.h"

#define TARGET  TARGET_NAME
#define BACKUP  BACKUP_NAME
#define TMPNAME TMP_NAME

#ifdef _WIN32
#include <windows.h>
#define SEP '\\'
#else
#include <unistd.h>
#define SEP '/'
#endif

/* ------------------------------------------------------------------ helpers */
static unsigned long crc32_of(const unsigned char *p, size_t n)
{
    static unsigned long table[256];
    static int ready = 0;
    unsigned long c = 0xFFFFFFFFul;
    size_t i;
    if (!ready) {
        unsigned long k, j;
        for (k = 0; k < 256; k++) {
            unsigned long v = k;
            for (j = 0; j < 8; j++) v = (v & 1) ? (0xEDB88320ul ^ (v >> 1)) : (v >> 1);
            table[k] = v;
        }
        ready = 1;
    }
    for (i = 0; i < n; i++) c = table[(c ^ p[i]) & 0xFF] ^ (c >> 8);
    return c ^ 0xFFFFFFFFul;
}

static unsigned char *read_file(const char *path, size_t *len)
{
    FILE *f = fopen(path, "rb");
    unsigned char *buf;
    long sz;
    if (!f) return NULL;
    fseek(f, 0, SEEK_END);
    sz = ftell(f);
    fseek(f, 0, SEEK_SET);
    if (sz < 0) { fclose(f); return NULL; }
    buf = (unsigned char *)malloc((size_t)sz + 1);
    if (!buf) { fclose(f); return NULL; }
    if (fread(buf, 1, (size_t)sz, f) != (size_t)sz) { free(buf); fclose(f); return NULL; }
    fclose(f);
    *len = (size_t)sz;
    return buf;
}

static int write_file(const char *path, const unsigned char *buf, size_t len)
{
    FILE *f = fopen(path, "wb");
    int ok;
    if (!f) return 0;
    ok = (fwrite(buf, 1, len, f) == len);
    if (fclose(f) != 0) ok = 0;
    return ok;
}

static int replace_file(const char *tmp, const char *dst)
{
#ifdef _WIN32
    SetFileAttributesA(dst, FILE_ATTRIBUTE_NORMAL);          /* clear read-only */
    return MoveFileExA(tmp, dst, MOVEFILE_REPLACE_EXISTING | MOVEFILE_COPY_ALLOWED) != 0;
#else
    return rename(tmp, dst) == 0;
#endif
}

static int file_exists(const char *path)
{
    FILE *f = fopen(path, "rb");
    if (f) { fclose(f); return 1; }
    return 0;
}

static void join(char *out, size_t cap, const char *dir, const char *name)
{
    size_t n = strlen(dir);
    if (n && dir[n - 1] != '/' && dir[n - 1] != '\\') snprintf(out, cap, "%s%c%s", dir, SEP, name);
    else snprintf(out, cap, "%s%s", dir, name);
}

/* Swap a new image in via temp file. */
static int install(const char *dir, const unsigned char *img, size_t len)
{
    char tmp[1024], dst[1024];
    join(tmp, sizeof tmp, dir, TMPNAME);
    join(dst, sizeof dst, dir, TARGET);
    if (!write_file(tmp, img, len)) { remove(tmp); return 0; }
    if (!replace_file(tmp, dst))    { remove(tmp); return 0; }
    return 1;
}

/* ------------------------------------------------------------------ actions */
enum { R_OK_PATCHED, R_OK_RESTORED, R_ALREADY, R_ERR, R_ASK_RESTORE };

static int do_patch(const char *dir, char *msg, size_t cap)
{
    char path[1024], bak[1024];
    size_t len = 0, i;
    unsigned char *buf;
    unsigned long crc;

    join(path, sizeof path, dir, TARGET);
    buf = read_file(path, &len);
    if (!buf) {
        snprintf(msg, cap, "Could not find or read %s in:\n%s\n\nPut this program in the game folder, "
                           "next to " TARGET ", and run it again.", TARGET, dir);
        return R_ERR;
    }
    crc = crc32_of(buf, len);

    if (len == ORIG_SIZE && crc == ORIG_CRC32) {
        join(bak, sizeof bak, dir, BACKUP);
        if (!file_exists(bak) && !write_file(bak, buf, len)) {
            free(buf);
            snprintf(msg, cap, "Could not write the backup file (%s).\nThe game folder may be read-only. "
                               "Nothing was changed.", BACKUP);
            return R_ERR;
        }
        for (i = 0; i < HUNK_COUNT; i++)
            memcpy(buf + HUNKS[i].off, HUNKS[i].data, HUNKS[i].len);
        if (crc32_of(buf, len) != PATCHED_CRC32) {
            free(buf);
            snprintf(msg, cap, "Internal check failed after patching. Nothing was changed.");
            return R_ERR;
        }
        if (!install(dir, buf, len)) {
            free(buf);
            snprintf(msg, cap, "Could not write %s.\nIs the game still running, or is the folder "
                               "write-protected? Nothing was changed.", TARGET);
            return R_ERR;
        }
        free(buf);
        snprintf(msg, cap, "Done! The game is now in English.\n\nYour original Japanese " TARGET " was "
                           "saved as %s.\nRun this program again any time to restore it.", BACKUP);
        return R_OK_PATCHED;
    }

    free(buf);
    if (len == ORIG_SIZE && crc == PATCHED_CRC32) {
        snprintf(msg, cap, "This game is already patched to English.\n\nRestore the Japanese original "
                           "from %s?", BACKUP);
        return R_ASK_RESTORE;
    }
    snprintf(msg, cap, "This " TARGET " is not the expected version (size %lu bytes, checksum %08lX).\n\n"
                       "This patch is for the original 1996 " TARGET " (%u bytes, checksum %08X).\n"
                       "Nothing was changed.", (unsigned long)len, crc, ORIG_SIZE, ORIG_CRC32);
    return R_ERR;
}

static int do_restore(const char *dir, char *msg, size_t cap)
{
    char bak[1024];
    size_t len = 0;
    unsigned char *buf;

    join(bak, sizeof bak, dir, BACKUP);
    buf = read_file(bak, &len);
    if (!buf) {
        snprintf(msg, cap, "Backup %s was not found, so there is nothing to restore.", BACKUP);
        return R_ERR;
    }
    if (len != ORIG_SIZE || crc32_of(buf, len) != ORIG_CRC32) {
        free(buf);
        snprintf(msg, cap, "Backup %s is not the original game file. Nothing was changed.", BACKUP);
        return R_ERR;
    }
    if (!install(dir, buf, len)) {
        free(buf);
        snprintf(msg, cap, "Could not write %s (is the game running?). Nothing was changed.", TARGET);
        return R_ERR;
    }
    free(buf);
    snprintf(msg, cap, "Restored the original Japanese " TARGET ".");
    return R_OK_RESTORED;
}

/* ------------------------------------------------------------------ entry */
#ifdef _WIN32
static void exe_dir(char *out, size_t cap)
{
    char *p;
    DWORD n = GetModuleFileNameA(NULL, out, (DWORD)cap);
    if (n == 0 || n >= cap) { GetCurrentDirectoryA((DWORD)cap, out); return; }
    p = strrchr(out, '\\');
    if (p) *p = 0;
}

int WINAPI WinMain(HINSTANCE hi, HINSTANCE hp, LPSTR cmd, int show)
{
    char dir[1024], msg[2048], cur[1024], path[1024];
    int r;
    const char *title = GAME_TITLE;
    (void)hi; (void)hp; (void)cmd; (void)show;

    exe_dir(dir, sizeof dir);
    join(path, sizeof path, dir, TARGET);
    if (!file_exists(path)) {                       /* fall back to the current directory */
        GetCurrentDirectoryA(sizeof cur, cur);
        join(path, sizeof path, cur, TARGET);
        if (file_exists(path)) strcpy(dir, cur);
    }
    r = do_patch(dir, msg, sizeof msg);
    if (r == R_ASK_RESTORE) {
        if (MessageBoxA(NULL, msg, title, MB_YESNO | MB_ICONQUESTION) == IDYES) {
            r = do_restore(dir, msg, sizeof msg);
            MessageBoxA(NULL, msg, title, MB_OK | (r == R_ERR ? MB_ICONERROR : MB_ICONINFORMATION));
        }
        return 0;
    }
    MessageBoxA(NULL, msg, title, MB_OK | (r == R_ERR ? MB_ICONERROR : MB_ICONINFORMATION));
    return r == R_ERR ? 1 : 0;
}
#else
int main(int argc, char **argv)
{
    char msg[2048];
    const char *dir = argc > 1 ? argv[1] : ".";
    int r = (argc > 2 && !strcmp(argv[2], "restore")) ? do_restore(dir, msg, sizeof msg)
                                                       : do_patch(dir, msg, sizeof msg);
    printf("[%d] %s\n", r, msg);
    return r == R_ERR ? 1 : (r == R_ASK_RESTORE ? 2 : 0);
}
#endif
