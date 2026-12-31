#include <stdio.h>
#include "game.hpp"

using Tyra::Color;
using Tyra::M4x4;
using Tyra::Vec4;

namespace Legacy {

static const float FRAME = 1.0F / 60.0F;
static const float WALK_SPEED = 7.0F;

void Model::box(float x, float y, float z, float w, float h, float d,
                const Color& c) {
  const float x0 = x - w / 2, x1 = x + w / 2, y1 = y + h;
  const float z0 = z - d / 2, z1 = z + d / 2;
  auto face = [&](const Vec4& a, const Vec4& b, const Vec4& cc, const Vec4& dd,
                  float light) {
    const Color shade(c.r * light, c.g * light, c.b * light);
    const Vec4 list[6] = {a, b, cc, b, dd, cc};
    for (const auto& v : list) {
      vertices.push_back(v);
      colors.push_back(shade);
    }
  };
  // Top, front (towards the camera), left, right, back
  face(Vec4(x0, y1, z0), Vec4(x1, y1, z0), Vec4(x0, y1, z1), Vec4(x1, y1, z1),
       1.0F);
  if (h <= 0.0F) return;
  face(Vec4(x0, y1, z1), Vec4(x1, y1, z1), Vec4(x0, y, z1), Vec4(x1, y, z1),
       0.8F);
  face(Vec4(x0, y1, z0), Vec4(x0, y1, z1), Vec4(x0, y, z0), Vec4(x0, y, z1),
       0.6F);
  face(Vec4(x1, y1, z1), Vec4(x1, y1, z0), Vec4(x1, y, z1), Vec4(x1, y, z0),
       0.65F);
  face(Vec4(x1, y1, z0), Vec4(x0, y1, z0), Vec4(x1, y, z0), Vec4(x0, y, z0),
       0.5F);
}

void Model::prepare() {
  matrix = M4x4::Identity;
  info.model = &matrix;
  info.shadingType = Tyra::TyraShadingGouraud;
  info.frustumCulling = Tyra::PipelineInfoBagFrustumCulling_Precise;
  info.fullClipChecks = true;
  color.many = colors.data();
  bag.info = &info;
  bag.color = &color;
  bag.vertices = vertices.data();
  bag.count = vertices.size();
}

void Model::moveTo(float x, float z) {
  matrix = M4x4::Identity;
  matrix.translateX(x);
  matrix.translateZ(z);
}

static void person(Model& m, const Color& shirt) {
  m.box(0.0F, 0.0F, 0.0F, 0.7F, 0.9F, 0.5F, Color(45.0F, 45.0F, 60.0F));
  m.box(0.0F, 0.9F, 0.0F, 1.0F, 1.0F, 0.6F, shirt);
  m.box(0.0F, 1.9F, 0.0F, 0.7F, 0.7F, 0.6F, Color(210.0F, 165.0F, 130.0F));
  m.prepare();
}

Game::Game(Tyra::Engine* t_engine)
    : engine(t_engine), lastTalked(-1), talkTimer(0.0F) {}

void Game::init() {
  stapip.setRenderer(&engine->renderer.core);

  // Grass, then one colored floor per place with a back wall
  ground.box(0.0F, -0.05F, 0.0F, 46.0F, 0.0F, 46.0F,
             Color(52.0F, 96.0F, 52.0F));
  const Color floors[PLACE_COUNT] = {
      Color(150.0F, 120.0F, 80.0F), Color(170.0F, 100.0F, 60.0F),
      Color(90.0F, 90.0F, 140.0F), Color(130.0F, 130.0F, 120.0F)};
  for (int i = 0; i < PLACE_COUNT; i++) {
    const Point c = placeCenter(static_cast<Place>(i));
    ground.box(c.x, 0.0F, c.z, 12.0F, 0.0F, 10.0F, floors[i]);
    if (i != YARD)
      ground.box(c.x, 0.0F, c.z - 5.5F, 12.0F, 3.0F, 0.6F, floors[i]);
  }
  ground.prepare();

  person(player, Color(230.0F, 230.0F, 235.0F));
  const Color shirts[NPC_COUNT] = {
      Color(220.0F, 90.0F, 150.0F), Color(70.0F, 140.0F, 220.0F),
      Color(235.0F, 190.0F, 60.0F), Color(80.0F, 190.0F, 170.0F),
      Color(130.0F, 60.0F, 50.0F)};
  for (int i = 0; i < NPC_COUNT; i++) {
    person(people[i], shirts[i]);
    moods[i].box(0.0F, 3.0F, 0.0F, 0.4F, 0.4F, 0.4F,
                 Color(200.0F, 200.0F, 200.0F));
    moods[i].prepare();
  }
}

void Game::readPad() {
  const auto& pressed = engine->pad.getPressed();
  const auto& clicked = engine->pad.getClicked();
  const auto& stick = engine->pad.getLeftJoyPad();
  const float step = WALK_SPEED * FRAME;
  float dx = 0.0F, dz = 0.0F;

  if (pressed.DpadLeft || stick.h < 64) dx -= step;
  if (pressed.DpadRight || stick.h > 192) dx += step;
  if (pressed.DpadUp || stick.v < 64) dz -= step;
  if (pressed.DpadDown || stick.v > 192) dz += step;
  school.movePlayer(dx, dz);

  if (clicked.Cross || clicked.Square) {
    const int who = school.interact(clicked.Cross);
    if (who >= 0) {
      lastTalked = who;
      talkTimer = 2.0F;
    }
  }
}

void Game::buildHud() {
  const Color white(240.0F, 240.0F, 240.0F), panel(20.0F, 20.0F, 30.0F);
  const Color good(80.0F, 220.0F, 100.0F), bad(230.0F, 80.0F, 70.0F);
  char line[48];
  hud.clear();

  hud.box(20.0F, 20.0F, 250.0F, 28.0F, panel);
  const int m = school.minuteOfDay();
  snprintf(line, sizeof(line), "DAY %d  %02d:%02d  %s", school.day(), m / 60,
           m % 60, periodName(school.period()));
  hud.text(28.0F, 27.0F, 3.0F, line, white);

  for (int i = 0; i < NPC_COUNT; i++) {
    const Npc& npc = school.npcs[i];
    const float y = 56.0F + i * 18.0F;
    hud.box(20.0F, y - 3.0F, 92.0F, 17.0F, panel);
    snprintf(line, sizeof(line), "%-4s %+d", npc.name, npc.opinion);
    hud.text(26.0F, y, 2.0F, line,
             npc.opinion > 0 ? good : (npc.opinion < 0 ? bad : white));
  }

  if (school.teacherSearching())
    hud.text(150.0F, 380.0F, 4.0F, "KRU IS LOOKING FOR YOU", bad);
  else if (talkTimer > 0.0F) {
    snprintf(line, sizeof(line), "%s REMEMBERS THAT",
             school.npcs[lastTalked].name);
    hud.text(150.0F, 380.0F, 4.0F, line, white);
  }
  hud.text(20.0F, 420.0F, 2.0F, "X: GREET   SQUARE: TEASE", white);
}

void Game::loop() {
  readPad();
  school.update(FRAME);
  if (talkTimer > 0.0F) talkTimer -= FRAME;

  player.moveTo(school.player.x, school.player.z);
  for (int i = 0; i < NPC_COUNT; i++) {
    const Npc& npc = school.npcs[i];
    people[i].moveTo(npc.pos.x, npc.pos.z);
    moods[i].moveTo(npc.pos.x, npc.pos.z);
    const Color mood = npc.opinion > 0   ? Color(60.0F, 230.0F, 90.0F)
                       : npc.opinion < 0 ? Color(240.0F, 60.0F, 50.0F)
                                         : Color(200.0F, 200.0F, 200.0F);
    for (auto& c : moods[i].colors) c = mood;
  }

  // The sky follows the clock
  const int minute = school.minuteOfDay();
  const Color sky = minute < 16 * 60   ? Color(110.0F, 160.0F, 220.0F)
                    : minute < 19 * 60 ? Color(220.0F, 130.0F, 90.0F)
                                       : Color(18.0F, 22.0F, 50.0F);
  engine->renderer.setClearScreenColor(sky);

  cameraLookAt = Vec4(school.player.x, 1.0F, school.player.z - 2.0F);
  cameraPosition = Vec4(school.player.x, 17.0F, school.player.z + 17.0F);
  buildHud();

  engine->renderer.beginFrame(
      Tyra::CameraInfo3D(&cameraPosition, &cameraLookAt));
  {
    engine->renderer.renderer3D.usePipeline(stapip);
    stapip.core.render(&ground.bag);
    stapip.core.render(&player.bag);
    for (int i = 0; i < NPC_COUNT; i++) {
      stapip.core.render(&people[i].bag);
      stapip.core.render(&moods[i].bag);
    }
    // Drawn last so it stays on top
    hud.render(stapip, cameraPosition, cameraLookAt);
  }
  engine->renderer.endFrame();
}

}  // namespace Legacy
