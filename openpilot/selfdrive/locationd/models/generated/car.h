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
void car_err_fun(double *nom_x, double *delta_x, double *out_8231433882789181109);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_6808212849895156321);
void car_H_mod_fun(double *state, double *out_8365345923969050842);
void car_f_fun(double *state, double dt, double *out_7708077184485017195);
void car_F_fun(double *state, double dt, double *out_3785768738984757026);
void car_h_25(double *state, double *unused, double *out_759741153860531858);
void car_H_25(double *state, double *unused, double *out_5177706324555835934);
void car_h_24(double *state, double *unused, double *out_1981434580196928117);
void car_H_24(double *state, double *unused, double *out_3000491900948685961);
void car_h_30(double *state, double *unused, double *out_4397190682114554208);
void car_H_30(double *state, double *unused, double *out_2659373366048587307);
void car_h_26(double *state, double *unused, double *out_207385383294080928);
void car_H_26(double *state, double *unused, double *out_8919209643429892158);
void car_h_27(double *state, double *unused, double *out_408002647215609879);
void car_H_27(double *state, double *unused, double *out_4834136677849012218);
void car_h_29(double *state, double *unused, double *out_9047880123934151763);
void car_H_29(double *state, double *unused, double *out_2149142021734195123);
void car_h_28(double *state, double *unused, double *out_3220554750485463262);
void car_H_28(double *state, double *unused, double *out_7231541038803725697);
void car_h_31(double *state, double *unused, double *out_2033450576010611810);
void car_H_31(double *state, double *unused, double *out_8901326328046307982);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}