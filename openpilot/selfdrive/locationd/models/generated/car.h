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
void car_err_fun(double *nom_x, double *delta_x, double *out_5233878685374420811);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_4219237822105583853);
void car_H_mod_fun(double *state, double *out_1235377339138635268);
void car_f_fun(double *state, double dt, double *out_949669297030576653);
void car_F_fun(double *state, double dt, double *out_8696828308768848184);
void car_h_25(double *state, double *unused, double *out_6342233823364852931);
void car_H_25(double *state, double *unused, double *out_1401179585876790926);
void car_h_24(double *state, double *unused, double *out_3953121464506069023);
void car_H_24(double *state, double *unused, double *out_4410206045145986039);
void car_h_30(double *state, double *unused, double *out_4341244993524026244);
void car_H_30(double *state, double *unused, double *out_1117153372630457701);
void car_h_26(double *state, double *unused, double *out_3737929108847548727);
void car_H_26(double *state, double *unused, double *out_5142682904750847150);
void car_h_27(double *state, double *unused, double *out_3122541078337857920);
void car_H_27(double *state, double *unused, double *out_3705281844820455907);
void car_h_29(double *state, double *unused, double *out_9103825812524679727);
void car_H_29(double *state, double *unused, double *out_5418644571690006940);
void car_h_28(double *state, double *unused, double *out_8124214345998703565);
void car_H_28(double *state, double *unused, double *out_3455014300124680689);
void car_h_31(double *state, double *unused, double *out_428601402985498005);
void car_H_31(double *state, double *unused, double *out_1370533623999830498);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}