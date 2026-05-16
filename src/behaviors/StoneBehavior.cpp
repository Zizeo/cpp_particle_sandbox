#include "StoneBehavior.hpp"
#include "../Sandbox.hpp"
#include <random>

void StoneBehavior::handleTemperature(int x, int y, Sandbox &sandbox) {
  Particle &p = sandbox.getParticle(x, y);

 
  if (p.temperature >= 800) {
    int temp = p.temperature;
    sandbox.setParticle(x, y, ParticleType::Lava);
    sandbox.getParticle(x, y).temperature = temp; 
    return;
  }

  ParticleBehavior::handleTemperature(x, y, sandbox);
}
