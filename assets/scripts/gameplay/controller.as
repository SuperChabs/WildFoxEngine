#include "../core/base.as"

float walkSpeed   = 5.0f;
float sprintSpeed = 9.0f;
float jumpSpeed   = 5.0f;
float gravity     = 15.0f;
float turnSpeed   = 720.0f; // degrees per second, 0 = snap instantly

float velY    = 0.0f;
bool  onGround = true;

// facing angle around Y, kept here: reading it back from the transform is unreliable
// once physics has tilted the body (the euler angles come back as e.g. (180, 180 - y, 180))
float facingYaw = 0.0f;

uint64 cam;

void OnUpdate(float dt) {
	cam = GetEntityByName("Game Camera");

    Transform@ t = GetTransform(self);
    if (t is null) return;

    float yaw = -90.0f;
    if (IsValidEntity(cam))
    {
        CameraOrientation@ o = GetCameraOrientation(cam);
        if (o !is null) yaw = o.yaw;
    }

    float forward = 0.0f;
    float side    = 0.0f;
    if (IsKeyDown(KEY_W)) forward += 1.0f;
    if (IsKeyDown(KEY_S)) forward -= 1.0f;
    if (IsKeyDown(KEY_D)) side += 1.0f;
    if (IsKeyDown(KEY_A)) side -= 1.0f;

    float len = sqrt(forward * forward + side * side);
    if (len > 0.0f) {
        float speed = IsKeyDown(KEY_LEFT_SHIFT) ? sprintSpeed : walkSpeed;
        float step  = speed * dt / len;

        float c = cos(yaw * DEG2RAD);
        float s = sin(yaw * DEG2RAD);

        float moveX = c * forward - s * side;
        float moveZ = s * forward + c * side;

        t.position.x += moveX * step;
        t.position.z += moveZ * step;

        TurnTowards(moveX, moveZ, dt);
    }

    // written every frame: keeps the body upright even if a collision tipped it over
    t.rotation = vec3(0.0f, facingYaw, 0.0f);

    if (IsKeyJustPressed(KEY_SPACE))
        velY = jumpSpeed;
}

// the cube's front is -Z: at angle a it looks along (-sin a, 0, -cos a)
void TurnTowards(float dirX, float dirZ, float dt)
{
    float target = atan2(-dirX, -dirZ) * RAD2DEG;

    // shortest way round: the difference wrapped into -180..180
    float diff = target - facingYaw;
    while (diff >  180.0f) diff -= 360.0f;
    while (diff < -180.0f) diff += 360.0f;

    float maxStep = turnSpeed * dt;
    if (turnSpeed <= 0.0f || abs(diff) <= maxStep)
        facingYaw += diff;
    else
        facingYaw += diff > 0.0f ? maxStep : -maxStep;

    // keep it in -180..180 so it does not grow forever
    if (facingYaw >  180.0f) facingYaw -= 360.0f;
    if (facingYaw < -180.0f) facingYaw += 360.0f;
}
