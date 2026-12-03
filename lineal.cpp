// Tutorial 2 - MOVIMIENTO LINEAL + EASING
// Posicion = A + (B - A) * e(u)     donde u es el progreso normalizado (0 a 1)
// fmodf(x, 1.0f) hace que u regrese a 0 al llegar a 1 (movimiento ciclico).
#include "raylib.h"
#include "camara_util.hpp"
#include <math.h>

// ===== FUNCIONES DE EASING: reciben u (0..1) y devuelven e (0..1) =====
float Easing(int tipo, float u)
{
    switch (tipo)
    {
        case 0:  return u;                                   // lineal: velocidad constante
        case 1:  return u * u;                               // ease-in: arranca lento, acelera
        case 2:  return 1.0f - (1.0f - u) * (1.0f - u);      // ease-out: arranca rapido, frena
        default: return u * u * (3.0f - 2.0f * u);           // smoothstep: acelera y frena
    }
}
// ======================================================================

int main(void)
{
    InitWindow(1000, 700, "Tutorial 2 - Movimiento Lineal y Easing");
    SetTargetFPS(60);

    CamaraOrbital camara = CrearCamara(1.5708f, 0.6f, 24.0f, { 0.0f, 0.0f, 0.0f });

    const char* nombres[4] = { "Lineal", "Ease-in", "Ease-out", "Smoothstep" };
    Color colores[4] = { RED, GREEN, BLUE, ORANGE };
    float carrilZ[4] = { -6.0f, -2.0f, 2.0f, 6.0f };

    float t = 0.0f;
    bool pausa = false;
    bool usarFmod = true;

    while (!WindowShouldClose())
    {
        ActualizarCamara(camara);
        if (IsKeyPressed(KEY_SPACE)) pausa = !pausa;
        if (IsKeyPressed(KEY_F)) usarFmod = !usarFmod;
        if (IsKeyPressed(KEY_T)) t = 0.0f;
        if (!pausa) t += GetFrameTime();

        // ===== CALCULO DEL PROGRESO Y DE LA POSICION =====
        float u = usarFmod ? fmodf(t * 0.35f, 1.0f) : t * 0.35f;   // progreso 0..1

        Vector3 pos[4];
        for (int i = 0; i < 4; i++)
        {
            float e = Easing(i, u);
            Vector3 A = { -8.0f, 1.0f, carrilZ[i] };
            Vector3 B = {  8.0f, 1.0f, carrilZ[i] };
            pos[i] = { A.x + (B.x - A.x) * e,
                       A.y + (B.y - A.y) * e,
                       A.z + (B.z - A.z) * e };
        }
        // =================================================

        BeginDrawing();
        ClearBackground(RAYWHITE);
        BeginMode3D(camara.cam);

            DrawGrid(24, 1.0f);

            for (int i = 0; i < 4; i++)
            {
                DrawLine3D({ -8.0f, 1.0f, carrilZ[i] }, { 8.0f, 1.0f, carrilZ[i] }, GRAY);
                DrawSphereWires({ -8.0f, 1.0f, carrilZ[i] }, 0.25f, 6, 6, DARKGRAY);   // inicio A
                DrawSphereWires({  8.0f, 1.0f, carrilZ[i] }, 0.25f, 6, 6, DARKGRAY);   // fin B
            }

            // Una figura distinta por carril
            DrawCube(pos[0], 1.4f, 1.4f, 1.4f, colores[0]);
            DrawCubeWires(pos[0], 1.4f, 1.4f, 1.4f, BLACK);

            DrawSphere(pos[1], 0.8f, colores[1]);
            DrawSphereWires(pos[1], 0.8f, 10, 10, BLACK);

            DrawCylinder({ pos[2].x, pos[2].y - 0.7f, pos[2].z }, 0.7f, 0.7f, 1.4f, 12, colores[2]);
            DrawCylinderWires({ pos[2].x, pos[2].y - 0.7f, pos[2].z }, 0.7f, 0.7f, 1.4f, 12, BLACK);

            DrawCylinder({ pos[3].x, pos[3].y - 0.7f, pos[3].z }, 0.0f, 0.8f, 1.4f, 12, colores[3]);
            DrawCylinderWires({ pos[3].x, pos[3].y - 0.7f, pos[3].z }, 0.0f, 0.8f, 1.4f, 12, BLACK);

        EndMode3D();

        // Etiquetas de cada carril (se proyecta la posicion 3D a la pantalla)
        for (int i = 0; i < 4; i++)
        {
            Vector2 p = GetWorldToScreen({ -8.0f, 2.0f, carrilZ[i] }, camara.cam);
            DrawText(nombres[i], (int)p.x - 40, (int)p.y - 10, 18, colores[i]);
        }

        // Grafica de las curvas e(u)
        const int gx = 770, gy = 60, gs = 200;
        DrawText("e(u)", gx, gy - 24, 18, DARKGRAY);
        DrawRectangle(gx, gy, gs, gs, Fade(LIGHTGRAY, 0.5f));
        DrawRectangleLines(gx, gy, gs, gs, DARKGRAY);
        float uG = fminf(fmaxf(u, 0.0f), 1.0f);
        for (int i = 0; i < 4; i++)
        {
            for (int k = 0; k < 40; k++)
            {
                float a = k / 40.0f, b = (k + 1) / 40.0f;
                DrawLineV({ gx + a * gs, gy + gs - Easing(i, a) * gs },
                          { gx + b * gs, gy + gs - Easing(i, b) * gs }, colores[i]);
            }
            DrawCircleV({ gx + uG * gs, gy + gs - Easing(i, uG) * gs }, 5.0f, colores[i]);
        }

        DrawText("MOVIMIENTO LINEAL + EASING", 10, 10, 24, DARKGRAY);
        DrawText("P = A + (B - A) * e(u)", 10, 45, 20, DARKGRAY);
        DrawText(TextFormat("u = %.2f", u), 10, 75, 20, DARKGRAY);
        DrawText(TextFormat("fmodf: %s  (F = activar/desactivar)", usarFmod ? "ACTIVADO" : "DESACTIVADO"), 10, 105, 18, usarFmod ? DARKGREEN : MAROON);
        DrawText("ESPACIO = pausa | T = reiniciar tiempo", 10, 130, 18, GRAY);
        DibujarAyudaCamara();

        EndDrawing();
    }

    CloseWindow();
    return 0;
}