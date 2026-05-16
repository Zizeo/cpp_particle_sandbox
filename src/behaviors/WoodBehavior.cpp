#include "WoodBehavior.hpp"
#include "../Sandbox.hpp"
#include <random>

void WoodBehavior::init(int x, int y, Sandbox& sandbox) {
    Particle& p = sandbox.getParticle(x, y);
    p.burnable = true;
    p.lifetime = 0;
}

void WoodBehavior::update(int x, int y, Sandbox& sandbox) {
    Particle& p = sandbox.getParticle(x, y);

   
    if (p.lifetime > 0) {
        p.lifetime--;
        
        
        if (rand() % 5 == 0) {
            p.color = 0xFFCC5500; 
        } else {
            p.color = 0xFF8B4513; 
        }

        
        if (y > 0 && sandbox.isEmpty(x, y - 1) && rand() % 10 == 0) {
            sandbox.setParticle(x, y - 1, ParticleType::Steam);
        }

        
        const int dirs[4][2] = {{0, -1}, {0, 1}, {-1, 0}, {1, 0}};
        for (int i = 0; i < 4; ++i) {
            int nx = x + dirs[i][0];
            int ny = y + dirs[i][1];
            if (sandbox.isInBounds(nx, ny)) {
                Particle& neighbor = sandbox.getParticle(nx, ny);
                if (neighbor.burnable && neighbor.lifetime == 0 && rand() % 20 == 0) {
                    neighbor.lifetime = 50 + rand() % 100;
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
                    if (rand() % 10 == 0) {
                        p.lifetime = 50 + rand() % 100;
                        break;
                    }
                }
            }
        }
    }
    

}
