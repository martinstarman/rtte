#pragma once

#include <algorithm>
#include <array>
#include <filesystem>
#include <iterator>
#include <optional>
#include <raylib.h>
#include <string>
#include <toml.hpp>
#include <vector>

#include "area.h"
#include "character.h"
#include "navigation.h"
#include "sprite.h"

class Mission
{
public:
  Mission(const std::string &path);
  ~Mission();
  void Update(float dt);
  void Render();

private:
  static constexpr float k_cameraSpeed = 500.0f;

  std::string m_path;
  Vector2 m_mapSize;
  std::vector<Sprite *> m_sprites;
  std::vector<Area *> m_areas;
  Navigation *m_navigation;
  Camera2D m_camera;
  std::vector<Character *> m_characters;

  void HandleCameraMovement(float dt);
  void HandleCharacterMovement(float dt);
  void HandleFootprints();

  Vector3 ParsePosition(const toml::value &table);
  Vector2 ParseSize(const toml::value &table);
  std::optional<Animation> ParseAnimation(const toml::value &table);
  void ParseMap(const toml::value &data);
  void ParseSprites(const toml::value &data);
  std::vector<Vector2> ParsePoints(const toml::value &table);
  void ParseAreas(const toml::value &data);
  void ParseCharacters(const toml::value &data);
};
