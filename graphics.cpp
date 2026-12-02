
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <errno.h>
#include <string>

#include "graphics.h"

Scene2D::Scene2D(int w, int h, int pixelDepth)
{
    width = w;
    height = h;
    depth = pixelDepth;
    frameBufferSize = width * height * depth;
    video = -1;
    videoMem = NULL;
    videoMemSP = 0;
    frameBuffers = NULL;
    activeFrameBufferIdx = 0;
}

Scene2D::~Scene2D()
{
}

bool Scene2D::Init(size_t memSize, int numFrameBuffers)
{
    video = sceVideoOutOpen(ORBIS_VIDEO_USER_MAIN,
                            ORBIS_VIDEO_OUT_BUS_MAIN, 0, 0);

    if (video < 0)
        return false;

    if (!initFlipQueue())
        return false;

    if (!allocateVideoMem(memSize, 0x200000))
        return false;

    if (!allocateFrameBuffers(numFrameBuffers))
        return false;

    sceVideoOutSetFlipRate(video, 0);
    return true;
}

bool Scene2D::initFlipQueue()
{
    int rc = sceKernelCreateEqueue(&flipQueue, "MAHDI TROPHY");
    if (rc < 0)
        return false;

    return sceVideoOutAddFlipEvent(flipQueue, video, 0) == 0;
}

bool Scene2D::allocateFrameBuffers(int num)
{
    frameBufferCount = num;
    frameBuffers = new char*[num];

    for (int i = 0; i < num; i++)
        frameBuffers[i] = allocateDisplayMem(frameBufferSize);

    sceVideoOutSetBufferAttribute(
        &attr, 0x80000000, 1, 0,
        width, height, width
    );

    return sceVideoOutRegisterBuffers(
        video, 0, (void**)frameBuffers, num, &attr
    ) == 0;
}

char* Scene2D::allocateDisplayMem(size_t size)
{
    char* result = (char*)videoMemSP;
    videoMemSP += size;
    return result;
}

bool Scene2D::allocateVideoMem(size_t size, int alignment)
{
    directMemAllocationSize =
        (size + alignment - 1) / alignment * alignment;

    int rc = sceKernelAllocateDirectMemory(
        0, sceKernelGetDirectMemorySize(),
        directMemAllocationSize, alignment,
        3, &directMemOff
    );

    if (rc < 0)
        return false;

    rc = sceKernelMapDirectMemory(
        &videoMem, directMemAllocationSize,
        0x33, 0, directMemOff, alignment
    );

    if (rc < 0)
    {
        sceKernelReleaseDirectMemory(
            directMemOff, directMemAllocationSize
        );
        return false;
    }

    videoMemSP = (uintptr_t)videoMem;
    return true;
}

void Scene2D::deallocateVideoMem()
{
    if (directMemAllocationSize)
    {
        sceKernelReleaseDirectMemory(
            directMemOff, directMemAllocationSize
        );
    }

    delete[] frameBuffers;
    frameBuffers = NULL;
}

void Scene2D::SetActiveFrameBuffer(int index)
{
    if (index >= 0 && index < frameBufferCount)
        activeFrameBufferIdx = index;
}

void Scene2D::SubmitFlip(int frameID)
{
    sceVideoOutSubmitFlip(
        video, activeFrameBufferIdx,
        ORBIS_VIDEO_OUT_FLIP_VSYNC, frameID
    );
}

void Scene2D::FrameWait(int frameID)
{
    OrbisKernelEvent evt;
    int count = 0;

    for (;;)
    {
        OrbisVideoOutFlipStatus status;
        sceVideoOutGetFlipStatus(video, &status);

        if (status.flipArg == frameID)
            break;

        if (sceKernelWaitEqueue(
            flipQueue, &evt, 1, &count, 0
        ) != 0)
            break;
    }
}

void Scene2D::FrameBufferSwap()
{
    activeFrameBufferIdx =
        (activeFrameBufferIdx + 1) % frameBufferCount;
}

void Scene2D::FrameBufferClear()
{
    Color white = {255, 255, 255};
    FrameBufferFill(white);
}

void Scene2D::FrameBufferFill(Color color)
{
    DrawRectangle(0, 0, width, height, color);
}

void Scene2D::DrawPixel(int x, int y, Color color)
{
    if (x < 0 || y < 0 || x >= width || y >= height)
        return;

    int pixel = (y * width) + x;

    uint32_t encoded =
        0x80000000 |
        ((uint32_t)color.r << 16) |
        ((uint32_t)color.g << 8) |
        color.b;

    ((uint32_t*)frameBuffers[activeFrameBufferIdx])[pixel] =
        encoded;
}

void Scene2D::DrawRectangle(
    int x, int y, int w, int h, Color color)
{
    if (w <= 0 || h <= 0)
        return;

    int xEnd = x + w;
    int yEnd = y + h;

    if (x < 0) x = 0;
    if (y < 0) y = 0;
    if (xEnd > width) xEnd = width;
    if (yEnd > height) yEnd = height;

    for (int py = y; py < yEnd; py++)
    {
        for (int px = x; px < xEnd; px++)
            DrawPixel(px, py, color);
    }
}
