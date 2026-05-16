#pragma once
#include <cstdint>

enum class ParticleType : uint8_t {
  Empty = 0,
  Sand,
  Water,
  Wall,
  Acid,
  Fire,
  Steam,
  Oil,
  Lava,
  Plant,
  Metal,
  Stone,
  Wood,
  Ice,
  Gas,
  GunPowder
};

struct Particle {
  ParticleType type = ParticleType::Empty;
  uint32_t color = 0xFF000000; 
  bool hasUpdated = false;     // To prevent double updates in a single frame
  int lifetime = 0;
  int maxLifetime = 0;
  bool burnable = false;
  int temperature = 20; // In Celsius
  int velX = 0;         // Horizontal velocity for fluids
  int velY = 0;         // Vertical velocity 
  int growth = 0;
  int max_growth = 0;
};
