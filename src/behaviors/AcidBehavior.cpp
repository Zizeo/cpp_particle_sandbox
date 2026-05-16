#include "AcidBehavior.hpp"
#include "../Sandbox.hpp"
#include <random>
#include <algorithm>

void AcidBehavior::update(int x, int y, Sandbox& sandbox) {

    const int dirs[4][2] = {{0, -1}, {0, 1}, {-1, 0}, {1, 0}};
    for (int i = 0; i < 4; ++i) {
        int nx = x + dirs[i][0];
        int ny = y + dirs[i][1];
        if (sandbox.isInBounds(nx, ny)) {
            ParticleType adjType = sandbox.getParticleType(nx, ny);
            if (adjType != ParticleType::Empty && adjType != ParticleType::Acid && adjType != ParticleType::Wall) {
                sandbox.destroyParticle(nx, ny);
                sandbox.destroyParticle(x, y);
                return;
            }
        }
    }


    FluidBehavior::update(x, y, sandbox);
}
