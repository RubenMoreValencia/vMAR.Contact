# vMAR.Contact

**Contact-law library for the vMAR ecosystem**  
**Milestone:** CONTACT-H01 · MP-F7 / SPEC-09  
**Version:** `0.1.0`, initial CONTACT-H01 version with local acceptance passed; folder is ready for publication by the author. Not yet published or tagged on GitHub.  
**Language:** [Español](README.md) · English

`vMAR.Contact` implements analytic proximity for primitive shapes, local contact laws, and physical result diagnostics. The first milestone covers sphere–sphere and sphere–plane geometry, a compliant unilateral normal force with regularized kinetic friction, and an impact impulse with restitution and Coulomb friction.

## Ecosystem position

```mermaid
flowchart TD
    GEO["GeoAlgSpa: general geometry"] --> C["Contact: primitive proximity, law, impulse"]
    DYN["DinDifMBody: velocity and effective mass"] --> C
    CIN["CinEstArt: point kinematics, if needed"] --> DYN
    HYB["Hybrid: event ordering, if needed"] -. "orchestrates" .-> C
    C --> RESULT["force/impulse and balance"]
```

Contact computes signed distances for sphere–sphere and sphere–plane; GeoAlgSpa supplies general operations for other shapes, CinEstArt and DinDifMBody supply kinematics/dynamics, and Hybrid may order events. **Contact does not integrate the system, detect collisions on meshes, replace dynamics, or plan trajectories.** See the [ecosystem architecture](docs/ARQUITECTURA_ECOSISTEMA.md) for ownership and source-version review.

## CONTACT-H01 capabilities

- Unilateral Kelvin–Voigt normal law: `F_n = max(0, k*max(0,-g) - c*v_n)`.
- Signed gap, normal, and surface points for sphere–sphere and sphere–plane.
- Regularized kinetic tangential friction and dissipated power.
- Newton–Coulomb point impact with restitution, normal impulse, and tangential projection onto the friction disk.
- Normal-law residual, cone excess, and energy before/after.
- Finite-value validation, deterministic errors, and atomic outputs.

The impact model assumes a diagonal inverse effective-mass operator in the local contact basis: `diag(w_n,w_t,w_t)`, `w_n,w_t > 0`. It does not infer effective mass matrices from bodies.

## API and independent reference

The public header is [`contact.h`](include/vmar_contact/contact.h), the detailed contract is in [`API_ABI.md`](docs/API_ABI.md), and assumptions/exclusions are in [`SPEC_MP_F7_CONTACT.md`](docs/SPEC_MP_F7_CONTACT.md). An installed CMake consumer is provided in `examples/installed_consumer`.

The independent RStudio oracle uses base R and does not load the C engine:

```r
setwd("/path/to/vMAR.Contact")
source("reference/run_in_RStudio_CONTACT_H01.R", encoding = "UTF-8")
```

## Dependencies

CONTACT-H01 does not link Opt, GeoAlgSpa, DinDifMBody, CinEstArt, or Hybrid. It consumes gap, velocities, and effective masses through C data fields. This preserves their pins: GeoAlgSpa 1.1.0 keeps NumAlg 1.2.0, while the unpublished Opt H01 snapshot pins NumAlg 1.3.0. Also, Opt H01 solves differentiable objectives with box bounds; it does not solve complementarity or the Coulomb cone. Providers will be integrated when a concrete task needs their APIs.

The full matrix distinguishes published provider versions from unpublished attached snapshots and records their local acceptance status in [`dependencies.lock`](docs/dependencies.lock) and [`ARQUITECTURA_ECOSISTEMA.md`](docs/ARQUITECTURA_ECOSISTEMA.md).

## Validation and scope

CONTACT-H01 passed 65 workspace C23 contract checks. On macOS, CMake/CTest Release, ASan/UBSan, installation, external consumer, and symbol/load inspection passed; the independent RStudio oracle also passed. Results and limits are recorded in [`RESULTADOS_CONTACT_H01_MACOS.md`](docs/RESULTADOS_CONTACT_H01_MACOS.md), with the current gate status in [`ESTADO_ACEPTACION.md`](docs/ESTADO_ACEPTACION.md). The reproducible grouped sequence is in [macOS acceptance](docs/ACEPTACION_MACOS.md).

H01 excludes collision detection, contact sets/multiple contacts, LCP/MLCP, a global second-order-cone solver, position projection, DAE, integration, events, and planning. Full assumptions are in [SPEC-09/H01](docs/SPEC_MP_F7_CONTACT.md).
