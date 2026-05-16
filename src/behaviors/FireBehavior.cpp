#include "FireBehavior.hpp"
#include "../Sandbox.hpp"
#include <random>

void FireBehavior::init(int x, int y, Sandbox& sandbox) {
    Particle& p = sandbox.getParticle(x, y);
    p.maxLifetime = 10 + rand() % 20;
    p.lifetime = p.maxLifetime;
    p.temperature = 1100; 
}

void FireBehavior::handleTemperature(int x, int y, Sandbox& sandbox) {
    Particle& p = sandbox.getParticle(x, y);
    
    if (p.temperature < 1000) p.temperature = 1000;
    
    ParticleBehavior::handleTemperature(x, y, sandbox);
}

void FireBehavior::update(int x, int y, Sandbox& sandbox) {
    Particle& p = sandbox.getParticle(x, y);
    p.lifetime--;
    if (p.lifetime <= 0) {
        sandbox.destroyParticle(x, y);
        return;
    }

    float lifeRatio = (float)p.lifetime / p.maxLifetime;
    if (lifeRatio > 0.7f) {
        p.color = 0xFFFFFF00; 
    } else if (lifeRatio > 0.3f) {
        p.color = 0xFFFFA500; 
    } else {
        p.color = 0xFFFF4444; 
    }

    int nextY = y - 1;
    int nextX = x + (rand() % 3 - 1); 

    if (nextY >= 0) {
        if (nextX >= 0 && nextX < sandbox.getWidth() && sandbox.isEmpty(nextX, nextY)) {
            sandbox.moveParticle(x, y, nextX, nextY);
        } else if (sandbox.isEmpty(x, nextY)) {
            sandbox.moveParticle(x, y, x, nextY);
        } else {
            int sideX = x + (rand() % 2 == 0 ? 1 : -1);
            if (sideX >= 0 && sideX < sandbox.getWidth() && sandbox.isEmpty(sideX, y)) {
                sandbox.moveParticle(x, y, sideX, y);
            }
        }
    } else {
        sandbox.destroyParticle(x, y);
    }
}
