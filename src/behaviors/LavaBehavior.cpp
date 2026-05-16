#include "LavaBehavior.hpp"
#include "../Sandbox.hpp"
#include <random>

void LavaBehavior::init(int x, int y, Sandbox& sandbox) {
    sandbox.getParticle(x, y).temperature = 1200; 
}

void LavaBehavior::update(int x, int y, Sandbox& sandbox) {
    Particle& p = sandbox.getParticle(x, y);
    
    
    if (p.temperature < 800) {
        float currentTemp = p.temperature;
        sandbox.setParticle(x, y, ParticleType::Stone);
        sandbox.getParticle(x, y).temperature = currentTemp;
        return;
    }

   
    if (rand() % 3 != 0) return;

    FluidBehavior::update(x, y, sandbox);
}

