#pragma once
#include "FallingSolidBehavior.hpp"

class SandBehavior : public FallingSolidBehavior {
public:
    uint32_t getColor() const override { return 0xFFECC878; }
};
