#ifndef slic3r_FuzzySkinMeshQuery_hpp_
#define slic3r_FuzzySkinMeshQuery_hpp_

#include "AABBMesh.hpp"
#include "Point.hpp"
#include "TriangleMesh.hpp"

#include <memory>

namespace Slic3r {

// Closest-point + surface-normal lookup for fuzzy-skin displacement.
// Built once per PrintObject (transformed into the same frame as slice XY / slice_z)
// and queried from the parallel perimeter pass.
class FuzzySkinMeshQuery
{
public:
    explicit FuzzySkinMeshQuery(indexed_triangle_set its);
    FuzzySkinMeshQuery(const FuzzySkinMeshQuery &) = delete;
    FuzzySkinMeshQuery &operator=(const FuzzySkinMeshQuery &) = delete;

    bool empty() const { return m_its.indices.empty(); }

    // Unit 3D mesh normal at the closest surface point to (p, slice_z).
    // Sign is flipped to agree with path_perp (classic outward/inward).
    // Falls back to path_perp as a horizontal vector if the query is unusable.
    Vec3d displacement_dir(const Point &p, coordf_t slice_z, const Vec2d &path_perp) const;

private:
    static Vec3d fallback_dir(const Vec2d &path_perp);

    indexed_triangle_set     m_its;
    std::unique_ptr<AABBMesh> m_aabb;
};

} // namespace Slic3r

#endif
