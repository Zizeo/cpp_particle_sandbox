#pragma once
#include "ParticleBehavior.hpp"

class SteamBehavior : public ParticleBehavior {
public:
    void init(int x, int y, Sandbox& sandbox) override;
    void update(int x, int y, Sandbox& sandbox) override;
    void handleTemperature(int x, int y, Sandbox& sandbox) override;
    uint32_t getColor() const override { return 0xFFD3D3D3; }
};
