#pragma once
#include "ParticleBehavior.hpp"

class EmptyBehavior : public ParticleBehavior {
public:
    void update(int x, int y, Sandbox& sandbox) override {}
    void handleTemperature(int x, int y, Sandbox& sandbox) override;
    uint32_t getColor() const override { return 0xFF000000; }
};
