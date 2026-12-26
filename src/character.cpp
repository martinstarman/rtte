#include "character.h"

Character::Character(Vector3 position)
    : Drawable(position, k_size),
      Movable(),
      m_movableSprite(new MovableSprite("sample/soldier.png", position, k_size, {k_frames, k_size, k_fps}))
{
}

Character::~Character()
{
    delete m_movableSprite;
}

void Character::Update(float dt)
{
    m_movableSprite->Update(dt);
    Move(dt);
}

void Character::Render() const
{
    m_movableSprite->Render();
}
