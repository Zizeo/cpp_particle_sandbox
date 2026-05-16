#include "GunPowderBehavior.hpp"
#include "../Sandbox.hpp"
#include <random>

void GunPowderBehavior::init(int x, int y, Sandbox& sandbox) {
    Particle& p = sandbox.getParticle(x, y);
    p.burnable = true;
    p.lifetime = 0;
    p.temperature = 20;
}

void GunPowderBehavior::handleTemperature(int x, int y, Sandbox& sandbox) {
    Particle& p = sandbox.getParticle(x, y);
    
    // Gunpowder ignites at 150C
    if (p.lifetime == 0 && p.temperature >= 150) {
        if (rand() % 2 == 0) {
            p.lifetime = 5 + rand() % 10; // Burns very fast
        }
    }
    
    ParticleBehavior::handleTemperature(x, y, sandbox);
}

void GunPowderBehavior::update(int x, int y, Sandbox& sandbox) {
    Particle& p = sandbox.getParticle(x, y);

    
    if (p.lifetime > 0) {
        p.lifetime--;
        p.temperature = std::max(p.temperature, 800); 
        
        p.color = 0xFFFFFFCC; // Bright flash

        
        if (y > 0 && sandbox.isEmpty(x, y - 1)) {
            if (rand() % 2 == 0) sandbox.setParticle(x, y - 1, ParticleType::Fire);
            else if (rand() % 3 == 0) sandbox.setParticle(x, y - 1, ParticleType::Steam);
        }

        
        const int dirs[4][2] = {{0, -1}, {0, 1}, {-1, 0}, {1, 0}};
        for (int i = 0; i < 4; ++i) {
            int nx = x + dirs[i][0];
            int ny = y + dirs[i][1];
            if (sandbox.isInBounds(nx, ny)) {
                Particle& neighbor = sandbox.getParticle(nx, ny);
                if (neighbor.burnable && neighbor.lifetime == 0 && rand() % 2 == 0) {
                    neighbor.lifetime = 5 + rand() % 10;
                }
            }
        }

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
                    if (rand() % 2 == 0) {
                        p.lifetime = 5 + rand() % 10;
                        break;
                    }
                }
            }
        }
    }

   
    FallingSolidBehavior::update(x, y, sandbox);
}
