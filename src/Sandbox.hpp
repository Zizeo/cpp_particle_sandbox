#pragma once
#include <vector>
#include <cstdint>
#include <memory>
#include "Particle.hpp"

class ParticleBehavior;
class EmptyBehavior;
class SandBehavior;
class WaterBehavior;
class WallBehavior;
class AcidBehavior;
class FireBehavior;
class SteamBehavior;
class OilBehavior;
class LavaBehavior;
class PlantBehavior;
class MetalBehavior;
class StoneBehavior;
class WoodBehavior;
class IceBehavior;
class GasBehavior;
class GunPowderBehavior;

class Sandbox {
public:
    Sandbox(int width, int height);
    ~Sandbox();

    void update();
    void setParticle(int x, int y, ParticleType type);
    void clear();

    int getWidth() const { return m_width; }
    int getHeight() const { return m_height; }
    const uint32_t* getData() const { return m_colorData.data(); }

    const Particle& getParticle(int x, int y) const;
    Particle& getParticle(int x, int y);
    ParticleType getParticleType(int x, int y) const;

    bool isFluid(ParticleType type) const;
    bool isEmpty(int x, int y) const;
    bool isInBounds(int x, int y) const;

    void moveParticle(int x1, int y1, int x2, int y2);
    void swapParticles(int x1, int y1, int x2, int y2);
    void destroyParticle(int x, int y);

private:
    int m_width;
    int m_height;
    std::vector<Particle> m_grid;
    std::vector<uint32_t> m_colorData;

    std::vector<std::unique_ptr<ParticleBehavior>> m_behaviors;

    void initializeBehaviors();
    int getIndex(int x, int y) const;
    void updateParticle(int x, int y);
    uint32_t getColor(ParticleType type) const;
};
