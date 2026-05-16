#include "WaterBehavior.hpp"
#include "../Sandbox.hpp"
#include <random>

void WaterBehavior::handleTemperature(int x, int y, Sandbox& sandbox) {
    Particle& p = sandbox.getParticle(x, y);
    

    if (p.temperature >= 100) {
        if (rand() % 10 == 0) {
            sandbox.setParticle(x, y, ParticleType::Steam);
            return;
        }
    }

   
    if (p.temperature <= 0) {
        if (rand() % 50 == 0) {
            sandbox.setParticle(x, y, ParticleType::Ice);
            return;
        }
    }

   
    if (rand() % 100 == 0) {
        if (p.temperature > 20) p.temperature--;
        else if (p.temperature < 20) p.temperature++;
    }
}
