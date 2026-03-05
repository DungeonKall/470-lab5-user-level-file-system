#ifndef KYLE_LIBFC_H
#define KYLE_LIBFC_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILENAME 256
#define MAX_MODE 10
#define MAX_BUFFER 2048

typedef struct
{
    FILE *fp;
    char filename[MAX_FILENAME];
    char mode[MAX_MODE];
    int isOpen;
} FSFile;

int fileCreate(const char *filename);
FSFile *fileOpen(const char *filename, const char *mode);
int fileWrite(FSFile *file, const char *data);
int fileRead(FSFile *file, char *buffer, size_t bufferSize);
int fileClose(FSFile *file);
int fileDelete(const char *filename);

#endif
