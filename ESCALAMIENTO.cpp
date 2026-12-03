// Tutorial 1 - ESCALAMIENTO 3D
// Idea: multiplicar las dimensiones de la figura por un factor en cada eje:  P' = (sx*x, sy*y, sz*z)
// rlScalef(sx, sy, sz): uniforme si sx = sy = sz, no uniforme si son distintos.
#include "raylib.h"
#include "rlgl.h"
#include "camara_util.hpp"
#include <math.h>

int main(void)
{
    InitWindow(1000, 700, "Tutorial 1 - Escalamiento 3D");
    SetTargetFPS(60);

    CamaraOrbital camara = CrearCamara(1.5708f, 0.5f, 20.0f, { 0.0f, 2.0f, 0.0f });

    float t = 0.0f;
    bool pausa = false;

    while (!WindowShouldClose())
    {
        ActualizarCamara(camara);
        if (IsKeyPressed(KEY_SPACE)) pausa = !pausa;
        if (!pausa) t += GetFrameTime();

        // ===== CALCULO DEL FACTOR DE ESCALA =====
        float s = 1.25f + 0.75f * sinf(t * 2.0f);   // oscila entre 0.5 y 2.0
        // ========================================

        BeginDrawing();
        ClearBackground(RAYWHITE);
        BeginMode3D(camara.cam);

            DrawGrid(20, 1.0f);

            // Tamano original (alambre gris, sin escalar)
            DrawCubeWires({ -6.0f, 2.0f, 0.0f }, 2.0f, 2.0f, 2.0f, LIGHTGRAY);
            DrawSphereWires({ 0.0f, 2.0f, 0.0f }, 1.0f, 10, 10, LIGHTGRAY);
            DrawCylinderWires({ 6.0f, 1.0f, 0.0f }, 1.0f, 1.0f, 2.0f, 16, LIGHTGRAY);

            // --- Cubo: escalamiento NO uniforme solo en X  ->  S = (s, 1, 1) ---
            rlPushMatrix();
                rlTranslatef(-6.0f, 2.0f, 0.0f);   // 1) lo coloco
                rlScalef(s, 1.0f, 1.0f);           // 2) lo escalo (sobre su propio centro)
                DrawCube({ 0.0f, 0.0f, 0.0f }, 2.0f, 2.0f, 2.0f, ORANGE);
                DrawCubeWires({ 0.0f, 0.0f, 0.0f }, 2.0f, 2.0f, 2.0f, BLACK);
            rlPopMatrix();

            // --- Esfera: escalamiento UNIFORME  ->  S = (s, s, s) ---
            rlPushMatrix();
                rlTranslatef(0.0f, 2.0f, 0.0f);
                rlScalef(s, s, s);
                DrawSphere({ 0.0f, 0.0f, 0.0f }, 1.0f, SKYBLUE);
                DrawSphereWires({ 0.0f, 0.0f, 0.0f }, 1.0f, 10, 10, DARKBLUE);
            rlPopMatrix();

            // --- Cilindro: escalamiento NO uniforme solo en Y  ->  S = (1, s, 1) ---
            rlPushMatrix();
                rlTranslatef(6.0f, 2.0f, 0.0f);
                rlScalef(1.0f, s, 1.0f);
                DrawCylinder({ 0.0f, -1.0f, 0.0f }, 1.0f, 1.0f, 2.0f, 16, LIME);   // y = -1 para centrarlo
                DrawCylinderWires({ 0.0f, -1.0f, 0.0f }, 1.0f, 1.0f, 2.0f, 16, DARKGREEN);
            rlPopMatrix();

        EndMode3D();

        DrawText("ESCALAMIENTO:  rlScalef(sx, sy, sz)", 10, 10, 24, DARKGRAY);
        DrawText(TextFormat("factor s = %.2f", s), 10, 45, 20, DARKGRAY);
        DrawText(TextFormat("Cubo     S = (%.2f, 1.00, 1.00)  no uniforme", s), 10, 75, 18, BROWN);
        DrawText(TextFormat("Esfera   S = (%.2f, %.2f, %.2f)  uniforme", s, s, s), 10, 98, 18, DARKBLUE);
        DrawText(TextFormat("Cilindro S = (1.00, %.2f, 1.00)  no uniforme", s), 10, 121, 18, DARKGREEN);
        DrawText("ESPACIO = pausa", 10, 151, 18, GRAY);
        DibujarAyudaCamara();

        EndDrawing();
    }

    CloseWindow();
    return 0;
}