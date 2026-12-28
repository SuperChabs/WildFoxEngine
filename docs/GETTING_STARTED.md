# WildFox Engine: як зробити гру

Коротка інструкція для тих, хто відкриває рушій уперше.

## 1. Запуск

```
./WildFoxEditor
```

Можна запускати з будь-якої теки: рушій шукає свої файли поруч з exe.

Що в теці:

| Тека | Що там |
|---|---|
| `assets/` | твої файли: моделі (`objects/`), скрипти (`scripts/`), звуки (`sounds/`), текстури (`textures/`) |
| `levels/` | збережені сцени |
| `assets/objects/shapes/`, `assets/scripts/core/`, `assets/scripts/templates/`, `assets/shaders/` | файли рушію, не видаляй |
| `game_runtime/` | заготовка гри для Ctrl+B. **Не запускай її напряму** |
| `lib/`, `editor_resources/` | бібліотеки й шрифти редактора |

Нічого не переміщай і не перейменовуй: `assets/`, `levels/` і `lib/` мають лежати поруч з `WildFoxEditor`. Якщо щось зламалося, просто розпакуй архів заново.

Грати в гру прямо в редакторі можна через Play (**Ctrl+P**). Окремий виконуваний файл гри робиться через **Ctrl+B** (див. розділ 5).

## 2. Редактор

**Камера в Scene-вікні**

| Дія | Що робить |
|---|---|
| Середня кнопка миші | обертати камеру навколо точки |
| Shift + середня кнопка | зсунути камеру |
| Ctrl + середня кнопка | наблизити / віддалити |
| Колесо миші | наблизити / віддалити |
| F | сфокусуватись на вибраному об'єкті |

**Гарячі клавіші**

| Клавіша | Дія |
|---|---|
| W / E / R | гізмо: переміщення / обертання / масштаб |
| F2 | перейменувати об'єкт |
| Del | видалити об'єкт |
| Esc | зняти виділення |
| Ctrl+N | нова сцена |
| Ctrl+O | відкрити сцену |
| Ctrl+S | зберегти сцену |
| Ctrl+Shift+S | зберегти як… |
| Ctrl+P | Play / Stop |
| Ctrl+B | зібрати гру |
| F5 | перезавантажити шейдери |

Undo/Redo і Duplicate поки не працюють.

**Об'єкти й компоненти**

- **Створити об'єкт:** меню `GameObject`. Там є Empty, `3D Object` (Cube, Sphere, Plane, Cylinder, Cone, Torus), `Light` (Directional, Point, Spot), Camera, Audio Source, Hitbox, `Model from File…` і `Prefab…`.
- **Додати компонент:** вибери об'єкт і в Inspector натисни `Add Component`.

## 3. Фізика

1. Додай об'єкту **Collider** і **RigidBody**.
2. **Mass = 0** — статичне тіло (підлога, стіни). Більше нуля — динамічне.
3. Для персонажа:
   - увімкни **Lock Rotation**, щоб він не перекидався;
   - постав **Friction = 0**, щоб не чіплявся за стіни. Рух тоді задає скрипт.

Не роби підлогу завеликою (масштаб понад ~1000): через точність обчислень об'єкти почнуть провалюватися.

## 4. Скрипти (AngelScript)

### Створити скрипт

1. Скопіюй `assets/scripts/templates/template.as`, наприклад у `assets/scripts/gameplay/player.as`.
2. У першому рядку має бути `#include` на `core/base.as`, шлях відносно твого файлу. Для `assets/scripts/gameplay/` це `#include "../core/base.as"`.
3. Вибери об'єкт і в Inspector додай компонент **Script**. Впиши шлях `assets/scripts/gameplay/player.as` і натисни `Attach Script`.
4. Натисни **Ctrl+P**: скрипти працюють тільки в режимі Play.

Змінив скрипт під час Play — натисни `Update Script` в Inspector, щоб перезавантажити його.

### Колбеки (оголошуй тільки потрібні)

```angelscript
void OnStart()                    // один раз на старті
void OnUpdate(float dt)           // кожен кадр: ввід, камера
void OnFixedUpdate(float dt)      // кожен крок фізики (60/с): рух тіл
void OnStop()                     // при зупинці
void OnTriggerEnter(uint64 other) // хтось увійшов у тригер-колайдер
void OnTriggerExit(uint64 other)
```

`self` — це об'єкт, на якому висить скрипт.

### Приклад: обертати об'єкт і стрибати пробілом

```angelscript
#include "../core/base.as"

float speed = 90.0f; // градусів за секунду

void OnUpdate(float dt)
{
    Transform@ t = GetTransform(self);
    if (t is null) return;

    vec3 r = t.rotation;
    r.y += speed * dt;
    t.rotation = r;
}

void OnFixedUpdate(float dt)
{
    RigidBody@ rb = GetRigidBody(self);
    if (rb is null) return;

    if (IsKeyJustPressed(KEY_SPACE))
        rb.linearVelocity.y = 5.0f;
}
```

`Transform@` означає посилання на компонент об'єкта, а не копію. Бери його заново в кожному кадрі і не зберігай у глобальних змінних.

### Довідник API

**Об'єкти**

| Функція | Що робить |
|---|---|
| `uint64 GetEntityByName(string)` | знайти об'єкт за ім'ям |
| `bool IsValidEntity(uint64)` | чи існує об'єкт |
| `void CreateEntity(string)` | створити об'єкт |
| `void DestroyEntity(uint64)` | видалити об'єкт |

**Компоненти** (повертають `null`, якщо компонента немає)

| Функція | Поля |
|---|---|
| `Transform@ GetTransform(uint64)` | `vec3 position`, `vec3 rotation` (градуси), `vec3 scale` |
| `RigidBody@ GetRigidBody(uint64)` | `vec3 linearVelocity`, `float invMass` (тільки читання) |
| `CameraOrientation@ GetCameraOrientation(uint64)` | `float yaw`, `float pitch` |

**Фізика**

| Функція | Що робить |
|---|---|
| `void AddImpulse(uint64, vec3, float maxSpeed = 0)` | поштовх тіла |

**Ввід**

| Функція | Що робить |
|---|---|
| `bool IsKeyDown(Key)` | клавіша затиснута |
| `bool IsKeyJustPressed(Key)` | клавішу щойно натиснули |
| `bool IsKeyReleased(Key)` | клавішу відпустили |
| `vec2 GetMouseDelta()` | на скільки зсунулась миша за кадр |
| `void SetCursorMode(CursorMode)` | `DISABLED` — сховати й захопити курсор (FPS), `NORMAL` — повернути |

Доступні клавіші: `KEY_W`, `KEY_A`, `KEY_S`, `KEY_D`, `KEY_SPACE`, `KEY_ESCAPE`, `KEY_LEFT_SHIFT`, `KEY_LEFT`, `KEY_RIGHT`.

**Звук**

| Функція | Що робить |
|---|---|
| `void PlayOneShot(string path, float volume = 1, float pitch = 1)` | одноразовий звук |
| `void PlaySound(uint64)` / `void StopSound(uint64)` | Audio Source на об'єкті |

**Сцени**

| Функція | Що робить |
|---|---|
| `void LoadScene(string)` | завантажити сцену (працює тільки в зібраній грі) |

**Математика**

- Типи: `vec2`, `vec3`, `vec4` з `+ - * /`.
- Функції: `sqrt`, `sin`, `cos`, `asin`, `acos`, `atan2`, `abs`, `min`, `max`, `clamp`, `lerp`, `dot`, `length`, `normalize`, `distance`.
- Константи з `base.as`: `PI`, `DEG2RAD`, `RAD2DEG`.

**Інше**

| Функція | Що робить |
|---|---|
| `void Log(string)` | вивести повідомлення в консоль |

### Головний персонаж від першої особи

Готовий робочий приклад: `assets/scripts/gameplay/fps_player.as`, якщо він є в твоїй копії рушію. Ідея така:

- **Камера.** В `OnUpdate` до `yaw`/`pitch` камери «Game Camera» додається `GetMouseDelta()`.
- **Рух.** В `OnFixedUpdate` з `yaw` рахується напрямок, і в `linearVelocity.x/z` записується напрямок × швидкість. Коли нічого не натиснуто, туди пишеться 0. `y` не чіпається, ним керує гравітація.

## 5. Зібрати гру

1. Збережи сцену (**Ctrl+S**). Сцени лежать у `levels/`.
2. Відкрий `assets/configs/game.json` і впиши в `startScene` ім'я сцени, з якої стартує гра.
3. Натисни **Ctrl+B** і вибери теку.

Вийде готова гра:

```
MyGame/
├── bin/WildFoxGame
└── data/
```

Запускається через `bin/WildFoxGame`. Цю теку можна передавати іншим.
