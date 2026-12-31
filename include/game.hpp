#pragma once

#include <tyra>
#include <vector>
#include "hud.hpp"
#include "sim.hpp"

namespace Legacy {

/** Colored triangles with a position. */
struct Model {
  std::vector<Tyra::Vec4> vertices;
  std::vector<Tyra::Color> colors;
  Tyra::M4x4 matrix;
  Tyra::StaPipInfoBag info;
  Tyra::StaPipColorBag color;
  Tyra::StaPipBag bag;

  void box(float x, float y, float z, float w, float h, float d,
           const Tyra::Color& c);
  /** Call once all boxes are added. */
  void prepare();
  void moveTo(float x, float z);
};

class Game : public Tyra::Game {
 public:
  Game(Tyra::Engine* engine);

  void init();
  void loop();

 private:
  void readPad();
  void buildHud();

  Tyra::Engine* engine;
  Tyra::StaticPipeline stapip;
  Tyra::Vec4 cameraPosition, cameraLookAt;
  School school;
  Model ground, player;
  Model people[NPC_COUNT];
  Model moods[NPC_COUNT];  // marker above the head
  Hud hud;
  int lastTalked;
  float talkTimer;
};

}  // namespace Legacy
