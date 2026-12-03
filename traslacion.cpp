// Tutorial 1 - TRASLACION 3D
// Idea: mover una figura sumando un vector de traslacion T a cada punto:  P' = P + T
#include "raylib.h"
#include "camara_util.hpp"
#include <math.h>

int main(void)
{
    InitWindow(1000, 700, "Tutorial 1 - Traslacion 3D");
    SetTargetFPS(60);

    CamaraOrbital camara = CrearCamara(1.5708f, 0.55f, 20.0f, { 0.0f, 1.0f, 0.0f });

    // Posicion original P de cada figura
    Vector3 pCubo   = { 0.0f, 1.0f, -5.0f };
    Vector3 pEsfera = { -7.0f, 3.0f, 0.0f };
    Vector3 pCono   = { 0.0f, 1.5f, 5.0f };   // para el cono, P es el centro de su base

    float t = 0.0f;
    bool pausa = false;

    while (!WindowShouldClose())
    {
        ActualizarCamara(camara);
        if (IsKeyPressed(KEY_SPACE)) pausa = !pausa;
        if (!pausa) t += GetFrameTime();

        // ===== CALCULO DE LA TRASLACION:  P' = P + T =====
        float s = sinf(t * 1.5f);                           // oscila entre -1 y 1

        Vector3 tCubo   = { 4.0f * s, 0.0f, 0.0f };         // solo sobre el eje X
        Vector3 tEsfera = { 0.0f, 2.0f * s, 0.0f };         // solo sobre el eje Y
        Vector3 tCono   = { 3.0f * s, 1.5f * s, -3.0f * s };// diagonal (X, Y y Z a la vez)

        Vector3 nCubo   = { pCubo.x + tCubo.x,     pCubo.y + tCubo.y,     pCubo.z + tCubo.z };
        Vector3 nEsfera = { pEsfera.x + tEsfera.x, pEsfera.y + tEsfera.y, pEsfera.z + tEsfera.z };
        Vector3 nCono   = { pCono.x + tCono.x,     pCono.y + tCono.y,     pCono.z + tCono.z };
        // ===== FIN DEL CALCULO =====

        BeginDrawing();
        ClearBackground(RAYWHITE);
        BeginMode3D(camara.cam);

            DrawGrid(20, 1.0f);
            DibujarEjes(10.0f);

            // Figuras originales (alambre gris = "antes" de trasladar)
            DrawCubeWires(pCubo, 2.0f, 2.0f, 2.0f, LIGHTGRAY);
            DrawSphereWires(pEsfera, 1.0f, 10, 10, LIGHTGRAY);
            DrawCylinderWires(pCono, 0.0f, 1.0f, 2.0f, 16, LIGHTGRAY);

            // Vector de traslacion (de P a P')
            DrawLine3D(pCubo, nCubo, MAROON);
            DrawLine3D(pEsfera, nEsfera, DARKGREEN);
            DrawLine3D(pCono, nCono, DARKBLUE);

            // Figuras trasladadas
            DrawCube(nCubo, 2.0f, 2.0f, 2.0f, RED);
            DrawCubeWires(nCubo, 2.0f, 2.0f, 2.0f, MAROON);

            DrawSphere(nEsfera, 1.0f, GREEN);
            DrawSphereWires(nEsfera, 1.0f, 10, 10, DARKGREEN);

            DrawCylinder(nCono, 0.0f, 1.0f, 2.0f, 16, BLUE);
            DrawCylinderWires(nCono, 0.0f, 1.0f, 2.0f, 16, DARKBLUE);

        EndMode3D();

        DrawText("TRASLACION:  P' = P + T", 10, 10, 24, DARKGRAY);
        DrawText(TextFormat("Cubo   T = (%.2f, %.2f, %.2f)", tCubo.x, tCubo.y, tCubo.z), 10, 45, 18, MAROON);
        DrawText(TextFormat("Esfera T = (%.2f, %.2f, %.2f)", tEsfera.x, tEsfera.y, tEsfera.z), 10, 70, 18, DARKGREEN);
        DrawText(TextFormat("Cono   T = (%.2f, %.2f, %.2f)", tCono.x, tCono.y, tCono.z), 10, 95, 18, DARKBLUE);
        DrawText("ESPACIO = pausa", 10, 125, 18, GRAY);
        DibujarAyudaCamara();

        EndDrawing();
    }

    CloseWindow();
    return 0;
}