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
      DrawLineEx(m_points.at(i), m_points.at((i + 1) % m_points.size()), 2.0f, YELLOW);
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

bool Area::Contains(Vector2 p) const
{
  return CheckCollisionPointPoly(p, &m_points.at(0), m_points.size());
}

const std::vector<Vector2> &Area::GetPoints() const
{
  return m_points;
}

bool Area::IsEdge(Vector2 p, Vector2 q) const
{
  for (size_t i = 0; i < m_points.size(); ++i)
  {
    Vector2 a = m_points.at(i);
    Vector2 b = m_points.at((i + 1) % m_points.size());

    if ((Vector2Equals(p, a) && Vector2Equals(q, b)) ||
        (Vector2Equals(p, b) && Vector2Equals(q, a)))
    {
      return true;
    }
  }

  return false;
}

bool Area::Collide(Vector2 p, Vector2 q) const
{
  for (size_t i = 0; i < m_points.size(); ++i)
  {
    Vector2 a = m_points.at(i);
    Vector2 b = m_points.at((i + 1) % m_points.size());

    if (Vector2Equals(p, a) || Vector2Equals(p, b) || Vector2Equals(q, a) || Vector2Equals(q, b))
    {
      continue;
    }

    if (CheckCollisionLines(p, q, a, b, nullptr))
    {
      return true;
    }
  }

  return false;
}
