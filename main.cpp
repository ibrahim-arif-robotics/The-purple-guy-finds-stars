#include "raylib.h"
#include <iostream>
#include <string>
#include <cmath>
const int screenwidth = 800;
const int screenheight = 600;
const int FPS =  60;
Vector2 velocity = {0.0f,0.0f};
float speed = 5.0f;
float jumpforce = -600.0f;
float g = 980.0f;
float warning = 0;
bool ground = false;
float dice = 3.0f;
float gametimer = 0;
int jump = 0;
Rectangle grond = {0, 500, 800, 100};
Rectangle lonelyplatform = {300,300,100,20};
//coin stuff initializiation
Rectangle coin = {300,400,40,30};
float contimer  = 0;
bool coinstatus = true;
int coinscollected = 0;
Rectangle coinhit = {300,400,20,20};
Texture2D crank;
int main() {
    InitWindow(screenwidth,screenheight,"the platormer");
    Texture2D purpleguy = LoadTexture("assets/pixil-frame-0 (1).png");
    Font gmaefont = LoadFont("assets/augiepixel.ttf");
    SetTargetFPS(FPS);
    Texture2D elevencoin  = LoadTexture("assets/pixil-frame2 (1).png");
    Texture2D cointt = LoadTexture("assets/coins.png");
    Rectangle hitbox = {200,500,120,182};
    Vector2 plyerpos = {100,400};
    //the main while loopy hing
    while (!WindowShouldClose()) {
        ground = false;
        float dt = GetFrameTime();
        velocity.y += g* dt;
        plyerpos.y += velocity.y * dt;
        hitbox.y = plyerpos.y;
        gametimer += dt;
        if (CheckCollisionRecs(hitbox,grond)) {
            plyerpos.y = grond.y - hitbox.height;
            velocity.y  = 0;
            ground = true;
            jump = 0;
        }
        dice = GetRandomValue(2,7);
        warning += dt;
        //some movement
        if (IsKeyDown(KEY_D))plyerpos.x += speed;
        if (IsKeyDown(KEY_A))plyerpos.x -= speed;
        contimer += dt;

        if (coinstatus == true && contimer > dice) {
            contimer = 0;
            coinstatus  = false;
        }
        if (coinstatus == false && contimer >=3 ) {
            coinstatus = true;
            contimer = 0;
            coinhit.x = GetRandomValue(40,400);
            coinhit.y = GetRandomValue(40,400);
        }
        hitbox.x = plyerpos.x;
        hitbox.y = plyerpos.y;
        // platform and player collison checker thingy
        if (velocity.y> 0 && hitbox.y+ hitbox.height >= 300 && CheckCollisionRecs(hitbox,lonelyplatform)) {
            plyerpos.y = 300  - hitbox.height;
            hitbox.y = plyerpos.y;
            velocity.y  = 0;
           ground = true;
            jump = 0;
        }
        if (coinstatus == true && CheckCollisionRecs(hitbox, coinhit)) {
            coinscollected++;
            coinstatus   = false;
            contimer  = 0;
        }
        if (hitbox.x<0) hitbox.x = 0;
        if (hitbox.x + hitbox.width > screenwidth) hitbox.x = screenwidth - hitbox.width;
        if (hitbox.y + hitbox.height >screenheight) hitbox.y = screenheight - hitbox.height;
        if (hitbox.x<0) hitbox.x = 0;
        plyerpos.x = hitbox.x;
        plyerpos.y  = hitbox.y ;
        if (IsKeyPressed(KEY_SPACE) && jump < 2) {
            velocity.y = jumpforce;
            jump++;
        }
        BeginDrawing();
        if (warning <6) {
            ClearBackground(BLACK);
            DrawText("WARNING ",90,200,60,RED);
            DrawText("this game contains flashing lights and rapidly changing colours ",50,300,20,RED);
        }
        else {
            ClearBackground(SKYBLUE);
            DrawText(TextFormat("time:%.1f",gametimer),20,20,20,BLACK);
            DrawTextEx(gmaefont,"cOlLeCT 25  STARS!!!!!!",{467,30},25,5,YELLOW);
            DrawRectangleRec(grond,ORANGE);
            DrawTextEx(gmaefont,"Crank it to 11!!!!!!!!!!!",{230,110},45,3,WHITE);
            DrawText(TextFormat("%i/25",coinscollected),600,60,20,YELLOW);
            DrawTextureEx(purpleguy,plyerpos,0,4,WHITE);
            DrawRectangleLinesEx(hitbox, 2, RED);
            DrawRectangleRec(lonelyplatform, MAROON);
            if (coinstatus == true ) {
                DrawTexture(cointt,coinhit.x,coinhit.y,WHITE);
            }
        }

        EndDrawing();
    }
    UnloadTexture(purpleguy);
    UnloadFont(gmaefont); BeginDrawing();
    if (warning <6) {
        ClearBackground(BLACK);
        DrawText("WARNING ",90,200,60,RED);
        DrawText("this game contains flashing lights and rapidly changing colours ",50,300,20,RED);
    }
    else  if (coinscollected = 25)
    {
        ClearBackground(ORANGE);
        DrawTextEx(gmaefont,"You WON! :) ",{230,110},50,3,WHITE);
    }
    else{
        ClearBackground(SKYBLUE);
        DrawText(TextFormat("time:%.1f",gametimer),20,20,20,BLACK);
        DrawTextEx(gmaefont,"cOlLeCT 25  STARS!!!!!!",{467,30},25,5,YELLOW);
        DrawRectangleRec(grond,ORANGE);
        DrawTextEx(gmaefont,"Crank it to 11!!!!!!!!!!!",{230,110},45,3,WHITE);
        DrawText(TextFormat("%i/25",coinscollected),600,60,20,YELLOW);
        DrawTextureEx(purpleguy,plyerpos,0,4,WHITE);
        DrawRectangleRec(lonelyplatform, MAROON);
        crank = LoadTexture("assets/dial.png")
        if (coinstatus == true ) {
            DrawTexture(cointt,coinhit.x,coinhit.y,WHITE);
        }
    }

    EndDrawing();
UnloadTexture(crank);
UnloadTexture(purpleguy);
UnloadFont(gmaefont);
CloseWindow();
}