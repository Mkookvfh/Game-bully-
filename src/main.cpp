#include <tyra>
#include "game.hpp"

int main() {
  Tyra::Engine engine;
  Legacy::Game game(&engine);
  engine.run(&game);
  return 0;
}
