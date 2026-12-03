// camara_util.hpp
// Camara orbital reutilizable para explorar las escenas 3D (todos los programas la usan).
//   Mouse: mantener click izquierdo y arrastrar = orbitar
//   Flechas = orbitar | Rueda del mouse o W/S = acercar/alejar | R = reiniciar camara
#pragma once
#include "raylib.h"
#include <math.h>

struct CamaraOrbital
{
    Camera3D cam;
    Vector3 objetivo;           // punto al que mira la camara
    float yaw, pitch, radio;    // coordenadas esfericas de la camara
    float yaw0, pitch0, radio0; // valores iniciales (para reiniciar con R)
};

// Convierte coordenadas esfericas (yaw, pitch, radio) en la posicion de la camara
inline void AplicarCamara(CamaraOrbital& c)
{
    c.cam.position.x = c.objetivo.x + c.radio * cosf(c.pitch) * cosf(c.yaw);
    c.cam.position.y = c.objetivo.y + c.radio * sinf(c.pitch);
    c.cam.position.z = c.objetivo.z + c.radio * cosf(c.pitch) * sinf(c.yaw);
}

inline CamaraOrbital CrearCamara(float yaw, float pitch, float radio, Vector3 objetivo)
{
    CamaraOrbital c = {};
    c.objetivo = objetivo;
    c.yaw = c.yaw0 = yaw;
    c.pitch = c.pitch0 = pitch;
    c.radio = c.radio0 = radio;
    c.cam.target = objetivo;
    c.cam.up = { 0.0f, 1.0f, 0.0f };
    c.cam.fovy = 45.0f;
    c.cam.projection = CAMERA_PERSPECTIVE;
    AplicarCamara(c);
    return c;
}

inline void ActualizarCamara(CamaraOrbital& c)
{
    float dt = GetFrameTime();

    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT))
    {
        Vector2 d = GetMouseDelta();
        c.yaw   += d.x * 0.005f;
        c.pitch += d.y * 0.005f;
    }
    if (IsKeyDown(KEY_LEFT))  c.yaw   -= 1.5f * dt;
    if (IsKeyDown(KEY_RIGHT)) c.yaw   += 1.5f * dt;
    if (IsKeyDown(KEY_UP))    c.pitch += 1.0f * dt;
    if (IsKeyDown(KEY_DOWN))  c.pitch -= 1.0f * dt;

    c.radio -= GetMouseWheelMove() * 1.0f;
    if (IsKeyDown(KEY_W)) c.radio -= 10.0f * dt;
    if (IsKeyDown(KEY_S)) c.radio += 10.0f * dt;

    if (IsKeyPressed(KEY_R)) { c.yaw = c.yaw0; c.pitch = c.pitch0; c.radio = c.radio0; }

    if (c.pitch >  1.45f) c.pitch =  1.45f;
    if (c.pitch < -1.45f) c.pitch = -1.45f;
    if (c.radio <  3.0f)  c.radio = 3.0f;
    if (c.radio > 60.0f)  c.radio = 60.0f;

    AplicarCamara(c);
}

// Ejes del mundo: X rojo, Y verde, Z azul (llamar dentro de BeginMode3D)
inline void DibujarEjes(float largo)
{
    DrawLine3D({ 0.0f, 0.0f, 0.0f }, { largo, 0.0f, 0.0f }, RED);
    DrawLine3D({ 0.0f, 0.0f, 0.0f }, { 0.0f, largo, 0.0f }, GREEN);
    DrawLine3D({ 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, largo }, BLUE);
}

// Texto de ayuda de la camara (llamar fuera de BeginMode3D)
inline void DibujarAyudaCamara(void)
{
    DrawText("Camara: arrastrar mouse / flechas = orbitar | rueda o W/S = zoom | R = reiniciar",
             10, GetScreenHeight() - 30, 18, DARKGRAY);
}
