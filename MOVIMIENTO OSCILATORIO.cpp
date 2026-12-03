// Tutorial 2 - MOVIMIENTO OSCILATORIO (M.A.S.)
// x(t) = A * sin(w * t + fase)
//   A = amplitud (distancia maxima al centro) | w = frecuencia angular (rad/s)
//   T = 2*PI / w = periodo (s)                | f = 1 / T = frecuencia (Hz)
#include "raylib.h"
#include "camara_util.hpp"
#include <math.h>

int main(void)
{
    InitWindow(1000, 700, "Tutorial 2 - Movimiento Oscilatorio");
    SetTargetFPS(60);

    CamaraOrbital camara = CrearCamara(1.5708f, 0.5f, 22.0f, { 0.0f, 2.0f, 0.0f });

    float A = 4.0f;      // amplitud
    float w = 2.0f;      // frecuencia angular
    float t = 0.0f;
    bool pausa = false;

    while (!WindowShouldClose())
    {
        float dt = GetFrameTime();
        ActualizarCamara(camara);
        if (IsKeyPressed(KEY_SPACE)) pausa = !pausa;
        if (!pausa) t += dt;

        // Z/X cambian la amplitud, C/V cambian la frecuencia angular
        if (IsKeyDown(KEY_Z)) A -= 2.0f * dt;
        if (IsKeyDown(KEY_X)) A += 2.0f * dt;
        if (IsKeyDown(KEY_C)) w -= 2.0f * dt;
        if (IsKeyDown(KEY_V)) w += 2.0f * dt;
        if (A < 0.5f) A = 0.5f;
        if (A > 7.0f) A = 7.0f;
        if (w < 0.2f) w = 0.2f;
        if (w > 8.0f) w = 8.0f;

        // ===== CALCULO DE LA OSCILACION:  x(t) = A * sin(w * t + fase) =====
        float xCubo   = A * sinf(w * t);                      // horizontal (eje X)
        float yEsfera = 4.0f + (A * 0.5f) * sinf(w * t + PI / 2.0f);   // vertical, desfasada 90 grados
        float zCil    = A * sinf(2.0f * w * t);               // eje Z, doble frecuencia

        float periodo = 2.0f * PI / w;                        // T = 2*PI / w
        // ===================================================================

        BeginDrawing();
        ClearBackground(RAYWHITE);
        BeginMode3D(camara.cam);

            DrawGrid(24, 1.0f);

            // Trayectorias y centros de equilibrio
            DrawLine3D({ -A, 1.0f, -5.0f }, { A, 1.0f, -5.0f }, GRAY);
            DrawLine3D({ -7.0f, 4.0f - A * 0.5f, 0.0f }, { -7.0f, 4.0f + A * 0.5f, 0.0f }, GRAY);
            DrawLine3D({ 7.0f, 1.0f, -A }, { 7.0f, 1.0f, A }, GRAY);
            DrawSphere({ 0.0f, 1.0f, -5.0f }, 0.1f, DARKGRAY);
            DrawSphere({ -7.0f, 4.0f, 0.0f }, 0.1f, DARKGRAY);
            DrawSphere({ 7.0f, 1.0f, 0.0f }, 0.1f, DARKGRAY);

            // Cubo: oscila en X
            DrawCube({ xCubo, 1.0f, -5.0f }, 1.6f, 1.6f, 1.6f, PURPLE);
            DrawCubeWires({ xCubo, 1.0f, -5.0f }, 1.6f, 1.6f, 1.6f, DARKPURPLE);

            // Esfera: oscila en Y
            DrawSphere({ -7.0f, yEsfera, 0.0f }, 0.9f, SKYBLUE);
            DrawSphereWires({ -7.0f, yEsfera, 0.0f }, 0.9f, 10, 10, DARKBLUE);

            // Cilindro: oscila en Z al doble de frecuencia
            DrawCylinder({ 7.0f, 0.2f, zCil }, 0.6f, 0.6f, 1.6f, 12, ORANGE);
            DrawCylinderWires({ 7.0f, 0.2f, zCil }, 0.6f, 0.6f, 1.6f, 12, MAROON);

        EndMode3D();

        DrawText("MOVIMIENTO OSCILATORIO:  x(t) = A * sin(w * t + fase)", 10, 10, 22, DARKGRAY);
        DrawText(TextFormat("A = %.2f   w = %.2f rad/s   T = 2*PI/w = %.2f s   f = %.2f Hz", A, w, periodo, 1.0f / periodo), 10, 42, 18, DARKGRAY);
        DrawText(TextFormat("Cubo: x = %.2f", xCubo), 10, 72, 18, DARKPURPLE);
        DrawText(TextFormat("Esfera (fase +90 grados): y = %.2f", yEsfera), 10, 95, 18, DARKBLUE);
        DrawText(TextFormat("Cilindro (2w): z = %.2f", zCil), 10, 118, 18, MAROON);
        DrawText("Z/X = amplitud | C/V = frecuencia | ESPACIO = pausa", 10, 148, 18, GRAY);
        DibujarAyudaCamara();

        EndDrawing();
    }

    CloseWindow();
    return 0;
}