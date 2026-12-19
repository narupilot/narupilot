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
void car_err_fun(double *nom_x, double *delta_x, double *out_6903869213992382516);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_1205518368799759587);
void car_H_mod_fun(double *state, double *out_310920592985976419);
void car_f_fun(double *state, double dt, double *out_2910890062515795914);
void car_F_fun(double *state, double dt, double *out_677691211630031018);
void car_h_25(double *state, double *unused, double *out_1989847233532852723);
void car_H_25(double *state, double *unused, double *out_3212128045659388729);
void car_h_24(double *state, double *unused, double *out_5591373134013151191);
void car_H_24(double *state, double *unused, double *out_345797553142934407);
void car_h_30(double *state, double *unused, double *out_8249400094093792043);
void car_H_30(double *state, double *unused, double *out_3704562295832228026);
void car_h_26(double *state, double *unused, double *out_3194581275822693794);
void car_H_26(double *state, double *unused, double *out_6953631364533444953);
void car_h_27(double *state, double *unused, double *out_7030696178907623719);
void car_H_27(double *state, double *unused, double *out_1529798984031803115);
void car_h_29(double *state, double *unused, double *out_6873509510556494574);
void car_H_29(double *state, double *unused, double *out_183563742837747918);
void car_h_28(double *state, double *unused, double *out_6414374627141082252);
void car_H_28(double *state, double *unused, double *out_5265962759907278492);
void car_h_31(double *state, double *unused, double *out_1832660565181723578);
void car_H_31(double *state, double *unused, double *out_3181482083782428301);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}