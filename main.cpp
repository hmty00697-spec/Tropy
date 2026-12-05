
#include <stdio.h>
#include <stdint.h>
#include <unistd.h>

#include <orbis/Pad.h>
#include <orbis/UserService.h>

#include "graphics.h"
#include "save.h"

#define SCREEN_WIDTH 1920
#define SCREEN_HEIGHT 1080
#define SCREEN_DEPTH 4

// -------------------- FONT --------------------

static const uint8_t* getGlyph(char c)
{
    static const uint8_t A[7] = {14,17,17,31,17,17,17};
    static const uint8_t D[7] = {30,17,17,17,17,17,30};
    static const uint8_t H[7] = {17,17,17,31,17,17,17};
    static const uint8_t I[7] = {31,4,4,4,4,4,31};
    static const uint8_t M[7] = {17,27,21,21,17,17,17};
    static const uint8_t O[7] = {14,17,17,17,17,17,14};
    static const uint8_t P[7] = {30,17,17,30,16,16,16};
    static const uint8_t R[7] = {30,17,17,30,20,18,17};
    static const uint8_t T[7] = {31,4,4,4,4,4,4};
    static const uint8_t Y[7] = {17,17,10,4,4,4,4};
    static const uint8_t E[7] = {31,16,16,30,16,16,31};
    static const uint8_t S[7] = {15,16,16,14,1,1,30};
    static const uint8_t G[7] = {14,17,16,23,17,17,14};
    static const uint8_t C[7] = {14,17,16,16,16,17,14};
    static const uint8_t N[7] = {17,25,25,21,19,19,17};
    static const uint8_t L[7] = {16,16,16,16,16,16,31};

    switch (c)
    {
        case 'A': return A;
        case 'D': return D;
        case 'H': return H;
        case 'I': return I;
        case 'M': return M;
        case 'O': return O;
        case 'P': return P;
        case 'R': return R;
        case 'T': return T;
        case 'Y': return Y;
        case 'E': return E;
        case 'S': return S;
        case 'G': return G;
        case 'C': return C;
        case 'N': return N;
        case 'L': return L;
        default: return 0;
    }
}

static void drawText(
    Scene2D* scene,
    const char* text,
    int x,
    int y,
    int scale,
    Color color
)
{
    while (*text)
    {
        const uint8_t* glyph = getGlyph(*text);

        if (glyph)
        {
            for (int row = 0; row < 7; row++)
            {
                for (int col = 0; col < 5; col++)
                {
                    if (glyph[row] & (1 << (4 - col)))
                    {
                        scene->DrawRectangle(
                            x + col * scale,
                            y + row * scale,
                            scale,
                            scale,
                            color
                        );
                    }
                }
            }
        }

        x += 6 * scale;
        text++;
    }
}

// -------------------- NUMBERS --------------------

static void drawDigit(
    Scene2D* scene,
    int digit,
    int x,
    int y,
    int scale,
    Color color
)
{
    static const uint8_t numbers[10][7] =
    {
        {14,17,19,21,25,17,14},
        {4,12,4,4,4,4,14},
        {14,17,1,2,4,8,31},
        {30,1,1,14,1,1,30},
        {2,6,10,18,31,2,2},
        {31,16,16,30,1,1,30},
        {14,16,16,30,17,17,14},
        {31,1,2,4,8,8,8},
        {14,17,17,14,17,17,14},
        {14,17,17,15,1,1,14}
    };

    if (digit < 0 || digit > 9)
        return;

    for (int row = 0; row < 7; row++)
    {
        for (int col = 0; col < 5; col++)
        {
            if (numbers[digit][row] & (1 << (4 - col)))
            {
                scene->DrawRectangle(
                    x + col * scale,
                    y + row * scale,
                    scale,
                    scale,
                    color
                );
            }
        }
    }
}

static void drawNumber(
    Scene2D* scene,
    uint64_t number,
    int x,
    int y,
    int scale,
    Color color
)
{
    char buffer[32];

    snprintf(
        buffer,
        sizeof(buffer),
        "%llu",
        (unsigned long long)number
    );

    int length = 0;

    while (buffer[length])
        length++;

    int totalWidth = length * 6 * scale - scale;
    x -= totalWidth / 2;

    for (int i = 0; i < length; i++)
    {
        drawDigit(
            scene,
            buffer[i] - '0',
            x,
            y,
            scale,
            color
        );

        x += 6 * scale;
    }
}

// -------------------- SCREEN --------------------

static void drawScreen(
    Scene2D* scene,
    uint64_t clicks,
    uint32_t trophies,
    bool controllerReady
)
{
    Color background = {12, 17, 35};
    Color panel = {24, 33, 59};
    Color gold = {245, 190, 65};
    Color white = {245, 245, 250};
    Color blue = {55, 110, 190};
    Color green = {60, 200, 130};
    Color red = {220, 75, 75};

    scene->FrameBufferFill(background);

    scene->DrawRectangle(310, 220, 1300, 640, panel);

    scene->DrawRectangle(310, 220, 1300, 8, gold);
    scene->DrawRectangle(310, 852, 1300, 8, gold);
    scene->DrawRectangle(310, 220, 8, 640, gold);
    scene->DrawRectangle(1602, 220, 8, 640, gold);

    drawText(scene, "MAHDI", 690, 300, 12, white);
    drawText(scene, "TROPHY", 690, 405, 12, gold);

    drawNumber(scene, clicks, 960, 555, 10, white);

    scene->DrawRectangle(710, 700, 500, 90, blue);
    scene->DrawRectangle(710, 700, 500, 5, gold);
    scene->DrawRectangle(710, 785, 500, 5, gold);

    if (controllerReady)
        scene->DrawRectangle(925, 815, 70, 12, green);
    else
        scene->DrawRectangle(925, 815, 70, 12, red);
}

// -------------------- MAIN --------------------

int main()
{
    setvbuf(stdout, NULL, _IONBF, 0);

    printf("MAHDI TROPHY STARTED\n");

    // Initialize user service before loading saved data
    int userID = -1;

    int userResult = sceUserServiceInitialize(NULL);

    if (userResult < 0)
    {
        printf("User service initialization failed: %d\n",
               userResult);

        for (;;)
            sleep(1);
    }

    if (sceUserServiceGetForegroundUser(&userID) < 0)
    {
        printf("Could not get foreground user.\n");

        for (;;)
            sleep(1);
    }

    // Initialize graphics
    Scene2D* scene = new Scene2D(
        SCREEN_WIDTH,
        SCREEN_HEIGHT,
        SCREEN_DEPTH
    );

    if (!scene->Init(0xC000000, 2))
    {
        printf("Graphics initialization failed!\n");

        for (;;)
            sleep(1);
    }

    scene->SetActiveFrameBuffer(0);

    // Load saved progress
    GameProgress progress = {};

    if (!ProgressLoad(&progress))
    {
        ProgressReset(&progress);
        printf("No previous save found.\n");
    }
    else
    {
        printf("Progress loaded.\n");
    }

    uint64_t clicks = progress.clicks;

    // Initialize controller
    bool controllerReady = false;
    bool previousCross = false;

    int controllerHandle = -1;

    if (scePadInit() >= 0)
    {
        controllerHandle = scePadOpen(
            userID,
            ORBIS_PAD_PORT_TYPE_STANDARD,
            0,
            NULL
        );

        if (controllerHandle >= 0)
            controllerReady = true;
    }

    int frameID = 0;

    // Main game loop
    for (;;)
    {
        if (controllerHandle >= 0)
        {
            OrbisPadData padData = {};

            int result = scePadReadState(
                controllerHandle,
                &padData
            );

            if (result > 0 && padData.connected)
            {
                bool currentCross =
                    (padData.buttons & ORBIS_PAD_BUTTON_CROSS) != 0;

                // Count one click per button press
                if (currentCross && !previousCross)
                {
                    clicks++;

                    progress.clicks = clicks;

                    uint32_t newTrophies =
                        (clicks / 50 > 100)
                        ? 100
                        : (uint32_t)(clicks / 50);

                    bool trophyChanged =
                        newTrophies != progress.trophiesUnlocked;

                    progress.trophiesUnlocked = newTrophies;

                    progress.specialTrophyUnlocked =
                        (clicks >= 1000) ? 1 : 0;

                    // Save every 10 clicks or when a trophy unlocks
                    if ((clicks % 10 == 0) || trophyChanged)
                    {
                        if (ProgressSave(&progress))
                        {
                            printf(
                                "Progress saved: %llu\n",
                                (unsigned long long)clicks
                            );
                        }
                        else
                        {
                            printf("Save failed!\n");
                        }
                    }
                }

                previousCross = currentCross;
                controllerReady = true;
            }
            else
            {
                controllerReady = false;
                previousCross = false;
            }
        }

        drawScreen(
            scene,
            clicks,
            progress.trophiesUnlocked,
            controllerReady
        );

        scene->SubmitFlip(frameID);
        scene->FrameWait(frameID);
        scene->FrameBufferSwap();

        frameID++;
    }

    return 0;
}
