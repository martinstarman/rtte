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
  if (HasLineOfSight(start, target))
  {
    return {start, target};
  }

  std::vector<Vector2> nodes = m_nodes;
  std::vector<std::vector<std::tuple<int, float>>> adjacencyList = m_adjacencyList;

  int startIndex = nodes.size();
  int targetIndex = startIndex + 1;
  nodes.push_back(start);
  nodes.push_back(target);
  adjacencyList.resize(nodes.size());

  for (int i = 0; i < startIndex; ++i)
  {
    if (HasLineOfSight(nodes.at(startIndex), nodes.at(i)))
    {
      float dist = Vector2Distance(nodes.at(startIndex), nodes.at(i));
      adjacencyList.at(i).push_back({startIndex, dist});
      adjacencyList.at(startIndex).push_back({i, dist});
    }

    if (HasLineOfSight(nodes.at(targetIndex), nodes.at(i)))
    {
      float dist = Vector2Distance(nodes.at(targetIndex), nodes.at(i));
      adjacencyList.at(i).push_back({targetIndex, dist});
      adjacencyList.at(targetIndex).push_back({i, dist});
    }
  }

  size_t n = nodes.size();
  std::vector<float> distances(n, std::numeric_limits<float>::max());
  std::vector<int> previous(n, -1);
  std::vector<bool> visited(n, false);
  distances.at(startIndex) = 0.0f;

  while (true)
  {
    int curr = -1;

    for (size_t i = 0; i < n; ++i)
    {
      if (!visited.at(i) && (curr == -1 || distances.at(i) < distances.at(curr)))
      {
        curr = i;
      }
    }

    if (curr == -1 || distances.at(curr) == std::numeric_limits<float>::max())
    {
      return {};
    }

    if (curr == targetIndex)
    {
      break;
    }

    visited.at(curr) = true;

    for (const std::tuple<int, float> &neighbor : adjacencyList.at(curr))
    {
      int next = std::get<0>(neighbor);
      float dist = distances.at(curr) + std::get<1>(neighbor);

      if (dist < distances.at(next))
      {
        distances.at(next) = dist;
        previous.at(next) = curr;
      }
    }
  }

  std::vector<Vector2> path;

  for (int i = targetIndex; i != -1; i = previous.at(i))
  {
    path.push_back(nodes.at(i));
  }

  std::reverse(path.begin(), path.end());

  return path;
}

void Navigation::Render() const
{
  if (g_debug)
  {
    for (size_t i = 0; i < m_nodes.size(); ++i)
    {
      DrawCircleV(m_nodes.at(i), 4.0f, RED);

      for (const std::tuple<int, float> &neighbor : m_adjacencyList.at(i))
      {
        if (static_cast<int>(i) < std::get<0>(neighbor))
        {
          DrawLineV(m_nodes.at(i), m_nodes.at(std::get<0>(neighbor)), RED);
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
  m_adjacencyList.resize(n);

  for (size_t i = 0; i < n; ++i)
  {
    for (size_t j = i + 1; j < n; ++j)
    {
      if (HasLineOfSight(m_nodes.at(i), m_nodes.at(j)))
      {
        float dist = Vector2Distance(m_nodes.at(i), m_nodes.at(j));
        m_adjacencyList.at(i).push_back({static_cast<int>(j), dist});
        m_adjacencyList.at(j).push_back({static_cast<int>(i), dist});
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
