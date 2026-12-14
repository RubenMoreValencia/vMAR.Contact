#include "vmar_contact/contact.h"

#include <float.h>
#include <math.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

static int finite_penalty(const vmar_contact_penalty_problem *p) {
    return isfinite(p->gap_m) && isfinite(p->normal_velocity_m_per_s) &&
        isfinite(p->tangential_velocity_m_per_s[0]) &&
        isfinite(p->tangential_velocity_m_per_s[1]) &&
        isfinite(p->normal_stiffness_n_per_m) &&
        isfinite(p->normal_damping_n_s_per_m) &&
        isfinite(p->friction_coefficient) &&
        isfinite(p->friction_speed_regularization_m_per_s) &&
        isfinite(p->gap_tolerance_m);
}

static int finite_impact(const vmar_contact_impact_problem *p) {
    return isfinite(p->gap_m) && isfinite(p->normal_velocity_m_per_s) &&
        isfinite(p->tangential_velocity_m_per_s[0]) &&
        isfinite(p->tangential_velocity_m_per_s[1]) &&
        isfinite(p->inverse_effective_mass_normal_per_kg) &&
        isfinite(p->inverse_effective_mass_tangent_per_kg) &&
        isfinite(p->restitution) && isfinite(p->friction_coefficient) &&
        isfinite(p->gap_tolerance_m);
}

static int overlap(const void *a, size_t as, const void *b, size_t bs) {
    uintptr_t aa = (uintptr_t)a;
    uintptr_t bb = (uintptr_t)b;
    if (as > UINTPTR_MAX - aa || bs > UINTPTR_MAX - bb) return 1;
    return aa < bb + bs && bb < aa + as;
}

static int finite_double(long double x) {
    return isfinite(x) && fabsl(x) <= (long double)DBL_MAX;
}

static int finite_vec3(const double x[3]) {
    return isfinite(x[0]) && isfinite(x[1]) && isfinite(x[2]);
}

static vmar_contact_status validate_pair(const void *input, size_t input_size,
                                         const void *output, size_t output_size) {
    if (input == NULL || output == NULL) return VMAR_CONTACT_ERR_ARGUMENT;
    if (overlap(input, input_size, output, output_size)) return VMAR_CONTACT_ERR_ALIAS;
    return VMAR_CONTACT_OK;
}

vmar_contact_status vmar_contact_sphere_sphere_geometry(
    const double center_a_m[3], double radius_a_m,
    const double center_b_m[3], double radius_b_m,
    vmar_contact_geometry *result) {
    if (center_a_m == NULL || center_b_m == NULL || result == NULL)
        return VMAR_CONTACT_ERR_ARGUMENT;
    if (overlap(center_a_m, 3 * sizeof(double), result, sizeof(*result)) ||
        overlap(center_b_m, 3 * sizeof(double), result, sizeof(*result)))
        return VMAR_CONTACT_ERR_ALIAS;
    double a[3], b[3];
    memcpy(a, center_a_m, sizeof a);
    memcpy(b, center_b_m, sizeof b);
    if (!finite_vec3(a) || !finite_vec3(b) || !isfinite(radius_a_m) || !isfinite(radius_b_m))
        return VMAR_CONTACT_ERR_NONFINITE;
    if (radius_a_m < 0.0 || radius_b_m < 0.0) return VMAR_CONTACT_ERR_ARGUMENT;

    long double dx = (long double)b[0] - a[0];
    long double dy = (long double)b[1] - a[1];
    long double dz = (long double)b[2] - a[2];
    long double distance = hypotl(hypotl(dx, dy), dz);
    if (distance == 0.0L) return VMAR_CONTACT_ERR_GEOMETRY;
    long double n[3] = {dx / distance, dy / distance, dz / distance};
    long double gap = distance - (long double)radius_a_m - radius_b_m;
    long double pa[3], pb[3];
    for (size_t i = 0; i < 3; ++i) {
        pa[i] = (long double)a[i] + (long double)radius_a_m * n[i];
        pb[i] = (long double)b[i] - (long double)radius_b_m * n[i];
        if (!finite_double(n[i]) || !finite_double(pa[i]) || !finite_double(pb[i]))
            return VMAR_CONTACT_ERR_RANGE;
    }
    if (!finite_double(gap)) return VMAR_CONTACT_ERR_RANGE;
    vmar_contact_geometry staged = {0};
    staged.gap_m = (double)gap;
    for (size_t i = 0; i < 3; ++i) {
        staged.normal[i] = (double)n[i];
        staged.point_a_m[i] = (double)pa[i];
        staged.point_b_m[i] = (double)pb[i];
    }
    *result = staged;
    return VMAR_CONTACT_OK;
}

vmar_contact_status vmar_contact_sphere_plane_geometry(
    const double sphere_center_m[3], double sphere_radius_m,
    const double plane_point_m[3], const double plane_normal[3],
    vmar_contact_geometry *result) {
    if (sphere_center_m == NULL || plane_point_m == NULL || plane_normal == NULL || result == NULL)
        return VMAR_CONTACT_ERR_ARGUMENT;
    if (overlap(sphere_center_m, 3 * sizeof(double), result, sizeof(*result)) ||
        overlap(plane_point_m, 3 * sizeof(double), result, sizeof(*result)) ||
        overlap(plane_normal, 3 * sizeof(double), result, sizeof(*result)))
        return VMAR_CONTACT_ERR_ALIAS;
    double center[3], point[3], normal[3];
    memcpy(center, sphere_center_m, sizeof center);
    memcpy(point, plane_point_m, sizeof point);
    memcpy(normal, plane_normal, sizeof normal);
    if (!finite_vec3(center) || !finite_vec3(point) || !finite_vec3(normal) ||
        !isfinite(sphere_radius_m)) return VMAR_CONTACT_ERR_NONFINITE;
    if (sphere_radius_m < 0.0) return VMAR_CONTACT_ERR_ARGUMENT;

    long double norm = hypotl(hypotl((long double)normal[0], normal[1]), normal[2]);
    if (norm == 0.0L) return VMAR_CONTACT_ERR_GEOMETRY;
    long double n[3] = {(long double)normal[0] / norm,
                        (long double)normal[1] / norm,
                        (long double)normal[2] / norm};
    long double relative[3] = {(long double)center[0] - point[0],
                               (long double)center[1] - point[1],
                               (long double)center[2] - point[2]};
    long double signed_distance = relative[0] * n[0] + relative[1] * n[1] + relative[2] * n[2];
    long double gap = signed_distance - sphere_radius_m;
    long double point_a[3], point_b[3];
    for (size_t i = 0; i < 3; ++i) {
        point_a[i] = (long double)center[i] - signed_distance * n[i];
        point_b[i] = (long double)center[i] - (long double)sphere_radius_m * n[i];
        if (!finite_double(n[i]) || !finite_double(point_a[i]) || !finite_double(point_b[i]))
            return VMAR_CONTACT_ERR_RANGE;
    }
    if (!finite_double(gap)) return VMAR_CONTACT_ERR_RANGE;
    vmar_contact_geometry staged = {0};
    staged.gap_m = (double)gap;
    for (size_t i = 0; i < 3; ++i) {
        staged.normal[i] = (double)n[i];
        staged.point_a_m[i] = (double)point_a[i];
        staged.point_b_m[i] = (double)point_b[i];
    }
    *result = staged;
    return VMAR_CONTACT_OK;
}

vmar_contact_status vmar_contact_penalty_evaluate(
    const vmar_contact_penalty_problem *problem,
    vmar_contact_penalty_result *result) {
    vmar_contact_status status = validate_pair(problem, sizeof(*problem), result, sizeof(*result));
    if (status != VMAR_CONTACT_OK) return status;

    vmar_contact_penalty_problem p;
    memcpy(&p, problem, sizeof p);
    if (!finite_penalty(&p)) return VMAR_CONTACT_ERR_NONFINITE;
    if (p.normal_stiffness_n_per_m < 0.0 || p.normal_damping_n_s_per_m < 0.0 ||
        p.friction_coefficient < 0.0 || p.friction_speed_regularization_m_per_s <= 0.0 ||
        p.gap_tolerance_m < 0.0) return VMAR_CONTACT_ERR_ARGUMENT;

    vmar_contact_penalty_result staged = {0};
    if (p.gap_m <= p.gap_tolerance_m) {
        long double penetration = p.gap_m < 0.0 ? -(long double)p.gap_m : 0.0L;
        long double normal = (long double)p.normal_stiffness_n_per_m * penetration -
            (long double)p.normal_damping_n_s_per_m * p.normal_velocity_m_per_s;
        if (normal < 0.0L) normal = 0.0L;
        long double energy = 0.5L * p.normal_stiffness_n_per_m * penetration * penetration;
        long double speed = hypotl((long double)p.tangential_velocity_m_per_s[0],
                                   (long double)p.tangential_velocity_m_per_s[1]);
        long double denominator = hypotl(speed, p.friction_speed_regularization_m_per_s);
        long double friction_limit = (long double)p.friction_coefficient * normal;
        long double ft0 = -friction_limit * p.tangential_velocity_m_per_s[0] / denominator;
        long double ft1 = -friction_limit * p.tangential_velocity_m_per_s[1] / denominator;
        long double dissipation = -(ft0 * p.tangential_velocity_m_per_s[0] +
                                    ft1 * p.tangential_velocity_m_per_s[1]);
        if (!finite_double(penetration) || !finite_double(normal) || !finite_double(energy) ||
            !finite_double(ft0) || !finite_double(ft1) || !finite_double(dissipation))
            return VMAR_CONTACT_ERR_RANGE;
        staged.contact_active = 1;
        staged.penetration_m = (double)penetration;
        staged.normal_force_n = (double)normal;
        staged.tangential_force_n[0] = (double)ft0;
        staged.tangential_force_n[1] = (double)ft1;
        staged.elastic_energy_j = (double)energy;
        staged.tangential_dissipation_w = (double)dissipation;
    }
    *result = staged;
    return VMAR_CONTACT_OK;
}

vmar_contact_status vmar_contact_impact_resolve(
    const vmar_contact_impact_problem *problem,
    vmar_contact_impact_result *result) {
    vmar_contact_status status = validate_pair(problem, sizeof(*problem), result, sizeof(*result));
    if (status != VMAR_CONTACT_OK) return status;

    vmar_contact_impact_problem p;
    memcpy(&p, problem, sizeof p);
    if (!finite_impact(&p)) return VMAR_CONTACT_ERR_NONFINITE;
    if (p.inverse_effective_mass_normal_per_kg <= 0.0 ||
        p.inverse_effective_mass_tangent_per_kg <= 0.0 || p.restitution < 0.0 ||
        p.restitution > 1.0 || p.friction_coefficient < 0.0 || p.gap_tolerance_m < 0.0)
        return VMAR_CONTACT_ERR_ARGUMENT;
    if (p.gap_m < -p.gap_tolerance_m) return VMAR_CONTACT_ERR_PENETRATION;

    vmar_contact_impact_result staged = {0};
    staged.post_normal_velocity_m_per_s = p.normal_velocity_m_per_s;
    staged.post_tangential_velocity_m_per_s[0] = p.tangential_velocity_m_per_s[0];
    staged.post_tangential_velocity_m_per_s[1] = p.tangential_velocity_m_per_s[1];
    long double initial_vn = p.normal_velocity_m_per_s;
    long double initial_vt0 = p.tangential_velocity_m_per_s[0];
    long double initial_vt1 = p.tangential_velocity_m_per_s[1];
    long double initial_energy = 0.5L * (initial_vn * initial_vn /
        p.inverse_effective_mass_normal_per_kg +
        (initial_vt0 * initial_vt0 + initial_vt1 * initial_vt1) /
        p.inverse_effective_mass_tangent_per_kg);
    if (!finite_double(initial_energy)) return VMAR_CONTACT_ERR_RANGE;
    staged.kinetic_energy_before_j = (double)initial_energy;
    staged.kinetic_energy_after_j = (double)initial_energy;

    if (p.gap_m <= p.gap_tolerance_m) {
        staged.contact_active = 1;
        if (p.normal_velocity_m_per_s < 0.0) {
            long double vn = p.normal_velocity_m_per_s;
            long double jn = -((1.0L + p.restitution) * vn) /
                p.inverse_effective_mass_normal_per_kg;
            long double wt = p.inverse_effective_mass_tangent_per_kg;
            long double vt0 = p.tangential_velocity_m_per_s[0];
            long double vt1 = p.tangential_velocity_m_per_s[1];
            long double speed = hypotl(vt0, vt1);
            long double limit = (long double)p.friction_coefficient * jn;
            long double jt0 = 0.0L, jt1 = 0.0L;
            if (speed > 0.0L && limit > 0.0L) {
                long double unconstrained = speed / wt;
                long double magnitude = unconstrained < limit ? unconstrained : limit;
                jt0 = -magnitude * vt0 / speed;
                jt1 = -magnitude * vt1 / speed;
            }
            long double post_vn = vn + p.inverse_effective_mass_normal_per_kg * jn;
            long double post_vt0 = vt0 + wt * jt0;
            long double post_vt1 = vt1 + wt * jt1;
            long double residual = post_vn + (long double)p.restitution * vn;
            long double jt_norm = hypotl(jt0, jt1);
            long double cone_excess = jt_norm - limit;
            if (cone_excess < 0.0L) cone_excess = 0.0L;
            long double energy_before = initial_energy;
            long double energy_after = 0.5L * (post_vn * post_vn / p.inverse_effective_mass_normal_per_kg +
                (post_vt0 * post_vt0 + post_vt1 * post_vt1) / wt);
            long double delta = energy_after - energy_before;
            if (!finite_double(jn) || !finite_double(jt0) || !finite_double(jt1) ||
                !finite_double(post_vn) || !finite_double(post_vt0) || !finite_double(post_vt1) ||
                !finite_double(residual) || !finite_double(cone_excess) ||
                !finite_double(energy_before) || !finite_double(energy_after) || !finite_double(delta))
                return VMAR_CONTACT_ERR_RANGE;
            staged.normal_impulse_kg_m_per_s = (double)jn;
            staged.tangential_impulse_kg_m_per_s[0] = (double)jt0;
            staged.tangential_impulse_kg_m_per_s[1] = (double)jt1;
            staged.post_normal_velocity_m_per_s = (double)post_vn;
            staged.post_tangential_velocity_m_per_s[0] = (double)post_vt0;
            staged.post_tangential_velocity_m_per_s[1] = (double)post_vt1;
            staged.normal_law_residual_m_per_s = (double)fabsl(residual);
            staged.friction_cone_excess_kg_m_per_s = (double)cone_excess;
            staged.kinetic_energy_before_j = (double)energy_before;
            staged.kinetic_energy_after_j = (double)energy_after;
            staged.kinetic_energy_change_j = (double)delta;
        } else {
            staged.normal_law_residual_m_per_s =
                (1.0 + p.restitution) * p.normal_velocity_m_per_s;
        }
    }
    *result = staged;
    return VMAR_CONTACT_OK;
}

const char *vmar_contact_status_string(vmar_contact_status status) {
    switch (status) {
        case VMAR_CONTACT_OK: return "success";
        case VMAR_CONTACT_ERR_ARGUMENT: return "invalid argument or physical parameter";
        case VMAR_CONTACT_ERR_NONFINITE: return "non-finite input";
        case VMAR_CONTACT_ERR_RANGE: return "result outside binary64 range";
        case VMAR_CONTACT_ERR_ALIAS: return "input and output overlap";
        case VMAR_CONTACT_ERR_PENETRATION: return "impact input exceeds penetration tolerance";
        case VMAR_CONTACT_ERR_GEOMETRY: return "contact geometry is degenerate";
        default: return "unknown contact status";
    }
}
