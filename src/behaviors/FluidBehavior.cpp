#include "FluidBehavior.hpp"
#include "../Sandbox.hpp"
#include <random>

void FluidBehavior::update(int x, int y, Sandbox& sandbox) {
    if (handleVerticalGravity(x, y, sandbox)) return;
    if (handleDiagonalFall(x, y, sandbox)) return;
    handleHorizontalSpread(x, y, sandbox);
}

bool FluidBehavior::handleVerticalGravity(int x, int y, Sandbox& sandbox) {
    Particle& p = sandbox.getParticle(x, y);
    int fallRate = getFallRate();
    int bestY = y;
    for (int i = 1; i <= fallRate; ++i) {
        if (sandbox.isInBounds(x, y + i) && sandbox.isEmpty(x, y + i)) {
            bestY = y + i;
        } else break;
    }

    if (bestY > y) {
        p.velX = 0;
        sandbox.moveParticle(x, y, x, bestY);
        return true;
    }
    return false;
}

bool FluidBehavior::handleDiagonalFall(int x, int y, Sandbox& sandbox) {
    Particle& p = sandbox.getParticle(x, y);
    if (y + 1 >= sandbox.getHeight()) return false;

    bool downLeft  = (x > 0 && sandbox.isEmpty(x - 1, y + 1));
    bool downRight = (x < sandbox.getWidth() - 1 && sandbox.isEmpty(x + 1, y + 1));
    
    if (downLeft && downRight) {
        int dir = (rand() % 2 == 0) ? -1 : 1;
        p.velX = dir * HORIZONTAL_VELOCITY;
        sandbox.moveParticle(x, y, x + dir, y + 1);
        return true;
    } else if (downLeft) {
        p.velX = -HORIZONTAL_VELOCITY;
        sandbox.moveParticle(x, y, x - 1, y + 1);
        return true;
    } else if (downRight) {
        p.velX = HORIZONTAL_VELOCITY;
        sandbox.moveParticle(x, y, x + 1, y + 1);
        return true;
    }
    return false;
}

void FluidBehavior::handleHorizontalSpread(int x, int y, Sandbox& sandbox) {
    Particle& p = sandbox.getParticle(x, y);
    if (p.velX == 0) {
        bool canLeft = (x > 0 && sandbox.isEmpty(x - 1, y));
        bool canRight = (x < sandbox.getWidth() - 1 && sandbox.isEmpty(x + 1, y));
        if (canLeft && canRight) p.velX = (rand() % 2 == 0) ? HORIZONTAL_VELOCITY : -HORIZONTAL_VELOCITY;
        else if (canLeft) p.velX = -HORIZONTAL_VELOCITY;
        else if (canRight) p.velX = HORIZONTAL_VELOCITY;
    }

    if (p.velX != 0) {
        int dir = (p.velX > 0) ? 1 : -1;
        int reached = 0;
        int spreadRate = getSpreadRate();
        for (int i = 1; i <= spreadRate; ++i) {
            if (sandbox.isInBounds(x + dir * i, y) && sandbox.isEmpty(x + dir * i, y)) reached = i;
            else break;
        }
        if (reached > 0) sandbox.moveParticle(x, y, x + dir * reached, y);
        else p.velX = 0;
    }
}
