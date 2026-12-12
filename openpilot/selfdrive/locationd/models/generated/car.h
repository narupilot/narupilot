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
void car_err_fun(double *nom_x, double *delta_x, double *out_7256627219043785848);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_503980715445099915);
void car_H_mod_fun(double *state, double *out_2692568785359522575);
void car_f_fun(double *state, double dt, double *out_2839369601554527081);
void car_F_fun(double *state, double dt, double *out_1099677298090480654);
void car_h_25(double *state, double *unused, double *out_2526874310916856332);
void car_H_25(double *state, double *unused, double *out_6215549435349014252);
void car_h_24(double *state, double *unused, double *out_5747712400703913263);
void car_H_24(double *state, double *unused, double *out_4812803004683610471);
void car_h_30(double *state, double *unused, double *out_8156604505972022843);
void car_H_30(double *state, double *unused, double *out_6086210488205774182);
void car_h_26(double *state, double *unused, double *out_3090186987253680120);
void car_H_26(double *state, double *unused, double *out_2474046116474958028);
void car_h_27(double *state, double *unused, double *out_5131279631725553983);
void car_H_27(double *state, double *unused, double *out_3911447176405349271);
void car_h_29(double *state, double *unused, double *out_5288466300076683128);
void car_H_29(double *state, double *unused, double *out_6596441832520166366);
void car_h_28(double *state, double *unused, double *out_8168065683169886668);
void car_H_28(double *state, double *unused, double *out_1514042815450635792);
void car_h_31(double *state, double *unused, double *out_2369687642565727187);
void car_H_31(double *state, double *unused, double *out_6246195397225974680);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}