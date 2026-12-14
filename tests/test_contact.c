#include "vmar_contact/contact.h"

#include <math.h>
#include <stdio.h>
#include <string.h>

static int checks = 0;
static int failures = 0;
#define CHECK(expr, label) do { \
    ++checks; \
    if (!(expr)) { \
        ++failures; \
        fprintf(stderr, "FAIL: %s (line %d)\n", label, __LINE__); \
    } \
} while (0)
#define NEAR(a, b, tol) (fabs((a) - (b)) <= (tol))

static vmar_contact_penalty_problem penalty_base(void) {
    return (vmar_contact_penalty_problem){
        .gap_m = -0.01,
        .normal_velocity_m_per_s = -0.2,
        .tangential_velocity_m_per_s = {1.0, 0.0},
        .normal_stiffness_n_per_m = 1000.0,
        .normal_damping_n_s_per_m = 10.0,
        .friction_coefficient = 0.5,
        .friction_speed_regularization_m_per_s = 0.1,
        .gap_tolerance_m = 1e-9
    };
}

static vmar_contact_impact_problem impact_base(void) {
    return (vmar_contact_impact_problem){
        .gap_m = 0.0,
        .normal_velocity_m_per_s = -2.0,
        .tangential_velocity_m_per_s = {1.0, 0.5},
        .inverse_effective_mass_normal_per_kg = 0.5,
        .inverse_effective_mass_tangent_per_kg = 1.0,
        .restitution = 0.5,
        .friction_coefficient = 0.4,
        .gap_tolerance_m = 1e-9
    };
}

int main(void) {
    const double center_a[3] = {0.0, 0.0, 0.0};
    const double center_b[3] = {1.5, 0.0, 0.0};
    vmar_contact_geometry geometry = {0};
    CHECK(vmar_contact_sphere_sphere_geometry(center_a, 0.5, center_b, 0.5, &geometry) ==
          VMAR_CONTACT_OK, "sphere-sphere geometry status");
    CHECK(NEAR(geometry.gap_m, 0.5, 1e-15), "sphere-sphere signed gap");
    CHECK(geometry.normal[0] == 1.0 && geometry.normal[1] == 0.0 &&
          geometry.normal[2] == 0.0, "sphere-sphere normal");
    CHECK(NEAR(geometry.point_a_m[0], 0.5, 1e-15) &&
          NEAR(geometry.point_b_m[0], 1.0, 1e-15), "sphere-sphere surface points");

    const double plane_point[3] = {0.0, 0.0, 0.0};
    const double plane_normal[3] = {0.0, 0.0, 2.0};
    const double sphere_center[3] = {0.0, 0.0, 0.4};
    CHECK(vmar_contact_sphere_plane_geometry(sphere_center, 0.5, plane_point,
          plane_normal, &geometry) == VMAR_CONTACT_OK, "sphere-plane geometry status");
    CHECK(NEAR(geometry.gap_m, -0.1, 1e-15), "sphere-plane signed gap");
    CHECK(geometry.normal[2] == 1.0 && geometry.point_a_m[2] == 0.0 &&
          NEAR(geometry.point_b_m[2], -0.1, 1e-15), "sphere-plane normalized frame and points");

    geometry.gap_m = 42.0;
    CHECK(vmar_contact_sphere_sphere_geometry(center_a, 0.5, center_a, 0.5, &geometry) ==
          VMAR_CONTACT_ERR_GEOMETRY, "coincident spheres rejected");
    CHECK(geometry.gap_m == 42.0, "degenerate geometry rejection is atomic");
    const double zero_normal[3] = {0.0, 0.0, 0.0};
    CHECK(vmar_contact_sphere_plane_geometry(sphere_center, 0.5, plane_point,
          zero_normal, &geometry) == VMAR_CONTACT_ERR_GEOMETRY, "zero plane normal rejected");
    CHECK(geometry.gap_m == 42.0, "zero-normal rejection is atomic");
    CHECK(vmar_contact_sphere_sphere_geometry(center_a, -1.0, center_b, 0.5, &geometry) ==
          VMAR_CONTACT_ERR_ARGUMENT, "negative sphere radius rejected");
    double nonfinite_center[3] = {NAN, 0.0, 0.0};
    CHECK(vmar_contact_sphere_sphere_geometry(nonfinite_center, 0.5, center_b, 0.5, &geometry) ==
          VMAR_CONTACT_ERR_NONFINITE, "non-finite geometry input rejected");
    CHECK(geometry.gap_m == 42.0, "non-finite geometry rejection is atomic");
    union {
        double center[3];
        vmar_contact_geometry geometry;
    } geometry_alias;
    geometry_alias.center[0] = 0.0;
    geometry_alias.center[1] = 0.0;
    geometry_alias.center[2] = 0.0;
    CHECK(vmar_contact_sphere_sphere_geometry(geometry_alias.center, 0.5, center_b, 0.5,
          &geometry_alias.geometry) == VMAR_CONTACT_ERR_ALIAS,
          "geometry input and output overlap rejected");

    vmar_contact_penalty_problem pp = penalty_base();
    vmar_contact_penalty_result pr = {0};
    CHECK(vmar_contact_penalty_evaluate(&pp, &pr) == VMAR_CONTACT_OK, "penalty analytic case status");
    CHECK(pr.contact_active == 1, "penalty contact active");
    CHECK(NEAR(pr.penetration_m, 0.01, 1e-15), "penalty penetration");
    CHECK(NEAR(pr.normal_force_n, 12.0, 1e-14), "Kelvin-Voigt normal force");
    CHECK(NEAR(pr.tangential_force_n[0], -0.5 * 12.0 / sqrt(1.01), 1e-14), "regularized Coulomb force");
    CHECK(pr.tangential_force_n[1] == 0.0, "zero second tangential force");
    CHECK(NEAR(pr.elastic_energy_j, 0.05, 1e-15), "elastic energy");
    CHECK(pr.tangential_dissipation_w >= 0.0, "nonnegative tangential dissipation");

    pp.gap_m = 0.1;
    memset(&pr, 0x5a, sizeof pr);
    CHECK(vmar_contact_penalty_evaluate(&pp, &pr) == VMAR_CONTACT_OK, "separated penalty status");
    CHECK(pr.contact_active == 0 && pr.normal_force_n == 0.0 && pr.tangential_force_n[0] == 0.0,
          "separated penalty has zero force");

    pp = penalty_base();
    pp.normal_velocity_m_per_s = 10.0;
    CHECK(vmar_contact_penalty_evaluate(&pp, &pr) == VMAR_CONTACT_OK, "separating penalty status");
    CHECK(pr.normal_force_n == 0.0 && pr.tangential_force_n[0] == 0.0,
          "damping does not create tensile force");

    pp = penalty_base();
    pp.friction_speed_regularization_m_per_s = 0.0;
    pr.normal_force_n = 123.0;
    CHECK(vmar_contact_penalty_evaluate(&pp, &pr) == VMAR_CONTACT_ERR_ARGUMENT,
          "invalid friction regularization rejected");
    CHECK(pr.normal_force_n == 123.0, "penalty error preserves output");

    pp = penalty_base();
    pp.gap_m = NAN;
    CHECK(vmar_contact_penalty_evaluate(&pp, &pr) == VMAR_CONTACT_ERR_NONFINITE,
          "non-finite penalty input rejected");
    CHECK(pr.normal_force_n == 123.0, "non-finite rejection is atomic");

    pp = penalty_base();
    pp.normal_stiffness_n_per_m = 1e308;
    pp.gap_m = -2.0;
    CHECK(vmar_contact_penalty_evaluate(&pp, &pr) == VMAR_CONTACT_ERR_RANGE,
          "unrepresentable penalty result rejected");
    CHECK(pr.normal_force_n == 123.0, "range rejection is atomic");

    vmar_contact_impact_problem ip = impact_base();
    vmar_contact_impact_result ir = {0};
    CHECK(vmar_contact_impact_resolve(&ip, &ir) == VMAR_CONTACT_OK, "sticking impact status");
    CHECK(ir.contact_active == 1, "impact contact active");
    CHECK(NEAR(ir.normal_impulse_kg_m_per_s, 6.0, 1e-14), "normal impulse with restitution");
    CHECK(NEAR(ir.tangential_impulse_kg_m_per_s[0], -1.0, 1e-14) &&
          NEAR(ir.tangential_impulse_kg_m_per_s[1], -0.5, 1e-14), "sticking tangential impulse");
    CHECK(NEAR(ir.post_normal_velocity_m_per_s, 1.0, 1e-14), "post-impact normal velocity");
    CHECK(ir.post_tangential_velocity_m_per_s[0] == 0.0 &&
          ir.post_tangential_velocity_m_per_s[1] == 0.0, "sticking removes tangent velocity");
    CHECK(ir.normal_law_residual_m_per_s <= 1e-14, "normal complementarity residual");
    CHECK(ir.friction_cone_excess_kg_m_per_s == 0.0, "impulse lies inside friction cone");
    CHECK(NEAR(ir.kinetic_energy_before_j, 4.625, 1e-14) &&
          NEAR(ir.kinetic_energy_after_j, 1.0, 1e-14), "impact energy balance");
    CHECK(ir.kinetic_energy_change_j <= 0.0, "impact does not add kinetic energy");

    ip = impact_base();
    ip.tangential_velocity_m_per_s[0] = 10.0;
    ip.tangential_velocity_m_per_s[1] = 0.0;
    ip.friction_coefficient = 0.25;
    CHECK(vmar_contact_impact_resolve(&ip, &ir) == VMAR_CONTACT_OK, "sliding impact status");
    CHECK(NEAR(ir.normal_impulse_kg_m_per_s, 6.0, 1e-14), "sliding normal impulse");
    CHECK(NEAR(ir.tangential_impulse_kg_m_per_s[0], -1.5, 1e-14), "Coulomb disk limit");
    CHECK(NEAR(ir.post_tangential_velocity_m_per_s[0], 8.5, 1e-14), "sliding post velocity");

    ip = impact_base();
    ip.gap_m = 0.2;
    CHECK(vmar_contact_impact_resolve(&ip, &ir) == VMAR_CONTACT_OK, "separated impact status");
    CHECK(ir.contact_active == 0 && ir.normal_impulse_kg_m_per_s == 0.0,
          "separated impact has no impulse");
    CHECK(NEAR(ir.kinetic_energy_before_j, 4.625, 1e-14) &&
          ir.kinetic_energy_after_j == ir.kinetic_energy_before_j,
          "separated impact preserves kinetic energy");

    ip = impact_base();
    ip.normal_velocity_m_per_s = 1.0;
    CHECK(vmar_contact_impact_resolve(&ip, &ir) == VMAR_CONTACT_OK, "separating impact status");
    CHECK(ir.normal_impulse_kg_m_per_s == 0.0, "separating contact has no normal impulse");
    CHECK(ir.kinetic_energy_after_j == ir.kinetic_energy_before_j,
          "separating contact preserves kinetic energy");

    ip = impact_base();
    ip.friction_coefficient = 0.0;
    CHECK(vmar_contact_impact_resolve(&ip, &ir) == VMAR_CONTACT_OK, "frictionless impact status");
    CHECK(ir.tangential_impulse_kg_m_per_s[0] == 0.0 &&
          ir.tangential_impulse_kg_m_per_s[1] == 0.0, "frictionless tangent impulse");

    ip = impact_base();
    ip.gap_m = -1e-3;
    ir.normal_impulse_kg_m_per_s = 77.0;
    CHECK(vmar_contact_impact_resolve(&ip, &ir) == VMAR_CONTACT_ERR_PENETRATION,
          "penetration correction is not implicit");
    CHECK(ir.normal_impulse_kg_m_per_s == 77.0, "penetration rejection is atomic");

    ip = impact_base();
    ip.restitution = 1.1;
    CHECK(vmar_contact_impact_resolve(&ip, &ir) == VMAR_CONTACT_ERR_ARGUMENT,
          "restitution outside unit interval rejected");
    CHECK(ir.normal_impulse_kg_m_per_s == 77.0, "invalid impact parameter is atomic");

    ip = impact_base();
    ip.tangential_velocity_m_per_s[0] = INFINITY;
    CHECK(vmar_contact_impact_resolve(&ip, &ir) == VMAR_CONTACT_ERR_NONFINITE,
          "non-finite impact input rejected");
    CHECK(ir.normal_impulse_kg_m_per_s == 77.0, "non-finite rejection is atomic");

    ip = impact_base();
    ip.inverse_effective_mass_normal_per_kg = 0.0;
    CHECK(vmar_contact_impact_resolve(&ip, &ir) == VMAR_CONTACT_ERR_ARGUMENT,
          "nonpositive effective inverse mass rejected");

    union {
        vmar_contact_impact_problem problem;
        vmar_contact_impact_result result;
    } aliased;
    aliased.problem = impact_base();
    CHECK(vmar_contact_impact_resolve(&aliased.problem, &aliased.result) == VMAR_CONTACT_ERR_ALIAS,
          "overlapping input and output rejected");

    CHECK(strcmp(vmar_contact_status_string(VMAR_CONTACT_OK), "success") == 0,
          "status string");
    CHECK(strcmp(vmar_contact_status_string((vmar_contact_status)99), "unknown contact status") == 0,
          "unknown status string");

    if (failures) {
        fprintf(stderr, "%d/%d contract checks failed\n", failures, checks);
        return 1;
    }
    printf("CONTACT-H01 contract PASS: %d checks\n", checks);
    return 0;
}
