#include <vmar_contact/contact.h>
#include <math.h>
#include <stdio.h>

int main(void) {
    const double center_a[3] = {0.0, 0.0, 0.0};
    const double center_b[3] = {1.5, 0.0, 0.0};
    vmar_contact_geometry geometry = {0};
    if (vmar_contact_sphere_sphere_geometry(center_a, 0.5, center_b, 0.5,
                                            &geometry) != VMAR_CONTACT_OK) return 1;
    if (fabs(geometry.gap_m - 0.5) > 1e-13) return 2;

    const vmar_contact_penalty_problem penalty = {
        .gap_m = -0.01,
        .normal_velocity_m_per_s = -0.2,
        .tangential_velocity_m_per_s = {1.0, 0.0},
        .normal_stiffness_n_per_m = 1000.0,
        .normal_damping_n_s_per_m = 10.0,
        .friction_coefficient = 0.5,
        .friction_speed_regularization_m_per_s = 0.1,
        .gap_tolerance_m = 1e-9
    };
    vmar_contact_penalty_result force = {0};
    if (vmar_contact_penalty_evaluate(&penalty, &force) != VMAR_CONTACT_OK) return 3;
    if (fabs(force.normal_force_n - 12.0) > 1e-13) return 4;

    const vmar_contact_impact_problem impact = {
        .gap_m = 0.0,
        .normal_velocity_m_per_s = -2.0,
        .tangential_velocity_m_per_s = {1.0, 0.5},
        .inverse_effective_mass_normal_per_kg = 0.5,
        .inverse_effective_mass_tangent_per_kg = 1.0,
        .restitution = 0.5,
        .friction_coefficient = 0.4,
        .gap_tolerance_m = 1e-9
    };
    vmar_contact_impact_result impulse = {0};
    if (vmar_contact_impact_resolve(&impact, &impulse) != VMAR_CONTACT_OK) return 5;
    if (fabs(impulse.normal_impulse_kg_m_per_s - 6.0) > 1e-13 ||
        fabs(impulse.kinetic_energy_change_j + 3.625) > 1e-13) return 6;
    printf("installed Contact consumer PASS; gap=%.12g, Fn=%.12g, jn=%.12g, deltaE=%.12g\n",
           geometry.gap_m, force.normal_force_n, impulse.normal_impulse_kg_m_per_s,
           impulse.kinetic_energy_change_j);
    return 0;
}
