#pragma once

#include <algorithm>
#include <array>
#include <cmath>
#include <filesystem>
#include <optional>
#include <raylib.h>
#include <raymath.h>
#include <string>
#include <toml.hpp>
#include <utility>
#include <vector>

#include "animation.h"
#include "character.h"
#include "enemy.h"
#include "footprint.h"
#include "globals.h"
#include "navmesh.h"
#include "renderable.h"
#include "sector.h"
#include "sprite.h"

class Mission
{
public:
  Mission(const std::string &path);
  void Update(float dt);
  void Render();

private:
  Mission(const std::string &path, const toml::value &data);
  bool IsDragSelecting(Vector2 mouse) const;
  void Click(Vector2 point);
  void RenderViewCone(const Enemy &enemy) const;
  void SelectInRectangle(Rectangle rect);
  void MoveSelected(Vector2 target);
  bool HasFootprints(Vector2 point) const;

  static constexpr float kDragThreshold = 4.0f;

  std::string m_path;
  Vector2 m_mapSize;
  Camera2D m_camera;
  float m_scrollSpeed;
  std::vector<Sector> m_sectores;
  Navmesh m_navmesh;
  std::vector<Sprite> m_staticSprites;
  std::vector<Character> m_characters;
  std::vector<Enemy> m_enemies;
  std::optional<size_t> m_selectedEnemy;
  std::vector<Footprint> m_footprints;
  bool m_dragging;
  Vector2 m_dragStart;
};
