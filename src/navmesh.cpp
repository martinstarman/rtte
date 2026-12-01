#include "navmesh.h"

Navmesh::Navmesh(Rectangle bounds, const std::vector<std::vector<Vector2>> &holes)
    : m_bounds(bounds),
      m_holes(holes)
{
}

Navmesh::~Navmesh() = default;

std::vector<Vector2> Navmesh::FindPath(Vector2 start, Vector2 target) const
{
  return {};
}

void Navmesh::Render() const
{
}
