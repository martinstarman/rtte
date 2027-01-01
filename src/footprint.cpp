#include "footprint.h"

Footprint::Footprint(Vector3 position, float rotation)
    : Drawable(position, k_size),
      m_rotation(rotation),
      m_age(0.0f)
{
}

void Footprint::Update(float dt)
{
  m_age += dt;
}

void Footprint::Render() const
{
  Rectangle rect = {m_position.x, m_position.y, k_size.x, k_size.y};
  Vector2 origin = {k_size.x / 2.0f, k_size.y / 2.0f};

  DrawRectanglePro(rect, origin, m_rotation, Fade(BLACK, GetOpacity()));
}

float Footprint::GetOpacity() const
{
  return std::clamp(1.0f - m_age / k_lifetime, 0.0f, 1.0f);
}

bool Footprint::IsExpired() const
{
  return m_age >= k_lifetime;
}
