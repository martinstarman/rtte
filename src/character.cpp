#include "character.h"

Character::Character(Vector3 position)
    : m_path({}),
      m_sprite(new Sprite("sample/soldier.png", position, k_size, true, {k_frames, k_size, k_fps})),
      m_foot(false)
{
}

Character::~Character()
{
    delete m_sprite;
}

void Character::Update(float dt)
{
    m_sprite->Update(dt);

    for (Footprint &footprint : m_footprints)
    {
        footprint.Update(dt);
    }

    m_footprints.erase(
        std::remove_if(
            m_footprints.begin(),
            m_footprints.end(),
            [](const Footprint &footprint)
            { return footprint.IsExpired(); }),
        m_footprints.end());

    Move(dt);
}

void Character::Render() const
{
    m_sprite->Render();

    for (const Footprint &footprint : m_footprints)
    {
        footprint.Render();
    }
}

void Character::SetPath(const std::vector<Vector2> &path)
{
    m_path = path;
}

void Character::Move(float dt)
{
    if (m_path.size() > 0)
    {
        Vector3 position = m_sprite->GetPosition3D();
        Vector2 start = {position.x, position.y};
        Vector2 target = m_path.at(0);
        float distance = Vector2Distance(start, target);

        Vector2 direction = Vector2Normalize(Vector2Subtract(target, start));
        float angle = std::atan2(direction.y, direction.x) * RAD2DEG;
        m_sprite->SetAngle(angle);

        if (distance > 0.0f)
        {
            float dist = k_movementSpeed * dt;
            Vector2 moved = Vector2MoveTowards(start, target, dist);

            Vector3 position = m_sprite->GetPosition3D();
            position.x = moved.x;
            position.y = moved.y;
            m_sprite->SetPosition(position);
        }
        else
        {
            m_path.erase(m_path.begin());
        }
    }
}

Sprite *Character::GetSprite() const
{
    return m_sprite;
}

Vector3 Character::GetPosition3D() const
{
    return m_sprite->GetPosition3D();
}

Vector2 Character::GetPosition2D() const
{
    Vector3 position = m_sprite->GetPosition3D();
    return {position.x, position.y};
}

void Character::HandleFootprints()
{
    Vector3 position = m_sprite->GetPosition3D();

    if (m_footprints.size() > 0)
    {
        Vector3 lastFootprintPosition = m_footprints.back().GetPosition3D();

        if (Vector3Distance(lastFootprintPosition, position) < k_footprintsDistance)
        {
            return;
        }
    }

    float rotation = m_sprite->GetAngle() + 90.0;
    float offset = m_foot ? -k_footOffset : k_footOffset;
    position.x += std::cos(rotation * DEG2RAD) * offset;
    position.y += std::sin(rotation * DEG2RAD) * offset;

    m_footprints.push_back(Footprint(position, rotation));
    m_foot = !m_foot;
}

const std::vector<Footprint> &Character::GetFootprints() const
{
    return m_footprints;
}
