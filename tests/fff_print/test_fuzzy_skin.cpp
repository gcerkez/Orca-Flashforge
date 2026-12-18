#include <catch2/catch_all.hpp>

#include "libslic3r/FuzzySkinMeshQuery.hpp"
#include "libslic3r/TriangleMesh.hpp"
#include "libslic3r/Point.hpp"

#include <cmath>

using namespace Slic3r;

TEST_CASE("FuzzySkinMeshQuery: cube face normals match path perp", "[FuzzySkin]")
{
    FuzzySkinMeshQuery query(its_make_cube(20., 20., 20.));

    const Point  px = Point::new_scale(20.0, 10.0);
    const Vec3d  nx = query.displacement_dir(px, 10.0, Vec2d(1.0, 0.0));
    REQUIRE(nx.x() == Catch::Approx(1.0).margin(0.05));
    REQUIRE(std::abs(nx.y()) < 0.05);
    REQUIRE(std::abs(nx.z()) < 0.05);

    const Point  py = Point::new_scale(10.0, 20.0);
    const Vec3d  ny = query.displacement_dir(py, 10.0, Vec2d(0.0, 1.0));
    REQUIRE(std::abs(ny.x()) < 0.05);
    REQUIRE(ny.y() == Catch::Approx(1.0).margin(0.05));
}

TEST_CASE("FuzzySkinMeshQuery: sign follows path_perp", "[FuzzySkin]")
{
    FuzzySkinMeshQuery query(its_make_cube(20., 20., 20.));
    const Point p = Point::new_scale(20.0, 10.0);

    const Vec3d outward = query.displacement_dir(p, 10.0, Vec2d(1.0, 0.0));
    const Vec3d inward  = query.displacement_dir(p, 10.0, Vec2d(-1.0, 0.0));
    REQUIRE(outward.x() > 0.5);
    REQUIRE(inward.x() < -0.5);
}

TEST_CASE("FuzzySkinMeshQuery: distant query falls back to path perp", "[FuzzySkin]")
{
    FuzzySkinMeshQuery query(its_make_cube(20., 20., 20.));
    const Point far = Point::new_scale(100.0, 100.0);
    const Vec2d perp(0.0, 1.0);
    const Vec3d dir = query.displacement_dir(far, 10.0, perp);
    REQUIRE(std::abs(dir.x()) < 1e-9);
    REQUIRE(dir.y() == Catch::Approx(1.0));
    REQUIRE(std::abs(dir.z()) < 1e-9);
}

TEST_CASE("FuzzySkinMeshQuery: empty mesh falls back", "[FuzzySkin]")
{
    FuzzySkinMeshQuery query(indexed_triangle_set{});
    const Vec3d dir = query.displacement_dir(Point::new_scale(1.0, 0.0), 0.0, Vec2d(1.0, 0.0));
    REQUIRE(dir.x() == Catch::Approx(1.0));
    REQUIRE(std::abs(dir.y()) < 1e-9);
}

TEST_CASE("FuzzySkinMeshQuery: sphere query is roughly radial", "[FuzzySkin]")
{
    FuzzySkinMeshQuery query(its_make_sphere(25.0, 2. * PI / 24.));
    const Point p = Point::new_scale(25.0, 0.0);
    const Vec3d n = query.displacement_dir(p, 0.0, Vec2d(1.0, 0.0));
    REQUIRE(n.x() > 0.85);
    REQUIRE(std::abs(n.y()) < 0.25);
}
