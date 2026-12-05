
#include <stdio.h>
#include <stdint.h>
#include <unistd.h>

#include <orbis/Pad.h>
#include <orbis/UserService.h>

#include "graphics.h"
#include "save.h"
#include "trophies.h"

#define SCREEN_WIDTH 1920
#define SCREEN_HEIGHT 1080
#define SCREEN_DEPTH 4

// ---------------- FONT ----------------

static const uint8_t* getGlyph(char c)
{
    static const uint8_t A[7] = {14,17,17,31,17,17,17};
    static const uint8_t B[7] = {30,17,17,30,17,17,30};
    static const uint8_t C[7] = {14,17,16,16,16,17,14};
    static const uint8_t D[7] = {30,17,17,17,17,17,30};
    static const uint8_t E[7] = {31,16,16,30,16,16,31};
    static const uint8_t F[7] = {31,16,16,30,16,16,16};
    static const uint8_t G[7] = {14,17,16,23,17,17,14};
    static const uint8_t H[7] = {17,17,17,31,17,17,17};
    static const uint8_t I[7] = {31,4,4,4,4,4,31};
    static const uint8_t K[7] = {17,18,20,24,20,18,17};
    static const uint8_t L[7] = {16,16,16,16,16,16,31};
    static const uint8_t M[7] = {17,27,21,21,17,17,17};
    static const uint8_t N[7] = {17,25,25,21,19,19,17};
    static const uint8_t O[7] = {14,17,17,17,17,17,14};
    static const uint8_t P[7] = {30,17,17,30,16,16,16};
    static const uint8_t R[7] = {30,17,17,30,20,18,17};
    static const uint8_t S[7] = {15,16,16,14,1,1,30};
    static const uint8_t T[7] = {31,4,4,4,4,4,4};
    static const uint8_t U[7] = {17,17,17,17,17,17,14};
    static const uint8_t X[7] = {17,17,10,4,10,17,17};
    static const uint8_t Y[7] = {17,17,10,4,4,4,4};

    switch (c)
    {
        case 'A': return A;
        case 'B': return B;
        case 'C': return C;
        case 'D': return D;
        case 'E': return E;
        case 'F': return F;
        case 'G': return G;
        case 'H': return H;
        case 'I': return I;
        case 'K': return K;
        case 'L': return L;
        case 'M': return M;
        case 'N': return N;
        case 'O': return O;
        case 'P': return P;
        case 'R': return R;
        case 'S': return S;
        case 'T': return T;
        case 'U': return U;
        case 'X': return X;
        case 'Y': return Y;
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

// ---------------- NUMBERS ----------------

static const uint8_t digits[10][7] =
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

static void drawDigit(
    Scene2D* scene,
    int digit,
    int x,
    int y,
    int scale,
    Color color
)
{
    if (digit < 0 || digit > 9)
        return;

    for (int row = 0; row < 7; row++)
    {
        for (int col = 0; col < 5; col++)
        {
            if (digits[digit][row] & (1 << (4 - col)))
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

static void drawNumberLeft(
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

    for (int i = 0; buffer[i]; i++)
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

// ---------------- MAIN SCREEN ----------------

static void drawMainScreen(
    Scene2D* scene,
    uint64_t clicks,
    uint32_t trophies,
    bool controllerReady,
    int toastFrames,
    uint32_t lastTrophy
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

    scene->DrawRectangle(310, 170, 1300, 740, panel);

    scene->DrawRectangle(310, 170, 1300, 8, gold);
    scene->DrawRectangle(310, 902, 1300, 8, gold);
    scene->DrawRectangle(310, 170, 8, 740, gold);
    scene->DrawRectangle(1602, 170, 8, 740, gold);

    drawText(scene, "MAHDI", 690, 235, 12, white);
    drawText(scene, "TROPHY", 690, 340, 12, gold);

    drawText(scene, "CLICKS", 820, 490, 5, white);
    drawNumber(scene, clicks, 960, 555, 10, white);

    scene->DrawRectangle(710, 680, 500, 100, blue);
    scene->DrawRectangle(710, 680, 500, 5, gold);
    scene->DrawRectangle(710, 775, 500, 5, gold);

    drawText(scene, "MAHDI", 850, 710, 7, white);

    drawText(scene, "TROPHY", 650, 825, 3, gold);
    drawNumberLeft(scene, trophies, 800, 825, 3, white);
    drawText(scene, "100", 1080, 825, 3, white);

    if (controllerReady)
        scene->DrawRectangle(925, 860, 70, 12, green);
    else
        scene->DrawRectangle(925, 860, 70, 12, red);

    if (toastFrames > 0)
    {
        scene->DrawRectangle(570, 80, 780, 75, gold);
        drawText(scene, "TROPHY", 690, 105, 5, background);
        drawText(scene, "UNLOCKED", 940, 105, 5, background);
        drawNumber(scene, lastTrophy, 1300, 105, 5, background);
    }
}

// ---------------- TROPHY MENU ----------------

static void drawTrophyMenu(
    Scene2D* scene,
    uint64_t clicks,
    uint32_t selected
)
{
    Color background = {12, 17, 35};
    Color panel = {24, 33, 59};
    Color gold = {245, 190, 65};
    Color white = {245, 245, 250};
    Color green = {60, 200, 130};
    Color gray = {115, 125, 145};
    Color blue = {55, 110, 190};

    scene->FrameBufferFill(background);

    scene->DrawRectangle(250, 100, 1420, 880, panel);

    scene->DrawRectangle(250, 100, 1420, 7, gold);
    scene->DrawRectangle(250, 973, 1420, 7, gold);

    drawText(scene, "TROPHY", 520, 145, 8, gold);
    drawText(scene, "100", 1100, 160, 5, white);

    uint32_t unlocked = TrophyUnlockedCount(clicks);

    drawText(scene, "UNLOCKED", 520, 240, 4, green);
    drawNumberLeft(scene, unlocked, 850, 240, 4, white);

    drawText(scene, "PAGE", 1120, 240, 4, white);
    drawNumberLeft(scene, (selected / 10) + 1, 1280, 240, 4, gold);
    drawText(scene, "10", 1350, 240, 4, white);

    uint32_t first = (selected / 10) * 10;

    for (uint32_t i = 0; i < 10; i++)
    {
        uint32_t trophyID = first + i + 1;
        int y = 310 + (int)i * 58;

        bool isUnlocked =
            TrophyIsUnlocked(clicks, trophyID);

        if (trophyID == selected + 1)
        {
            scene->DrawRectangle(
                420, y - 10, 1080, 48, blue
            );
        }

        drawText(scene, "TROPHY", 470, y, 3, white);
        drawNumberLeft(scene, trophyID, 620, y, 3, gold);

        if (isUnlocked)
        {
            drawText(scene, "UNLOCKED", 1050, y, 3, green);
        }
        else
        {
            drawText(scene, "LOCKED", 1050, y, 3, gray);
        }

        drawNumberLeft(
            scene,
            TrophyRequiredClicks(trophyID),
            1330,
            y,
            3,
            white
        );
    }

    drawText(scene, "BACK", 500, 920, 4, gold);
    drawText(scene, "L1", 850, 920, 4, white);
    drawText(scene, "R1", 1050, 920, 4, white);
}

// ---------------- MAIN ----------------

int main()
{
    setvbuf(stdout, NULL, _IONBF, 0);

    printf("MAHDI TROPHY STARTED\n");

    int userID = -1;

    if (sceUserServiceInitialize(NULL) < 0)
    {
        printf("User service initialization failed.\n");
        for (;;) sleep(1);
    }

    if (sceUserServiceGetForegroundUser(&userID) < 0)
    {
        printf("Could not get foreground user.\n");
        for (;;) sleep(1);
    }

    Scene2D* scene = new Scene2D(
        SCREEN_WIDTH,
        SCREEN_HEIGHT,
        SCREEN_DEPTH
    );

    if (!scene->Init(0xC000000, 2))
    {
        printf("Graphics initialization failed!\n");
        for (;;) sleep(1);
    }

    scene->SetActiveFrameBuffer(0);

    GameProgress progress = {};

    if (!ProgressLoad(&progress))
    {
        ProgressReset(&progress);
        printf("Starting new progress.\n");
    }
    else
    {
        printf("Progress loaded.\n");
    }

    if (progress.totalGamesOpened < 0xFFFFFFFF)
        progress.totalGamesOpened++;

    uint64_t clicks = progress.clicks;

    progress.trophiesUnlocked =
        TrophyUnlockedCount(clicks);

    progress.specialTrophyUnlocked =
        clicks >= 1000 ? 1 : 0;

    ProgressSave(&progress);

    bool controllerReady = false;
    int controllerHandle = -1;

    if (scePadInit() >= 0)
    {
        controllerHandle = scePadOpen(
            userID,
            ORBIS_PAD_PORT_TYPE_STANDARD,
            0,
            NULL
        );

        controllerReady = controllerHandle >= 0;
    }

    bool previousCross = false;
    bool previousTriangle = false;
    bool previousCircle = false;
    bool previousUp = false;
    bool previousDown = false;
    bool previousL1 = false;
    bool previousR1 = false;

    bool trophyMenu = false;

    uint32_t selectedTrophy = 0;
    uint32_t lastTrophy = 0;

    int toastFrames = 0;
    int frameID = 0;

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
                uint32_t buttons = padData.buttons;

                bool cross =
                    (buttons & ORBIS_PAD_BUTTON_CROSS) != 0;

                bool triangle =
                    (buttons & ORBIS_PAD_BUTTON_TRIANGLE) != 0;

                bool circle =
                    (buttons & ORBIS_PAD_BUTTON_CIRCLE) != 0;

                bool up =
                    (buttons & ORBIS_PAD_BUTTON_UP) != 0;

                bool down =
                    (buttons & ORBIS_PAD_BUTTON_DOWN) != 0;

                bool l1 =
                    (buttons & ORBIS_PAD_BUTTON_L1) != 0;

                bool r1 =
                    (buttons & ORBIS_PAD_BUTTON_R1) != 0;

                if (triangle && !previousTriangle)
                    trophyMenu = !trophyMenu;

                if (circle && !previousCircle)
                    trophyMenu = false;

                if (trophyMenu)
                {
                    if (up && !previousUp)
                    {
                        if (selectedTrophy > 0)
                            selectedTrophy--;
                    }

                    if (down && !previousDown)
                    {
                        if (selectedTrophy < 99)
                            selectedTrophy++;
                    }

                    if (l1 && !previousL1)
                    {
                        if (selectedTrophy >= 10)
                            selectedTrophy -= 10;
                    }

                    if (r1 && !previousR1)
                    {
                        if (selectedTrophy <= 89)
                            selectedTrophy += 10;
                    }
                }
                else
                {
                    if (cross && !previousCross)
                    {
                        if (clicks < MAX_CLICKS)
                        {
                            clicks++;

                            progress.clicks = clicks;

                            uint32_t newTrophies =
                                TrophyUnlockedCount(clicks);

                            bool trophyChanged =
                                newTrophies >
                                progress.trophiesUnlocked;

                            progress.trophiesUnlocked =
                                newTrophies;

                            progress.specialTrophyUnlocked =
                                clicks >= 1000 ? 1 : 0;

                            if (trophyChanged)
                            {
                                lastTrophy = newTrophies;
                                toastFrames = 180;
                            }

                            if (
                                (clicks % 10 == 0) ||
                                trophyChanged
                            )
                            {
                                if (ProgressSave(&progress))
                                {
                                    printf(
                                        "Saved clicks: %llu\n",
                                        (unsigned long long)clicks
                                    );
                                }
                                else
                                {
                                    printf("Save failed!\n");
                                }
                            }
                        }
                    }
                }

                previousCross = cross;
                previousTriangle = triangle;
                previousCircle = circle;
                previousUp = up;
                previousDown = down;
                previousL1 = l1;
                previousR1 = r1;

                controllerReady = true;
            }
            else
            {
                controllerReady = false;

                previousCross = false;
                previousTriangle = false;
                previousCircle = false;
                previousUp = false;
                previousDown = false;
                previousL1 = false;
                previousR1 = false;
            }
        }

        if (toastFrames > 0)
            toastFrames--;

        if (trophyMenu)
        {
            drawTrophyMenu(
                scene,
                clicks,
                selectedTrophy
            );
        }
        else
        {
            drawMainScreen(
                scene,
                clicks,
                progress.trophiesUnlocked,
                controllerReady,
                toastFrames,
                lastTrophy
            );
        }

        scene->SubmitFlip(frameID);
        scene->FrameWait(frameID);
        scene->FrameBufferSwap();

        frameID++;
    }

    return 0;
}
