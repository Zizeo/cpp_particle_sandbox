#pragma once
#include "ParticleBehavior.hpp"

class WoodBehavior : public ParticleBehavior {
public:
    void init(int x, int y, Sandbox& sandbox) override;
    void update(int x, int y, Sandbox& sandbox) override;
    uint32_t getColor() const override { return 0xFF8B4513; }
};
