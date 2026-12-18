#pragma once

#include "sprite.h"

class StaticSprite : public Sprite
{
public:
  StaticSprite(const std::string &path, Vector3 position, Vector2 size, Animation animation);
  ~StaticSprite();
  void Render() const override;

private:
};
