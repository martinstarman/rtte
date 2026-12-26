#include "movable_sprite.h"

MovableSprite::MovableSprite(const std::string &path, Vector3 position, Vector2 size, Animation animation)
    : Sprite(path, position, size, animation),
      m_facing(2) // TODO
{
}

MovableSprite::~MovableSprite() = default;

void MovableSprite::Render() const
{
    size_t frame = m_animation.GetCurrentFrame();
    Vector2 frameSize = m_animation.GetFrameSize();
    Rectangle source = {frame * frameSize.x, m_facing * frameSize.y, frameSize.x, frameSize.y};
    Vector2 position = {m_position.x, m_position.y};
    DrawTextureRec(m_texture, source, position, WHITE);
}

void MovableSprite::SetAngle(float degrees)
{
    int sector = (int)std::lround(degrees / (360.0f / k_directions));
    m_facing = ((sector % k_directions) + k_directions) % k_directions;
}
