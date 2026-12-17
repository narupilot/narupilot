#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void car_update_25(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_24(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_30(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_26(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_27(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_29(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_28(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_31(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_err_fun(double *nom_x, double *delta_x, double *out_4888013682468311803);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_6454218169865570125);
void car_H_mod_fun(double *state, double *out_100743835149869268);
void car_f_fun(double *state, double dt, double *out_9002003084228691107);
void car_F_fun(double *state, double dt, double *out_7120784845353798762);
void car_h_25(double *state, double *unused, double *out_6496016192657216273);
void car_H_25(double *state, double *unused, double *out_9092444390762367969);
void car_h_24(double *state, double *unused, double *out_35701426115870994);
void car_H_24(double *state, double *unused, double *out_2438238932654182212);
void car_h_30(double *state, double *unused, double *out_8313278352798312993);
void car_H_30(double *state, double *unused, double *out_4826603352819575449);
void car_h_26(double *state, double *unused, double *out_5276492301353980308);
void car_H_26(double *state, double *unused, double *out_5612796364073127423);
void car_h_27(double *state, double *unused, double *out_995683140913993689);
void car_H_27(double *state, double *unused, double *out_7050197424003518666);
void car_h_29(double *state, double *unused, double *out_3087371136962988046);
void car_H_29(double *state, double *unused, double *out_5336834697133967633);
void car_h_28(double *state, double *unused, double *out_4032469192358326374);
void car_H_28(double *state, double *unused, double *out_7300464968699293884);
void car_h_31(double *state, double *unused, double *out_3927058410960551907);
void car_H_31(double *state, double *unused, double *out_4986588261839775947);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}