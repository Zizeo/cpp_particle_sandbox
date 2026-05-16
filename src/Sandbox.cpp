#include "Sandbox.hpp"
#include "behaviors/ParticleBehavior.hpp"
#include "behaviors/EmptyBehavior.hpp"
#include "behaviors/SandBehavior.hpp"
#include "behaviors/WaterBehavior.hpp"
#include "behaviors/WallBehavior.hpp"
#include "behaviors/AcidBehavior.hpp"
#include "behaviors/FireBehavior.hpp"
#include "behaviors/SteamBehavior.hpp"
#include "behaviors/OilBehavior.hpp"
#include "behaviors/LavaBehavior.hpp"
#include "behaviors/PlantBehavior.hpp"
#include "behaviors/MetalBehavior.hpp"
#include "behaviors/StoneBehavior.hpp"
#include "behaviors/WoodBehavior.hpp"
#include "behaviors/IceBehavior.hpp"
#include "behaviors/GasBehavior.hpp"
#include "behaviors/GunPowderBehavior.hpp"
#include <random>

void Sandbox::initializeBehaviors() {
    m_behaviors.resize(16); 
    m_behaviors[static_cast<int>(ParticleType::Empty)] = std::make_unique<EmptyBehavior>();
    m_behaviors[static_cast<int>(ParticleType::Sand)] = std::make_unique<SandBehavior>();
    m_behaviors[static_cast<int>(ParticleType::Water)] = std::make_unique<WaterBehavior>();
    m_behaviors[static_cast<int>(ParticleType::Wall)] = std::make_unique<WallBehavior>();
    m_behaviors[static_cast<int>(ParticleType::Acid)] = std::make_unique<AcidBehavior>();
    m_behaviors[static_cast<int>(ParticleType::Fire)] = std::make_unique<FireBehavior>();
    m_behaviors[static_cast<int>(ParticleType::Steam)] = std::make_unique<SteamBehavior>();
    m_behaviors[static_cast<int>(ParticleType::Oil)] = std::make_unique<OilBehavior>();
    m_behaviors[static_cast<int>(ParticleType::Lava)] = std::make_unique<LavaBehavior>();
    m_behaviors[static_cast<int>(ParticleType::Plant)] = std::make_unique<PlantBehavior>();
    m_behaviors[static_cast<int>(ParticleType::Metal)] = std::make_unique<MetalBehavior>();
    m_behaviors[static_cast<int>(ParticleType::Stone)] = std::make_unique<StoneBehavior>();
    m_behaviors[static_cast<int>(ParticleType::Wood)] = std::make_unique<WoodBehavior>();
    m_behaviors[static_cast<int>(ParticleType::Ice)] = std::make_unique<IceBehavior>();
    m_behaviors[static_cast<int>(ParticleType::Gas)] = std::make_unique<GasBehavior>();
    m_behaviors[static_cast<int>(ParticleType::GunPowder)] = std::make_unique<GunPowderBehavior>();
}

Sandbox::Sandbox(int width, int height) 
    : m_width(width), m_height(height), 
      m_grid(width * height), 
      m_colorData(width * height, 0xFF000000) {
    initializeBehaviors();
}

Sandbox::~Sandbox() = default;

int Sandbox::getIndex(int x, int y) const {
    return y * m_width + x;
}

const Particle& Sandbox::getParticle(int x, int y) const {
    return m_grid[getIndex(x, y)];
}

Particle& Sandbox::getParticle(int x, int y) {
    return m_grid[getIndex(x, y)];
}

ParticleType Sandbox::getParticleType(int x, int y) const {
    return m_grid[getIndex(x, y)].type;
}

uint32_t Sandbox::getColor(ParticleType type) const {
    return m_behaviors[static_cast<int>(type)]->getColor();
}

void Sandbox::setParticle(int x, int y, ParticleType type) {
    if (x < 0 || x >= m_width || y < 0 || y >= m_height) return;
    int idx = getIndex(x, y);
    if (m_grid[idx].type == ParticleType::Wall && type != ParticleType::Empty) return;
    
    m_grid[idx].type = type;
    m_grid[idx].hasUpdated = false;
    m_grid[idx].lifetime = 0;
    m_grid[idx].maxLifetime = 0;
    m_grid[idx].velX = 0;
    m_grid[idx].velY = 0;
    
    m_behaviors[static_cast<int>(type)]->init(x, y, *this);
    
    m_grid[idx].color = getColor(type);
    m_colorData[idx] = m_grid[idx].color;
}

void Sandbox::clear() {
    for (int i = 0; i < m_width * m_height; ++i) {
        m_grid[i].type = ParticleType::Empty;
        m_grid[i].color = 0xFF000000;
        m_colorData[i] = 0xFF000000;
    }
}

void Sandbox::moveParticle(int x1, int y1, int x2, int y2) {
    int idx1 = getIndex(x1, y1);
    int idx2 = getIndex(x2, y2);
    m_grid[idx2] = m_grid[idx1];
    m_grid[idx2].hasUpdated = true;
    m_grid[idx1].type = ParticleType::Empty;
    m_grid[idx1].color = 0xFF000000;
}

void Sandbox::update() {
    for (auto& p : m_grid) p.hasUpdated = false;

    for (int y = 0; y < m_height; ++y) {
        for (int x = 0; x < m_width; ++x) {
            Particle& p = m_grid[getIndex(x, y)];
            m_behaviors[static_cast<int>(p.type)]->handleTemperature(x, y, *this);
        }
    }

    bool leftToRight = (rand() % 2 == 0);
    for (int y = m_height - 1; y >= 0; --y) {
        if (leftToRight) {
            for (int x = 0; x < m_width; ++x)
                updateParticle(x, y);
        } else {
            for (int x = m_width - 1; x >= 0; --x)
                updateParticle(x, y);
        }
    }
    for (int i = 0; i < m_width * m_height; ++i) {
        m_colorData[i] = m_grid[i].color;
    }
}

void Sandbox::destroyParticle(int x, int y) {
    if (x < 0 || x >= m_width || y < 0 || y >= m_height) return;
    int idx = getIndex(x, y);
    m_grid[idx].type = ParticleType::Empty;
    m_grid[idx].color = 0xFF000000;
    m_colorData[idx] = 0xFF000000;
}

void Sandbox::updateParticle(int x, int y) {
    int idx = getIndex(x, y);
    Particle& p = m_grid[idx];
    if (p.type == ParticleType::Empty || p.type == ParticleType::Wall || p.hasUpdated) return;

    m_behaviors[static_cast<int>(p.type)]->update(x, y, *this);
}

bool Sandbox::isFluid(ParticleType type) const {
    return type == ParticleType::Water || type == ParticleType::Acid;
}

bool Sandbox::isEmpty(int x, int y) const {
    return m_grid[getIndex(x, y)].type == ParticleType::Empty;
}

bool Sandbox::isInBounds(int x, int y) const {
    return x >= 0 && x < m_width && y >= 0 && y < m_height;
}

void Sandbox::swapParticles(int x1, int y1, int x2, int y2) {
    int idx1 = getIndex(x1, y1);
    int idx2 = getIndex(x2, y2);
    std::swap(m_grid[idx1], m_grid[idx2]);
    m_grid[idx1].hasUpdated = true;
    m_grid[idx2].hasUpdated = true;
}
