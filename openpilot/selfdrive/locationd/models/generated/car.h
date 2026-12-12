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
void car_err_fun(double *nom_x, double *delta_x, double *out_7266420784197152941);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_5136974044776597142);
void car_H_mod_fun(double *state, double *out_2834924867196360260);
void car_f_fun(double *state, double dt, double *out_8838791935937068346);
void car_F_fun(double *state, double dt, double *out_2823205363225030958);
void car_h_25(double *state, double *unused, double *out_1947510049409058301);
void car_H_25(double *state, double *unused, double *out_1885803945167878051);
void car_h_24(double *state, double *unused, double *out_4972036228530879913);
void car_H_24(double *state, double *unused, double *out_1672121653634445085);
void car_h_30(double *state, double *unused, double *out_8735968767479820874);
void car_H_30(double *state, double *unused, double *out_2015142892311118121);
void car_h_26(double *state, double *unused, double *out_8132652882803343357);
void car_H_26(double *state, double *unused, double *out_5627307264041934275);
void car_h_27(double *state, double *unused, double *out_4984296100853390986);
void car_H_27(double *state, double *unused, double *out_4189906204111543032);
void car_h_29(double *state, double *unused, double *out_4709102038568885097);
void car_H_29(double *state, double *unused, double *out_1504911547996725937);
void car_h_28(double *state, double *unused, double *out_5927805953755053421);
void car_H_28(double *state, double *unused, double *out_3939638659415767814);
void car_h_31(double *state, double *unused, double *out_2305327509354654856);
void car_H_31(double *state, double *unused, double *out_1855157983290917623);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}