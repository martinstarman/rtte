#pragma once

#include <algorithm>
#include <cmath>
#include <raylib.h>
#include <raymath.h>
#include <vector>

#include "footprint.h"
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
  Vector3 GetPosition3D() const;
  Vector2 GetPosition2D() const;
  void HandleFootprints();
  const std::vector<Footprint> &GetFootprints() const;

private:
  static constexpr Vector2 k_size = {24.0, 32.0};
  static constexpr int k_frames = 5;
  static constexpr int k_fps = 10;
  static constexpr float k_movementSpeed = 150.0;
  static constexpr float k_footprintsDistance = 15.0;
  static constexpr float k_footOffset = 3.0f;

  std::vector<Vector2> m_path;
  Sprite *m_sprite;
  std::vector<Footprint> m_footprints;
  bool m_foot;

  void Move(float dt);
};
