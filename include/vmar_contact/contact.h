#ifndef VMAR_CONTACT_CONTACT_H
#define VMAR_CONTACT_CONTACT_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define VMAR_CONTACT_API_VERSION_MAJOR 0
#define VMAR_CONTACT_API_VERSION_MINOR 1
#define VMAR_CONTACT_API_VERSION_PATCH 0
#define VMAR_CONTACT_ABI_EPOCH 0

typedef enum vmar_contact_status {
    VMAR_CONTACT_OK = 0,
    VMAR_CONTACT_ERR_ARGUMENT = 1,
    VMAR_CONTACT_ERR_NONFINITE = 2,
    VMAR_CONTACT_ERR_RANGE = 3,
    VMAR_CONTACT_ERR_ALIAS = 4,
    VMAR_CONTACT_ERR_PENETRATION = 5,
    VMAR_CONTACT_ERR_GEOMETRY = 6
} vmar_contact_status;

/* Primitive proximity result. For sphere/sphere, normal points from the first
 * center toward the second. For sphere/plane, it points into the plane's
 * allowed half-space, including when the sphere penetrates. Surface points
 * are in world coordinates; gap_m is signed. */
typedef struct vmar_contact_geometry {
    double gap_m;
    double normal[3];
    double point_a_m[3];
    double point_b_m[3];
} vmar_contact_geometry;

/* Analytic signed-distance geometry for two spheres. Radii must be finite
 * and nonnegative. Coincident centers have no unique contact normal and are
 * rejected. Output is atomic and may not overlap either input. */
vmar_contact_status vmar_contact_sphere_sphere_geometry(
    const double center_a_m[3], double radius_a_m,
    const double center_b_m[3], double radius_b_m,
    vmar_contact_geometry *result);

/* Analytic signed-distance geometry between a sphere and an oriented plane.
 * The plane normal is normalized internally; its direction defines the
 * allowed half-space. The sphere is shape B and the plane is shape A. */
vmar_contact_status vmar_contact_sphere_plane_geometry(
    const double sphere_center_m[3], double sphere_radius_m,
    const double plane_point_m[3], const double plane_normal[3],
    vmar_contact_geometry *result);

/* One scalar normal contact with two orthogonal tangent coordinates.
 * gap_m > 0 separates the surfaces; gap_m == 0 is touching; gap_m < 0
 * is penetration. Normal velocity is positive while separating.
 * Tangential coordinates are expressed in the contact basis supplied by the
 * geometry/model provider. All values use SI units. */
typedef struct vmar_contact_penalty_problem {
    double gap_m;
    double normal_velocity_m_per_s;
    double tangential_velocity_m_per_s[2];
    double normal_stiffness_n_per_m;
    double normal_damping_n_s_per_m;
    double friction_coefficient;
    double friction_speed_regularization_m_per_s;
    double gap_tolerance_m;
} vmar_contact_penalty_problem;

typedef struct vmar_contact_penalty_result {
    int contact_active;
    double penetration_m;
    double normal_force_n;
    double tangential_force_n[2];
    double elastic_energy_j;
    double tangential_dissipation_w;
} vmar_contact_penalty_result;

/* Evaluate a unilateral Kelvin–Voigt normal penalty and smooth kinetic
 * Coulomb friction. For active contact:
 *   delta=max(0,-gap), Fn=max(0,k*delta-c*vn)
 *   Ft=-mu*Fn*vt/sqrt(||vt||^2+vs^2).
 * Contact is active when gap <= gap_tolerance. This is a compliant model,
 * not a rigid constraint or an impact solver. */
vmar_contact_status vmar_contact_penalty_evaluate(
    const vmar_contact_penalty_problem *problem,
    vmar_contact_penalty_result *result);

/* One isolated point impact with uncoupled normal/tangent effective inverse
 * masses. The model assumes a diagonal contact-space inverse-mass operator:
 * wn in the normal direction and the same wt in both tangent directions.
 * Positive gap beyond tolerance is separated; penetration beyond tolerance
 * is rejected because this operation does not correct positions.
 * Coulomb friction uses the maximum-dissipation radial projection. */
typedef struct vmar_contact_impact_problem {
    double gap_m;
    double normal_velocity_m_per_s;
    double tangential_velocity_m_per_s[2];
    double inverse_effective_mass_normal_per_kg;
    double inverse_effective_mass_tangent_per_kg;
    double restitution;
    double friction_coefficient;
    double gap_tolerance_m;
} vmar_contact_impact_problem;

typedef struct vmar_contact_impact_result {
    int contact_active;
    double normal_impulse_kg_m_per_s;
    double tangential_impulse_kg_m_per_s[2];
    double post_normal_velocity_m_per_s;
    double post_tangential_velocity_m_per_s[2];
    double normal_law_residual_m_per_s;
    double friction_cone_excess_kg_m_per_s;
    double kinetic_energy_before_j;
    double kinetic_energy_after_j;
    double kinetic_energy_change_j;
} vmar_contact_impact_result;

/* Apply Newton restitution and Coulomb friction to one contact impulse.
 * The normal law is jn>=0, vn_after+e*vn_before>=0 and their product is zero.
 * No state is modified. Inputs are scalar contact coordinates and outputs
 * remain unchanged on every error. Input/output overlap is forbidden. */
vmar_contact_status vmar_contact_impact_resolve(
    const vmar_contact_impact_problem *problem,
    vmar_contact_impact_result *result);

const char *vmar_contact_status_string(vmar_contact_status status);

#ifdef __cplusplus
}
#endif
#endif
