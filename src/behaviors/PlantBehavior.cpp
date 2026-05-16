#include "PlantBehavior.hpp"
#include "../Sandbox.hpp"
#include <random>

void PlantBehavior::init(int x, int y, Sandbox &sandbox) {
  Particle &p = sandbox.getParticle(x, y);
  p.burnable = true;
  p.lifetime = 0;
  p.max_growth = 10;
  p.growth = 0;
}

void PlantBehavior::update(int x, int y, Sandbox &sandbox) {
  Particle &p = sandbox.getParticle(x, y);

  if (p.lifetime > 0) {
    p.lifetime--;
    if (rand() % 5 == 0)
      p.color = 0xFFCC5500;
    else
      p.color = 0xFF2ECC71;

    if (p.lifetime <= 0) {
      sandbox.setParticle(x, y, ParticleType::Fire);
      return;
    }
  } else {
    const int dirs[4][2] = {{0, -1}, {0, 1}, {-1, 0}, {1, 0}};
    for (int i = 0; i < 4; ++i) {
      int nx = x + dirs[i][0];
      int ny = y + dirs[i][1];
      if (sandbox.isInBounds(nx, ny)) {
        ParticleType adjType = sandbox.getParticleType(nx, ny);
        if (adjType == ParticleType::Fire || adjType == ParticleType::Lava) {
          if (rand() % 5 == 0) {
            p.lifetime = 30 + rand() % 50;
            break;
          }
        }
      }
    }
  }

  if (rand() % 100 == 0) {
    if (p.growth < p.max_growth) {
      int r = rand() % 100;
      int nx = x;
      int ny = y;
      bool isTwig = false;

      if (r < 85) {
        ny = y - 1;
        nx = x + (rand() % 3 - 1);
      } else if (r < 92) {
        nx = x - 1;
        isTwig = true;
      } else {
        nx = x + 1;
        isTwig = true;
      }

      if (sandbox.isInBounds(nx, ny) && sandbox.isEmpty(nx, ny)) {
        sandbox.setParticle(nx, ny, ParticleType::Plant);
        Particle &newP = sandbox.getParticle(nx, ny);
        
        if (isTwig) {
          newP.growth = p.growth + 1;
          if (newP.growth > newP.max_growth) newP.growth = newP.max_growth;
          p.growth++;
        } else {
          newP.growth = p.growth + 1;
          p.growth = p.max_growth;
        }
      } else {
        p.growth++;
      }
    }
  }
}
