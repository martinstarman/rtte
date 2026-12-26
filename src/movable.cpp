#include "movable.h"

Movable::Movable()
{
}

Movable::~Movable() = default;

void Movable::Move(float dt)
{
  // TODO:
}

void Movable::SetPath(const std::vector<Vector2> &path)
{
  m_path = path;
}
