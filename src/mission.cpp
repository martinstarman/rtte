#include "mission.h"

Mission::Mission(const std::string &path)
    : m_path(path),
      m_mapSize({0.0, 0.0}),
      m_sprites({}),
      m_areas({}),
      m_navigation(nullptr),
      m_camera({{0.0, 0.0}, {0.0, 0.0}, 0.0f, 1.0f}),
      m_characters({})
{
  toml::value tomlData = toml::parse(path);

  ParseMap(tomlData);
  ParseSprites(tomlData);
  ParseAreas(tomlData);
  ParseCharacters(tomlData);
}

Mission::~Mission()
{
  for (Sprite *sprite : m_sprites)
  {
    delete sprite;
  }

  for (Area *area : m_areas)
  {
    delete area;
  }

  for (Character *character : m_characters)
  {
    delete character;
  }
}

void Mission::Update(float dt)
{
  HandleCameraMovement(dt);
  HandleCharacterMovement(dt);
  HandleFootprints();

  for (Sprite *sprite : m_sprites)
  {
    sprite->Update(dt);
  }

  for (Character *character : m_characters)
  {
    character->Update(dt);
  }
}

void Mission::Render()
{
  BeginMode2D(m_camera);

  std::vector<const Drawable *> drawables;

  for (Sprite *sprite : m_sprites)
  {
    drawables.push_back(sprite);
  }

  for (Character *character : m_characters)
  {
    drawables.push_back(character->GetSprite());

    for (const Footprint &footprint : character->GetFootprints())
    {
      drawables.push_back(&footprint);
    }
  }

  std::stable_sort(drawables.begin(), drawables.end(),
                   [](const Drawable *a, const Drawable *b)
                   {
                     float az = a->GetPosition3D().z;
                     float bz = b->GetPosition3D().z;
                     return az != bz ? az < bz : a->GetYSortIndex() < b->GetYSortIndex();
                   });

  for (const Drawable *drawable : drawables)
  {
    drawable->Render();
  }

  for (Area *area : m_areas)
  {
    area->Render();
  }

  m_navigation->Render();

  EndMode2D();
}

void Mission::HandleCameraMovement(float dt)
{
  Vector2 direction = {0.0, 0.0};

  if (IsKeyDown(KEY_LEFT))
  {
    direction.x -= 1.0f;
  }

  if (IsKeyDown(KEY_RIGHT))
  {
    direction.x += 1.0f;
  }

  if (IsKeyDown(KEY_UP))
  {
    direction.y -= 1.0f;
  }

  if (IsKeyDown(KEY_DOWN))
  {
    direction.y += 1.0f;
  }

  float maxX = std::max(0.0f, m_mapSize.x - GetScreenWidth());
  float maxY = std::max(0.0f, m_mapSize.y - GetScreenHeight());

  m_camera.target.x = std::clamp(m_camera.target.x + direction.x * k_cameraSpeed * dt, 0.0f, maxX);
  m_camera.target.y = std::clamp(m_camera.target.y + direction.y * k_cameraSpeed * dt, 0.0f, maxY);
}

void Mission::HandleCharacterMovement(float dt)
{
  if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
  {
    for (Character *character : m_characters)
    {
      Vector3 position = character->GetPosition3D();
      Vector2 start = {position.x, position.y};
      Vector2 target = GetMousePosition();
      std::vector<Vector2> path = m_navigation->FindPath(start, target);
      character->SetPath(path);
    }
  }
}

void Mission::HandleFootprints()
{
  for (Character *character : m_characters)
  {
    Vector2 position = character->GetPosition2D();

    for (Area *area : m_areas)
    {
      if (area->ShowFootprints() && area->Contains(position))
      {
        character->HandleFootprints();
      }
    }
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

void Mission::ParseMap(const toml::value &data)
{
  toml::value table = toml::find<toml::value>(data, "map"); // TODO: required table
  m_mapSize = ParseSize(table);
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
    bool directional = toml::find_or<bool>(table, "directional", false);
    std::optional<Animation> animation = ParseAnimation(table);

    if (animation.has_value())
    {
      Sprite *sprite = new Sprite(path, position, size, directional, animation.value());
      m_sprites.push_back(sprite);
    }
    else
    {
      Animation staticAnimation = Animation(1, size, 0);
      Sprite *sprite = new Sprite(path, position, size, directional, staticAnimation);
      m_sprites.push_back(sprite);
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
    m_areas.push_back(area);
  }

  std::vector<Area *> holes;
  std::copy_if(m_areas.begin(), m_areas.end(), std::back_inserter(holes), [](Area *area)
               { return area->BlocksMovement(); });

  m_navigation = new Navigation(m_mapSize, holes);
}

void Mission::ParseCharacters(const toml::value &data)
{
  std::vector<toml::value> tables = toml::find_or<std::vector<toml::value>>(
      data, "characters", std::vector<toml::value>{});

  for (const toml::value &table : tables)
  {
    Vector3 position = ParsePosition(table);

    Character *character = new Character(position);
    m_characters.push_back(character);
  }
}
