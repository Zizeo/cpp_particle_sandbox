#include "ParticleBehavior.hpp"
#include "../Sandbox.hpp"
#include <algorithm>

void ParticleBehavior::handleTemperature(int x, int y, Sandbox& sandbox) {
    Particle& p = sandbox.getParticle(x, y);
    
    if (rand() % 10 == 0) {
        if (p.temperature > 20) p.temperature--;
        else if (p.temperature < 20) p.temperature++;
    }
    const int dirs[4][2] = {{0, -1}, {0, 1}, {-1, 0}, {1, 0}};
    for (int i = 0; i < 4; ++i) {
        int nx = x + dirs[i][0];
        int ny = y + dirs[i][1];
        if (sandbox.isInBounds(nx, ny)) {
            Particle& neighbor = sandbox.getParticle(nx, ny);
            
            if (p.temperature > neighbor.temperature && rand() % 2 == 0) {
                int diff = p.temperature - neighbor.temperature;
                int transfer = std::max(1, diff / 16); 
                p.temperature -= transfer;
                neighbor.temperature += transfer;
            }
        }
    }
}
