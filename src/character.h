#pragma once

#include <raylib.h>

#include "drawable.h"
#include "movable.h"
#include "movable_sprite.h"

enum CharacterState
{
  IDLE,
  WALK,
  RUN,
  CRAWL,
};

class Character : public Drawable, public Movable
{
public:
  Character(Vector3 position);
  ~Character();
  void Update(float dt);
  void Render() const override;

private:
  static constexpr Vector2 k_size = {24.0, 32.0};
  static constexpr int k_frames = 5;
  static constexpr int k_fps = 10;
  
  MovableSprite *m_movableSprite;
};
