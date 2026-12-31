#pragma once

#include <tyra>
#include <vector>

namespace Legacy {

/** Text and boxes in screen pixels (512x448), drawn on top of the scene. */
class Hud {
 public:
  Hud();

  void clear();
  void box(float x, float y, float w, float h, const Tyra::Color& color);
  void text(float x, float y, float pixel, const char* str,
            const Tyra::Color& color);
  void render(Tyra::StaticPipeline& pipeline, const Tyra::Vec4& camera,
              const Tyra::Vec4& target);

 private:
  struct Quad {
    float x, y, w, h;
    Tyra::Color color;
  };

  std::vector<Quad> quads;
  std::vector<Tyra::Vec4> vertices;
  std::vector<Tyra::Color> colors;
  Tyra::M4x4 matrix;
  Tyra::StaPipInfoBag info;
  Tyra::StaPipColorBag color;
  Tyra::StaPipBag bag;
};

}  // namespace Legacy
