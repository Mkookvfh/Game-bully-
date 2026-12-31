#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#include "sim.hpp"

using namespace Legacy;

#define CHECK(x)                                          \
  do {                                                    \
    if (!(x)) {                                           \
      printf("FAIL line %d: %s\n", __LINE__, #x);         \
      exit(1);                                            \
    }                                                     \
  } while (0)

static void run(School& s, float seconds) {
  for (int i = 0; i < static_cast<int>(seconds * 60); i++) s.update(1 / 60.0F);
}

static void runUntil(School& s, Period p) {
  for (int i = 0; i < 60 * 700 && s.period() != p; i++) s.update(1 / 60.0F);
  CHECK(s.period() == p);
}

int main() {
  {  // NPCs walk to where the schedule says
    School s;
    s.player = placeCenter(CLASSROOM);  // or the teacher goes looking
    runUntil(s, MORNING_CLASS);
    run(s, 20);
    for (int i = 0; i < NPC_COUNT; i++) {
      const Point c = placeCenter(CLASSROOM);
      CHECK(fabsf(s.npcs[i].pos.x - c.x) < 6 && fabsf(s.npcs[i].pos.z - c.z) < 5);
    }
  }
  {  // one reaction per period, and friends hear about it
    School s;
    s.player = s.npcs[0].pos;
    CHECK(s.interact(false) == 0);
    CHECK(s.interact(false) == -1);
    CHECK(s.npcs[0].opinion == -20 && s.npcs[1].opinion == 0);
    runUntil(s, MORNING_CLASS);
    CHECK(s.npcs[1].opinion == -10);
    CHECK(s.npcs[2].opinion == 0);
    runUntil(s, LUNCH);  // the same news is not repeated
    CHECK(s.npcs[1].opinion == -10);
  }
  {  // skipping class: the teacher comes, and only punishes once
    School s;
    runUntil(s, MORNING_CLASS);
    run(s, 60);
    CHECK(s.npcs[TEACHER].opinion == -10);
    CHECK(!s.teacherSearching());
  }
  {  // attending class is fine
    School s;
    s.player = placeCenter(CLASSROOM);
    runUntil(s, LUNCH);
    CHECK(s.npcs[TEACHER].opinion == 0);
  }
  {  // a day lasts ten minutes
    School s;
    run(s, 601);
    CHECK(s.day() == 2);
  }
  printf("simulation tests passed\n");
  return 0;
}
