#pragma once
#include "FluidBehavior.hpp"

class OilBehavior : public FluidBehavior {
public:
    void init(int x, int y, Sandbox& sandbox) override;
    void update(int x, int y, Sandbox& sandbox) override;
    void handleTemperature(int x, int y, Sandbox& sandbox) override;
    uint32_t getColor() const override { return 0xFF101010; }
};
