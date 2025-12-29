#include "raylib.h"
#include <vector>
#include <set>
#include <algorithm>
#include <tuple>

#define f first
#define s second

bool loser = 0, winner = 0, endGame = 0; // endGame == (loser || winner)

//////////////////////////// MISC FUNCTIONS ////////////////////
int random_number(int Min, int Max)
{
  return rand() % (Max - Min + 1) + Min;
}
////////////////////////////////////////////////////////////////

class timing
{
private:
  double currentTime = 0;
  size_t totalTime, timeLeft;
  Rectangle bounds;
  int textWidth, text_x, text_y;
  Color color = WHITE;

public:
  size_t get_timeLeft() { return timeLeft; }
  size_t get_totalTime() { return totalTime; }

  void construct(float screenWidth, size_t totalTime)
  {
    this->bounds = {screenWidth - 120, 20, 100, 30};
    this->text_y = bounds.y + bounds.height / 2 - 10;
    this->currentTime = 0; // reset timer
    this->totalTime = totalTime;
  }

  void update(float dt)
  {
    currentTime += dt;
    timeLeft = totalTime - (size_t)currentTime;
    textWidth = MeasureText(TextFormat("%i", timeLeft), 20);
    text_x = bounds.x + bounds.width / 2 - textWidth / 2;
    if (textWidth >= bounds.width + 10)
    {
      bounds.width += 10;
      bounds.x -= 5;
    }

    if (get_timeLeft() < 10)
    {
      color = RED;
    }
    else
    {
      color = WHITE;
    }
  }

  void draw()
  {
    DrawRectangleRounded(bounds, 0.8, 0, BLACK);
    DrawText(TextFormat("%i", timeLeft), text_x, text_y, 20, color);
    DrawRectangleRoundedLines({bounds.x + 1, bounds.y + 1,
                               bounds.width - 2, bounds.height - 2},
                              0.8, 0, 10, GRAY);
  }
};

class level
{
private:
  timing *timer;

  int maxScore;                // total number of balls to eat in the game
  int score;                   // how many balls the player have eaten so far
  size_t ghostsLifeTime = 2;   // how long the ghosts will last after they spawn
  size_t ghostsDieAt;          // == timeLeft - ghostsLifeTime.
  bool spawnGhosts = 0;        // ghosts will be displayed when this is true
  bool spawnGhostsWarning = 0; // draw a warning for the ghosts
  Color ghostsColor = GREEN;   // warning == GREEN, realGost == RED.
  int blockWidth = 40, blockHeight = 35;

  //////////////////////// CONTAINERS ///////////////////////////////////////
  std::vector<std::pair<int, int>> freePositions; // will be used to make a random spawn
  std::set<std::pair<int, int>> freePositionsSet; // will be used to check movement possibility
  std::set<std::pair<int, int>> ghostsPositions;
  std::set<std::pair<int, int>> pointsPositions; // same as freePositions, but the player will retrieve points from here

  //////////////////////// END OF CONTAINERS ///////////////////////////////////

public:
  std::vector<std::vector<short>> MAP; // receives a 2d array
  std::pair<int, int> playerPos;       // position of the player IN THE ARRAY, NOT IN PIXELS.

  void set_maxScore(int ms) { maxScore = ms; }
  void player_scores() { score++; } // setter for score

  int get_maxScore() { return maxScore; }
  int get_score() { return score; }

  void find_free_positions()
  {
    for (int i = 0; (size_t)i < MAP.size(); i++)
      for (int j = 0; (size_t)j < MAP[0].size(); j++)
        if (1 == MAP[i][j])
        {
          maxScore++;
          freePositions.push_back({i, j}); //  {y, x}, y is first x is second
          freePositionsSet.insert({i, j});
          pointsPositions.insert({i, j});
        }
  }

  void find_ghosts_positions()
  {
    ghostsPositions.clear();
    size_t offset = (size_t)random_number(0, 9); // (I'll leave this for later)
    for (size_t i = 0; i < freePositions.size(); i++)
    {
      if ((i + offset) % 10 == 0)
      {
        ghostsPositions.insert(freePositions[i]);
      }
    }
  }

  level(std::vector<std::vector<short>> MAP, timing *timer)
  {
    // initilize variables:
    this->MAP = MAP;
    this->timer = timer;

    maxScore = 0;
    score = 0;

    find_free_positions();
    find_ghosts_positions();

    // spawn in a random position:
    playerPos = freePositions[random_number(0, freePositions.size() - 1)];
  }

  std::pair<int, int> array_to_pixel_centered(std::pair<int, int> index)
  {
    int x = index.s * blockWidth + blockWidth / 2;
    int y = index.f * blockHeight + blockHeight / 2;
    return {y, x}; // convert array index into screen position to draw
  }

  void update()
  {
    loser = (spawnGhosts && (bool)ghostsPositions.count(playerPos));
    loser = (loser || (timer->get_timeLeft() == 0));
    winner = (score == maxScore);
    endGame = (loser || winner);
    if ((bool)pointsPositions.erase(playerPos))
    {
      score++;
    }
  }

  void update_and_draw_timed_ghosts()
  {
    size_t timeLeft = timer->get_timeLeft();
    ghostsLifeTime = 3; // random_number (2, 3);
    if (timeLeft % 6 == 0)
    {
      spawnGhostsWarning = 0;
      spawnGhosts = 1;
      ghostsColor = RED;
      ghostsDieAt = timeLeft - ghostsLifeTime;
    }
    else if ((timeLeft - 1) % 6 == 0) // after one second ghosts will spawn
    {
      spawnGhostsWarning = 1;
      ghostsColor = GREEN;
    }

    if (timeLeft == ghostsDieAt)
    {
      spawnGhosts = 0;
      find_ghosts_positions(); // generate new positions each time.
    }

    if (spawnGhosts || spawnGhostsWarning)
    {
      std::pair<int, int> pos;
      for (auto it = ghostsPositions.begin(); it != ghostsPositions.end(); it++)
      {
        pos = array_to_pixel_centered(*it);
        DrawCircle(pos.s, pos.f, 15, ghostsColor);
      }
    }
  }

  void draw()
  {
    int x;
    int y;
    for (int i = 0; (size_t)i < MAP.size(); i++)
    {
      for (int j = 0; (size_t)j < MAP[i].size(); j++)
      {
        x = j * blockWidth;
        y = i * blockHeight;

        switch (MAP[i][j])
        {
        case 0:
          DrawRectangle(x, y, blockWidth, blockHeight, BLACK);
          break;

        case 1:
          DrawRectangle(x, y, blockWidth, blockHeight, BLUE);
          if (pointsPositions.count({i, j}))
          {
            DrawCircle(x + blockWidth / 2, y + blockHeight / 2, 3, WHITE);
          }
          break;
        }
      }
    }

    DrawText("Score: ", 25, 25, 20, WHITE);
    DrawText(TextFormat("%i", score), 100, 25, 25, WHITE);
  }

  bool possible_move_to(std::pair<int, int> point)
  {
    return freePositionsSet.count(point);
  }
};

class player
{
private:
  level *LEVEL;
  char direction = 'N'; // U == UP, D == DOWN.... N == NO MOVE

  std::pair<int, int> position; // IN THE ARRAY, NOT IN PIXELS
                                // this is available in LEVEL but it's important to check collision with enemies

  // assistant variables:
  bool limitUp, limitDown, limitLeft, limitRight; // to check if it's possible to move in some direction.

  void set_direction()
  {
    // set limiters:
    limitUp = LEVEL->possible_move_to({position.f - 1, position.s});
    limitDown = LEVEL->possible_move_to({position.f + 1, position.s});
    limitLeft = LEVEL->possible_move_to({position.f, position.s - 1});
    limitRight = LEVEL->possible_move_to({position.f, position.s + 1});

    // set direction:
    if (IsKeyDown(KEY_UP))
    {
      direction = 'U';
    }
    if (IsKeyDown(KEY_DOWN))
    {
      direction = 'D';
    }
    if (IsKeyDown(KEY_LEFT))
    {
      direction = 'L';
    }
    if (IsKeyDown(KEY_RIGHT))
    {
      direction = 'R';
    }

    // check collision with walls using limiters:
    switch (direction)
    {
    case 'U':
      direction = 'U' * (limitUp) + 'N' * (!limitUp);
      break;
    case 'D':
      direction = 'D' * (limitDown) + 'N' * (!limitDown);
      break;
    case 'L':
      direction = 'L' * (limitLeft) + 'N' * (!limitLeft);
      break;
    case 'R':
      direction = 'R' * (limitRight) + 'N' * (!limitRight);
      break;
    }
  }

public:
  player(level *LEVEL)
  {
    this->LEVEL = LEVEL;
    position = LEVEL->playerPos;
  }
  void set_level(level *LEVEL)
  {
    this->LEVEL = LEVEL;
    position = LEVEL->playerPos;
  }
  void fix_position() { this->position = LEVEL->playerPos; }

  void update()
  {
    set_direction();

    switch (direction)
    {
    case 'U':
      position.f--;
      break;
    case 'D':
      position.f++;
      break;
    case 'L':
      position.s--;
      break;
    case 'R':
      position.s++;
      break;
    default:
      break; // case 'N', hit a wall so it don't move
    }

    // retrieve points if pacman lands on a position with a point:
    // moved to level class in update method...

    LEVEL->playerPos = position;
  }

  void draw()
  {
    int x, y;
    std::tie(y, x) = LEVEL->array_to_pixel_centered(position);
    DrawCircle(x, y, 15, YELLOW);
  }
};
