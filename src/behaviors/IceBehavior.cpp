#include "IceBehavior.hpp"
#include "../Sandbox.hpp"
#include <random>

void IceBehavior::init(int x, int y, Sandbox& sandbox) {
    Particle& p = sandbox.getParticle(x, y);
    p.temperature = -20; 
}

void IceBehavior::handleTemperature(int x, int y, Sandbox& sandbox) {
    Particle& p = sandbox.getParticle(x, y);
    
    if (p.temperature >= 0) {
        int temp = p.temperature;
        sandbox.setParticle(x, y, ParticleType::Water);
        sandbox.getParticle(x, y).temperature = temp;
        return;
    }
    
    ParticleBehavior::handleTemperature(x, y, sandbox);
}

void IceBehavior::update(int x, int y, Sandbox& sandbox) {
    
}
