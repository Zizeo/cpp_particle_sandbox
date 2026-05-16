#pragma once
#include "FluidBehavior.hpp"

class WaterBehavior : public FluidBehavior {
public:
    void handleTemperature(int x, int y, Sandbox& sandbox) override;
    uint32_t getColor() const override { return 0xFF3498DB; }
};
