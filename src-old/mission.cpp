#include "mission.h"

Mission::Mission(const std::string &path)
    : Mission(path, toml::parse(path))
{
}

Mission::Mission(const std::string &path, const toml::value &data)
    : m_path(path),
      m_mapSize(ParseMapSize(data)),
      m_camera({{0.0, 0.0}, {0.0, 0.0}, 0.0f, 1.0f}),
      m_scrollSpeed(500.0f),
      m_sectores(ParseSectores(data)),
      m_navmesh({0.0, 0.0, m_mapSize.x, m_mapSize.y}, GetMovementHoles(m_sectores), 8.0f),
      m_staticSprites(ParseSprites(data, std::filesystem::path(path).parent_path())),
      m_characters(ParseCharacters(data, std::filesystem::path(path).parent_path())),
      m_enemies(ParseEnemies(data, std::filesystem::path(path).parent_path())),
      m_selectedEnemy(std::nullopt),
      m_footprints({}),
      m_dragging(false),
      m_dragStart({0.0, 0.0})
{
}

void Mission::Update(float dt)
{
  Vector2 mouse = GetScreenToWorld2D(GetMousePosition(), m_camera);

  if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
  {
    m_dragging = true;
    m_dragStart = mouse;
  }

  if (m_dragging && IsMouseButtonReleased(MOUSE_BUTTON_LEFT))
  {
    if (IsDragSelecting(mouse))
    {
      SelectInRectangle(MakeRectangle(m_dragStart, mouse));
    }
    else
    {
      Click(mouse);
    }

    m_dragging = false;
  }

  m_footprints.erase(
      std::remove_if(m_footprints.begin(), m_footprints.end(), [](const Footprint &footprint)
                     { return footprint.IsExpired(); }),
      m_footprints.end());

  for (Character &character : m_characters)
  {
    character.Update(dt);

    for (const Footprint &footprint : character.GetFootprints())
    {
      Vector3 position = footprint.GetPosition();

      if (HasFootprints({position.x, position.y}))
      {
        m_footprints.push_back(footprint);
      }
    }
  }
}

void Mission::Render()
{
  if (m_selectedEnemy)
  {
    RenderViewCone(m_enemies.at(*m_selectedEnemy));
  }

  Vector2 mouse = GetScreenToWorld2D(GetMousePosition(), m_camera);

  if (IsDragSelecting(mouse))
  {
    Rectangle rect = MakeRectangle(m_dragStart, mouse);
    DrawRectangleRec(rect, Fade(YELLOW, 0.2f));
    DrawRectangleLinesEx(rect, 1.0f, YELLOW);
  }

  EndMode2D();
}

bool Mission::IsDragSelecting(Vector2 mouse) const
{
  return m_dragging && Vector2Distance(m_dragStart, mouse) >= kDragThreshold;
}

void Mission::Click(Vector2 point)
{
  for (size_t i = 0; i < m_characters.size(); ++i)
  {
    if (m_characters.at(i).Contains(point))
    {
      for (size_t j = 0; j < m_characters.size(); ++j)
      {
        m_characters.at(j).SetSelected(i == j);
      }

      return;
    }
  }

  for (size_t i = 0; i < m_enemies.size(); ++i)
  {
    if (m_enemies.at(i).Contains(point))
    {
      if (m_selectedEnemy == i)
      {
        m_selectedEnemy = std::nullopt;
      }
      else
      {
        m_selectedEnemy = i;
      }

      return;
    }
  }

  MoveSelected(point);
}

void Mission::RenderViewCone(const Enemy &enemy) const
{
  std::vector<Vector2> polygon = enemy.GetViewPolygon(m_sectores);
  Vector2 origin = polygon.at(0);

  for (size_t i = 1; i + 1 < polygon.size(); ++i)
  {
    Vector2 a = polygon.at(i);
    Vector2 b = polygon.at(i + 1);

    float cross = (a.x - origin.x) * (b.y - origin.y) - (a.y - origin.y) * (b.x - origin.x);

    if (cross > 0.0f)
    {
      std::swap(a, b);
    }

    DrawTriangle(origin, a, b, Fade(RED, 0.25f));
  }
}

void Mission::SelectInRectangle(Rectangle rect)
{
  for (Character &character : m_characters)
  {
    Vector3 position = character.GetPosition();
    character.SetSelected(CheckCollisionPointRec({position.x, position.y}, rect));
  }
}

void Mission::MoveSelected(Vector2 target)
{
  for (Character &character : m_characters)
  {
    if (character.IsSelected())
    {
      Vector3 position = character.GetPosition();
      character.SetPath(m_navmesh.FindPath({position.x, position.y}, target));
    }
  }
}

bool Mission::HasFootprints(Vector2 point) const
{
  for (const Sector &sector : m_sectores)
  {
    if (sector.ShowFootprints() && sector.Contains(point))
    {
      return true;
    }
  }

  return false;
}

std::vector<Enemy> Mission::ParseEnemies(const toml::value &data, const std::filesystem::path &directory)
{
  std::vector<Enemy> enemies;
  std::vector<toml::value> tables = toml::find_or<std::vector<toml::value>>(
      data, "Enemy", std::vector<toml::value>{});

  for (const toml::value &table : tables)
  {
    if (!table.contains("Position"))
    {
      continue;
    }

    Vector3 position = ParsePosition(table);
    std::vector<Vector2> path = ParsePoints(table, "Path");
    float direction = toml::find_or<float>(table, "Direction", 0.0f);

    if (table.contains("Sprite"))
    {
      std::string sprite = (directory / toml::find<std::string>(table, "Sprite")).string();
      enemies.emplace_back(position, path, direction, sprite);
    }
    else
    {
      enemies.emplace_back(position, path, direction);
    }
  }

  return enemies;
}
