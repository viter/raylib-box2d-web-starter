#include "box2d/box2d.h"
#include "raylib.h"
#include <emscripten/emscripten.h>

#define PPM 50.0f // pixels per meter

static b2WorldId world;
static b2BodyId ground;
static b2BodyId box;

static void DrawBox(b2BodyId body, float hw, float hh, Color color) {
  b2Vec2 p = b2Body_GetPosition(body);
  float angle = b2Rot_GetAngle(b2Body_GetRotation(body));
  Rectangle r = {p.x * PPM, p.y * PPM, hw * 2 * PPM, hh * 2 * PPM};
  DrawRectanglePro(r, (Vector2){hw * PPM, hh * PPM}, angle * RAD2DEG, color);
}

static void InitPhysics(void) {
  b2WorldDef worldDef = b2DefaultWorldDef();
  worldDef.gravity = (b2Vec2){0.0f, 9.8f}; // +y is down, like the screen
  world = b2CreateWorld(&worldDef);

  b2ShapeDef shapeDef = b2DefaultShapeDef();

  b2BodyDef groundDef = b2DefaultBodyDef();
  groundDef.position = (b2Vec2){8.0f, 8.5f};
  ground = b2CreateBody(world, &groundDef);
  b2Polygon groundShape = b2MakeBox(7.0f, 0.5f);
  b2CreatePolygonShape(ground, &shapeDef, &groundShape);

  b2BodyDef boxDef = b2DefaultBodyDef();
  boxDef.type = b2_dynamicBody;
  boxDef.position = (b2Vec2){8.0f, 1.0f};
  boxDef.rotation = b2MakeRot(0.5f);
  box = b2CreateBody(world, &boxDef);
  b2Polygon boxShape = b2MakeBox(0.5f, 0.5f);
  b2CreatePolygonShape(box, &shapeDef, &boxShape);
}

static void ResetGame(void) {
  if (b2World_IsValid(world)) {
    b2DestroyWorld(world); // frees the world and every body and shape in it
  }
  InitPhysics(); // creates a fresh world and new bodies
}

static void UpdateDrawFrame(void) {
  if (IsKeyPressed(KEY_R))
    ResetGame();

  // Fixed 1/60 s physics steps, whatever the display's refresh rate
  static float accumulator = 0.0f;
  const float step = 1.0f / 60.0f;
  float dt = GetFrameTime();
  accumulator += dt < 0.25f ? dt : 0.25f;
  while (accumulator >= step) {
    b2World_Step(world, step, 4);
    accumulator -= step;
  }

  BeginDrawing();
  ClearBackground(RAYWHITE);
  DrawBox(ground, 7.0f, 0.5f, DARKGRAY);
  DrawBox(box, 0.5f, 0.5f, MAROON);
  EndDrawing();
}

int main(void) {
  InitWindow(800, 450, "raylib + Box2D");
  ResetGame(); // the world is still empty here, so it only calls InitPhysics

  // 0 = let the browser set the frame rate; this call does not return
  emscripten_set_main_loop(UpdateDrawFrame, 0, 1);
  return 0;
}