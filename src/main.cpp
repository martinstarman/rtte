#include <raylib.h>

#include "global.h"
#include "mission.h"

int main(int argc, char *argv[])
{
  InitWindow(800, 600, "RTTE");
  SetTargetFPS(60);

  {
    Mission mission("sample/sample.toml");

    while (!WindowShouldClose())
    {
      if (IsKeyPressed(KEY_F1))
      {
        g_debug = !g_debug;
      }

      BeginDrawing();
      ClearBackground(MAGENTA);

      float dt = GetFrameTime();

      mission.Update(dt);
      mission.Render();

      EndDrawing();
    }
  }

  CloseWindow();
  return 0;
}
