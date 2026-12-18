#include "navigation.h"

Navigation::Navigation(Vector2 mapSize, const std::vector<Area *> &holes)
    : m_mapSize(mapSize),
      m_holes(holes),
      m_nodes({})
{
  BuildVisibilityGraph();
}

Navigation::~Navigation() = default;

std::vector<Vector2> Navigation::FindPath(Vector2 start, Vector2 target) const
{
  // TODO
  return {};
}

void Navigation::Render() const
{
  if (g_debug)
  {
    for (size_t i = 0; i < m_nodes.size(); ++i)
    {
      DrawCircleV(m_nodes.at(i), 4.0f, RED);

      for (const Edge &edge : m_edges.at(i))
      {
        if (static_cast<int>(i) < std::get<0>(edge))
        {
          DrawLineV(m_nodes.at(i), m_nodes.at(std::get<0>(edge)), RED);
        }
      }
    }
  }
}

void Navigation::BuildVisibilityGraph()
{
  for (const Area *area : m_holes)
  {
    const std::vector<Vector2> &points = area->GetPoints();
    m_nodes.insert(m_nodes.end(), points.begin(), points.end());
  }

  size_t n = m_nodes.size();
  m_edges.resize(n);

  for (size_t i = 0; i < n; ++i)
  {
    for (size_t j = i + 1; j < n; ++j)
    {
      if (HasLineOfSight(m_nodes.at(i), m_nodes.at(j)))
      {
        float dist = Vector2Distance(m_nodes.at(i), m_nodes.at(j));
        m_edges.at(i).push_back({static_cast<int>(j), dist});
        m_edges.at(j).push_back({static_cast<int>(i), dist});
      }
    }
  }
}

bool Navigation::HasLineOfSight(Vector2 p, Vector2 q) const
{
  Vector2 mid = Vector2Lerp(p, q, 0.5f);

  for (const Area *area : m_holes)
  {
    if (area->IsEdge(p, q))
    {
      continue;
    }

    if (area->Contains(mid))
    {
      return false;
    }

    if (area->Collide(p, q))
    {
      return false;
    }
  }

  return true;
}
