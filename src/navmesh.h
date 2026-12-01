#pragma once

#include <raylib.h>
#include <vector>

class Navmesh
{
public:
  Navmesh(Rectangle bounds, const std::vector<std::vector<Vector2>> &holes);
  ~Navmesh();
  std::vector<Vector2> FindPath(Vector2 start, Vector2 target) const;
  void Render() const;

private:
  Rectangle m_bounds;
  std::vector<std::vector<Vector2>> m_holes;
};
