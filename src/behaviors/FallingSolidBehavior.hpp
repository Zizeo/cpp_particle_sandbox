#pragma once
#include "ParticleBehavior.hpp"

class FallingSolidBehavior : public ParticleBehavior {
public:
    void update(int x, int y, Sandbox& sandbox) override;

protected:
    virtual bool handleVerticalFall(int x, int y, Sandbox& sandbox);
    virtual bool handleDiagonalFall(int x, int y, Sandbox& sandbox);
};
