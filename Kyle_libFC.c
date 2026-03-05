#include "Kyle_libFC.h"

int fileCreate(const char *filename)
{
    FILE *fp = fopen(filename, "w");

    if (fp == NULL)
    {
        perror("fileCreate failed");
        return -1;
    }

    fclose(fp);
    return 0;
}

FSFile *fileOpen(const char *filename, const char *mode)
{
    FSFile *file = (FSFile *)malloc(sizeof(FSFile));

    if (file == NULL)
    {
        perror("memory allocation failed in fileOpen");
        return NULL;
    }

    file->fp = fopen(filename, mode);

    if (file->fp == NULL)
    {
        perror("fileOpen failed");
        free(file);
        return NULL;
    }

    strncpy(file->filename, filename, MAX_FILENAME - 1);
    file->filename[MAX_FILENAME - 1] = '\0';

    strncpy(file->mode, mode, MAX_MODE - 1);
    file->mode[MAX_MODE - 1] = '\0';

    file->isOpen = 1;

    return file;
}

int fileWrite(FSFile *file, const char *data)
{
    if (file == NULL || file->fp == NULL || file->isOpen == 0)
    {
        fprintf(stderr, "fileWrite failed: invalid or closed file\n");
        return -1;
    }

    if (fputs(data, file->fp) == EOF)
    {
        perror("fileWrite failed");
        return -1;
    }

    return 0;
}

int fileRead(FSFile *file, char *buffer, size_t bufferSize)
{
    if (file == NULL || file->fp == NULL || file->isOpen == 0)
    {
        fprintf(stderr, "fileRead failed: invalid or closed file\n");
        return -1;
    }

    if (buffer == NULL || bufferSize == 0)
    {
        fprintf(stderr, "fileRead failed: invalid buffer\n");
        return -1;
    }

    size_t bytesRead = fread(buffer, 1, bufferSize - 1, file->fp);
    buffer[bytesRead] = '\0';

    if (ferror(file->fp))
    {
        perror("fileRead failed");
        return -1;
    }

    return (int)bytesRead;
}

int fileClose(FSFile *file)
{
    if (file == NULL)
    {
        fprintf(stderr, "fileClose failed: file pointer is NULL\n");
        return -1;
    }

    if (file->fp != NULL && file->isOpen == 1)
    {
        if (fclose(file->fp) != 0)
        {
            perror("fileClose failed");
            free(file);
            return -1;
        }
    }

    file->fp = NULL;
    file->isOpen = 0;
    free(file);

    return 0;
}

int fileDelete(const char *filename)
{
    if (remove(filename) != 0)
    {
        perror("fileDelete failed");
        return -1;
    }

    return 0;
}
