// fileutil.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "fileutil.h"

/* ------------------------------------------------------------------
   Local helper for strdup (since strdup is POSIX, not standard C)
   ------------------------------------------------------------------ */
static char *xstrdup(const char *s)
{
    size_t n = strlen(s) + 1;
    char *p = (char *)malloc(n);
    if (!p)
        return NULL;
    memcpy(p, s, n);
    return p;
}

/* =========================
   Array-of-Arrays versions
   ========================= */

char **loadFileAA(char *filename, int *size)
{
    FILE *fp = fopen(filename, "r");
    if (!fp) {
        perror("Error opening file");
        return NULL;
    }

    char **arr = NULL;
    int capacity = 0;
    int count = 0;
    char buf[256];

    while (fgets(buf, sizeof(buf), fp)) {
        buf[strcspn(buf, "\n")] = '\0';  // strip trailing newline

        if (count == capacity) {
            int newcap = capacity ? capacity * 2 : 8;
            char **tmp = (char **)realloc(arr, (size_t)newcap * sizeof(*arr));
            if (!tmp) {
                perror("realloc failed");
                // free anything we already allocated before bailing
                for (int i = 0; i < count; i++) free(arr[i]);
                free(arr);
                fclose(fp);
                return NULL;
            }
            arr = tmp;
            capacity = newcap;
        }

        arr[count] = xstrdup(buf);
        if (!arr[count]) {
            perror("xstrdup failed");
            for (int i = 0; i < count; i++) free(arr[i]);
            free(arr);
            fclose(fp);
            return NULL;
        }
        count++;
    }

    fclose(fp);
    if (size) *size = count;
    return arr;
}

char *substringSearchAA(char *target, char **arr, int size)
{
    if (!target || !arr) return NULL;
    for (int i = 0; i < size; i++) {
        if (arr[i] && strstr(arr[i], target)) {
            return arr[i]; // first matching line
        }
    }
    return NULL;
}

void freeAA(char **arr, int size)
{
    if (!arr) return;
    for (int i = 0; i < size; i++) {
        free(arr[i]);
    }
    free(arr);
}

/* =========================
   2D-array versions (stubs)
   These are only here so the
   header compiles cleanly.
   ========================= */

char (*loadFile2D(char *filename, int *size))[COLS]
{
    (void)filename; (void)size;
    return NULL;
}

char *substringSearch2D(char *target, char (*arr)[COLS], int size)
{
    (void)target; (void)arr; (void)size;
    return NULL;
}

void free2D(char (*arr)[COLS])
{
    (void)arr;
}
