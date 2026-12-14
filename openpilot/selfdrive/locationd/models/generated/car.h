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
void car_err_fun(double *nom_x, double *delta_x, double *out_7841566855680709977);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_5826258594864861450);
void car_H_mod_fun(double *state, double *out_6782341200439595010);
void car_f_fun(double *state, double dt, double *out_5809578435940711501);
void car_F_fun(double *state, double dt, double *out_4280016076129541200);
void car_h_25(double *state, double *unused, double *out_8117246331824227098);
void car_H_25(double *state, double *unused, double *out_2471214647357719369);
void car_h_24(double *state, double *unused, double *out_6261898642068829024);
void car_H_24(double *state, double *unused, double *out_4696922431336587931);
void car_h_30(double *state, double *unused, double *out_235973681070177913);
void car_H_30(double *state, double *unused, double *out_9058839084860215492);
void car_h_26(double *state, double *unused, double *out_5237646948731023558);
void car_H_26(double *state, double *unused, double *out_1270288671516336855);
void car_h_27(double *state, double *unused, double *out_5367117744204031286);
void car_H_27(double *state, double *unused, double *out_167112388414054388);
void car_h_29(double *state, double *unused, double *out_521876464090640897);
void car_H_29(double *state, double *unused, double *out_2852107044528871483);
void car_h_28(double *state, double *unused, double *out_8457440300049412016);
void car_H_28(double *state, double *unused, double *out_417379933109829606);
void car_h_31(double *state, double *unused, double *out_353981075003554657);
void car_H_31(double *state, double *unused, double *out_2501860609234679797);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}