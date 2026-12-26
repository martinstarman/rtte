#pragma once

#include <cmath>
#include <raylib.h>
#include <string>

#include "animation.h"
#include "sprite.h"

class MovableSprite : public Sprite
{
public:
  MovableSprite(const std::string &path, Vector3 position, Vector2 size, Animation animation);
  ~MovableSprite();
  void Render() const override;
  void SetAngle(float degrees);

private:
  static constexpr int k_directions = 8;

  int m_facing;
};
