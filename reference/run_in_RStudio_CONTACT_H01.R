# Independent base-R oracles for CONTACT-H01. This script does not load C.
cat("CONTACT-H01 independent R oracle\n")
near <- function(x, y, tol = 2e-12) is.finite(x) && abs(x - y) <= tol * max(1, abs(y))

# Primitive proximity geometry.
center_a <- c(0, 0, 0)
center_b <- c(1.5, 0, 0)
radius_a <- 0.5
radius_b <- 0.5
delta <- center_b - center_a
distance <- sqrt(sum(delta^2))
normal <- delta / distance
gap_spheres <- distance - radius_a - radius_b
point_a <- center_a + radius_a * normal
point_b <- center_b - radius_b * normal
stopifnot(near(gap_spheres, 0.5), all(abs(normal - c(1, 0, 0)) < 2e-12),
          near(point_a[1], 0.5), near(point_b[1], 1))
plane_normal <- c(0, 0, 2)
plane_normal <- plane_normal / sqrt(sum(plane_normal^2))
sphere_center <- c(0, 0, 0.4)
sphere_radius <- 0.5
signed_distance <- sum((sphere_center - c(0, 0, 0)) * plane_normal)
gap_plane <- signed_distance - sphere_radius
stopifnot(near(gap_plane, -0.1), near(plane_normal[3], 1))
cat(sprintf("geometry: sphere gap=%.12g, sphere-plane gap=%.12g\n", gap_spheres, gap_plane))

# Kelvin-Voigt normal penalty and regularized kinetic Coulomb friction.
gap <- -0.01
vn <- -0.2
vt <- c(1, 0)
k <- 1000
c_damp <- 10
mu <- 0.5
v_reg <- 0.1
penetration <- max(0, -gap)
fn <- max(0, k * penetration - c_damp * vn)
ft <- -mu * fn * vt / sqrt(sum(vt^2) + v_reg^2)
energy_elastic <- 0.5 * k * penetration^2
power_friction <- -sum(ft * vt)
stopifnot(near(penetration, 0.01), near(fn, 12), near(ft[1], -6 / sqrt(1.01)),
          near(energy_elastic, 0.05), power_friction >= 0)
cat(sprintf("penalty: Fn=%.12g, Ft=[%.12g, %.12g], Eel=%.12g\n",
            fn, ft[1], ft[2], energy_elastic))

# One point impact: uncoupled normal and isotropic tangential inverse masses.
wn <- 0.5
wt <- 1
vn0 <- -2
vt0 <- c(1, 0.5)
e <- 0.5
mu <- 0.4
jn <- -(1 + e) * vn0 / wn
jt_free <- -vt0 / wt
jt_limit <- mu * jn
jt_norm <- sqrt(sum(jt_free^2))
jt <- if (jt_norm <= jt_limit) jt_free else jt_free * jt_limit / jt_norm
vn1 <- vn0 + wn * jn
vt1 <- vt0 + wt * jt
energy_before <- 0.5 * (vn0^2 / wn + sum(vt0^2) / wt)
energy_after <- 0.5 * (vn1^2 / wn + sum(vt1^2) / wt)
normal_residual <- abs(vn1 + e * vn0)
friction_excess <- max(0, sqrt(sum(jt^2)) - mu * jn)
stopifnot(near(jn, 6), all(abs(jt - c(-1, -0.5)) < 2e-12), near(vn1, 1),
          all(abs(vt1) < 2e-12), near(energy_before, 4.625),
          near(energy_after, 1), near(energy_after - energy_before, -3.625),
          normal_residual < 2e-12, friction_excess < 2e-12)
cat(sprintf("impact: jn=%.12g, jt=[%.12g, %.12g], deltaE=%.12g\n",
            jn, jt[1], jt[2], energy_after - energy_before))

# Sliding saturates the Coulomb disk; a separated contact delivers no impulse.
vt_slide <- c(10, 0)
mu_slide <- 0.25
jt_slide <- -vt_slide / wt
jt_slide <- jt_slide * (mu_slide * jn / sqrt(sum(jt_slide^2)))
gap_separated <- 0.2
jn_separated <- if (gap_separated <= 1e-9 && vn0 < 0) -(1 + e) * vn0 / wn else 0
stopifnot(near(jt_slide[1], -1.5), near(vt_slide[1] + wt * jt_slide[1], 8.5),
          jn_separated == 0)
cat("sliding limit, separated contact, and independent formulas PASS\n")
cat("CONTACT-H01 independent R oracle PASS\n")
