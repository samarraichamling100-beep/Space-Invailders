#include "raylib.h"
#include <iostream>
#include <vector>
#include "math.h"
#include <algorithm>


struct Bullet{
    int x;
    int y;
    int BulletSpeed;
    Rectangle rect;
};


struct SpaceshipStructure{
    int x;
    int y;
    int w;
    int h;
    Rectangle rect;
    Image img;
    Texture texture;
};


class BULLET{
    public:
    Bullet PlayerBulletLV1;
    Texture LevelOneBulletTexture;
    Image LevelOneBulletImg;
    std::vector<Bullet>Bullets;

    
    void setup_bullet(){
        PlayerBulletLV1.x = 0;
        PlayerBulletLV1.y = 0;
        PlayerBulletLV1.BulletSpeed = 25;
        LevelOneBulletImg = LoadImage("Images/Bullets/playerBullet.png");
        ImageResize(&LevelOneBulletImg,100,100);
        LevelOneBulletTexture = LoadTextureFromImage(LevelOneBulletImg);
        UnloadImage(LevelOneBulletImg);
    }
    void unload_bullet(){
        UnloadTexture(LevelOneBulletTexture);
    }
    void remove_bullets() {
        std::erase_if(Bullets, [](const auto& SingleBullet) {
            return SingleBullet.y < 0;
        });
    }
    void draw_bullet(){
        if (Bullets.size() > 0){
            for (auto& SingleBullet : Bullets){
                DrawTexture(LevelOneBulletTexture,SingleBullet.x + 40,SingleBullet.y,WHITE);
            }
        }
    }

    void move_bullets(){
        if (Bullets.size() > 0){
            for (auto& SingleBullet : Bullets){
                SingleBullet.y -= SingleBullet.BulletSpeed;
            }
        }
    }

    void check_fire(auto& Spaceship){
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
            shoot_bullet(Spaceship);
            std::cout << "Firing Detected"<< std::endl;
        }
    }
    void shoot_bullet(auto& Spaceship){
        Bullets.push_back(PlayerBulletLV1);
        std::cout << "Shooting Detected"<< std::endl;
            for (auto& SingleBullet : Bullets){
                SingleBullet.x = Spaceship.x;
                SingleBullet.y = Spaceship.y;
            }
    }

}; 





class PLAYER{
    public:
    SpaceshipStructure PlayerSpaceship;
    int PlayerSpaceshipSpeed = 10;
    float degree;
    Rectangle sourceRect;
    Image PlayerImg;
    Texture PlayerTexture;
    Image SpaceBgImg;
    Texture SpaceBgTexture;
    Rectangle destination;
    Vector2 origin;


    void the_spaceshipRotation(){
        int mouse_x = GetMouseX();
        int mouse_y = GetMouseY();
        float dX =  mouse_x - PlayerSpaceship.x;
        float dY = mouse_y - PlayerSpaceship.y;
        float radian = atan2f(-dY,-dX);
        degree = radian * (180/PI) - 60;
    }

    void set_background(){
        SpaceBgImg = LoadImage("Images/Background/space_bg.png");
        SpaceBgTexture = LoadTextureFromImage(SpaceBgImg);
    }
    void draw_background(){
        DrawTexture(SpaceBgTexture,0,0,WHITE);
    }
    void unload_BG(){
        UnloadImage(SpaceBgImg);
        UnloadTexture(SpaceBgTexture);
    }
    void set_player(){
        PlayerSpaceship.x = (float)400;
        PlayerSpaceship.y = (float)400;
        PlayerSpaceship.w = (float)200;
        PlayerSpaceship.h = (float)225;
        destination = {(float)PlayerSpaceship.x,(float)PlayerSpaceship.y,(float)PlayerSpaceship.w,(float)PlayerSpaceship.h};
        origin = {(float)PlayerSpaceship.w/2,(float)PlayerSpaceship.h/2};
        sourceRect = {(float)PlayerSpaceship.x,(float)PlayerSpaceship.y,(float)PlayerSpaceship.w,(float)PlayerSpaceship.h};
        PlayerImg = LoadImage("Images/Spaceship/player1.png");
        PlayerSpaceship.rect = destination;
        ImageResize(&PlayerImg,PlayerSpaceship.w,PlayerSpaceship.h);
        PlayerTexture = LoadTextureFromImage(PlayerImg);

    }
    void unload_player(){
        UnloadTexture(PlayerTexture);
    }
    void draw_player(){
        PlayerSpaceship.rect = destination;
        DrawTexturePro(PlayerTexture, 
                sourceRect, // Source rect
                destination, 
                origin, 
                degree, 
                WHITE);
    }
    void move_player(){
        if (IsKeyDown(KEY_S)){
            destination.y += PlayerSpaceshipSpeed;
        }
        else if (IsKeyDown(KEY_W)){
            destination.y -= PlayerSpaceshipSpeed;
        }
        else if (IsKeyDown(KEY_A)){
            destination.x -= PlayerSpaceshipSpeed;
        }
        else if (IsKeyDown(KEY_D)){
            destination.x += PlayerSpaceshipSpeed;
        }
    }
};

class MAIN{
    public:

    PLAYER player;
    BULLET bullet;

    void Inizlize(){
        player.set_player();
        player.set_background();
        bullet.setup_bullet();
    }
    void draw_elements(){
        player.draw_background();
        player.the_spaceshipRotation();
        player.draw_player();
        bullet.draw_bullet();
    }
    void move_elements(){
        player.move_player();
    }
    void check_elements(){
        bullet.check_fire(player.PlayerSpaceship);
    }
    void unload_elements() {
        bullet.unload_bullet();
        player.unload_player();
        player.unload_BG();
       }

};

int main () {
    int ScreenHeight = 600;
    int ScreenWidth = 800;
    int fps = 60;
    MAIN game;
    InitWindow(ScreenWidth,ScreenHeight,"SpaceGame");
    SetTargetFPS(60);
    game.Inizlize();

    while(!WindowShouldClose()){
        BeginDrawing();
        ClearBackground(WHITE);
        game.draw_elements();
        game.move_elements();
        game.check_elements();
        EndDrawing();
    }
    game.unload_elements();
    return 0;
}