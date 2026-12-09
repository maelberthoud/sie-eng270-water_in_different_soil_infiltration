#include "computation.h"
#include <stdio.h>

int load_rosetta_est_params(char * filename, struct VGparams * params) {
    FILE * f = fopen(filename, "r");
    if (f == NULL) {
        printf("Error while opening file of rosetta parameters");
        return -1;
    }

    double tr, ts, al, n_vg, ksat_day, k0_day, l_exp;
    fscanf(f, "%lf, %lf, %lf, %lf, %lf, %lf, %lf", &tr, &ts, &al, &n_vg, &ksat_day, &k0_day, &l_exp); /* %lf, historic reason for reading double in fscanf */

    fclose(f);

    params->theta_r = tr;
    params->theta_s = ts;
    params->alpha = al;
    params->n = n_vg;
    params->m = 1.0 - (1.0 / n_vg);
    params->ks_h = ksat_day / 24.0; /* cm/jour -> cm/h */
    params->k0_h = k0_day   / 24.0; /* cm/jour -> cm/h */
    params->L = l_exp;

    return 0;
}