#pragma once

#include <algorithm>
#include <raylib.h>

#include "drawable.h"

class Footprint : public Drawable
{
public:
  Footprint(Vector3 position, float rotation);
  void Update(float dt);
  void Render() const override;
  float GetOpacity() const;
  bool IsExpired() const;

private:
  static constexpr float k_lifetime = 10.0f;
  static constexpr Vector2 k_size = {3.0f, 6.0f};

  float m_rotation;
  float m_age;
};
