#include "geometry/triangle.h"

#include <cmath>

Triangle::Triangle(const std::array<Vector, 3> &corners, const Material &material)
    : _a(corners[0]), _b(corners[1]), _c(corners[2]), _material(material)
{
}

std::optional<Hit> Triangle::hit(const Ray &ray) const
{
  const Vector edge1 = _b - _a;
  const Vector edge2 = _c - _a;
  const Vector h = ray.direction().cross(edge2);
  const double a = edge1.dot(h);
  if (std::abs(a) < 1e-9)
    return std::nullopt;

  const double f = 1.0 / a;
  const Vector s = ray.origin() - _a;
  const double u = f * s.dot(h);
  if (u < 0.0 || u > 1.0)
    return std::nullopt;

  const Vector q = s.cross(edge1);
  const double v = f * ray.direction().dot(q);
  if (v < 0.0 || u + v > 1.0)
    return std::nullopt;

  const double t = f * edge2.dot(q);
  if (t <= 0.0)
    return std::nullopt;

  Vector normal = edge1.cross(edge2).normalised();
  if (normal.dot(ray.direction()) > 0.0)
    normal = -1.0 * normal;
  return Hit{t, ray.at(t), normal, _material};
}