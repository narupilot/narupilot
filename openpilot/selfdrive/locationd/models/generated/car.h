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
void car_err_fun(double *nom_x, double *delta_x, double *out_37626892765717012);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_8731799300991942021);
void car_H_mod_fun(double *state, double *out_8474015251289278257);
void car_f_fun(double *state, double dt, double *out_8518315555601912187);
void car_F_fun(double *state, double dt, double *out_2046563181614418306);
void car_h_25(double *state, double *unused, double *out_4777687863259560458);
void car_H_25(double *state, double *unused, double *out_552677218315418452);
void car_h_24(double *state, double *unused, double *out_450467393204632125);
void car_H_24(double *state, double *unused, double *out_3005248380486904684);
void car_h_30(double *state, double *unused, double *out_4502493800975054569);
void car_H_30(double *state, double *unused, double *out_1965655740191830175);
void car_h_26(double *state, double *unused, double *out_1896547716438794577);
void car_H_26(double *state, double *unused, double *out_4294180537189474676);
void car_h_27(double *state, double *unused, double *out_223985404401285187);
void car_H_27(double *state, double *unused, double *out_7255136860243451561);
void car_h_29(double *state, double *unused, double *out_7539279852419387254);
void car_H_29(double *state, double *unused, double *out_4570142204128634466);
void car_h_28(double *state, double *unused, double *out_719524448500377248);
void car_H_28(double *state, double *unused, double *out_2606511932563308215);
void car_h_31(double *state, double *unused, double *out_8415137391513582808);
void car_H_31(double *state, double *unused, double *out_4920388639422826152);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}