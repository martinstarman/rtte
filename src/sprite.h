#pragma once

#include <algorithm>
#include <cassert>
#include <cmath>
#include <raylib.h>
#include <string>

#include "animation.h"
#include "drawable.h"

class Sprite : public Drawable
{
public:
  Sprite(const std::string &path, Vector3 position, Vector2 size, bool directional, Animation animation);
  ~Sprite();
  void Update(float dt);
  void Render() const;
  void SetAngle(float degrees);
  float GetAngle() const;

protected:
  static constexpr int k_directions = 8;

  std::string m_path;
  Texture m_texture;
  bool m_directional;
  Animation m_animation;
  int m_facing;
  float m_angle;
};
