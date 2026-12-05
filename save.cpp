
#include "save.h"

#include <stdio.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>

#include <orbis/SaveData.h>
#include <orbis/UserService.h>

#define SAVE_DIRECTORY "MAHDI_TROPHY"
#define SAVE_FILENAME "progress.dat"

static bool MountSave(
    OrbisSaveDataMountResult* result,
    OrbisSaveDataMountPoint* point
)
{
    int userID = -1;

    if (sceUserServiceGetForegroundUser(&userID) < 0)
        return false;

    if (sceSaveDataInitialize3(0) < 0)
        return false;

    OrbisSaveDataDirName dirName = {};

    strncpy(
        dirName.data,
        SAVE_DIRECTORY,
        sizeof(dirName.data) - 1
    );

    OrbisSaveDataMount2 mount = {};

    mount.userId = userID;
    mount.dirName = &dirName;
    mount.blocks = ORBIS_SAVE_DATA_BLOCKS_MIN2;
    mount.mountMode =
        ORBIS_SAVE_DATA_MOUNT_MODE_RDWR |
        ORBIS_SAVE_DATA_MOUNT_MODE_CREATE2;

    memset(result, 0, sizeof(*result));

    if (sceSaveDataMount2(&mount, result) < 0)
    {
        sceSaveDataTerminate();
        return false;
    }

    memset(point, 0, sizeof(*point));

    strncpy(
        point->data,
        result->mountPathName,
        sizeof(point->data) - 1
    );

    return true;
}

static void UnmountSave(OrbisSaveDataMountPoint* point)
{
    sceSaveDataUmount(point);
    sceSaveDataTerminate();
}

static bool GetSavePath(
    const OrbisSaveDataMountResult* result,
    char* path,
    size_t pathSize
)
{
    if (!result || result->mountPathName[0] == '\0')
        return false;

    snprintf(
        path,
        pathSize,
        "%s/%s",
        result->mountPathName[0] == '/'
            ? result->mountPathName
            : "/",
        SAVE_FILENAME
    );

    if (result->mountPathName[0] != '/')
    {
        snprintf(
            path,
            pathSize,
            "/%s/%s",
            result->mountPathName,
            SAVE_FILENAME
        );
    }

    return true;
}

void ProgressReset(GameProgress* progress)
{
    if (!progress)
        return;

    memset(progress, 0, sizeof(GameProgress));

    progress->magic = SAVE_MAGIC;
    progress->version = SAVE_VERSION;
}

bool ProgressLoad(GameProgress* progress)
{
    if (!progress)
        return false;

    ProgressReset(progress);

    OrbisSaveDataMountResult result = {};
    OrbisSaveDataMountPoint point = {};

    if (!MountSave(&result, &point))
        return false;

    char path[128] = {};
    bool success = false;

    if (GetSavePath(&result, path, sizeof(path)))
    {
        int fd = open(path, O_RDONLY);

        if (fd >= 0)
        {
            GameProgress loaded = {};
            ssize_t total = 0;

            while (total < (ssize_t)sizeof(loaded))
            {
                ssize_t bytes = read(
                    fd,
                    ((char*)&loaded) + total,
                    sizeof(loaded) - total
                );

                if (bytes <= 0)
                    break;

                total += bytes;
            }

            close(fd);

            if (
                total == (ssize_t)sizeof(loaded) &&
                loaded.magic == SAVE_MAGIC &&
                loaded.version == SAVE_VERSION
            )
            {
                *progress = loaded;
                success = true;
            }
        }
    }

    UnmountSave(&point);
    return success;
}

bool ProgressSave(const GameProgress* progress)
{
    if (!progress)
        return false;

    GameProgress data = *progress;

    data.magic = SAVE_MAGIC;
    data.version = SAVE_VERSION;

    OrbisSaveDataMountResult result = {};
    OrbisSaveDataMountPoint point = {};

    if (!MountSave(&result, &point))
        return false;

    char path[128] = {};
    bool success = false;

    if (GetSavePath(&result, path, sizeof(path)))
    {
        int fd = open(
            path,
            O_WRONLY | O_CREAT | O_TRUNC,
            0777
        );

        if (fd >= 0)
        {
            ssize_t total = 0;

            while (total < (ssize_t)sizeof(data))
            {
                ssize_t bytes = write(
                    fd,
                    ((const char*)&data) + total,
                    sizeof(data) - total
                );

                if (bytes <= 0)
                    break;

                total += bytes;
            }

            success = (total == (ssize_t)sizeof(data));

            if (success)
                fsync(fd);

            close(fd);
        }
    }

    UnmountSave(&point);
    return success;
}
