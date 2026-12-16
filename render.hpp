#pragma once
#include "circuit.hpp"

template <typename T>
class Design_Renderer{
public:
    virtual ~Design_Renderer() = default;
    virtual void render(T& scene, const Circuit& C) const = 0;
};
