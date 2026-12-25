#include "../core/base.as"

float speedY = 90.0f;
float speedX = 10.0f;

void OnUpdate(float dt)
{
    Transform@ t = GetSelfTransform();
    if (t is null) return;

    vec3 rot = t.rotation;
    rot.y += speedY * dt;
    rot.x += speedX * dt;
    t.rotation = rot;
}
