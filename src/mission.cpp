#include "mission.h"

Mission::Mission(const std::string &path)
    : m_path(path),
      m_sprites({})
{
  toml::value tomlData = toml::parse(path);
  ParseSprites(tomlData);
  ParseAreas(tomlData);
}

Mission::~Mission()
{
  for (auto sprite : m_sprites)
  {
    delete sprite;
  }

  for (auto area : m_areas)
  {
    delete area;
  }
}

void Mission::Update(float dt)
{
  for (auto sprite : m_sprites)
  {
    sprite->Update(dt);
  }
}

void Mission::Render()
{
  for (auto sprite : m_sprites)
  {
    sprite->Render();
  }

  for (auto area : m_areas)
  {
    area->Render();
  }
}

Vector3 Mission::ParsePosition(const toml::value &table)
{
  std::array<int, 3> position = toml::find<std::array<int, 3>>(table, "position");

  return {(float)position.at(0), (float)position.at(1), (float)position.at(2)};
}

Vector2 Mission::ParseSize(const toml::value &table)
{
  std::array<int, 2> size = toml::find<std::array<int, 2>>(table, "size");

  return {(float)size.at(0), (float)size.at(1)};
}

std::optional<Animation> Mission::ParseAnimation(const toml::value &table)
{
  if (!table.contains("animation"))
  {
    return std::nullopt;
  }

  const toml::value &animation = toml::find(table, "animation");
  int frameCount = toml::find<int>(animation, "frame_count");
  std::array<int, 2> frameSize = toml::find<std::array<int, 2>>(animation, "frame_size");
  float fps = toml::find_or<int>(animation, "fps", 1);

  return Animation(frameCount, {(float)frameSize.at(0), (float)frameSize.at(1)}, fps);
}

void Mission::ParseSprites(const toml::value &data)
{
  std::vector<toml::value> tables = toml::find_or<std::vector<toml::value>>(
      data, "sprites", std::vector<toml::value>{});

  std::filesystem::path dir = std::filesystem::path(m_path).parent_path();

  for (const toml::value &table : tables)
  {
    std::string path = (dir / toml::find<std::string>(table, "path")).string();
    Vector3 position = ParsePosition(table);
    Vector2 size = ParseSize(table);
    std::optional<Animation> animation = ParseAnimation(table);

    if (animation.has_value())
    {
      Sprite *sprite = new Sprite(path, position, size, animation.value());
      m_sprites.emplace_back(sprite);
    }
    else
    {
      Sprite *sprite = new Sprite(path, position, size);
      m_sprites.emplace_back(sprite);
    }
  }
}

std::vector<Vector2> Mission::ParsePoints(const toml::value &table)
{
  std::vector<std::array<int, 2>> points = toml::find_or<std::vector<std::array<int, 2>>>(
      table, "points", std::vector<std::array<int, 2>>{});
  std::vector<Vector2> result;

  for (const std::array<int, 2> &point : points)
  {
    result.push_back({(float)point.at(0), (float)point.at(1)});
  }

  return result;
}

void Mission::ParseAreas(const toml::value &data)
{
  std::vector<toml::value> tables = toml::find_or<std::vector<toml::value>>(
      data, "areas", std::vector<toml::value>{});

  for (const toml::value &table : tables)
  {
    std::vector<Vector2> points = ParsePoints(table);

    if (points.size() < 3)
    {
      continue;
    }

    bool blocksMovement = toml::find_or<bool>(table, "blocks_movement", false);
    bool blocksVision = toml::find_or<bool>(table, "blocks_vision", false);
    bool showFootprints = toml::find_or<bool>(table, "show_footprints", false);

    Area *area = new Area(points, blocksMovement, blocksVision, showFootprints);
    m_areas.emplace_back(area);
  }
}
