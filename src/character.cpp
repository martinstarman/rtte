#include "character.h"

Character::Character(Vector3 position)
    : m_path({}),
      m_sprite(new Sprite("sample/soldier.png", position, k_size, true, {k_frames, k_size, k_fps}))
{
}

Character::~Character()
{
    delete m_sprite;
}

void Character::Update(float dt)
{
    m_sprite->Update(dt);
    Move(dt);
}

void Character::Render() const
{
    m_sprite->Render();
}

void Character::Move(float dt)
{
    if (m_path.size() > 0)
    {
        Vector3 position = m_sprite->GetPosition();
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

            Vector3 position = m_sprite->GetPosition();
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

Vector3 Character::GetPosition() const
{
    return m_sprite->GetPosition();
}

void Character::SetPath(const std::vector<Vector2> &path)
{
    m_path = path;
}
