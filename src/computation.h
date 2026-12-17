#ifndef COMPUTATION_H
#define COMPUTATION_H

/* Defining initial volumetric water content, dimension of the 3D mesh and the time steps parameters */

#define theta_init 0.20 /* [-] */

#define NX (30 + 2) /* + 2 because of boundary conditions */
#define NY (30 + 2)
#define NZ (30 + 2)
#define N_TOTAL (NX * NY * NZ)

#define DX 2.0 /* cm */
#define DY 2.0 /* cm */
#define DZ 2.0 /* cm */
#define DT 0.01 /* h */
#define DT_INT_100 (int)(DT * 100) /* helps the instant comparison for exporting .csv files */
#define T_TOTAL 2.0 /* h */
#define t_steps_TOTAL (int)(T_TOTAL / DT) /* integer */

/* water input parameters */
#define spill_period_h 0.16 /* h */
#define spill_radius_cm 10.0 /* cm */

/* exporting .csv parameters */
#define DELTA_EXPORT_STEPS 0.25 /* h */
#define N_EXPORT_STEPS ((int)(T_TOTAL / DELTA_EXPORT_STEPS))

/*Structure for rosetta parameters from python, VG : Van Genuchten */
struct VGparams {
    double theta_r;
    double theta_s;
    double alpha;
    double n;
    double m;
    double ks_h;
};

/* quick function widely used in the whole C code */

/* idx */
static inline int id3(int ix, int iy, int iz) { /* static inline for time consumption save */
    return ix + NX * (iy + NY * iz);
}

/* clamping (numeric security )*/
static inline double clamp_d(double val, double min_val, double max_val) {
    if (val < min_val) return min_val;
    if (val > max_val) return max_val;
    return val;
}

/* Prototypes of functions */
double psi_from_theta(double theta, struct VGparams * p);
double theta_from_psi(double psi, struct VGparams * p);
double C_from_psi(double psi, struct VGparams * p);
double K_from_psi(double psi, struct VGparams * p);

int load_rosetta_est_params(char * filename, struct VGparams * params);

#endif
