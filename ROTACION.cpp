// Tutorial 1 - ROTACION 3D
// Idea: girar una figura un angulo (en grados) alrededor de un eje: rlRotatef(angulo, ejeX, ejeY, ejeZ)
// Orden importante: primero rlTranslatef (la coloco) y despues rlRotatef (gira sobre su propio centro).
#include "raylib.h"
#include "rlgl.h"
#include "camara_util.hpp"
#include <math.h>

int main(void)
{
    InitWindow(1000, 700, "Tutorial 1 - Rotacion 3D");
    SetTargetFPS(60);

    CamaraOrbital camara = CrearCamara(1.5708f, 0.45f, 18.0f, { 0.0f, 2.0f, 0.0f });

    float t = 0.0f;
    bool pausa = false;

    while (!WindowShouldClose())
    {
        ActualizarCamara(camara);
        if (IsKeyPressed(KEY_SPACE)) pausa = !pausa;
        if (!pausa) t += GetFrameTime();

        // ===== CALCULO DEL ANGULO DE ROTACION (grados) =====
        float angulo = fmodf(90.0f * t, 360.0f);   // 90 grados por segundo, reinicia cada vuelta
        // ===================================================

        BeginDrawing();
        ClearBackground(RAYWHITE);
        BeginMode3D(camara.cam);

            DrawGrid(20, 1.0f);

            // Ejes de giro (fijos, no se rotan)
            DrawLine3D({ -9.0f, 2.0f, 0.0f }, { -3.0f, 2.0f, 0.0f }, RED);    // eje X
            DrawLine3D({ 0.0f, -1.0f, 0.0f }, { 0.0f, 5.0f, 0.0f }, GREEN);   // eje Y
            DrawLine3D({ 6.0f, 2.0f, -3.0f }, { 6.0f, 2.0f, 3.0f }, BLUE);    // eje Z

            // --- Cubo: rotacion sobre el eje X (1,0,0) ---
            rlPushMatrix();
                rlTranslatef(-6.0f, 2.0f, 0.0f);       // 1) lo coloco en su lugar
                rlRotatef(angulo, 1.0f, 0.0f, 0.0f);   // 2) lo roto sobre X
                DrawCube({ 0.0f, 0.0f, 0.0f }, 2.0f, 2.0f, 2.0f, RED);
                DrawCubeWires({ 0.0f, 0.0f, 0.0f }, 2.0f, 2.0f, 2.0f, MAROON);
            rlPopMatrix();

            // --- Prisma (cilindro de 5 lados): rotacion sobre el eje Y (0,1,0) ---
            rlPushMatrix();
                rlTranslatef(0.0f, 2.0f, 0.0f);
                rlRotatef(angulo, 0.0f, 1.0f, 0.0f);
                DrawCylinder({ 0.0f, -1.0f, 0.0f }, 1.2f, 1.2f, 2.0f, 5, GREEN);   // y = -1 para centrarlo
                DrawCylinderWires({ 0.0f, -1.0f, 0.0f }, 1.2f, 1.2f, 2.0f, 5, DARKGREEN);
            rlPopMatrix();

            // --- Piramide (cono de 4 lados): rotacion sobre el eje Z (0,0,1) ---
            rlPushMatrix();
                rlTranslatef(6.0f, 2.0f, 0.0f);
                rlRotatef(angulo, 0.0f, 0.0f, 1.0f);
                DrawCylinder({ 0.0f, -1.0f, 0.0f }, 0.0f, 1.5f, 2.0f, 4, BLUE);
                DrawCylinderWires({ 0.0f, -1.0f, 0.0f }, 0.0f, 1.5f, 2.0f, 4, DARKBLUE);
            rlPopMatrix();

        EndMode3D();

        DrawText("ROTACION:  rlRotatef(angulo, x, y, z)", 10, 10, 24, DARKGRAY);
        DrawText(TextFormat("angulo = %.1f grados", angulo), 10, 45, 20, DARKGRAY);
        DrawText("Cubo: eje X", 10, 75, 18, MAROON);
        DrawText("Prisma: eje Y", 10, 98, 18, DARKGREEN);
        DrawText("Piramide: eje Z", 10, 121, 18, DARKBLUE);
        DrawText("ESPACIO = pausa", 10, 151, 18, GRAY);
        DibujarAyudaCamara();

        EndDrawing();
    }

    CloseWindow();
    return 0;
}