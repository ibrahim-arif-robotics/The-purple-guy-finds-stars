#include "raylib.h"
#include <iostream>
#include <string>
#include <cmath>
const int screenwidth = 800;
const int screenheight = 600;
const int FPS =  60;
Vector2 velocity = {0.0f,0.0f};
float speed = 7.0f;
float jumpforce = -642.0f;
float g = 980.0f;
float warning = 0;
int crankometer = 1;
float timerthreee = 0.0f;
bool ground = false;
float dice = 3.0f;
float gscroeb = 0.0f;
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
    InitAudioDevice();
    Texture2D purpleguy = LoadTexture("assets/pixil-frame-0 (1).png");
    Font gmaefont = LoadFont("assets/augiepixel.ttf");
    crank = LoadTexture("assets/dial.png");
    SetTargetFPS(FPS);
    Music mainmusic = LoadMusicStream("assets/mixkit-creepy-tomb-ambience-2500.wav");
    PlayMusicStream(mainmusic);
    SetMusicVolume(mainmusic,1.0f);
    dice = GetRandomValue(2,7);
    Sound cointerr   = LoadSound("assets/mixkit-space-coin-win-notification-271.wav");
    Texture2D elevencoin  = LoadTexture("assets/pixil-frame-2.png");
    Texture2D cointt = LoadTexture("assets/coins.png");
    Rectangle hitbox = {200,500,102,182};
    Vector2 plyerpos = {100,400};
    //the main while loopy hing
    while (!WindowShouldClose()) {
        ground = false;
        float dt = GetFrameTime();
        velocity.y += g* dt;
        plyerpos.y += velocity.y * dt;
        hitbox.y = plyerpos.y;
        UpdateMusicStream(mainmusic);
        if (coinscollected < 25) {
            gametimer += dt;
        }
        if (CheckCollisionRecs(hitbox,grond)) {
            plyerpos.y = grond.y - hitbox.height;
            velocity.y  = 0;
            ground = true;
            jump = 0;
        }
        warning += dt;
        //some movement
        if (IsKeyDown(KEY_D))plyerpos.x += speed * crankometer/2;
        if (IsKeyDown(KEY_A))plyerpos.x -= speed * crankometer/2;
        contimer += dt;

        if (coinstatus == true && contimer > dice) {
            contimer = 0;
            coinstatus  = false;
            dice = GetRandomValue(2,7);

        }
        if (coinstatus == false && contimer >=3 ) {
            coinstatus = true;
            contimer = 0;
            coinhit.x = GetRandomValue(40,720);
            coinhit.y = GetRandomValue(40,400);
            while (CheckCollisionRecs(lonelyplatform,coinhit)) {
                coinhit.x = GetRandomValue(40,720);
                coinhit.y = GetRandomValue(40,400);
            }
            while (CheckCollisionRecs(hitbox,coinhit)) {
                coinhit.x = GetRandomValue(40,720);
                coinhit.y = GetRandomValue(40,400);
            }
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
            PlaySound(cointerr);
        }
        if (hitbox.x<0) hitbox.x = 0;
        if (hitbox.x + hitbox.width > screenwidth) hitbox.x = screenwidth - hitbox.width;
        if (hitbox.y + hitbox.height >screenheight) hitbox.y = screenheight - hitbox.height;
        if (hitbox.x<0) hitbox.x = 0;
        plyerpos.x = hitbox.x;
        plyerpos.y  = hitbox.y ;
        if (IsKeyPressed(KEY_SPACE) && jump < 2) {
            velocity.y = jumpforce*(1.0f+ crankometer * 0.05f);
            jump++;
        }
        //
        if (IsKeyPressed(KEY_E) && crankometer < 11) {
            crankometer++;
        }
        if (IsKeyPressed(KEY_Q) && crankometer > 1) {
            crankometer--;
        }
        timerthreee += dt;
       //high score system [part
        if (coinscollected >=  25 && gscroeb == 0) {
            gscroeb = gametimer;
        }
        if (coinscollected >=  25 && gametimer < gscroeb ) {
            gscroeb = gametimer;
        }
        BeginDrawing();
        if (timerthreee < 4) {
            ClearBackground(BLACK);
            DrawText("The Universe is losing its light........",123,130,30,WHITE);
            DrawTextEx(gmaefont,"Find the remaining 25 stars fast ",{248,230},25,5,WHITE);
            DrawTextEx(gmaefont,"to restore its light. ",{235,270},25,5,WHITE);
        }
         else  if (warning <8) {
                ClearBackground(BLACK);
                DrawText("WARNING ",90,200,60,RED);
                DrawText("this game contains flashing lights and rapidly changing colours ",50,300,20,RED);
            }
            else
                if (coinscollected >= 25) {
                    ClearBackground(ORANGE);
                    DrawTextEx(gmaefont,"You WON! :) ",{230,110},50,3,WHITE);
                    DrawTextEx(gmaefont,TextFormat("%.2f click r to replay    Highest score:", gscroeb),{200,250},25,3,YELLOW);
                    DrawTextEx(gmaefont,TextFormat("%.2f  click r to replay   Your time", gametimer),{200,300},25,3,YELLOW);
                    if (IsKeyPressed(KEY_R)) {
                        coinscollected = 0;
                        gametimer = 0;
                        coinstatus = true;
                        crankometer =1;
                        warning =6;
                        contimer = 0;
                        jump = 0;
                        timerthreee = 4;
                        dice = GetRandomValue(2,7);
                    }
            }
                 else {
                if (crankometer ==  11)
                {
                    ClearBackground(ColorFromHSV(GetRandomValue(0.0f,360.0f),0.9f,1.0f));
                    DrawRectangleRec(grond,ColorFromHSV(GetRandomValue(0.0f,360.0f),0.7f,0.7f));
                    DrawRectangleRec(lonelyplatform, ColorFromHSV(GetRandomValue(0.0f,360.0f),0.7f,0.7f));
                    DrawText(TextFormat("time:%.1f",gametimer),20,20,20,BLACK);
                    DrawTextEx(gmaefont,"cOlLeCT 25  STARS!!!!!!",{467,30},25,5,YELLOW);
                    DrawTextureEx(purpleguy,plyerpos,0,4,WHITE);
                    DrawText(TextFormat("%i/25",coinscollected),600,60,20,YELLOW);
                    DrawText("Btw the E and q key lets you change the dial",20,336,13,BLACK);
                    DrawText(TextFormat("%i",crankometer),65,400,25,Fade(BLACK,1.0F));
                    DrawTextureEx(crank,{20,360},0,2.0F,WHITE);
                    DrawText(TextFormat("%i",crankometer),65,400,25,Fade(RED,1.0F));

                    if (coinstatus == true ) {
                        DrawTexture(elevencoin,coinhit.x,coinhit.y,WHITE);
                    }
                }
            else {
                    ClearBackground(DARKBLUE);
                    DrawText(TextFormat("time:%.1f",gametimer),20,20,20,BLACK);
                    DrawTextEx(gmaefont,"cOlLeCT 25  STARS!!!!!!",{467,30},25,5,YELLOW);
                    DrawRectangleRec(grond,ORANGE);
                    DrawTextureEx(crank,{20,360},0,2.0F,WHITE);
                    DrawTextEx(gmaefont,"Crank it to 11!!!!!!!!!!!",{230,110},45,3,WHITE);
                    DrawText(TextFormat("%i/25",coinscollected),600,60,20,YELLOW);
                    DrawTextureEx(purpleguy,plyerpos,0,4,WHITE);
                    DrawRectangleRec(lonelyplatform, MAROON);
                    DrawText("Btw the E and q key lets you change the dial",20,336,10,BLACK);
                    DrawText(TextFormat("%i",crankometer),65,400,25,Fade(BLACK,1.0F));
                    if (coinstatus == true ) {
                        DrawTexture(cointt,coinhit.x,coinhit.y,WHITE);
                    }
                }
            }
            EndDrawing();

        }
    UnloadSound(cointerr);

    UnloadMusicStream(mainmusic);
    UnloadTexture(elevencoin);
    UnloadTexture(crank);
    UnloadTexture(purpleguy);
    UnloadFont(gmaefont);
    CloseWindow();
    CloseAudioDevice();
}