#pragma once

#include <raylib.h>
#include <vector>

class Movable
{
public:
  Movable();
  ~Movable();
  void Move(float dt);
  void SetPath(const std::vector<Vector2> &path);

private:
  std::vector<Vector2> m_path;
};
