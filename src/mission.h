#pragma once

#include <array>
#include <filesystem>
#include <optional>
#include <raylib.h>
#include <string>
#include <toml.hpp>
#include <vector>

#include "area.h"
#include "footprint.h"
#include "sprite.h"

class Mission
{
public:
  Mission(const std::string &path);
  ~Mission();
  void Update(float dt);
  void Render();

private:
  std::string m_path;
  std::vector<Sprite *> m_sprites;
  std::vector<Area *> m_areas;

  Vector3 ParsePosition(const toml::value &table);
  Vector2 ParseSize(const toml::value &table);
  std::optional<Animation> ParseAnimation(const toml::value &table);
  void ParseSprites(const toml::value &data);
  std::vector<Vector2> ParsePoints(const toml::value &table);
  void ParseAreas(const toml::value &data);
};
