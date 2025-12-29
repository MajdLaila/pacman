#include <ctime>
#include <string>
#include "raylib.h"
#include "objects.h"
#include "user_interface.h"
#include "maps.h"

const float screenWidth = 800;
const float screenHeight = 720;

void setup_environment();

//////////////////////// loops functions ///////////////////
void restart_game_loop();
void game_loop();
void options_loop();
void menu_loop();
////////////////////////////////////////////////////////////

//////////////////////// game objects //////////////////////
timing timer;
level LEVEL(mapsList[0], &timer);
player p1(&LEVEL);
////////////////////////////////////////////////////////////

int main()
{
  setup_environment();
  menu_loop();
  return 0;
}

void setup_environment()
{
  InitWindow(screenWidth, screenHeight, "Pacman reborn");
  SetTargetFPS(60);
  srand(time(NULL));
  initilize_menu_buttons();
  initilize_restart_buttons();
}

//////////////////////////////////// loops /////////////////////////////////////////
void restart_game_loop()
{
  char msg1[] = "YOUR FUCKING LOSER!\n Do you want to restart the fucking Game????";
  char msg2[] = "CONGRATIOLATIONS!! YOU ARE TOP!!\n Do You Want to continue??";
  std::string msg = loser ? msg1 : msg2;
  while (!restart_b[0].is_pressed() && !restart_b[1].is_pressed())
  {
    for (int i = 0; i < 2; i++)
    {
      restart_b[i].update();
    }

    BeginDrawing();
    DrawText(msg.c_str(), 50, screenHeight / 4, 30, RED);
    for (int i = 0; i < 2; i++)
    {
      restart_b[i].draw();
    }
    ClearBackground(BLACK);
    EndDrawing();

    if (restart_b[1].is_pressed())
    {
      menu_b[2].press();
    } // press the exit button
  }
  restart_b[0].release();
  restart_b[1].release();
}

void game_loop()
{
  SetTargetFPS(9);
  timer.construct(screenWidth, 119);
  p1.fix_position();
  endGame = 0;
  while (!endGame)
  {
    //////// update //////////
    p1.update();
    timer.update(GetFrameTime());
    LEVEL.update();

    /////// draw //////
    BeginDrawing();

    LEVEL.draw();
    p1.draw();
    LEVEL.update_and_draw_timed_ghosts();
    timer.draw();

    ClearBackground(BLACK);
    EndDrawing();
  }
  SetTargetFPS(60);
  restart_game_loop();
}

void options_loop()
{
  while (!IsKeyPressed(KEY_B))
  {
    BeginDrawing();
    DrawText("nothing here yet...", 200, 300, 60, ORANGE);
    ClearBackground(WHITE);
    EndDrawing();
  }
}

void menu_loop()
{
  int i = 0;
  while (!menu_b[2].is_pressed())
  {
    //////// update //////////
    for (int j = 0; j < 3; j++)
    {
      menu_b[j].update();
    }

    if (menu_b[0].is_pressed())
    {
      game_loop();
    }
    if (menu_b[1].is_pressed())
    {
      options_loop();
    }

    if (IsKeyPressed(KEY_LEFT))
    {
      i = i - (i > 0);
    }
    if (IsKeyPressed(KEY_RIGHT))
    {
      i = i + (i < 5);
    }

    /////// draw //////
    BeginDrawing();
    for (int j = 0; j < 3; j++)
    {
      menu_b[j].draw();
    }

    LEVEL = level(mapsList[i], &timer);
    draw_map_preview(LEVEL.MAP, 40, 35, screenWidth, screenHeight);

    DrawText("CHOSE  MAP ", 460, 300, 30, BLACK);
    DrawText("Pacman reborn", 300, 75, 40, RED);
    DrawText("     by", 300, 110, 40, RED);
    DrawText("PHOENIX && CACTUS!!", 300, 155, 40, RED);

    ClearBackground(WHITE);
    EndDrawing();
  }
  CloseWindow();
}
