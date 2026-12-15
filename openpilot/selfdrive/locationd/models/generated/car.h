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
void car_err_fun(double *nom_x, double *delta_x, double *out_356494301180194140);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_4272084214369343891);
void car_H_mod_fun(double *state, double *out_2251137998474434236);
void car_f_fun(double *state, double dt, double *out_6158569066060984324);
void car_F_fun(double *state, double dt, double *out_2924022950507612763);
void car_h_25(double *state, double *unused, double *out_6430317116152525900);
void car_H_25(double *state, double *unused, double *out_1271842651515057441);
void car_h_24(double *state, double *unused, double *out_4801699207422417331);
void car_H_24(double *state, double *unused, double *out_3474666675451451593);
void car_h_30(double *state, double *unused, double *out_4253161700736353275);
void car_H_30(double *state, double *unused, double *out_8188532993006674196);
void car_h_26(double *state, double *unused, double *out_3550717733059322360);
void car_H_26(double *state, double *unused, double *out_2469660667358998783);
void car_h_27(double *state, double *unused, double *out_9203874854287172333);
void car_H_27(double *state, double *unused, double *out_6013769681206249285);
void car_h_29(double *state, double *unused, double *out_2433039627936821397);
void car_H_29(double *state, double *unused, double *out_8698764337321066380);
void car_h_28(double *state, double *unused, double *out_3637773670226662468);
void car_H_28(double *state, double *unused, double *out_781992062732832322);
void car_h_31(double *state, double *unused, double *out_340518110197825036);
void car_H_31(double *state, double *unused, double *out_1302488613392017869);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}