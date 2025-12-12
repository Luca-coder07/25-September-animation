#include "raylib.h"
#include "math.h"
//#include <stdio.h>

#define NB_MANIFESTANTS 6

typedef struct {
    Vector2 position;
    float animationOffset;
    char *msg;
} Manifestant;

int main(void)
{
    const int screenWidth = 800;
    const int screenHeight = 450;

    InitWindow(screenWidth, screenHeight, "Manifestation - Animation");

    Manifestant manifestants[NB_MANIFESTANTS];

    char *all_msgs[4] = {"AMPY\nIZAY", "DELESTAZY", "RANO\nTAPAKA", "HOANO\nNY TAY"};

    // Initialisation des positions et décalages d'animation
    for (int i = 0; i < NB_MANIFESTANTS; i++)
    {
        manifestants[i].position.x = 100 + i * 120;
        manifestants[i].position.y = screenHeight / 2;
        manifestants[i].animationOffset = (float)i * 0.5f;
        manifestants[i].msg = all_msgs[i % 4];
    }

    SetTargetFPS(60);

    while (!WindowShouldClose())
    {
        float time = GetTime();

        BeginDrawing();
        ClearBackground(RAYWHITE);

        DrawRectangle(0, screenHeight - 50, screenWidth, 50, DARKGRAY);
        DrawText("Manifestation 25 Septembre 2025 ", 10, 10, 20, BLACK);

        DrawText("AMBOHIJATOVO", 50, 50, 50, RED);

        for (int i = 0; i < NB_MANIFESTANTS; i++)
        {
            float time = GetTime();
            // Animation de mouvement vertical (battement)
            float yOffset = 5 * sinf(time * 3 + manifestants[i].animationOffset);

            float footYOffset = 3 * sinf(time * 5 + manifestants[i].animationOffset);

            Vector2 pos = { manifestants[i].position.x, (screenHeight - 50) - 50 + 20 + yOffset };

            // Corps du manifestant (cercle)
            DrawCircleV((Vector2){pos.x, pos.y - 20}, 20, BLUE);

            // Yeux
            int eyeRadius = 5;
            int eyeOffsetX = 8;
            int eyeOffsetY = -25;
            DrawCircle(pos.x - eyeOffsetX, pos.y + eyeOffsetY, eyeRadius, WHITE);
            DrawCircle(pos.x + eyeOffsetX, pos.y + eyeOffsetY, eyeRadius, WHITE);

            float pupilMove = 2 * sinf(GetTime() * 5 + manifestants[i].animationOffset);
            DrawCircle(pos.x - eyeOffsetX + pupilMove, pos.y + eyeOffsetY, 2, BLACK);
            DrawCircle(pos.x + eyeOffsetX + pupilMove, pos.y + eyeOffsetY, 2, BLACK);

            // Bouche animée
            float mouthHeight = 5 + 5 * fabsf(sinf(GetTime() * 6 + manifestants[i].animationOffset));
            Rectangle bouche = { pos.x - 10, pos.y - 20, 20, mouthHeight };
            DrawRectangle((int)(pos.x - 10), (int)(pos.y - 20), 20, 50, BLUE);
            DrawRectangleRec(bouche, RED);
            // Bras gauche
            DrawLine((int)(pos.x - 10), (int)(pos.y + 10), (int)(pos.x - 40), (int)(pos.y - 50), BLUE);
            // Bras droite
            DrawLine((int)(pos.x + 10), (int)(pos.y + 10), (int)(pos.x + 40), (int)(pos.y - 50), BLUE);
            // Pied gauche animé
            DrawRectangle((int)(pos.x - 15), (int)(pos.y + 20), 10, 15, BLUE);
            DrawRectangle((int)(pos.x - 15), (int)(pos.y + 30 + footYOffset), 10, 15, BLUE);
            // Pied droit animé, avec un décalage de phase pour faire l’opposé
            DrawRectangle((int)(pos.x + 5), (int)(pos.y + 20), 10, 15, BLUE);
            DrawRectangle((int)(pos.x + 5), (int)(pos.y + 30 - footYOffset), 10, 15, BLUE);

            // Pancarte : rectangle + texte
            Rectangle pancarte = { pos.x - 40, pos.y - 90, 80, 40 };
            DrawRectangleRec(pancarte, LIGHTGRAY);
            DrawRectangleLinesEx(pancarte, 2, BLACK);
            DrawText(manifestants[i].msg, (int)pancarte.x + 15, (int)pancarte.y + 10, 10, RED);

            // Manche de la pancarte
            DrawLine((int)pos.x, (int)(pos.y - 30), (int)(pos.x), (int)(pos.y - 70), BROWN);
        }

        EndDrawing();
    }

    CloseWindow();

    return 0;
}
