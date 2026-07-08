#include "raylib.h"
#include <math.h>
#include <iostream>
void the_spaceshipRotation(){
    int mouse_x = GetMouseX();
    int mouse_y = GetMouseY();
    float dX = mouse_x;
    float dY = mouse_y;
    float radian = atan2f(dY,dX);
    std::cout << radian * (180/PI) << std::endl;
    }
int main() {
    InitWindow(800, 600, "raylib [textures] - rotation");
    SetTargetFPS(1);

    while (!WindowShouldClose()) {

        BeginDrawing();
        ClearBackground(RAYWHITE);
        the_spaceshipRotation();
        EndDrawing();
    }

    CloseWindow();

    return 0;
}
