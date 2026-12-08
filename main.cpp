#include "raylib.h"
#include <iostream>
#include <string>
#include <cmath>
const int screenwidth = 800;
const int screenheight = 600;
const int FPS =  60;
Vector2 velocity = {0.0f,0.0f};
float speed = 20.0f;
float jumpforce = -50.0f;
float g = 9.8f;
bool ground = false;
Rectangle grond = {0, 500, 800, 100};
int main() {
    InitWindow(screenwidth,screenheight,"the platormer");
    Texture2D purpleguy = LoadTexture("assets/pixil-frame-0.png");
    Font gmaefont = LoadFont("assets/augiepixel.ttf");
    SetTargetFPS(FPS);
    Rectangle hitbox = {100,300,123,124};
    Vector2 plyerpos = {100,300};
    //the main while loopy hing
        while (!WindowShouldClose()) {
         velocity.y += g;
         plyerpos.y += velocity.y;
          if (CheckCollisionRecs(hitbox,grond)) {
            plyerpos.y = grond.y - hitbox.height;
            velocity.y  = 0;
        }
            //some movement
         if (IsKeyDown(KEY_D))plyerpos.x += speed;
         if (IsKeyDown(KEY_A))plyerpos.x -= speed;
         if (IsKeyDown(KEY_SPACE))plyerpos.y -= jumpforce;
          hitbox.x = plyerpos.x;
          hitbox.y = plyerpos.y;
          if (hitbox.x<0) hitbox.x = 0;
          if (hitbox.x + hitbox.width > screenwidth) hitbox.x = screenwidth - hitbox.x;
          if (hitbox.y + hitbox.height >screenheight) hitbox.y = screenheight - hitbox.height;
          if (hitbox.x<0) hitbox.x = 0;
          hitbox.x = plyerpos.x;
          hitbox.y = plyerpos.y;
            BeginDrawing();
            ClearBackground(SKYBLUE);
            DrawTextEx(gmaefont,"Crank it to 11!!!!!!!!!!!",{230,110},45,3,WHITE);
            DrawTextureEx(purpleguy,plyerpos,0,4,WHITE);



            EndDrawing();


        }
    UnloadTexture(purpleguy);
    UnloadFont(gmaefont);
    CloseWindow();
}