#pragma once
#include <cstdint>

class Sandbox;

class ParticleBehavior {
public:
    virtual ~ParticleBehavior() = default;
    virtual void update(int x, int y, Sandbox& sandbox) = 0;
    virtual void init(int x, int y, Sandbox& sandbox) {}
    virtual void handleTemperature(int x, int y, Sandbox& sandbox);
    virtual uint32_t getColor() const = 0;
};
