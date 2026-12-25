#include "../core/base.as"

// Third-person follow camera. Put it on any entity (e.g. an empty "CameraRig"), NOT on the camera:
// scene loading copies the saved camera into the persistent "Game Camera" and destroys the loaded
// one, so a script on the camera itself is lost.
// The camera must not be a child of the target: the game renders it from its local position.

string cameraName = "Game Camera";
string targetName = "Player";

// camera position relative to the target, in world axes
float offsetX = 0.0f;
float offsetY = 3.0f;
float offsetZ = 5.0f;

// point above the target origin the camera looks at (e.g. head instead of feet)
float lookHeight = 1.0f;

// higher = snappier; 0 = no smoothing
float followSmoothing = 5.0f;

uint64 cam;
uint64 target;

void OnStart()
{
    cam    = GetEntityByName(cameraName);
    target = GetEntityByName(targetName);

    if (!IsValidEntity(cam))    Log("camera_follow: camera '" + cameraName + "' not found");
    if (!IsValidEntity(target)) Log("camera_follow: target '" + targetName + "' not found");
}

void OnUpdate(float dt)
{
    // either entity may be spawned or loaded later
    if (!IsValidEntity(cam))    { cam    = GetEntityByName(cameraName); return; }
    if (!IsValidEntity(target)) { target = GetEntityByName(targetName); return; }

    Transform@ c = GetTransform(cam);
    Transform@ t = GetTransform(target);
    CameraOrientation@ orient = GetCameraOrientation(cam);
    if (c is null || t is null || orient is null) return;

    vec3 targetPos = t.position;

    // follow
    vec3 desired = vec3(targetPos.x + offsetX, targetPos.y + offsetY, targetPos.z + offsetZ);
    float k = followSmoothing > 0.0f ? clamp01(followSmoothing * dt) : 1.0f;
    c.position = lerp(c.position, desired, k);

    // look at, per component: engine functions returning vec3 (normalize) give garbage for now
    vec3 camPos = c.position;
    float dx = targetPos.x - camPos.x;
    float dy = targetPos.y + lookHeight - camPos.y;
    float dz = targetPos.z - camPos.z;

    float horizontal = sqrt(dx * dx + dz * dz);
    if (horizontal < EPSILON && abs(dy) < EPSILON) return;

    // same convention as c_CameraOrientation::GetFront
    if (horizontal > EPSILON)
        orient.yaw = atan2(dz, dx) * RAD2DEG;
    orient.pitch = clamp(atan2(dy, horizontal) * RAD2DEG, -89.0f, 89.0f);
}
