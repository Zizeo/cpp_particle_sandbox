#pragma once
#include "ParticleBehavior.hpp"

class WallBehavior : public ParticleBehavior {
public:
    void update(int x, int y, Sandbox& sandbox) override {}
    uint32_t getColor() const override { return 0xFF95A5A6; }
};
