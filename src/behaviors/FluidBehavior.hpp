#pragma once
#include "ParticleBehavior.hpp"

class FluidBehavior : public ParticleBehavior {
public:
    void update(int x, int y, Sandbox& sandbox) override;

protected:
    virtual int getFallRate() const { return 4; }
    virtual int getSpreadRate() const { return 5; }

    bool handleVerticalGravity(int x, int y, Sandbox& sandbox);
    bool handleDiagonalFall(int x, int y, Sandbox& sandbox);
    void handleHorizontalSpread(int x, int y, Sandbox& sandbox);

    static constexpr int HORIZONTAL_VELOCITY = 2;
};
