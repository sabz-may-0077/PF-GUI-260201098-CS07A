#include "raylib.h"
#include <string>

const int GRID_SIZE = 24;
const int COLOR_COUNT = 10;
const int CELL_SIZE = 18;

Color getPixelColor(int code) {
    switch (code) {
        case 0: return Color{16, 22, 38, 255};
        case 1: return Color{31, 58, 56, 255};
        case 2: return Color{74, 153, 112, 255};
        case 3: return Color{112, 190, 132, 255};
        case 4: return Color{180, 226, 166, 255};
        case 5: return Color{221, 244, 202, 255};
        case 6: return Color{255, 214, 126, 255};
        case 7: return Color{54, 65, 75, 255};
        case 8: return Color{115, 132, 137, 255};
        case 9: return Color{125, 185, 91, 255};
        default: return MAGENTA;
    }
}

int main() {
    std::string studentName = "Sabahat Fatimah";
    std::string rollNumber = "260201098";
    std::string section = "BS-CS07A";
    std::string artworkTitle = "little smiski";
    std::string artworkTheme = "theme: a tiny, cute, green figure";

    int artwork[GRID_SIZE][GRID_SIZE] = {0};

    const char character[16][13] = {
        "000009900000",
        "000999990000",
        "000991199000",
        "001111111100",
        "011222222110",
        "112222222211",
        "122222222221",
        "122333332221",
        "122222222221",
        "122122122221",
        "122444222221",
        "112266662211",
        "011222222110",
        "001122221100",
        "001100001100",
        "011100001110"
    };

    for (int row = 0; row < 16; row++) {
        for (int column = 0; column < 12; column++) {
            artwork[row + 4][column + 6] = character[row][column] - '0';
        }
    }

    artwork[3][3] = 5;
    artwork[3][20] = 5;
    artwork[8][3] = 5;
    artwork[10][21] = 5;
    artwork[15][20] = 5;

    artwork[4][18] = 6;
    artwork[4][19] = 6;
    artwork[5][18] = 6;
    artwork[6][18] = 6;
    artwork[7][18] = 6;

    artwork[19][3] = 9;
    artwork[18][4] = 9;
    artwork[19][4] = 9;
    artwork[19][19] = 9;
    artwork[18][20] = 9;

    for (int column = 5; column <= 18; column++) {
        artwork[20][column] = 7;
    }

    for (int column = 6; column <= 17; column++) {
        artwork[21][column] = 8;
    }

    int colorTotals[COLOR_COUNT] = {0};
    int colorsUsed = 0;

    for (int row = 0; row < GRID_SIZE; row++) {
        for (int column = 0; column < GRID_SIZE; column++) {
            colorTotals[artwork[row][column]]++;
        }
    }

    for (int color = 0; color < COLOR_COUNT; color++) {
        if (colorTotals[color] > 0) {
            colorsUsed++;
        }
    }

    const std::string colorNames[COLOR_COUNT] = {
        "Night", "Deep green", "Glow green", "Leaf green", "Soft mint",
        "Star glow", "Moon gold", "Stone shadow", "Stone light", "Fresh leaf"
    };

    const int screenWidth = 1040;
    const int screenHeight = 650;

    InitWindow(screenWidth, screenHeight, "my pixel art gallery card");
    SetTargetFPS(60);

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(Color{20, 24, 39, 255});

        DrawRectangleLinesEx(
            Rectangle{18, 18, 1004, 614}, 3, Color{100, 132, 166, 255}
        );

        DrawRectangleLinesEx(
            Rectangle{38, 34, 964, 76}, 2, Color{80, 110, 145, 255}
        );
        DrawText(artworkTitle.c_str(), 56, 43, 30, Color{231, 240, 247, 255});
        DrawText(artworkTheme.c_str(), 58, 78, 16, Color{151, 181, 205, 255});

        const int canvasX = 58;
        const int canvasY = 139;

        DrawRectangleLinesEx(
            Rectangle{38, 122, 466, 452}, 2, Color{80, 110, 145, 255}
        );
        DrawText("PIXEL CANVAS  |  24 x 24", 56, 128, 15, Color{190, 211, 227, 255});

        for (int row = 0; row < GRID_SIZE; row++) {
            for (int column = 0; column < GRID_SIZE; column++) {
                int x = canvasX + column * CELL_SIZE;
                int y = canvasY + row * CELL_SIZE;

                DrawRectangle(
                    x, y, CELL_SIZE, CELL_SIZE,
                    getPixelColor(artwork[row][column])
                );
                DrawRectangleLines(
                    x, y, CELL_SIZE, CELL_SIZE, Color{26, 35, 55, 255}
                );
            }
        }

        DrawRectangleLinesEx(
            Rectangle{522, 122, 480, 452}, 2, Color{80, 110, 145, 255}
        );
        DrawText("COLOR LEGEND & LIVE STATS", 542, 132, 18, Color{231, 240, 247, 255});

        for (int color = 0; color < COLOR_COUNT; color++) {
            int y = 166 + color * 29;

            DrawRectangle(544, y, 22, 22, getPixelColor(color));
            DrawRectangleLines(
                544, y, 22, 22, Color{176, 193, 207, 255}
            );
            DrawText(
                colorNames[color].c_str(), 580, y + 2, 17,
                Color{213, 225, 234, 255}
            );
            DrawText(
                TextFormat("%d px", colorTotals[color]),
                880, y + 2, 17, Color{170, 199, 219, 255}
            );
        }

        DrawLine(544, 464, 976, 464, Color{80, 110, 145, 255});
        DrawText(TextFormat("Total cells: %d", GRID_SIZE * GRID_SIZE),
                 544, 478, 17, RAYWHITE);
        DrawText(TextFormat("Artwork pixels: %d",
                 GRID_SIZE * GRID_SIZE - colorTotals[0]),
                 544, 502, 17, RAYWHITE);
        DrawText(TextFormat("Colors used: %d", colorsUsed),
                 544, 526, 17, RAYWHITE);

        DrawRectangleLinesEx(
            Rectangle{38, 590, 964, 28}, 2, Color{80, 110, 145, 255}
        );
        DrawText(
            TextFormat("Student: %s    Roll No: %s    Section: %s",
            studentName.c_str(), rollNumber.c_str(), section.c_str()),
            52, 596, 15, Color{213, 225, 234, 255}
        );
        DrawText(
            "card #098",
            726, 596, 13, Color{151, 181, 205, 255}
        );

        EndDrawing();
    }

    CloseWindow();
    return 0;
}