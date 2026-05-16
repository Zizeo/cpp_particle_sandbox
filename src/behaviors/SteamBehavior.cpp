#include "SteamBehavior.hpp"
#include "../Sandbox.hpp"
#include <random>

void SteamBehavior::init(int x, int y, Sandbox& sandbox) {
    Particle& p = sandbox.getParticle(x, y);
    p.maxLifetime = 100 + rand() % 100;
    p.lifetime = p.maxLifetime;
    p.temperature = 120; 
}

void SteamBehavior::handleTemperature(int x, int y, Sandbox& sandbox) {
    Particle& p = sandbox.getParticle(x, y);
    
    if (p.temperature < 100) {
        p.lifetime -= (100 - p.temperature) / 10;
    }
    
    ParticleBehavior::handleTemperature(x, y, sandbox);
}

void SteamBehavior::update(int x, int y, Sandbox& sandbox) {
    Particle& p = sandbox.getParticle(x, y);


    p.lifetime--;
    if (p.lifetime <= 0) {
        if (rand() % 10 == 0) { 
            sandbox.setParticle(x, y, ParticleType::Water);
        } else {
            sandbox.destroyParticle(x, y);
        }
        return;
    }

    float ratio = (float)p.lifetime / p.maxLifetime;
    uint32_t alpha = (uint32_t)(ratio * 128); 
    p.color = (alpha << 24) | 0xD3D3D3;
    if (y > 0) {
        if (sandbox.isEmpty(x, y - 1)) {
            sandbox.moveParticle(x, y, x, y - 1);
        } else if (sandbox.isFluid(sandbox.getParticleType(x, y - 1))) {
            sandbox.swapParticles(x, y, x, y - 1);
        } else {
            bool upLeft = (x > 0 && sandbox.isEmpty(x - 1, y - 1));
            bool upRight = (x < sandbox.getWidth() - 1 && sandbox.isEmpty(x + 1, y - 1));
            if (upLeft && upRight) {
                if (rand() % 2 == 0) sandbox.moveParticle(x, y, x - 1, y - 1);
                else sandbox.moveParticle(x, y, x + 1, y - 1);
            } else if (upLeft) sandbox.moveParticle(x, y, x - 1, y - 1);
            else if (upRight) sandbox.moveParticle(x, y, x + 1, y - 1);
        }
    }
}
