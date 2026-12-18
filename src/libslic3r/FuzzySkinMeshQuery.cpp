#include "FuzzySkinMeshQuery.hpp"

#include <cmath>

namespace Slic3r {

namespace {
constexpr double k_min_xy_norm     = 1e-6;
constexpr double k_max_query_dist  = 3.0; // mm; outer walls sit ~half a line-width inside the mesh
constexpr double k_max_query_dist_sq = k_max_query_dist * k_max_query_dist;
}

FuzzySkinMeshQuery::FuzzySkinMeshQuery(indexed_triangle_set its)
    : m_its(std::move(its))
{
    if (!m_its.indices.empty())
        m_aabb = std::make_unique<AABBMesh>(m_its, false);
}

Vec3d FuzzySkinMeshQuery::fallback_dir(const Vec2d &path_perp)
{
    const double n2 = path_perp.squaredNorm();
    if (n2 < 1e-20)
        return Vec3d::Zero();
    const Vec2d u = path_perp / std::sqrt(n2);
    return Vec3d(u.x(), u.y(), 0.0);
}

Vec3d FuzzySkinMeshQuery::displacement_dir(const Point &p, coordf_t slice_z, const Vec2d &path_perp) const
{
    const Vec3d fallback = fallback_dir(path_perp);
    if (empty() || !m_aabb)
        return fallback;

    const Vec3d query(unscale<double>(p.x()), unscale<double>(p.y()), double(slice_z));
    int         face_id = -1;
    Vec3d       closest = Vec3d::Zero();
    const double dist_sq = m_aabb->squared_distance(query, face_id, closest);
    if (face_id < 0 || !std::isfinite(dist_sq) || dist_sq > k_max_query_dist_sq)
        return fallback;

    Vec3d n = m_aabb->normal_by_face_id(face_id);
    if (!n.allFinite() || n.squaredNorm() < 1e-20)
        return fallback;
    n.normalize();

    const Vec2d nxy(n.x(), n.y());
    if (nxy.squaredNorm() < k_min_xy_norm * k_min_xy_norm)
        return fallback;

    if (nxy.dot(Vec2d(fallback.x(), fallback.y())) < 0.0)
        n = -n;
    return n;
}

} // namespace Slic3r
