#include "GasBehavior.hpp"
#include "../Sandbox.hpp"
#include <random>

void GasBehavior::init(int x, int y, Sandbox& sandbox) {
    Particle& p = sandbox.getParticle(x, y);
    p.maxLifetime = 300 + rand() % 500;
    p.lifetime = p.maxLifetime;
    p.temperature = 20;
}

void GasBehavior::handleTemperature(int x, int y, Sandbox& sandbox) {
    ParticleBehavior::handleTemperature(x, y, sandbox);
}

void GasBehavior::update(int x, int y, Sandbox& sandbox) {
    Particle& p = sandbox.getParticle(x, y);

    // 1. Life Management
    p.lifetime--;
    if (p.lifetime <= 0) {
        sandbox.destroyParticle(x, y);
        return;
    }

    p.color = (100 << 24) | 0xD3D3D3;

    int dx = (rand() % 3) - 1; 
    int dy = (rand() % 4) - 2; 
    
    if (dy > 0 && rand() % 2 == 0) dy = 0; 

    int nx = x + dx;
    int ny = y + dy;

    if (sandbox.isInBounds(nx, ny)) {
        if (sandbox.isEmpty(nx, ny)) {
            sandbox.moveParticle(x, y, nx, ny);
        } else if (sandbox.isFluid(sandbox.getParticleType(nx, ny))) {
            sandbox.swapParticles(x, y, nx, ny);
        }
    }
}
