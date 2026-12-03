// Tutorial 2 - MOVIMIENTO ORBITAL (circular)
// Plano XZ:  x = cx + R * cos(w * t)     z = cz + R * sin(w * t)
// Plano XY:  x = cx + R * cos(w * t)     y = cy + R * sin(w * t)
// El angulo crece con el tiempo: theta = w * t   (R = radio, w = velocidad angular en rad/s)
#include "raylib.h"
#include "camara_util.hpp"
#include <math.h>

int main(void)
{
    InitWindow(1000, 700, "Tutorial 2 - Movimiento Orbital");
    SetTargetFPS(60);

    CamaraOrbital camara = CrearCamara(1.5708f, 0.6f, 26.0f, { 2.0f, 1.0f, 0.0f });

    float R = 5.0f;     // radio de la orbita del planeta
    float w = 1.2f;     // velocidad angular
    float t = 0.0f;
    bool pausa = false;

    Vector3 sol    = { -5.0f, 1.0f, 0.0f };   // centro del sistema 1 (orbita en plano XZ)
    Vector3 centro2 = { 11.0f, 4.0f, 0.0f };  // centro del sistema 2 (orbita en plano XY)

    while (!WindowShouldClose())
    {
        float dt = GetFrameTime();
        ActualizarCamara(camara);
        if (IsKeyPressed(KEY_SPACE)) pausa = !pausa;
        if (!pausa) t += dt;

        // Z/X cambian el radio, C/V cambian la velocidad angular
        if (IsKeyDown(KEY_Z)) R -= 2.0f * dt;
        if (IsKeyDown(KEY_X)) R += 2.0f * dt;
        if (IsKeyDown(KEY_C)) w -= 1.5f * dt;
        if (IsKeyDown(KEY_V)) w += 1.5f * dt;
        if (R < 2.5f) R = 2.5f;
        if (R > 7.0f) R = 7.0f;
        if (w < 0.2f) w = 0.2f;
        if (w > 6.0f) w = 6.0f;

        // ===== CALCULO DE LAS ORBITAS =====
        float theta = w * t;                                   // angulo = w * t

        // Planeta: orbita circular en el plano XZ alrededor del sol
        Vector3 planeta = { sol.x + R * cosf(theta),
                            sol.y,
                            sol.z + R * sinf(theta) };

        // Luna: orbita alrededor del planeta (radio 1.4, el triple de rapido)
        float thetaLuna = 3.0f * theta;
        Vector3 luna = { planeta.x + 1.4f * cosf(thetaLuna),
                         planeta.y,
                         planeta.z + 1.4f * sinf(thetaLuna) };

        // Figura del sistema 2: orbita circular en el plano XY (vertical)
        float R2 = 3.0f;
        Vector3 orbitante = { centro2.x + R2 * cosf(theta),
                              centro2.y + R2 * sinf(theta),
                              centro2.z };
        // ==================================

        BeginDrawing();
        ClearBackground(RAYWHITE);
        BeginMode3D(camara.cam);

            DrawGrid(30, 1.0f);

            // Sistema 1: sol, planeta y luna
            DrawCircle3D(sol, R, { 1.0f, 0.0f, 0.0f }, 90.0f, GRAY);               // orbita del planeta (plano XZ)
            DrawCircle3D(planeta, 1.4f, { 1.0f, 0.0f, 0.0f }, 90.0f, LIGHTGRAY);   // orbita de la luna
            DrawSphere(sol, 1.0f, GOLD);
            DrawSphereWires(sol, 1.0f, 10, 10, ORANGE);
            DrawSphere(planeta, 0.6f, BLUE);
            DrawSphereWires(planeta, 0.6f, 8, 8, DARKBLUE);
            DrawSphere(luna, 0.25f, LIGHTGRAY);
            DrawSphereWires(luna, 0.25f, 6, 6, DARKGRAY);

            // Sistema 2: orbita vertical (plano XY)
            DrawCircle3D(centro2, R2, { 1.0f, 0.0f, 0.0f }, 0.0f, GRAY);
            DrawSphereWires(centro2, 0.3f, 6, 6, DARKGRAY);
            DrawCube(orbitante, 1.2f, 1.2f, 1.2f, RED);
            DrawCubeWires(orbitante, 1.2f, 1.2f, 1.2f, MAROON);

        EndMode3D();

        DrawText("MOVIMIENTO ORBITAL:  x = cx + R*cos(w*t)   z = cz + R*sin(w*t)", 10, 10, 22, DARKGRAY);
        DrawText(TextFormat("R = %.2f   w = %.2f rad/s   theta = w*t = %.2f rad", R, w, fmodf(theta, 2.0f * PI)), 10, 42, 18, DARKGRAY);
        DrawText("Izquierda: planeta y luna (plano XZ)  |  Derecha: orbita vertical (plano XY)", 10, 70, 18, DARKGRAY);
        DrawText("Z/X = radio | C/V = velocidad angular | ESPACIO = pausa", 10, 98, 18, GRAY);
        DibujarAyudaCamara();

        EndDrawing();
    }

    CloseWindow();
    return 0;
}