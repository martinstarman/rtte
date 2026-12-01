#include "area.h"

Area::Area(
    const std::vector<Vector2> &points,
    bool blocksMovement,
    bool blocksVision,
    bool showFootprints)
    : m_points(points),
      m_blocksMovement(blocksMovement),
      m_blocksVision(blocksVision)
{
}

Area::~Area() = default;

void Area::Render()
{
  if (g_debug)
  {
    for (size_t i = 0; i < m_points.size(); ++i)
    {
      DrawLineEx(m_points.at(i), m_points.at((i + 1) % m_points.size()), 3.0f, YELLOW);
    }
  }
}

bool Area::BlocksMovement() const
{
  return m_blocksMovement;
}

bool Area::BlocksVision() const
{
  return m_blocksVision;
}

bool Area::ShowFootprints() const
{
  return m_showFootprints;
}

bool Area::Contains(Vector2 point) const
{
  return CheckCollisionPointPoly(point, &m_points.at(0), m_points.size());
}
