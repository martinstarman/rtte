#pragma once

#include <raylib.h>
#include <raymath.h>
#include <tuple>
#include <vector>

#include "area.h"
#include "global.h"

class Navigation
{
public:
  using Edge = std::tuple<int, float>;

  Navigation(Vector2 mapSize, const std::vector<Area *> &holes);
  ~Navigation();
  std::vector<Vector2> FindPath(Vector2 start, Vector2 target) const;
  void Render() const;

private:
  Vector2 m_mapSize;
  std::vector<Area *> m_holes;
  std::vector<Vector2> m_nodes;
  std::vector<std::vector<Edge>> m_edges; // TODO: rename? is adjacent list of vertexes
  void BuildVisibilityGraph();
  bool HasLineOfSight(Vector2 p, Vector2 q) const;
};
