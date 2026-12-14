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
void car_err_fun(double *nom_x, double *delta_x, double *out_6050684410105023684);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_8165320566064807545);
void car_H_mod_fun(double *state, double *out_820040557025714711);
void car_f_fun(double *state, double dt, double *out_6380975075898777143);
void car_F_fun(double *state, double dt, double *out_8464687553246840269);
void car_h_25(double *state, double *unused, double *out_6476467975730483459);
void car_H_25(double *state, double *unused, double *out_7055950197033834125);
void car_h_24(double *state, double *unused, double *out_6603692885177428255);
void car_H_24(double *state, double *unused, double *out_7900946805817529524);
void car_h_30(double *state, double *unused, double *out_8332826569725045807);
void car_H_30(double *state, double *unused, double *out_4474103535184100736);
void car_h_26(double *state, double *unused, double *out_1893920392081122781);
void car_H_26(double *state, double *unused, double *out_3314446878159777901);
void car_h_27(double *state, double *unused, double *out_5806563982619651020);
void car_H_27(double *state, double *unused, double *out_6648866846984525647);
void car_h_29(double *state, double *unused, double *out_3331153302064200162);
void car_H_29(double *state, double *unused, double *out_3963872190869708552);
void car_h_28(double *state, double *unused, double *out_7837634005567779786);
void car_H_28(double *state, double *unused, double *out_9046271207939239126);
void car_h_31(double *state, double *unused, double *out_4509717333730179832);
void car_H_31(double *state, double *unused, double *out_7086596158910794553);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}