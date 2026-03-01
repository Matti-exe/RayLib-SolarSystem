#include <cmath>
#include <iostream>
#include <ostream>
#include <sstream>
#include <string>

#include "raylib.h"

//====Constant Variables====
int SCREEN_WIDTH = 1920;
int SCREEN_HEIGHT = 1100;

struct Planet
{
    int x;
    int y;
    int radius;
    int orbitRadius;
    double orbitSpeed;
    double orbitDegreePosition;
    Color color;
} sun, mercury, venus, earth, mars, jupiter, saturn, uranus, neptune, moon, pluto;

//====Function Prototypes====
double DegToRad(double deg);
Vector2 GetNewOrbitPosition(Planet& p, float centerX, float centerY);

#define WINDOW_TITLE "Window title"

int main(void)
{
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, WINDOW_TITLE);
    int SCREEN_WIDTH = GetMonitorWidth(GetCurrentMonitor());
    int SCREEN_HEIGHT = GetMonitorHeight(GetCurrentMonitor())- 100;
    SetTargetFPS(60);

    //====Variables====
    float speedMultiplier = 1;

    // ==== SUN (The Center) ====
    sun.x = SCREEN_WIDTH / 2;
    sun.y = SCREEN_HEIGHT / 2;
    sun.radius = 48;
    sun.color = GetColor(0xFFD700FF); // #FFD700 (Gold)

    // ==== MERCURY ====
    mercury.radius = 8;
    mercury.orbitRadius = 100;
    mercury.orbitSpeed = 2.5;
    mercury.color = GetColor(0xA5A5A5FF); // #A5A5A5 (Gray)

    // ==== VENUS ====
    venus.radius = 18;
    venus.orbitRadius = 160;
    venus.orbitSpeed = 1.2;
    venus.color = GetColor(0xE3BB76FF); // #E3BB76 (Beige)

    // ==== EARTH ====
    earth.radius = 24;
    earth.orbitRadius = 240;
    earth.orbitSpeed = 0.7;
    earth.color = GetColor(0x2271B3FF); // #2271B3 (Blue)

    // ==== MOON (Orbits Earth) ====
    moon.radius = 6;
    moon.orbitRadius = 50;
    moon.orbitSpeed = -3.0;
    moon.color = GetColor(0xDADADAFF); // #DADADA (Light Gray)

    // ==== MARS ====
    mars.radius = 14;
    mars.orbitRadius = 320;
    mars.orbitSpeed = 0.5;
    mars.color = GetColor(0xE27B58FF); // #E27B58 (Mars Red)

    // ==== JUPITER ====
    jupiter.radius = 40;
    jupiter.orbitRadius = 390;
    jupiter.orbitSpeed = 0.2;
    jupiter.color = GetColor(0xD39C7EFF); // #D39C7E (Tan)

    // ==== SATURN ====
    saturn.radius = 34;
    saturn.orbitRadius = 470;
    saturn.orbitSpeed = 0.15;
    saturn.color = GetColor(0xC5AB6EFF); // #C5AB6E (Pale Gold)

    // ==== URANUS ====
    uranus.radius = 22;
    uranus.orbitRadius = 525;
    uranus.orbitSpeed = 0.08;
    uranus.color = GetColor(0xBBE1E4FF); // #BBE1E4 (Cyan)

    // ==== NEPTUNE ====
    neptune.radius = 22;
    neptune.orbitRadius = 570;
    neptune.orbitSpeed = 0.05;
    neptune.color = GetColor(0x6081FFFF); // #6081FF (Dark Blue)

    // ==== Pluto ====
    pluto. radius = 6;
    pluto.orbitRadius = 610;
    pluto.orbitSpeed = 0.03;
    pluto.color = GetColor(0x918E8CFF);

    while (!WindowShouldClose())
    {
        while (!WindowShouldClose())
        {
            // ---- Increment Planet Positions ----
            mercury.orbitDegreePosition += mercury.orbitSpeed * speedMultiplier;
            venus.orbitDegreePosition   += venus.orbitSpeed * speedMultiplier;
            earth.orbitDegreePosition   += earth.orbitSpeed * speedMultiplier;
            moon.orbitDegreePosition    += moon.orbitSpeed * speedMultiplier;
            mars.orbitDegreePosition    += mars.orbitSpeed * speedMultiplier;
            jupiter.orbitDegreePosition += jupiter.orbitSpeed * speedMultiplier;
            saturn.orbitDegreePosition  += saturn.orbitSpeed * speedMultiplier;
            uranus.orbitDegreePosition  += uranus.orbitSpeed * speedMultiplier;
            neptune.orbitDegreePosition += neptune.orbitSpeed * speedMultiplier;
            pluto.orbitDegreePosition += pluto.orbitSpeed * speedMultiplier;

            // ---- Ajust Speed Based on Input ----
            if (IsKeyPressed(KEY_LEFT))
            {
               speedMultiplier -= 0.2;
            }else if (IsKeyPressed(KEY_RIGHT))
            {
                speedMultiplier += 0.2;
            }

            BeginDrawing();
                ClearBackground(BLACK);

                // ---- Text to show Speed Multiplier
                DrawText(TextFormat("Speed: %.2f", speedMultiplier), 50, 50, 50, WHITE);

                // ---- DRAW SUN ----
                DrawCircle(sun.x, sun.y, (float)sun.radius, sun.color);
                DrawCircleGradient(sun.x, sun.y, (float)sun.radius + 10, sun.color, BLANK); // Optional Glow

                // ---- MERCURY ----
                Vector2 mercPos = GetNewOrbitPosition(mercury, (float)sun.x, (float)sun.y);
                mercury.x = mercPos.x; mercury.y = mercPos.y;
                DrawCircleLines(sun.x, sun.y, (float)mercury.orbitRadius, DARKGRAY);
                DrawCircle(mercury.x, mercury.y, (float)mercury.radius, mercury.color);

                // ---- VENUS ----
                Vector2 venPos = GetNewOrbitPosition(venus, (float)sun.x, (float)sun.y);
                venus.x = venPos.x; venus.y = venPos.y;
                DrawCircleLines(sun.x, sun.y, (float)venus.orbitRadius, DARKGRAY);
                DrawCircle(venus.x, venus.y, (float)venus.radius, venus.color);

                // ---- EARTH ----
                Vector2 earthPos = GetNewOrbitPosition(earth, (float)sun.x, (float)sun.y);
                earth.x = earthPos.x; earth.y = earthPos.y;
                DrawCircleLines(sun.x, sun.y, (float)earth.orbitRadius, DARKGRAY);
                DrawCircle(earth.x, earth.y, (float)earth.radius, earth.color);

                // ---- MOON (Centered on Earth) ----
                Vector2 moonPos = GetNewOrbitPosition(moon, (float)earth.x, (float)earth.y);
                moon.x = moonPos.x; moon.y = moonPos.y;
                DrawCircleLines(sun.x, sun.y, (float)moon.orbitRadius, DARKGRAY);
                DrawCircle(moon.x, moon.y, (float)moon.radius, moon.color);

                // ---- MARS ----
                Vector2 marsPos = GetNewOrbitPosition(mars, (float)sun.x, (float)sun.y);
                mars.x = marsPos.x; mars.y = marsPos.y;
                DrawCircleLines(sun.x, sun.y, (float)mars.orbitRadius, DARKGRAY);
                DrawCircle(mars.x, mars.y, (float)mars.radius, mars.color);

                // ---- JUPITER ----
                Vector2 jupPos = GetNewOrbitPosition(jupiter, (float)sun.x, (float)sun.y);
                jupiter.x = jupPos.x; jupiter.y = jupPos.y;
                DrawCircleLines(sun.x, sun.y, (float)jupiter.orbitRadius, DARKGRAY);
                DrawCircle(jupiter.x, jupPos.y, (float)jupiter.radius, jupiter.color);

                // ---- SATURN (With Rings) ----
                Vector2 satPos = GetNewOrbitPosition(saturn, (float)sun.x, (float)sun.y);
                saturn.x = satPos.x; saturn.y = satPos.y;
                DrawCircleLines(sun.x, sun.y, (float)saturn.orbitRadius, DARKGRAY);
                DrawCircle(saturn.x, saturn.y, (float)saturn.radius, saturn.color);
                // Drawing a Ring for Saturn
                DrawEllipseLines(saturn.x, saturn.y, saturn.radius + 15, saturn.radius / 2.0f, saturn.color);

                // ---- URANUS ----
                Vector2 uraPos = GetNewOrbitPosition(uranus, (float)sun.x, (float)sun.y);
                uranus.x = uraPos.x; uranus.y = uraPos.y;
                DrawCircleLines(sun.x, sun.y, (float)uranus.orbitRadius, DARKGRAY);
                DrawCircle(uranus.x, uranus.y, (float)uranus.radius, uranus.color);

                // ---- NEPTUNE ----
                Vector2 nepPos = GetNewOrbitPosition(neptune, (float)sun.x, (float)sun.y);
                neptune.x = nepPos.x; neptune.y = nepPos.y;
                DrawCircleLines(sun.x, sun.y, (float)neptune.orbitRadius, DARKGRAY);
                DrawCircle(neptune.x, neptune.y, (float)neptune.radius, neptune.color);

                // ---- PLUTO ----
                Vector2 pluPos = GetNewOrbitPosition(pluto, (float)sun.x, (float)sun.y);
                pluto.x = pluPos.x; pluto.y = pluPos.y;
                DrawCircleLines(sun.x, sun.y, (float)pluto.orbitRadius, DARKGRAY);
                DrawCircle(pluto.x, pluto.y, (float)pluto.radius, pluto.color);
            EndDrawing();
        }
    }

    CloseWindow();

    return 0;
}

double DegToRad(double deg)
{
    return deg * PI / 180;
}

Vector2 GetNewOrbitPosition(Planet& p, float centerX, float centerY)
{
    Vector2 newPosition;
    newPosition.x = centerX + p.orbitRadius * std::cos(DegToRad(p.orbitDegreePosition));
    newPosition.y = centerY - p.orbitRadius * std::sin(DegToRad(p.orbitDegreePosition));
    return newPosition;
}

/*
 DrawTextureEx(earthTexture, {(float)earth.x - earth.radius, (float)earth.y - earth.radius}, 0, 4, WHITE);
DrawTextureEx(sunTexture, {(float)sun.x - sun.radius, (float)sun.y - sun.radius}, 0, 8, WHITE);

 */
