#include "MetalBehavior.hpp"
#include "../Sandbox.hpp"
#include <random>

void MetalBehavior::handleTemperature(int x, int y, Sandbox& sandbox) {
    Particle& p = sandbox.getParticle(x, y);
    
    // Metal melts into Lava at 1500C
    if (p.temperature >= 1500) {
        int temp = p.temperature;
        sandbox.setParticle(x, y, ParticleType::Lava);
        sandbox.getParticle(x, y).temperature = temp;
        return;
    }
    
    ParticleBehavior::handleTemperature(x, y, sandbox);
}
