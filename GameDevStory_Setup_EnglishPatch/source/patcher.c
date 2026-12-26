/*
 * Apply_English_Patch - English patch for the Visual Basic 4 Setup package of the 1996 game
 * "ゲーム発展途上国" (Game Dev Story). Run it inside the setup folder (next to SETUP.EXE).
 *
 * It patches four files: SETUP.EXE, SETUP.LST, SETUP132.EX_ and ST4UNST.EX_.
 * The last two are stored in Microsoft's compressed (SZDD) format, so they are expanded, patched
 * and compressed again.
 *
 *  - every file is checked (size + CRC32) BEFORE anything is changed; a wrong file stops the patch
 *  - the Japanese originals are kept in the folder JP_original
 *  - files are written to temp files first; if anything fails the originals are put back
 *  - run it again on a patched folder to restore the Japanese originals
 *
 * Windows build : i686-w64-mingw32-gcc -O2 -mwindows -static -o Apply_English_Patch.exe patcher.c szdd.c
 * Linux test    : gcc -O2 -o patch_test patcher.c szdd.c      (usage: patch_test <folder> [restore])
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "szdd.h"

typedef struct { unsigned long off, len; const unsigned char *data; } Hunk;
typedef struct {
    const char *name; int szdd;
    unsigned long file_size, file_crc;                    /* the file as shipped (compressed for SZDD) */
    unsigned long raw_size, raw_orig_crc, raw_new_crc;    /* the expanded data */
    unsigned char missing; int nh; const Hunk *h;
} Target;
#include "patch_data.h"

#define BACKUP_DIR "JP_original"
#define TITLE      "Game Dev Story Setup - English Patch"

#ifdef _WIN32
#include <windows.h>
#define SEP '\\'
#else
#include <sys/stat.h>
#include <unistd.h>
#define SEP '/'
#endif

enum { ST_ORIG, ST_PATCHED, ST_BAD, ST_MISSING };
enum { R_PATCHED, R_RESTORED, R_ERR, R_ASK_RESTORE };

/* ------------------------------------------------------------------ helpers */
static unsigned long crc32_of(const unsigned char *p, size_t n)
{
    static unsigned long table[256]; static int ready = 0; unsigned long c = 0xFFFFFFFFul; size_t i;
    if (!ready) {
        unsigned long k, j;
        for (k = 0; k < 256; k++) { unsigned long v = k; for (j = 0; j < 8; j++) v = (v & 1) ? (0xEDB88320ul ^ (v >> 1)) : (v >> 1); table[k] = v; }
        ready = 1;
    }
    for (i = 0; i < n; i++) c = table[(c ^ p[i]) & 0xFF] ^ (c >> 8);
    return c ^ 0xFFFFFFFFul;
}

static unsigned char *read_file(const char *path, size_t *len)
{
    FILE *f = fopen(path, "rb"); unsigned char *buf; long sz;
    if (!f) return NULL;
    fseek(f, 0, SEEK_END); sz = ftell(f); fseek(f, 0, SEEK_SET);
    if (sz < 0) { fclose(f); return NULL; }
    buf = (unsigned char *)malloc((size_t)sz + 1);
    if (!buf) { fclose(f); return NULL; }
    if (fread(buf, 1, (size_t)sz, f) != (size_t)sz) { free(buf); fclose(f); return NULL; }
    fclose(f); *len = (size_t)sz; return buf;
}

static int write_file(const char *path, const unsigned char *buf, size_t len)
{
    FILE *f = fopen(path, "wb"); int ok;
    if (!f) return 0;
    ok = (fwrite(buf, 1, len, f) == len);
    if (fclose(f) != 0) ok = 0;
    return ok;
}

static int file_exists(const char *path) { FILE *f = fopen(path, "rb"); if (f) { fclose(f); return 1; } return 0; }

static int replace_file(const char *tmp, const char *dst)
{
#ifdef _WIN32
    SetFileAttributesA(dst, FILE_ATTRIBUTE_NORMAL);
    return MoveFileExA(tmp, dst, MOVEFILE_REPLACE_EXISTING | MOVEFILE_COPY_ALLOWED) != 0;
#else
    return rename(tmp, dst) == 0;
#endif
}

static void make_dir(const char *path)
{
#ifdef _WIN32
    CreateDirectoryA(path, NULL);
#else
    mkdir(path, 0755);
#endif
}

static void join(char *out, size_t cap, const char *a, const char *b)
{
    size_t n = strlen(a);
    if (n && a[n - 1] != '/' && a[n - 1] != '\\') snprintf(out, cap, "%s%c%s", a, SEP, b);
    else snprintf(out, cap, "%s%s", a, b);
}

/* ------------------------------------------------------------------ per-file logic */
/* Decide what state a file is in. On ST_ORIG, *raw (malloc'd) holds the expanded original data. */
static int classify(const Target *t, const unsigned char *buf, size_t n, unsigned char **raw, size_t *rawlen)
{
    unsigned char *r = NULL; size_t rl = 0; int st = ST_BAD;
    *raw = NULL;
    if (!t->szdd) {
        unsigned long c = crc32_of(buf, n);
        if (n == t->raw_size && c == t->raw_orig_crc) {
            r = (unsigned char *)malloc(n ? n : 1); if (!r) return ST_BAD; memcpy(r, buf, n); rl = n; st = ST_ORIG;
        } else if (n == t->raw_size && c == t->raw_new_crc) st = ST_PATCHED;
    } else {
        r = szdd_decompress(buf, n, &rl);
        if (r && rl == t->raw_size) {
            unsigned long c = crc32_of(r, rl);
            if (c == t->raw_orig_crc) st = ST_ORIG;
            else if (c == t->raw_new_crc) st = ST_PATCHED;
        }
        if (st != ST_ORIG) { free(r); r = NULL; rl = 0; }
    }
    *raw = r; *rawlen = rl; return st;
}

/* original expanded data -> patched file image (compressed again for SZDD) */
static unsigned char *build_patched(const Target *t, unsigned char *raw, size_t rawlen, size_t *outlen)
{
    int i;
    for (i = 0; i < t->nh; i++) {
        if (t->h[i].off + t->h[i].len > rawlen) return NULL;
        memcpy(raw + t->h[i].off, t->h[i].data, t->h[i].len);
    }
    if (crc32_of(raw, rawlen) != t->raw_new_crc) return NULL;       /* self-check of the result */
    if (!t->szdd) { unsigned char *o = (unsigned char *)malloc(rawlen ? rawlen : 1); if (!o) return NULL; memcpy(o, raw, rawlen); *outlen = rawlen; return o; }
    {
        size_t cl = 0; unsigned char *c = szdd_compress(raw, rawlen, t->missing, &cl), *back; size_t bl = 0;
        if (!c) return NULL;
        back = szdd_decompress(c, cl, &bl);                          /* the compressed file must expand to exactly what we built */
        if (!back || bl != rawlen || memcmp(back, raw, rawlen) != 0) { free(c); free(back); return NULL; }
        free(back); *outlen = cl; return c;
    }
}

/* ------------------------------------------------------------------ actions */
static int do_patch(const char *dir, char *msg, size_t cap)
{
    int i, norig = 0, npatched = 0, rc = R_ERR;
    unsigned char *file[TARGET_COUNT] = {0}, *raw[TARGET_COUNT] = {0}, *out[TARGET_COUNT] = {0};
    size_t flen[TARGET_COUNT] = {0}, rawlen[TARGET_COUNT] = {0}, outlen[TARGET_COUNT] = {0};
    int st[TARGET_COUNT]; char path[1024], tmp[1024], bdir[1024], bak[1024];
    int replaced[TARGET_COUNT] = {0};

    /* 1) read + classify everything first */
    for (i = 0; i < TARGET_COUNT; i++) {
        join(path, sizeof path, dir, TARGETS[i].name);
        file[i] = read_file(path, &flen[i]);
        if (!file[i]) { st[i] = ST_MISSING; continue; }
        st[i] = classify(&TARGETS[i], file[i], flen[i], &raw[i], &rawlen[i]);
        if (st[i] == ST_ORIG) norig++; else if (st[i] == ST_PATCHED) npatched++;
    }
    for (i = 0; i < TARGET_COUNT; i++) {
        if (st[i] == ST_MISSING) {
            snprintf(msg, cap, "Could not find or read %s in:\n%s\n\nPut this program in the setup folder, next to SETUP.EXE, "
                               "and run it again.", TARGETS[i].name, dir);
            goto done;
        }
        if (st[i] == ST_BAD) {
            snprintf(msg, cap, "%s is not the expected original file, so nothing was changed.\n\nThis patch is for the original "
                               "1996 setup files of the game (see README.txt). Get a fresh copy of the setup folder and try again.",
                     TARGETS[i].name);
            goto done;
        }
    }
    if (norig == 0) {                                           /* everything already patched */
        snprintf(msg, cap, "The setup is already patched to English.\n\nRestore the Japanese originals from the %s folder?", BACKUP_DIR);
        rc = R_ASK_RESTORE; goto done;
    }

    /* 2) build all new images in memory */
    for (i = 0; i < TARGET_COUNT; i++) {
        if (st[i] != ST_ORIG) continue;
        out[i] = build_patched(&TARGETS[i], raw[i], rawlen[i], &outlen[i]);
        if (!out[i]) { snprintf(msg, cap, "Internal check failed while preparing %s. Nothing was changed.", TARGETS[i].name); goto done; }
    }

    /* 3) back up the originals (never overwrite an existing backup) */
    join(bdir, sizeof bdir, dir, BACKUP_DIR); make_dir(bdir);
    for (i = 0; i < TARGET_COUNT; i++) {
        if (st[i] != ST_ORIG) continue;
        join(bak, sizeof bak, bdir, TARGETS[i].name);
        if (!file_exists(bak) && !write_file(bak, file[i], flen[i])) {
            snprintf(msg, cap, "Could not write the backup folder (%s).\nThe folder may be read-only. Nothing was changed.", BACKUP_DIR);
            goto done;
        }
    }

    /* 4) write temp files, then swap them in; roll back on any failure */
    for (i = 0; i < TARGET_COUNT; i++) {
        if (st[i] != ST_ORIG) continue;
        snprintf(path, sizeof path, "%s%c%s.patchtmp", dir, SEP, TARGETS[i].name);
        if (!write_file(path, out[i], outlen[i])) {
            int j; for (j = 0; j <= i; j++) { snprintf(path, sizeof path, "%s%c%s.patchtmp", dir, SEP, TARGETS[j].name); remove(path); }
            snprintf(msg, cap, "Could not write %s.\nThe folder may be write-protected. Nothing was changed.", TARGETS[i].name);
            goto done;
        }
    }
    for (i = 0; i < TARGET_COUNT; i++) {
        if (st[i] != ST_ORIG) continue;
        join(path, sizeof path, dir, TARGETS[i].name);
        snprintf(tmp, sizeof tmp, "%s%c%s.patchtmp", dir, SEP, TARGETS[i].name);
        if (!replace_file(tmp, path)) {
            int j;
            for (j = 0; j < TARGET_COUNT; j++) {                /* undo: put back every file already replaced */
                if (j != i && !replaced[j]) { snprintf(tmp, sizeof tmp, "%s%c%s.patchtmp", dir, SEP, TARGETS[j].name); remove(tmp); }
                if (replaced[j]) { join(path, sizeof path, dir, TARGETS[j].name); write_file(path, file[j], flen[j]); }
            }
            snprintf(tmp, sizeof tmp, "%s%c%s.patchtmp", dir, SEP, TARGETS[i].name); remove(tmp);
            snprintf(msg, cap, "Could not replace %s (is the setup running?). The original files were put back.", TARGETS[i].name);
            goto done;
        }
        replaced[i] = 1;
    }
    snprintf(msg, cap, "Done! The setup is now in English.\n\nYour Japanese originals were saved in the %s folder.\n"
                       "Now run SETUP.EXE to install the game.\nRun this program again any time to restore the originals.", BACKUP_DIR);
    rc = R_PATCHED;
done:
    for (i = 0; i < TARGET_COUNT; i++) { free(file[i]); free(raw[i]); free(out[i]); }
    return rc;
}

static int do_restore(const char *dir, char *msg, size_t cap)
{
    int i, rc = R_ERR; unsigned char *bk[TARGET_COUNT] = {0}; size_t bl[TARGET_COUNT] = {0}; char bdir[1024], path[1024], tmp[1100];
    join(bdir, sizeof bdir, dir, BACKUP_DIR);
    for (i = 0; i < TARGET_COUNT; i++) {
        unsigned char *raw = NULL; size_t rl = 0; int st;
        join(path, sizeof path, bdir, TARGETS[i].name);
        bk[i] = read_file(path, &bl[i]);
        if (!bk[i]) { snprintf(msg, cap, "The backup of %s was not found in %s, so there is nothing to restore.", TARGETS[i].name, BACKUP_DIR); goto done; }
        st = classify(&TARGETS[i], bk[i], bl[i], &raw, &rl); free(raw);
        if (st != ST_ORIG) { snprintf(msg, cap, "The backup of %s is not the original file. Nothing was changed.", TARGETS[i].name); goto done; }
    }
    for (i = 0; i < TARGET_COUNT; i++) {
        join(path, sizeof path, dir, TARGETS[i].name); snprintf(tmp, sizeof tmp, "%s.patchtmp", path);
        if (!write_file(tmp, bk[i], bl[i]) || !replace_file(tmp, path)) { remove(tmp); snprintf(msg, cap, "Could not write %s. Close the setup and try again.", TARGETS[i].name); goto done; }
    }
    snprintf(msg, cap, "Restored the original Japanese setup files.");
    rc = R_RESTORED;
done:
    for (i = 0; i < TARGET_COUNT; i++) free(bk[i]);
    return rc;
}

/* ------------------------------------------------------------------ entry */
#ifdef _WIN32
static void exe_dir(char *out, size_t cap)
{
    char *p; DWORD n = GetModuleFileNameA(NULL, out, (DWORD)cap);
    if (n == 0 || n >= cap) { GetCurrentDirectoryA((DWORD)cap, out); return; }
    p = strrchr(out, '\\'); if (p) *p = 0;
}

int WINAPI WinMain(HINSTANCE hi, HINSTANCE hp, LPSTR cmd, int show)
{
    char dir[1024], msg[2048], cur[1024], path[1024]; int r;
    (void)hi; (void)hp; (void)cmd; (void)show;
    exe_dir(dir, sizeof dir); join(path, sizeof path, dir, "SETUP.EXE");
    if (!file_exists(path)) { GetCurrentDirectoryA(sizeof cur, cur); join(path, sizeof path, cur, "SETUP.EXE"); if (file_exists(path)) strcpy(dir, cur); }
    r = do_patch(dir, msg, sizeof msg);
    if (r == R_ASK_RESTORE) {
        if (MessageBoxA(NULL, msg, TITLE, MB_YESNO | MB_ICONQUESTION) == IDYES) {
            r = do_restore(dir, msg, sizeof msg);
            MessageBoxA(NULL, msg, TITLE, MB_OK | (r == R_ERR ? MB_ICONERROR : MB_ICONINFORMATION));
        }
        return 0;
    }
    MessageBoxA(NULL, msg, TITLE, MB_OK | (r == R_ERR ? MB_ICONERROR : MB_ICONINFORMATION));
    return r == R_ERR ? 1 : 0;
}
#else
int main(int argc, char **argv)
{
    char msg[2048]; const char *dir = argc > 1 ? argv[1] : ".";
    int r = (argc > 2 && !strcmp(argv[2], "restore")) ? do_restore(dir, msg, sizeof msg) : do_patch(dir, msg, sizeof msg);
    printf("[%d] %s\n", r, msg);
    return r == R_ERR ? 1 : (r == R_ASK_RESTORE ? 2 : 0);
}
#endif
