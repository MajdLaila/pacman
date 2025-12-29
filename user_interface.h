#include <string>
#include <vector>
#include <tuple>
#include "raylib.h"

class button
{
private:
  Rectangle bounds;
  std::string text;
  int textSize, textWidth, text_x, text_y;
  bool active = 0, pressed = 0;

  Color background, outlines, textColor;
  Color activeBackground, activeOutlines, activeTextColor; // when mouse hover over button
  Color currentBackground, currentOutlines, currentTextColor;

public:
  void press() { pressed = 1; }         // setter
  void release() { pressed = 0; }       // setter
  bool is_pressed() { return pressed; } // getter
  void activate() { active = 1; }       // setter
  void disactivate() { active = 0; }    // setter
  bool is_active() { return active; }   // getter

  float get_x() { return bounds.x; }
  float get_y() { return bounds.y; }
  float get_width() { return bounds.width; }
  float get_size() { return textSize; }

  void initilize(std::tuple<Rectangle, std::string, int> basics,
                 std::tuple<Color, Color, Color> normalColors,
                 std::tuple<Color, Color, Color> activeColors)
  {
    std::tie(bounds, text, textSize) = basics;
    std::tie(background, outlines, textColor) = normalColors;
    std::tie(activeBackground, activeOutlines, activeTextColor) = activeColors;

    // text center alignment:
    textWidth = MeasureText(text.c_str(), textSize);
    text_x = bounds.x + bounds.width / 2 - textWidth / 2;
    text_y = bounds.y + bounds.height / 2 - 10;
  }

  void change_colors()
  {
    if (active)
    {
      currentBackground = activeBackground;
      currentOutlines = activeOutlines;
      currentTextColor = activeTextColor;
    }
    else
    {
      currentBackground = background;
      currentOutlines = outlines;
      currentTextColor = textColor;
    }
  }

  void update()
  {
    if (CheckCollisionPointRec(GetMousePosition(), bounds))
    {
      active = 1;
      change_colors();
    }
    else
    {
      active = 0;
      change_colors();
    }

    if (active && IsMouseButtonReleased(MOUSE_BUTTON_LEFT))
    {
      pressed = 1;
    }
    else
    {
      pressed = 0;
    }
  }

  void draw()
  {
    DrawRectangleRec(bounds, currentBackground);
    DrawText(text.c_str(), text_x, text_y, textSize, currentTextColor);
  }
};

void draw_map_preview(std::vector<std::vector<short>> MAP,
                      int blockWidth, int blockHeight,
                      int screenWidth, int screenHeight)
{
  int x, y;
  blockWidth /= 2;
  blockHeight /= 2;
  int offsetX = screenWidth / 2 - blockWidth * MAP[0].size();
  offsetX *= blockWidth;
  int offsetY = screenHeight / 2;
  for (int i = 0; (size_t)i < MAP.size(); i++)
  {
    for (int j = 0; (size_t)j < MAP[i].size(); j++)
    {
      x = j * blockWidth + offsetX;
      y = i * blockHeight + offsetY;

      if (0 == MAP[i][j])
      {
        DrawRectangle(x, y, blockWidth, blockHeight, BLACK);
      }

      else
      {
        DrawRectangle(x, y, blockWidth, blockHeight, BLUE);
      }
    }
  }
}

////////////////////////////// buttons declarations ///////////////////////////
button menu_b[3];
button restart_b[2];

////////////////////////////// buttons initilization //////////////////////////

void initilize_menu_buttons()
{
  // int screenWidth = GetRenderWidth ();
  // int screenHeight = GetScreenHeight ();

  std::tuple<Color, Color, Color> defaultNormalColors = {LIGHTGRAY, LIGHTGRAY, BLACK};
  std::tuple<Color, Color, Color> defaultActiveColors = {SKYBLUE, SKYBLUE, WHITE};
  std::tuple<Rectangle, std::string, int> basics;
  Rectangle rec;

  rec = {25, 25, 200, 40};          // x, y, width, height
  basics = {rec, "Start game", 20}; // position, text, text size
  menu_b[0].initilize(basics, defaultNormalColors, defaultActiveColors);

  rec = {25, 85, 200, 40};
  basics = {rec, "Options", 20};
  menu_b[1].initilize(basics, defaultNormalColors, defaultActiveColors);

  rec = {25, 145, 200, 40};
  basics = {rec, "Exit", 20};
  menu_b[2].initilize(basics, defaultNormalColors, defaultActiveColors);
}

void initilize_restart_buttons()
{
  float screenHeight = GetScreenHeight();
  float screenWidth = GetScreenWidth();

  std::tuple<Color, Color, Color> defaultNormalColors = {LIGHTGRAY, LIGHTGRAY, PURPLE};
  std::tuple<Color, Color, Color> defaultActiveColors = {WHITE, WHITE, MAGENTA};
  std::tuple<Rectangle, std::string, int> basics;

  Rectangle rec;

  rec = {screenWidth / 4, 3 * screenHeight / 4, 150, 40}; // x, y, width, height
  basics = {rec, "YES", 20};                              // position, text, text size
  restart_b[0].initilize(basics, defaultNormalColors, defaultActiveColors);

  rec = {3 * screenWidth / 4 - 100, 3 * screenHeight / 4, 150, 40}; // x, y, width, height
  basics = {rec, "NO", 20};                                         // position, text, text size
  restart_b[1].initilize(basics, defaultNormalColors, defaultActiveColors);
}
