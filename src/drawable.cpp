#include "drawable.h"

Drawable::Drawable(Vector3 position, Vector2 size)
    : m_position(position),
      m_size(size)
{
}

float Drawable::GetYSortIndex() const
{
  return m_position.y + m_size.y;
}

Vector3 Drawable::GetPosition3D() const
{
  return m_position;
}

Vector2 Drawable::GetPosition2D() const
{
  return {m_position.x, m_position.y};
}

Vector2 Drawable::GetSize() const
{
  return m_size;
}

void Drawable::SetPosition(Vector3 position)
{
  m_position = position;
}
