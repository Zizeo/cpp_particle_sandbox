#include "OilBehavior.hpp"
#include "../Sandbox.hpp"
#include <random>

void OilBehavior::init(int x, int y, Sandbox& sandbox) {
    Particle& p = sandbox.getParticle(x, y);
    p.burnable = true;
    p.lifetime = 0;
    p.temperature = 20;
}

void OilBehavior::handleTemperature(int x, int y, Sandbox& sandbox) {
    Particle& p = sandbox.getParticle(x, y);
    
    
    if (p.lifetime == 0 && p.temperature >= 200) {
        if (rand() % 5 == 0) {
            p.lifetime = 100 + rand() % 200;
        }
    }
    
    ParticleBehavior::handleTemperature(x, y, sandbox);
}

void OilBehavior::update(int x, int y, Sandbox& sandbox) {
    Particle& p = sandbox.getParticle(x, y);

    
    if (p.lifetime > 0) {
        p.lifetime--;
        p.temperature = std::max(p.temperature, 500); 
        
        
        if (rand() % 3 == 0) p.color = 0xFFFF6600; 
        else p.color = 0xFF101010; 

        
        if (y > 0 && sandbox.isEmpty(x, y - 1) && rand() % 5 == 0) {
            sandbox.setParticle(x, y - 1, ParticleType::Fire);
        }

        
        const int dirs[4][2] = {{0, -1}, {0, 1}, {-1, 0}, {1, 0}};
        for (int i = 0; i < 4; ++i) {
            int nx = x + dirs[i][0];
            int ny = y + dirs[i][1];
            if (sandbox.isInBounds(nx, ny)) {
                Particle& neighbor = sandbox.getParticle(nx, ny);
                if (neighbor.burnable && neighbor.lifetime == 0 && rand() % 10 == 0) {
                    neighbor.lifetime = 100 + rand() % 200;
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
                    if (rand() % 5 == 0) {
                        p.lifetime = 100 + rand() % 200;
                        break;
                    }
                }
            }
        }
    }

    
    FluidBehavior::update(x, y, sandbox);
}
