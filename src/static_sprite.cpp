#include "static_sprite.h"

StaticSprite::StaticSprite(const std::string &path, Vector3 position, Vector2 size, Animation animation)
    : Sprite(path, position, size, animation)
{
}

StaticSprite::~StaticSprite() = default;

void StaticSprite::Render() const
{
  Vector2 position = {m_position.x, m_position.y};
  Vector2 frameSize = m_animation.GetFrameSize();
  size_t currentFrame = m_animation.GetCurrentFrame();
  Rectangle rect = {
      currentFrame * m_size.x,
      0.0f,
      m_size.x,
      m_size.y,
  };

  DrawTextureRec(m_texture, rect, position, WHITE);
}
