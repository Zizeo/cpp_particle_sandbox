#pragma once
#include "FluidBehavior.hpp"

class AcidBehavior : public FluidBehavior {
public:
    void update(int x, int y, Sandbox& sandbox) override;
    uint32_t getColor() const override { return 0xFF2ECC71; }

protected:
    int getSpreadRate() const override { return 60; }
};
