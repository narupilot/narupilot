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
void car_err_fun(double *nom_x, double *delta_x, double *out_7324670813288011875);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_6555501220659377814);
void car_H_mod_fun(double *state, double *out_4787226408315652397);
void car_f_fun(double *state, double dt, double *out_639066342762013988);
void car_F_fun(double *state, double dt, double *out_709454741724455842);
void car_h_25(double *state, double *unused, double *out_1398764592369849308);
void car_H_25(double *state, double *unused, double *out_4405961817596584840);
void car_h_24(double *state, double *unused, double *out_7131524341927973117);
void car_H_24(double *state, double *unused, double *out_6134824936773898909);
void car_h_30(double *state, double *unused, double *out_5036214120623871658);
void car_H_30(double *state, double *unused, double *out_2510728523895031915);
void car_h_26(double *state, double *unused, double *out_8073000172068204343);
void car_H_26(double *state, double *unused, double *out_1101435847835784239);
void car_h_27(double *state, double *unused, double *out_291683242365831652);
void car_H_27(double *state, double *unused, double *out_335965212094607004);
void car_h_29(double *state, double *unused, double *out_4389986540645203516);
void car_H_29(double *state, double *unused, double *out_3020959868209424099);
void car_h_28(double *state, double *unused, double *out_3328469293810164337);
void car_H_28(double *state, double *unused, double *out_6459796531844474603);
void car_h_31(double *state, double *unused, double *out_6644032181603883970);
void car_H_31(double *state, double *unused, double *out_4375315855719624412);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}