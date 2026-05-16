#pragma once
#include "ParticleBehavior.hpp"

class MetalBehavior : public ParticleBehavior {
public:
    void update(int x, int y, Sandbox& sandbox) override {}
    void handleTemperature(int x, int y, Sandbox& sandbox) override;
    uint32_t getColor() const override { return 0xFF95A5A6; }
};
