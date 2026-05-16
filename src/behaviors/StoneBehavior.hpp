#pragma once
#include "FallingSolidBehavior.hpp"

class StoneBehavior : public FallingSolidBehavior {
public:
    void handleTemperature(int x, int y, Sandbox& sandbox) override;
    uint32_t getColor() const override { return 0xFF95A5A6; }
};
