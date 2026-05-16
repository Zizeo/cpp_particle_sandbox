#include "FallingSolidBehavior.hpp"
#include "../Sandbox.hpp"
#include <random>

void FallingSolidBehavior::update(int x, int y, Sandbox& sandbox) {
    if (handleVerticalFall(x, y, sandbox)) return;
    handleDiagonalFall(x, y, sandbox);
}

bool FallingSolidBehavior::handleVerticalFall(int x, int y, Sandbox& sandbox) {
    if (y + 1 >= sandbox.getHeight()) return false;

    if (sandbox.isEmpty(x, y + 1)) {
        sandbox.moveParticle(x, y, x, y + 1);
        return true;
    } else if (sandbox.isFluid(sandbox.getParticleType(x, y + 1))) {
        sandbox.swapParticles(x, y, x, y + 1);
        return true;
    }
    return false;
}

bool FallingSolidBehavior::handleDiagonalFall(int x, int y, Sandbox& sandbox) {
    if (y + 1 >= sandbox.getHeight()) return false;

    bool left = (x > 0 && sandbox.isEmpty(x - 1, y + 1));
    bool right = (x < sandbox.getWidth() - 1 && sandbox.isEmpty(x + 1, y + 1));
    
    if (left && right) {
        if (rand() % 2 == 0) sandbox.moveParticle(x, y, x - 1, y + 1);
        else sandbox.moveParticle(x, y, x + 1, y + 1);
        return true;
    } else if (left) {
        sandbox.moveParticle(x, y, x - 1, y + 1);
        return true;
    } else if (right) {
        sandbox.moveParticle(x, y, x + 1, y + 1);
        return true;
    }
    return false;
}
