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
void car_err_fun(double *nom_x, double *delta_x, double *out_2685517527161542265);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_6008589780658484223);
void car_H_mod_fun(double *state, double *out_4060010063326870975);
void car_f_fun(double *state, double dt, double *out_4382641615516782574);
void car_F_fun(double *state, double dt, double *out_8418829827125769143);
void car_h_25(double *state, double *unused, double *out_4379083550471085291);
void car_H_25(double *state, double *unused, double *out_6574256959665616567);
void car_h_24(double *state, double *unused, double *out_5110257422323924985);
void car_H_24(double *state, double *unused, double *out_447036457503934370);
void car_h_30(double *state, double *unused, double *out_2588231614209947203);
void car_H_30(double *state, double *unused, double *out_9092589918172865194);
void car_h_26(double *state, double *unused, double *out_2413441653450898442);
void car_H_26(double *state, double *unused, double *out_2832753640791560343);
void car_h_27(double *state, double *unused, double *out_1499201937087629797);
void car_H_27(double *state, double *unused, double *out_6917826606372440283);
void car_h_29(double *state, double *unused, double *out_897783779474266243);
void car_H_29(double *state, double *unused, double *out_8843922811222294238);
void car_h_28(double *state, double *unused, double *out_6500875204748475442);
void car_H_28(double *state, double *unused, double *out_4520422245417726804);
void car_h_31(double *state, double *unused, double *out_8016533078725107641);
void car_H_31(double *state, double *unused, double *out_2206545538558208867);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}