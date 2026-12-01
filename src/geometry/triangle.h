#pragma once

#include "geometry/hit.h"
#include "geometry/ray.h"
#include "geometry/shape.h"
#include "material/material.h"
#include "math/vector.h"

#include <optional>
#include <array>

class Triangle : public Shape
{
public:
  Triangle(const std::array<Vector, 3> &corners, const Material &material);

  [[nodiscard]] std::optional<Hit> hit(const Ray &ray) const override;

private:
  Vector _a;
  Vector _b;
  Vector _c;
  Material _material;
};