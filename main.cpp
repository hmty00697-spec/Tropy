
#include <stdio.h>
#include <stdint.h>
#include <unistd.h>

#include "graphics.h"

#define SCREEN_WIDTH 1920
#define SCREEN_HEIGHT 1080
#define SCREEN_DEPTH 4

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

static void drawText(Scene2D* scene, const char* text,
                     int x, int y, int scale, Color color)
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

static void drawScreen(Scene2D* scene)
{
    Color background = {12, 17, 35};
    Color panel = {24, 33, 59};
    Color gold = {245, 190, 65};
    Color white = {245, 245, 250};
    Color blue = {55, 110, 190};

    scene->FrameBufferFill(background);

    // Main panel
    scene->DrawRectangle(310, 220, 1300, 640, panel);

    // Gold decorations
    scene->DrawRectangle(310, 220, 1300, 8, gold);
    scene->DrawRectangle(310, 852, 1300, 8, gold);
    scene->DrawRectangle(310, 220, 8, 640, gold);
    scene->DrawRectangle(1602, 220, 8, 640, gold);

    // Title
    drawText(scene, "MAHDI", 690, 350, 12, white);
    drawText(scene, "TROPHY", 690, 455, 12, gold);

    // Decorative button
    scene->DrawRectangle(710, 650, 500, 90, blue);
    scene->DrawRectangle(710, 650, 500, 5, gold);
    scene->DrawRectangle(710, 735, 500, 5, gold);

    // Ready indicator
    scene->DrawRectangle(925, 785, 70, 12, gold);
}

int main()
{
    setvbuf(stdout, NULL, _IONBF, 0);

    printf("MAHDI TROPHY GRAPHICS TEST\n");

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

    int frameID = 0;

    for (;;)
    {
        drawScreen(scene);

        scene->SubmitFlip(frameID);
        scene->FrameWait(frameID);
        scene->FrameBufferSwap();

        frameID++;
    }

    return 0;
}
