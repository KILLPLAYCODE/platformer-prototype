#include "raylib.h"
#include <iostream>
#include <vector>

int main(){

struct Player { 
    Vector2 position;
    Vector2 velocity;
    Rectangle hitbox;
    float size;
    bool onGround;
}; //player
Player player;

struct Camera { 
    Vector2 target;
    Vector2 offset;
    float rotation;
    float zoom;
}; //camera

Rectangle Ground = {-100,400,6000,400};  //floor

std::vector<Rectangle> Platforms = {
    {300,300,150,32},
    {855,135,150,32},
    {1555,215,150,32},
    {2255,255,600,32},
    {2800,155,150,32},
    {3400,255,150,32},
    {3800,165,150,32},
    {4450,96,150,32}
}; //platforms

int platformsCount = Platforms.size();

int doubler = 100; //count ground spikes

Rectangle Spikes[doubler * 2] = {
    {2300,255,50,64},
    {2350,255,50,64},
    {2400,255,50,64},
    {2450,255,50,64},
    {2500,255,50,64},
    {2550,255,50,64}
}; //spikes on platforms


for(int c = 6; c < doubler;c++){
    Spikes[c] = (Rectangle){
        c * 50,
        400,
        50,
        64
    }; //Ground spikes
}

int spikeCount = doubler;

player.velocity = {0,0};
player.position = {0,0};
player.size = 64; 
player.onGround = false;

const int screenWidth = 900;

const int screenHeight = 580;

const float GRAVITY = 20; //falls
const float JUMP = 600; //jump gravity

InitWindow(screenWidth, screenHeight, "Platformer Prototype");

Camera2D camera = {0};
camera.offset = {GetScreenWidth()/2.0f,GetScreenHeight()/2.0f}; //Screen center
camera.rotation = 0;
camera.zoom = 1;

float speed = 500;

float moveX;
float dt;

SetTargetFPS(60);

while(!WindowShouldClose()){

    if(IsKeyDown(KEY_ONE) && camera.zoom > 0.1){
        camera.zoom -= 0.1;
    } //zoom

    if(IsKeyDown(KEY_TWO) && camera.zoom < 0.9){
        camera.zoom += 0.1;
    } //zoom

    float pastY = player.position.y; //Y in the past frame

    camera.target = player.position; //camera bind

    player.hitbox = {player.position.x,player.position.y,player.size,player.size}; //player hitbox

    dt = GetFrameTime();

    player.velocity.x = 0;

    if(IsKeyDown(KEY_D)){
        player.velocity.x += 1;
    }
    if(IsKeyDown(KEY_A)){
        player.velocity.x -= 1;
    }
    moveX = speed * player.velocity.x * dt; //move formula

    player.position.x += moveX; //move on X

    if(player.onGround == false){
        player.velocity.y += GRAVITY * dt;
    } //fall
    
    if(CheckCollisionRecs(player.hitbox,Ground) && pastY + player.size/2 <= Ground.y){
        player.position.y = Ground.y - player.size;
        player.onGround = true;
        player.velocity.y = 0;
    } else if(!CheckCollisionRecs(player.hitbox,Ground)){
        player.onGround = false;
    } //ground collision

    for(int i = 0; i < platformsCount;i++){
        if(CheckCollisionRecs(player.hitbox,Platforms[i])){
            if(player.velocity.y > 0 && pastY + player.size/2 <= Platforms[i].y){
                player.position.y = Platforms[i].y - player.size;
                player.onGround = true;
                player.velocity.y = 0;
            }
            if(player.velocity.y < 0){
                player.velocity.y += JUMP * dt;
            }
        }
    } //platforms collision

    if(IsKeyDown(KEY_SPACE) && player.onGround){
        player.velocity.y -= JUMP * dt;
    } //jump

    if(pastY + player.size/2 >= Ground.y && pastY + player.size/2 <= Ground.y + Ground.height){
        if(CheckCollisionRecs(player.hitbox,Ground) && player.position.x - player.size > Ground.x + Ground.width){
        player.position.x += moveX;
        }
    if(CheckCollisionRecs(player.hitbox,Ground) && player.position.x + player.size > Ground.x){
        player.position.x -= moveX;
    }
} //Checking player hitboxes against to ground

for(int i = 0 ; i < platformsCount ; i++){

    if(CheckCollisionRecs(player.hitbox,Platforms[i]) && pastY + player.size/2 >= Platforms[i].y && pastY + player.size/2 <= Platforms[i].y + Platforms[i].height){
        if(player.position.x - player.size*2 >= Platforms[i].x + Platforms[i].width){
        player.position.x += moveX;
        }
    if(player.position.x + player.size*2 >= Platforms[i].x){
        player.position.x -= moveX;
    }
}
} //Checking player hitboxes relative to platforms

    player.position.y += player.velocity.y; //move player on Y

    if(player.position.y > 1200){
        player.position = {0,0};
    } //falls spawn
    
    for(int s = 0; s < spikeCount; s++){
        if(CheckCollisionRecs(player.hitbox,Spikes[s])){
            player.position = {0,325};
        }
    }// spikes spawn
    
    BeginDrawing();

    ClearBackground(RAYWHITE);

    BeginMode2D(camera); //draw objects inside camera

    DrawRectangleRec(player.hitbox, BLUE); //draw player

    DrawRectangleRec(Ground, GRAY); //draw ground

    for(int i = 0;i < platformsCount;i++){
        DrawRectangleRec(Platforms[i], GRAY);
    }//draw platforms

    for(int a = 0; a < spikeCount;a++){
        if(player.position.x <= Spikes[a].x + 500 && player.position.x >= Spikes[a].x - 500){
        DrawTriangle(
            (Vector2){Spikes[a].x + Spikes[a].width/2, Spikes[a].y - Spikes[a].height},
            (Vector2){Spikes[a].x,Spikes[a].y},
            (Vector2){Spikes[a].x + Spikes[a].width,Spikes[a].y},
            RED
        );
    }
    } //draw spikes

    if(player.position.x > 5050){
    DrawText("Congratulation!",5500,200,50,YELLOW);
    } //draw text
    EndMode2D();
    //other objects
    EndDrawing();
}
CloseWindow();
return 0;
}
