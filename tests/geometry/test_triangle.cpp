#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>

#include "geometry/ray.h"
#include "geometry/triangle.h"
#include "test_helpers.h"

namespace
{
  Triangle triangleAtZ(double z)
  {
    return Triangle({Vector(-1, -1, z), Vector(1, -1, z), Vector(0, 1, z)},
                    Material(Colour(0, 1, 0)));
  }
}

TEST_CASE("a ray through the middle of a triangle hits it", "[triangle]")
{
  std::optional<Hit> hit = triangleAtZ(5).hit(Ray(Vector(0, 0, -1), Vector(0, 0, 1)));

  REQUIRE(hit.has_value());
  REQUIRE_THAT(hit->t, Catch::Matchers::WithinAbs(6, tolerance));
  requireVectorsEqual(hit->point, Vector(0, 0, 5));
  requireVectorsEqual(hit->normal, Vector(0, 0, -1));
  requireColoursEqual(hit->material.colour(), Colour(0, 1, 0));
}

TEST_CASE("a ray off the centre of a triangle hits it", "[triangle]")
{
  std::optional<Hit> hit = triangleAtZ(5).hit(Ray(Vector(0.5, -0.5, -1), Vector(0, 0, 1)));

  REQUIRE(hit.has_value());
  REQUIRE_THAT(hit->t, Catch::Matchers::WithinAbs(6, tolerance));
  requireVectorsEqual(hit->point, Vector(0.5, -0.5, 5));
}

TEST_CASE("the normal faces the ray that comes from the other side", "[triangle]")
{
  std::optional<Hit> hit = triangleAtZ(5).hit(Ray(Vector(0, 0, 11), Vector(0, 0, -1)));

  REQUIRE(hit.has_value());
  REQUIRE_THAT(hit->t, Catch::Matchers::WithinAbs(6, tolerance));
  requireVectorsEqual(hit->normal, Vector(0, 0, 1));
}

TEST_CASE("a ray beside a triangle misses it", "[triangle]")
{
  REQUIRE_FALSE(triangleAtZ(5).hit(Ray(Vector(3, 0, -1), Vector(0, 0, 1))).has_value());
}

TEST_CASE("a triangle behind the ray has no hit", "[triangle]")
{
  REQUIRE_FALSE(triangleAtZ(-5).hit(Ray(Vector(0, 0, -1), Vector(0, 0, 1))).has_value());
}

TEST_CASE("a ray parallel to a triangle misses it", "[triangle]")
{
  REQUIRE_FALSE(triangleAtZ(5).hit(Ray(Vector(-5, 0, 0), Vector(1, 0, 0))).has_value());
}

TEST_CASE("a ray past each edge of a triangle misses it", "[triangle]")
{
  const Triangle triangle = triangleAtZ(5);

  REQUIRE_FALSE(triangle.hit(Ray(Vector(-3, 0, -1), Vector(0, 0, 1))).has_value());
  REQUIRE_FALSE(triangle.hit(Ray(Vector(0, -3, -1), Vector(0, 0, 1))).has_value());
  REQUIRE_FALSE(triangle.hit(Ray(Vector(0.6, 0.6, -1), Vector(0, 0, 1))).has_value());
}