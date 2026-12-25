uint64 self;

void _SetEntity(uint64 e) { self = e; }

void OnFixedUpdate(float dt) {
	Transform@ t = GetTransform(self);

	if (IsKeyDown(KEY_W)) AddImpulse(self, vec3(0, 5, 0));
}
