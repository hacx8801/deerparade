#include "Ground.hpp"
#include "GroundTiler.hpp"
#include "Plants.hpp"
#include "ShaderWrapper.hpp"
#include <algorithm>
#include <ctime>
#include <iostream>
#include <raylib.h>
#include <raymath.h>
#include <vector>

// movement constraints
#define GRAVITY 32.0f
#define MAX_SPEED 20.0f
#define CROUCH_SPEED 5.0f
#define JUMP_FORCE 12.0f
#define MAX_ACCEL 150.0f

// shorthand
#define uint unsigned int
#define null NULL

// grounded drag
#define FRICTION 0.86f
// increasing drag for air to increase strafing speed
#define AIR_DRAG 0.98f

#define CONTROL 15.0f
#define CROUCH_HEIGHT 0.0f
#define STAND_HEIGHT 1.0f
#define BOTTOM_HEIGHT 0.5f

#define NORMALIZE_INPUT 0

float getDistance(float x1, float z1, float x2, float z2);

// body structure
typedef struct {
  Vector3 position;
  Vector3 velocity;
  Vector3 dir;
  bool isGrounded;
} Body;

// global variable definitions
static Vector2 sensitivity = {0.001f, 0.001f};

static Body player = {0};
static Vector2 lookRotation = {0};
static float headTimer = 0.0f;
static float walkLerp = 0.0f;
static float headLerp = STAND_HEIGHT;
static Vector2 lean = {0};

// module function delcarations
static void UpdateCameraFPS(Camera *camera);
static void UpdateBody(Body *body, float rot, char side, char forward,
                       bool jumpPressed, bool crouchHold, float floorHeight);
void DrawLevel(Ground &ground, std::vector<Vector3> terrain, int arrSize);
void DrawLevel(GroundTiler &ground, std::vector<Vector3> terrain, int arrSize);
float GetRandom(unsigned int scalar);
void GenerateTerrainArray(std::vector<Vector3> &arr, int arrSize, int width,
                          int height);

void drawWalls(const std::vector<Vector3> &points, const ShaderWrapper &shader,
               Texture &texBrick, float width, float length, float height) {

  BeginShaderMode(shader.get());
  rlActiveTextureSlot(0);
  rlEnableTexture(texBrick.id);

  int loc = GetShaderLocation(shader.get(), "brick");

  int pointCount = points.size();

  SetShaderValueTexture(shader.get(), loc, texBrick);

  if (pointCount < 3)
    return; // Security check

  rlBegin(RL_TRIANGLES);

  float wallLength = fabs(points.at(0).x - points.at(2).x);
  const float TEX_WIDTH = 5.0f;
  const float endTexCoord = wallLength / TEX_WIDTH;

  float wallHeight = fabs(points.at(0).y - points.at(1).y);
  const float TEX_HEIGHT = 5.0f;
  const float botTexCoord = wallHeight / TEX_HEIGHT;

  for (int i = 2; i < pointCount; i++) {
    if ((i % 2) == 0) {
      rlTexCoord2f(endTexCoord, botTexCoord);
      rlVertex3f(points[i].x, points[i].y, points[i].z);

      rlTexCoord2f(0, botTexCoord);
      rlVertex3f(points[i - 2].x, points[i - 2].y, points[i - 2].z);

      rlTexCoord2f(0, 0);
      rlVertex3f(points[i - 1].x, points[i - 1].y, points[i - 1].z);
    } else {
      rlTexCoord2f(endTexCoord, 0);
      rlVertex3f(points[i].x, points[i].y, points[i].z);
      rlTexCoord2f(endTexCoord, botTexCoord);
      rlVertex3f(points[i - 1].x, points[i - 1].y, points[i - 1].z);
      rlTexCoord2f(0, 0);
      rlVertex3f(points[i - 2].x, points[i - 2].y, points[i - 2].z);
    }
  }
  rlEnd();

  EndShaderMode();
}

void unloadShaders(std::vector<ShaderWrapper> &shaders) {
  const int LEN = shaders.size();

  for (int i = 0; i < LEN; i++) {
    shaders.at(i).unloadShader();
  }
}

int main(void) {
  std::vector<ShaderWrapper> shaders;

  // initialize data
  const int screenWidth = 1600;
  const int screenHeight = 900;

  // seed for random terrain height
  srand((uint)time(NULL));

  SetConfigFlags(FLAG_MSAA_4X_HINT);
  InitWindow(screenWidth, screenHeight, "DEER/parade");
  // initialize camera variables to pass to UpdateCameraFPS()
  Camera camera = {0};
  camera.fovy = 60.0f;
  camera.projection = CAMERA_PERSPECTIVE;
  camera.position = (Vector3){
      player.position.x,
      player.position.y + (BOTTOM_HEIGHT + headLerp),
      player.position.z,
  };
  uint width = 50;
  uint height = 50;

  /* Vector3 origin = (Vector3){0.0f, 0.0f, 0.0f}; */
  /* FIXME: allocate shader outside of groundtile to pass by reference */
  /* GroundTiler ground = GroundTiler("terrain_shader_grass_vs.glsl", */
  /*                                  "terrain_shader_grass_fs.glsl"); */

  UpdateCameraFPS(&camera);
  DisableCursor();

  SetTargetFPS(60);

  float ratio = 6.0f / 10;
  uint arrSize = (int)floor((float)width * ratio);

  std::vector<Vector3> terrain;
  GenerateTerrainArray(terrain, arrSize, width, height);

  shaders.emplace_back(ShaderWrapper(NULL, "wall_shader_fs.glsl"));
  const int brickShaderIdx = shaders.size() - 1;
  std::cout << "original shader idx is " << shaders.at(brickShaderIdx).get().id
            << std::endl;

  Image brick = LoadImage("./brick.png");
  Texture brickTex = LoadTextureFromImage(brick); // Our billboard
  const float wallLength = 50.0f;
  const float wallWidth = 50.0f;
  const float wallHeight = 20.0f;
  const std::vector<Vector3> points = {
      {-wallWidth / 2.0f, 0, wallLength / 2.0f},
      {-wallWidth / 2.0f, wallHeight, wallLength / 2.0f},
      {wallWidth / 2.0f, 0, wallLength / 2.0f},
      {wallWidth / 2.0f, wallHeight, wallLength / 2.0f}};

  // billboard testing
  Image tree = LoadImage("./tree.png");

  Texture texBillboard = LoadTextureFromImage(tree); // Our billboard

  shaders.emplace_back(ShaderWrapper("terrain_shader_grass_vs.glsl",
                                     "terrain_shader_grass_fs.glsl"));

  int groundShaderIdx = shaders.size() - 1;

  shaders.emplace_back(ShaderWrapper(NULL, "tree_shader_fs.glsl"));
  const Shader &treeShader = shaders.at(shaders.size() - 1).get();

  GroundTiler ground = GroundTiler(shaders.at(groundShaderIdx).get());

  Plants plants = Plants(treeShader, ground, texBillboard, camera);

  // main game loop
  while (!WindowShouldClose()) {
    // get delta for mouse movement
    Vector2 mouseDelta = GetMouseDelta();

    // change look rotation based on mouse movement delta
    lookRotation.x -= mouseDelta.x * sensitivity.x;
    lookRotation.y += mouseDelta.y * sensitivity.y;

    float height = 0;
    height = ground.getHeightAt(player.position.x, player.position.z);
    // get inputs
    char sideway = (IsKeyDown(KEY_D) - IsKeyDown(KEY_A));
    char forward = (IsKeyDown(KEY_W) - IsKeyDown(KEY_S));
    bool crouching = IsKeyDown(KEY_LEFT_CONTROL);
    UpdateBody(&player, lookRotation.x, sideway, forward,
               IsKeyPressed(KEY_SPACE), crouching, height);

    float delta = GetFrameTime();

    // update headLerp to converge on crouch vs stand status
    headLerp = Lerp(headLerp, (crouching ? CROUCH_HEIGHT : STAND_HEIGHT),
                    20.0f * delta);

    // update camera to match player's current position
    camera.position = (Vector3){
        player.position.x,
        player.position.y + (BOTTOM_HEIGHT + headLerp),
        player.position.z,
    };

    // lerp fov and set head bob timer when moving
    if (player.isGrounded && ((forward != 0) || (sideway != 0))) {
      headTimer += delta * 3.0f;
      walkLerp = Lerp(walkLerp, 1.0f, 10.0f * delta);
      camera.fovy = Lerp(camera.fovy, 55.0f, 5.0f * delta);
    }
    // lerp to zero if not
    else {
      walkLerp = Lerp(walkLerp, 0.0f, 10.0f * delta);
      camera.fovy = Lerp(camera.fovy, 60.0f, 5.0f * delta);
    }

    lean.x = Lerp(lean.x, sideway * 0.02f, 10.0f * delta);
    lean.y = Lerp(lean.y, forward * 0.015f, 10.0f * delta);

    UpdateCameraFPS(&camera);

    // start drawing
    BeginDrawing();

    ClearBackground(SKYBLUE);

    BeginMode3D(camera);

    DrawLevel(ground, terrain, arrSize);
    plants.draw();
    drawWalls(points, shaders.at(brickShaderIdx), brickTex, 50, 50, 10);

    EndMode3D();

    // draw the info box
    DrawRectangle(5, 5, 330, 75, Fade(YELLOW, 0.5f));
    DrawRectangleLines(5, 5, 330, 75, BLACK);

    DrawText("Camera controls:", 15, 15, 10, BLACK);
    DrawText("- Move keys: W, A, S, D, Space, Left-Ctrl", 15, 30, 10, BLACK);
    DrawText("- Look around: arrow keys or mouse", 15, 45, 10, BLACK);
    DrawText(TextFormat("- Velocity Len: (%06.3f)",
                        Vector2Length(
                            (Vector2){player.velocity.x, player.velocity.y})),
             15, 60, 10, BLACK);

    EndDrawing();
  }

  // de-init window and ogl context
  ground.unloadResources();

  unloadShaders(shaders);

  UnloadTexture(texBillboard);
  UnloadTexture(brickTex);

  UnloadImage(tree);
  UnloadImage(brick);

  CloseWindow();

  return 0;
}

void UpdateBody(Body *body, float rot, char side, char forward,
                bool jumpPressed, bool crouchHold, float floorHeight) {
  Vector2 input = (Vector2){(float)side, (float)-forward};

#ifdef NORMALIZE_INPUT
  if ((side != 0) && (forward != 0))
    input = Vector2Normalize(input);
#endif

  float delta = GetFrameTime();

  if (body->position.y > floorHeight) {
    body->isGrounded = false;
  }

  // if the body is in the air, account for gravity acceleration
  // m/s each frame is acceleration if (!body->isGrounded) body->velocity.y
  // -= GRAVITY*delta;
  if (!body->isGrounded)
    body->velocity.y -= GRAVITY * delta;

  if (body->isGrounded && jumpPressed) {
    body->velocity.y = JUMP_FORCE;
    body->isGrounded = false;
  }

  // forward and right vector based on camera rotation,
  // we construct these for moving the camera.
  Vector3 front = (Vector3){sinf(rot), 0.f, cosf(rot)};
  Vector3 right = (Vector3){cosf(-rot), 0.f, sinf(-rot)};

  Vector3 desiredDir = (Vector3){input.x * right.x + input.y * front.x, 0.0f,
                                 input.x * right.z + input.y * front.z};

  body->dir = Vector3Lerp(body->dir, desiredDir, CONTROL * delta);

  float decel = (body->isGrounded ? FRICTION : AIR_DRAG);
  Vector3 hvel =
      (Vector3){body->velocity.x * decel, 0.0f, body->velocity.z * decel};

  float hvelLength = Vector3Length(hvel);
  if (hvelLength < (MAX_SPEED * 0.01f))
    hvel = (Vector3){0};

  // this is what creates strafing?
  float speed = Vector3DotProduct(hvel, body->dir);

  float maxSpeed = (crouchHold ? CROUCH_SPEED : MAX_SPEED);
  float accel = Clamp(maxSpeed - speed, 0.f, MAX_ACCEL * delta);
  hvel.x += body->dir.x * accel;
  hvel.z += body->dir.z * accel;

  body->velocity.x = hvel.x;
  body->velocity.z = hvel.z;

  body->position.x += body->velocity.x * delta;
  body->position.y += body->velocity.y * delta;
  body->position.z += body->velocity.z * delta;

  if (body->position.y <= floorHeight) {
    body->position.y = Lerp(body->position.y, floorHeight, CONTROL * delta);
    /* std::cout << "height is " << floorHeight << std::endl; */
    body->velocity.y = 0.0f;
    body->isGrounded = true;
  }
}

void UpdateCameraFPS(Camera *camera) {
  const Vector3 up = (Vector3){0.0f, 1.0f, 0.0f};
  const Vector3 targetOffset = (Vector3){0.0f, 0.0f, -1.0f};

  Vector3 yaw = Vector3RotateByAxisAngle(targetOffset, up, lookRotation.x);

  // clamp view up
  float maxAngleUp = Vector3Angle(up, yaw);
  maxAngleUp -= 0.001f; // avoid numerical errors
  if (-(lookRotation.y) > maxAngleUp) {
    lookRotation.y = -maxAngleUp;
  }

  // clamp view down
  float maxAngleDown = Vector3Angle(Vector3Negate(up), yaw);
  maxAngleDown *= -1.0f;
  maxAngleDown += 0.001f; // avoid numerical errors
  if (-(lookRotation.y) < maxAngleDown) {
    lookRotation.y = -maxAngleDown;
  }

  // up and down
  Vector3 right = Vector3Normalize(Vector3CrossProduct(yaw, up));

  // rotate the view vector around the right axis
  float pitchAngle = -lookRotation.y - lean.y;
  pitchAngle = Clamp(pitchAngle, -PI / 2 + 0.0001f, PI / 2 - 0.0001f);
  Vector3 pitch = Vector3RotateByAxisAngle(yaw, right, pitchAngle);

  // head animation
  // rotate up direction around forward axis
  float headSin = sinf(headTimer * PI);
  float headCos = cosf(headTimer * PI);
  const float stepRotation = 0.01f;
  camera->up =
      Vector3RotateByAxisAngle(up, pitch, headSin * stepRotation + lean.x);

  // camera BOB
  const float bobSide = 0.1f;
  const float bobUp = 0.15f;
  Vector3 bobbing = Vector3Scale(right, headSin * bobSide);
  bobbing.y = fabsf(headCos * bobUp);

  camera->position =
      Vector3Add(camera->position, Vector3Scale(bobbing, walkLerp));
  camera->target = Vector3Add(camera->position, pitch);
}

void GenerateTerrainArray(std::vector<Vector3> &arr, int arrSize, int width,
                          int height) {
  arr = std::vector<Vector3>();

  for (int i = 0; i < arrSize; i++) {
    float ei = (float)i / (float)arrSize;

    for (int j = 0; j < arrSize; j++) {
      float ej = (float)j / (float)arrSize;
      float w = (ej - 0.5f) * (float)width;
      float h = (ei - 0.5f) * (float)height;
      arr.push_back({w, GetRandom(1), h});
    }
  }
}

float GetRandom(unsigned int scalar) {
  float scale = (float)rand() / ((float)RAND_MAX + 1.0f);
  return (scale - 0.5f) + (float)scalar;
}

void printvec3(Vector3 vec) { printf("\t(%f, %f, %f) ", vec.x, vec.y, vec.z); }

void DrawLevel(Ground &ground, std::vector<Vector3> terrain, int arrSize) {
  ground.draw();
}

void DrawLevel(GroundTiler &ground, std::vector<Vector3> terrain, int arrSize) {
  ground.draw();
}
