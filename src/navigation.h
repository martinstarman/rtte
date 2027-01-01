#pragma once

#include <algorithm>
#include <limits>
#include <raylib.h>
#include <raymath.h>
#include <tuple>
#include <vector>

#include "area.h"
#include "global.h"

class Navigation
{
public:
  Navigation(Vector2 mapSize, const std::vector<Area *> &holes);
  ~Navigation();
  std::vector<Vector2> FindPath(Vector2 start, Vector2 target) const;
  void Render() const;

private:
  Vector2 m_mapSize;
  std::vector<Area *> m_holes;
  std::vector<Vector2> m_nodes;
  std::vector<std::vector<std::tuple<int, float>>> m_adjacencyList;

  void BuildVisibilityGraph();
  bool HasLineOfSight(Vector2 p, Vector2 q) const;
};
