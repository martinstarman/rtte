#pragma once

#include <raylib.h>
#include <raymath.h>
#include <vector>

#include "global.h"

class Area
{
public:
  Area(const std::vector<Vector2> &points, bool blocksMovement, bool blocksVision, bool showFootprints);
  ~Area();
  void Render();
  bool BlocksMovement() const;
  bool BlocksVision() const;
  bool ShowFootprints() const;
  bool Contains(Vector2 p) const;
  const std::vector<Vector2> &GetPoints() const;
  bool IsEdge(Vector2 p, Vector2 q) const;
  bool Collide(Vector2 p, Vector2 q) const;

private:
  std::vector<Vector2> m_points;
  bool m_blocksMovement;
  bool m_blocksVision;
  bool m_showFootprints;
};
