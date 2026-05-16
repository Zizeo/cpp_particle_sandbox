#pragma once
#include "FallingSolidBehavior.hpp"

class GunPowderBehavior : public FallingSolidBehavior {
public:
    void init(int x, int y, Sandbox& sandbox) override;
    void update(int x, int y, Sandbox& sandbox) override;
    void handleTemperature(int x, int y, Sandbox& sandbox) override;
    uint32_t getColor() const override { return 0xFF95A5A6; }
};
