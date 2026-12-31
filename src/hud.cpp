#include <math.h>
#include "hud.hpp"

using Tyra::Color;
using Tyra::Vec4;

namespace Legacy {

/** 3x5 font, one row per 3 bits, top row first. */
static int glyph(char c) {
  static const int digits[10] = {075557, 026227, 071747, 071717, 055711,
                                 074717, 074757, 071111, 075757, 075717};
  static const int letters[26] = {
      025755, 065656, 034443, 065556, 074647, 074644, 034553, 055755, 072227,
      011152, 055655, 044447, 057755, 065555, 025552, 065644, 025563, 065655,
      034216, 072222, 055557, 055552, 055775, 055255, 055222, 071247};
  if (c >= '0' && c <= '9') return digits[c - '0'];
  if (c >= 'A' && c <= 'Z') return letters[c - 'A'];
  if (c == ':') return 002020;
  if (c == '+') return 002720;
  if (c == '-') return 000700;
  return 0;
}

static const int MAX_QUADS = 1500;

Hud::Hud() {
  vertices.resize(MAX_QUADS * 6);
  colors.resize(MAX_QUADS * 6);
  matrix = Tyra::M4x4::Identity;
  info.model = &matrix;
  info.zTestType = Tyra::PipelineZTest_AllPass;
  color.many = colors.data();
  bag.info = &info;
  bag.color = &color;
  bag.vertices = vertices.data();
}

void Hud::clear() { quads.clear(); }

void Hud::box(float x, float y, float w, float h, const Color& c) {
  if (quads.size() < MAX_QUADS) quads.push_back({x, y, w, h, c});
}

void Hud::text(float x, float y, float pixel, const char* str, const Color& c) {
  for (; *str; str++, x += pixel * 4) {
    const int bits = glyph(*str);
    for (int row = 0; row < 5; row++) {
      // Neighbouring pixels in a row become one box
      const int line = (bits >> ((4 - row) * 3)) & 7;
      for (int col = 0; col < 3;) {
        int end = col;
        while (end < 3 && (line & (4 >> end))) end++;
        if (end > col)
          box(x + col * pixel, y + row * pixel, (end - col) * pixel, pixel, c);
        col = end + 1;
      }
    }
  }
}

/** Places every quad on a plane just in front of the camera. */
void Hud::render(Tyra::StaticPipeline& pipeline, const Vec4& camera,
                 const Vec4& target) {
  float fx = target.x - camera.x, fy = target.y - camera.y,
        fz = target.z - camera.z;
  const float fl = sqrtf(fx * fx + fy * fy + fz * fz);
  fx /= fl;
  fy /= fl;
  fz /= fl;
  const float rl = sqrtf(fx * fx + fz * fz);
  const float rx = -fz / rl, rz = fx / rl;  // right
  const float ux = -rz * fy, uy = rz * fx - rx * fz, uz = rx * fy;  // up

  const float distance = 2.0F;
  const float halfHeight = distance * 0.57735F;  // tan(60 / 2)
  const float unit = halfHeight / 224.0F;
  const float unitX = halfHeight * (512.0F / 448.0F) / 256.0F;

  auto point = [&](float sx, float sy) {
    const float a = (sx - 256.0F) * unitX, b = (224.0F - sy) * unit;
    return Vec4(camera.x + fx * distance + rx * a + ux * b,
                camera.y + fy * distance + uy * b,
                camera.z + fz * distance + rz * a + uz * b);
  };

  for (size_t i = 0; i < quads.size(); i++) {
    Vec4* v = &vertices[i * 6];
    Color* c = &colors[i * 6];
    const Quad& q = quads[i];
    v[0] = point(q.x, q.y);
    v[1] = point(q.x + q.w, q.y);
    v[2] = point(q.x, q.y + q.h);
    v[3] = v[1];
    v[4] = point(q.x + q.w, q.y + q.h);
    v[5] = v[2];
    for (int k = 0; k < 6; k++) c[k] = q.color;
  }
  bag.count = quads.size() * 6;
  pipeline.core.render(&bag);
}

}  // namespace Legacy
