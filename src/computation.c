#include "computation.h"
#include <stdio.h>
#include <stdlib.h>
#include <math.h>


int main(int argc, char * argv[]) {

    /* allocating space for the parameters array, with random values before loading from rosetta */
    struct VGparams params = {0.09999, 0.454924, 0.0066938, 1.40028, 1.0 - (1.0 / 1.40028), 26.4143829 / 24.0, 1.38141729 / 24.0, -0.2757274835};


    /* allocating dynamic array3D (resp 1D) */
    double * psi = malloc(N_TOTAL * sizeof(double));
    double * psi_old = malloc(N_TOTAL * sizeof(double));
    double * psi_pic = malloc(N_TOTAL * sizeof(double));

    if (!psi || !psi_old || !psi_pic) {
        fprintf(stderr, "Allocation error\n");
        return 1;
    } // TBA delete

    /* initialising semi-saturated soil */
    for (int i = 0; i < N_TOTAL; i++) {
        psi[i] = -250.0; /* [cm] */ // TBA -250
        psi_old[i] = psi[i];
    }

    /* loading soil parameters via .txt file from our python program; needing a 7 elemnts, gives 8 */
    load_rosetta_est_params("rosetta_parameters_1.txt", &params);

    /* check loading of new params */
    printf("check loading of new params.\n");
    printf("tr %f\n", params.theta_r);
    printf("ts %f\n", params.theta_s);
    printf("alpha %f\n", params.alpha);
    printf("n %f\n", params.n);
    printf("m %f\n", params.m);
    printf("ks_h %f\n", params.ks_h);
    printf("k0_h %f\n", params.k0_h);
    printf("L %f\n", params.L);


    /* numerical parameters for Picard iteration and SOR iterative solver */
    int picard_max = 12;
    int sor_max = 80;
    double omega = 1.4; /* SOR over-relaxation factor (typically from 1.0 to 1.8) */

    /* steps where .csv file will be exported */
    double export_step = 0;
    double export_steps[N_EXPORT_STEPS + 1];
    printf("steps double\n");
    for (int n = 0; n < N_EXPORT_STEPS + 1; n++) {
        export_steps[n] = export_step;
        export_step += DELTA_EXPORT_STEPS;
        printf("export step %d is %.4f.\n", n, export_steps[n]);
    }

    /* changing the steps from double to integers and increasing them by a factor 100, for further comparison purposes */
    printf("steps int * 100\n");
    int exports_steps_int_100[N_EXPORT_STEPS + 1];
    for (int n = 0; n < N_EXPORT_STEPS + 1; n++) {
        exports_steps_int_100[n] = (int)(export_steps[n] * 100.0);
        printf("the export step %d is %d\n", n, exports_steps_int_100[n]);
    }

    /* boolean array to check if .csv of interest has been already exported */
    int * exported = malloc((N_EXPORT_STEPS + 1) * sizeof(int));
    if (!exported) {
        fprintf(stderr, "Allocation error\n");
        return 1;
    }
    for (int n = 0; n < N_EXPORT_STEPS + 1; n++) {
        exported[n] = 0;
    }

    /* temporal iteration */
    printf("total step equal %d.\n", t_steps_TOTAL);

    int final_step = 1;

    for (int step = 0; step < t_steps_TOTAL + 1; step++) {
        double t = step * DT;

        printf("step %d at time t %.4f.\n", step, t);
    }    

    for (int step = 0; step < t_steps_TOTAL + 1; step++) {
        double t = step * DT;

        printf("the step %d at time t %.4f is in progress.\n", step, t);

        /* Picard iteration: linearisation */
        for (int picard = 0; picard < picard_max; picard++) {

            /* putting every psi in psi_iter */
            for (int i =0; i < N_TOTAL; i++) {
                psi_pic[i] = psi[i];
            }
            
            /* SOR iteration: solve 3D linear system */
            for (int sor = 0; sor < sor_max; sor++) {

                /* iteration on each nods */
                for (int iz = 1; iz < NZ - 1; iz++) { /* 1 to NZ - 2 (included) because we need all the neighborhood */
                    for (int iy = 1; iy < NY - 1; iy++) {
                        for (int ix = 1; ix < NX - 1; ix++) {

                            /* getting the idx for the nod and its neighborhood */
                            int c_idx = id3(ix, iy, iz); /* actual nod */
                            int xm = id3(ix - 1, iy, iz); /* m for minus */
                            int xp = id3(ix + 1, iy, iz); /* p for plus */
                            int ym = id3(ix, iy - 1, iz);
                            int yp = id3(ix, iy + 1, iz);
                            int zm = id3(ix, iy, iz - 1);
                            int zp = id3(ix, iy, iz + 1);

                            /* K and C of the nods */
                            double Ci = C_from_psi(psi[c_idx], &params);
                            double Ki = K_from_psi(psi[c_idx], &params);
                            double Kxm_n = K_from_psi(psi[xm], &params); /* n for the exact poition in the mesh, no in betweem (see later) */
                            double Kxp_n = K_from_psi(psi[xp], &params);
                            double Kym_n = K_from_psi(psi[ym], &params);
                            double Kyp_n = K_from_psi(psi[yp], &params);
                            double Kzm_n = K_from_psi(psi[zm], &params);
                            double Kzp_n = K_from_psi(psi[zp], &params);

                            /* mean values at the intrface between the mesh */

                            // TBA: see what happen if no mean values

                            double Kxm = 0.5 * (Ki + Kxm_n);
                            double Kxp = 0.5 * (Ki + Kxp_n);
                            double Kym = 0.5 * (Ki + Kym_n);
                            double Kyp = 0.5 * (Ki + Kyp_n);
                            double Kzm = 0.5 * (Ki + Kzm_n);
                            double Kzp = 0.5 * (Ki + Kzp_n);

                            /* coefficent for the differential equation resolution */
                            double ax = DT / (DX * DX);
                            double ay = DT / (DY * DY);
                            double az = DT / (DZ * DZ);

                            /* diagonal coefficient for the c_idx mesh (the running one) */

                            //need to put that developpement in the documentation report

                            double diag = Ci + ax * (Kxp + Kxm) + ay * (Kyp + Kym) + az * (Kzp + Kzm);

                            /* gravitation term */
                            double grav_term = (DT / DZ) * (Kzp - Kzm);

                            /* second member using running values psi_iter of the neighborhood */
                            double rhs = Ci * psi_old[c_idx] 
                            + ax * (Kxp * psi_pic[xp] + Kxm * psi_pic[xm])
                            + ay * (Kyp * psi_pic[yp] + Kym * psi_pic[ym])
                            + az * (Kzp * psi_pic[zp] + Kzm * psi_pic[zm])
                            + grav_term;

                            /* update for SOR */
                            double psi_sor = rhs / diag;
                            psi_pic[c_idx] = (1.0 - omega) * psi_pic[c_idx] + omega * psi_sor;
                        }
                    }
                }

                /* conditions over differents limits */
                
                /* infiltration zone over spill_period_h */
                double cx = 0.5 * (NX - 1) * DX; /* x spill idx at center [cm] */
                double cy = 0.5 * (NY - 1) * DY; /* y spill idx at center [cm]*/ 
                /* no consideration for z bc at iz = 0 */
                
                /* check if in the spill zone */
                for (int iy = 1; iy < NY - 1; iy++) {
                    for (int ix = 1; ix < NX - 1; ix ++) {
                        double rx = ix * DX - cx;
                        double ry = iy * DY - cy;
                        double dist_sq = rx * rx + ry * ry;

                        if (t <= spill_period_h && dist_sq <= spill_radius_cm * spill_radius_cm) {
                            /* value for psi for near saturation ~<= 0 in the spill active zone */
                            psi_pic[id3(ix, iy, 0)] = -1.0; /* cm */
                        }
                        else {
                            psi_pic[id3(ix, iy, 0)] = psi_pic[id3(ix, iy, 1)];
                        }
                        /* for the base at the very bottom iz max = NZ - 1, we put no gradiient condition */

                        // TBA

                        psi_pic[id3(ix, iy, NZ - 1)] = psi_pic[id3(ix, iy, NZ - 2)];
                    }
                }

                /* lateral border i.e. ix at 0 & NX -1, iy at 0 & NY - 1, we put no gradient condition */
                for (int iz = 1; iz < NZ - 1; iz++) {
                    for (int iy = 1; iy < NY - 1; iy++) {
                        psi_pic[id3(0, iy, iz)] = psi_pic[id3(1, iy, iz)];
                        psi_pic[id3(NX - 1, iy, iz)] = psi_pic[id3(NX - 2, iy, iz)];
                    }
                    for (int ix = 1; ix < NX - 1; ix++) {
                        psi_pic[id3(ix, 0, iz)] = psi_pic[id3(ix, 1, iz)];
                        psi_pic[id3(ix, NY - 1, iz)] = psi_pic[id3(ix, NY - 2, iz)];
                    }
                }
            }

            /* update psi after picard iteration */
            for (int i = 0; i < N_TOTAL; i++) {
                psi[i] = psi_pic[i];
            }
        }

        /* EXPORTING TO .csv FILES at instant of interest +- 0.02h (~1 min) */
        char file_name[64]; /* saving space for the name of each .csv file */
        double t_current = (step + 1) * DT; /* current step of time after calculation of new psi */
        int t_current_int_100 = (int)(t_current * 100);
        printf("t_current_int_100 is %d\n", t_current_int_100);

        /* comparison between current time and instants of interest (that we want to export) */
        for (int n = 0; n < N_EXPORT_STEPS + 1; n++) {
            if (!exported[n] && fabs(t_current_int_100 - exports_steps_int_100[n]) <= DT_INT_100) { /* !exported[n] equivalent to exported[n] == 0, !0 = 1 */
                snprintf(file_name, sizeof(file_name), "theta_file_instant_%d.csv", n);
                FILE * fout = fopen(file_name, "w");
                if (fout == NULL) {
                    printf("File creation error");
                    return 1;
                }
                for (int iz = 1; iz < NZ - 1; iz++) {
                    for (int iy = 1; iy < NY - 1; iy++) {
                        for (int ix = 1; ix < NX - 1; ix++) {
                            int idx = id3(ix, iy, iz);
                            double theta = theta_from_psi(psi[idx], &params);
                            fprintf(fout, "%f", theta);
                            if (ix < NX - 2) {
                                fprintf(fout, ",");
                            }
                        }
                        fprintf(fout, "\n");
                    }
                }
                fclose(fout);

                exported[n] = 1;
                printf(".csv file for instant %d has been created at t = %.4f h.\n", n, t_current);


                break; /* saving time at each time step */
            }
        }

        /* going to next instant, psi become psi old */
        for (int i = 0; i < N_TOTAL; i++) {
            psi_old[i] = psi[i];
        }
        final_step = step;
    }

    printf("simulation terminated, final step was %d.\n", final_step);

    /* free dynamic memory allocation for array */
    free(psi);
    free(psi_old);
    free(psi_pic);

    free(exported);

    return 0;
}

// gcc -Wall computation.c VG_Function.c load_rosetta_est_params.c -o computation -lm

// ./computation
