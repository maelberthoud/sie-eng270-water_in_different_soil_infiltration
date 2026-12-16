#include "computation.h"
#include <math.h>

/* psi is the matric potential, is dependant of his neighbourhood over time */

/* compute psi from volumetric water content, to INITIALISE every 3 soils with different VG parameters with the same volumetric water content */
/* psi is determined analyticaly */
double psi_from_theta(double theta, struct VGparams * p) {
    double span = p->theta_s - p->theta_r;

    if (theta >= p->theta_s) {
        return 0.0; /* saturation */
    }

    if (theta <= p->theta_r) {
        /* minimal value if theta is below the retention theta of the soil, avoid -infinity convergence */
        return -1e6;
    }

    double se = (theta - p->theta_r) / span;
    se = clamp_d(se, 1e-9, 1.0); /* not 0.0 to avoid division by zero furthermore */

    double term = pow(se, -1.0 / p->m) - 1.0;
    if (term < 0.0) {
        term = 0.0;
    }

    double abs_psi = pow(term, 1.0 / p->n) / p->alpha;
    return -abs_psi;
}

/* compute volumetric water content from psi and other soil parameters calculeted from rosetta */
double theta_from_psi(double psi, struct VGparams * p) {
    if (psi >= 0.0) return p->theta_s; /* saturated */

    double term = pow(p->alpha * fabs(psi), p->n);

    return p->theta_r + (p->theta_s - p->theta_r) / pow(1.0 + term, p->m);
}

/* compute specific moisture capacity (~ psi), C(psi) = dtheta/dpsi */
double C_from_psi(double psi, struct VGparams * p) {
    if (psi >= 0.0) return 1e-4; /* saturated */

    double ha = p->alpha * fabs(psi);
    double term = pow(ha, p->n);
    double dth_dpsi = (p->theta_s - p->theta_r) * p->m * p->n * pow(ha, p->n - 1.0) * p->alpha / pow(1.0 + term, p->m + 1.0);
    return fmax(dth_dpsi, 1e-7);
}

/* compute hydraulic conductivity (~psi) */
double K_from_psi(double psi, struct VGparams * p) {
    if (psi >= 0.0) return p->ks_h; /* saturated */
    double denom = p->theta_s - p->theta_r;
    if (denom <= 1e-12) return p->ks_h;

    double se = (theta_from_psi(psi, p) - p->theta_r) / denom;
    se = clamp_d(se, 0.0, 1.0);
    if (se <= 1e-12) return 1e-12;

    double one_minus_se_inv_m = 1.0 - pow(se, 1.0 / p->m);
    one_minus_se_inv_m = clamp_d(one_minus_se_inv_m, 0.0, 1.0);

    double bracket = 1.0 - pow(one_minus_se_inv_m, p->m);
    double k_unsat = p->ks_h * pow(se, 0.5) * (bracket * bracket);
    return fmax(k_unsat, 1e-12);
}
