#pragma once

// School life simulation. No PS2 or Tyra code here, so it can be tested on PC.

namespace Legacy {

enum Place { CLASSROOM, CANTEEN, DORM, YARD, PLACE_COUNT };
enum Period { BREAKFAST, MORNING_CLASS, LUNCH, AFTERNOON_CLASS, FREE_TIME, NIGHT };

static const int NPC_COUNT = 5;
static const int TEACHER = 4;
static const int DAY_START = 7 * 60;
static const int DAY_END = 22 * 60;
/** 07:00-22:00 takes 10 real minutes. */
static const float MINUTES_PER_SECOND = (DAY_END - DAY_START) / 600.0F;
static const float TALK_RANGE = 3.0F;

struct Point {
  float x, z;
};

struct Npc {
  const char* name;
  Point pos;
  int opinion;  // -100..100, what this person thinks of the player
  bool talked;  // only one reaction per period
};

Point placeCenter(Place place);
Period periodAt(int minuteOfDay);
const char* periodName(Period period);
Place scheduledPlace(int npc, Period period);
bool areFriends(int a, int b);

class School {
 public:
  School();

  void update(float seconds);
  void movePlayer(float dx, float dz);
  /** Greet (kind) or tease the closest NPC. Returns its index or -1. */
  int interact(bool kind);

  int minuteOfDay() const { return static_cast<int>(clock); }
  int day() const { return dayNumber; }
  Period period() const { return periodAt(minuteOfDay()); }
  bool playerIn(Place place) const;
  /** True while the teacher is looking for a player who skips class. */
  bool teacherSearching() const { return searching; }

  Point player;
  Npc npcs[NPC_COUNT];

 private:
  void startPeriod(Period previous);
  void spreadRumors(Period period);

  float clock, classStartedFor;
  int dayNumber;
  bool searching, caught;
  int news[NPC_COUNT];  // opinion changes not yet passed on to friends
  Period lastPeriod;
};

}  // namespace Legacy
