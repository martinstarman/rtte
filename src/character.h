#pragma once

#include <cmath>
#include <raylib.h>
#include <raymath.h>
#include <vector>

#include "sprite.h"

enum CharacterState
{
  IDLE,
  WALK,
  RUN,
  CRAWL,
};

class Character
{
public:
  Character(Vector3 position);
  ~Character();
  void Update(float dt);
  void Render() const;
  void SetPath(const std::vector<Vector2> &path);
  Sprite *GetSprite() const;
  Vector3 GetPosition() const;

private:
  static constexpr Vector2 k_size = {24.0, 32.0};
  static constexpr int k_frames = 5;
  static constexpr int k_fps = 10;
  static constexpr float k_movementSpeed = 150.0;

  std::vector<Vector2> m_path;
  Sprite *m_sprite;

  void Move(float dt);
};
