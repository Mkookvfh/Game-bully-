#include "sim.hpp"

#include <math.h>

namespace Legacy {

static const float NPC_SPEED = 3.0F;  // units per real second
static const float HALF_MAP = 22.0F;
static const float CLASS_GRACE_SECONDS = 15.0F;

static const Point CENTERS[PLACE_COUNT] = {
    {0.0F, -16.0F},  // classroom
    {16.0F, 0.0F},   // canteen
    {-16.0F, 0.0F},  // dorm
    {0.0F, 14.0F},   // yard
};

// Where each NPC stands inside a place, so they do not overlap
static const Point SPOTS[NPC_COUNT] = {
    {-3.0F, 1.0F}, {-1.5F, -1.5F}, {1.5F, 1.5F}, {3.0F, -1.0F}, {0.0F, -3.0F}};

static const char* NAMES[NPC_COUNT] = {"MAY", "TON", "FAH", "BEAM", "KRU"};

Point placeCenter(Place place) { return CENTERS[place]; }

Period periodAt(int m) {
  if (m < 8 * 60) return BREAKFAST;
  if (m < 12 * 60) return MORNING_CLASS;
  if (m < 13 * 60) return LUNCH;
  if (m < 16 * 60) return AFTERNOON_CLASS;
  if (m < 20 * 60) return FREE_TIME;
  return NIGHT;
}

const char* periodName(Period period) {
  static const char* names[] = {"BREAKFAST", "CLASS", "LUNCH",
                                "CLASS",     "FREE",  "NIGHT"};
  return names[period];
}

Place scheduledPlace(int npc, Period period) {
  static const Place freeTime[NPC_COUNT] = {YARD, YARD, CANTEEN, DORM,
                                            CLASSROOM};
  switch (period) {
    case BREAKFAST:
    case LUNCH:
      return CANTEEN;
    case MORNING_CLASS:
    case AFTERNOON_CLASS:
      return CLASSROOM;
    case FREE_TIME:
      return freeTime[npc];
    default:
      return npc == TEACHER ? CLASSROOM : DORM;
  }
}

/** MAY and TON are friends, so are FAH and BEAM. */
bool areFriends(int a, int b) {
  return a != b && a < TEACHER && b < TEACHER && a / 2 == b / 2;
}

static Point spotFor(int npc, Place place) {
  return {CENTERS[place].x + SPOTS[npc].x, CENTERS[place].z + SPOTS[npc].z};
}

static float distance(const Point& a, const Point& b) {
  return sqrtf((a.x - b.x) * (a.x - b.x) + (a.z - b.z) * (a.z - b.z));
}

static void walk(Point& from, const Point& to, float step) {
  const float d = distance(from, to);
  if (d <= step) {
    from = to;
    return;
  }
  from.x += (to.x - from.x) / d * step;
  from.z += (to.z - from.z) / d * step;
}

static int clampOpinion(int v) { return v > 100 ? 100 : (v < -100 ? -100 : v); }

School::School()
    : player{0.0F, 6.0F},
      clock(DAY_START),
      classStartedFor(0.0F),
      dayNumber(1),
      searching(false),
      caught(false),
      lastPeriod(BREAKFAST) {
  for (int i = 0; i < NPC_COUNT; i++) {
    npcs[i] = {NAMES[i], spotFor(i, scheduledPlace(i, BREAKFAST)), 0, false};
    news[i] = 0;
  }
}

bool School::playerIn(Place place) const {
  return fabsf(player.x - CENTERS[place].x) <= 6.0F &&
         fabsf(player.z - CENTERS[place].z) <= 5.0F;
}

void School::movePlayer(float dx, float dz) {
  player.x += dx;
  player.z += dz;
  if (player.x > HALF_MAP) player.x = HALF_MAP;
  if (player.x < -HALF_MAP) player.x = -HALF_MAP;
  if (player.z > HALF_MAP) player.z = HALF_MAP;
  if (player.z < -HALF_MAP) player.z = -HALF_MAP;
}

/** Friends tell each other when they meet: half of the news is passed on. */
void School::spreadRumors(Period period) {
  int heard[NPC_COUNT] = {0};
  for (int a = 0; a < NPC_COUNT; a++) {
    for (int b = 0; b < NPC_COUNT; b++) {
      if (areFriends(a, b) &&
          scheduledPlace(a, period) == scheduledPlace(b, period))
        heard[b] += news[a] / 2;
    }
  }
  for (int i = 0; i < NPC_COUNT; i++) {
    bool told = false;
    for (int j = 0; j < NPC_COUNT; j++)
      if (areFriends(i, j) &&
          scheduledPlace(i, period) == scheduledPlace(j, period))
        told = true;
    if (told) news[i] = 0;
    npcs[i].opinion = clampOpinion(npcs[i].opinion + heard[i]);
  }
}

void School::startPeriod(Period previous) {
  spreadRumors(previous);
  for (auto& npc : npcs) npc.talked = false;
  classStartedFor = 0.0F;
  searching = false;
  caught = false;
}

void School::update(float seconds) {
  clock += seconds * MINUTES_PER_SECOND;
  if (clock >= DAY_END) {
    clock = DAY_START;
    dayNumber++;
  }

  const Period now = period();
  if (now != lastPeriod) {
    startPeriod(lastPeriod);
    lastPeriod = now;
  }

  const bool inClassTime = now == MORNING_CLASS || now == AFTERNOON_CLASS;
  if (inClassTime) {
    classStartedFor += seconds;
    if (!caught && classStartedFor > CLASS_GRACE_SECONDS)
      searching = !playerIn(CLASSROOM);
  }

  for (int i = 0; i < NPC_COUNT; i++) {
    if (i == TEACHER && searching) {
      walk(npcs[i].pos, player, NPC_SPEED * 1.3F * seconds);
      if (distance(npcs[i].pos, player) < 1.5F) {
        npcs[i].opinion = clampOpinion(npcs[i].opinion - 10);
        caught = true;
        searching = false;
      }
    } else {
      walk(npcs[i].pos, spotFor(i, scheduledPlace(i, now)),
           NPC_SPEED * seconds);
    }
  }
}

int School::interact(bool kind) {
  int best = -1;
  float bestDistance = TALK_RANGE;
  for (int i = 0; i < NPC_COUNT; i++) {
    const float d = distance(npcs[i].pos, player);
    if (d <= bestDistance) {
      best = i;
      bestDistance = d;
    }
  }
  if (best < 0 || npcs[best].talked) return -1;

  const int change = kind ? 10 : -20;
  npcs[best].opinion = clampOpinion(npcs[best].opinion + change);
  npcs[best].talked = true;
  news[best] += change;
  return best;
}

}  // namespace Legacy
