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
void car_err_fun(double *nom_x, double *delta_x, double *out_2509070839209712549);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_3768952991866458458);
void car_H_mod_fun(double *state, double *out_3810016283237903910);
void car_f_fun(double *state, double dt, double *out_8681376032615430998);
void car_F_fun(double *state, double dt, double *out_9145078260975385589);
void car_h_25(double *state, double *unused, double *out_1390787926762889262);
void car_H_25(double *state, double *unused, double *out_8713708108422568750);
void car_h_24(double *state, double *unused, double *out_4870722044135288047);
void car_H_24(double *state, double *unused, double *out_1271033515433852430);
void car_h_30(double *state, double *unused, double *out_6372477330057783179);
void car_H_30(double *state, double *unused, double *out_4186011778294960552);
void car_h_26(double *state, double *unused, double *out_5971747307918574047);
void car_H_26(double *state, double *unused, double *out_4972204789548512526);
void car_h_27(double *state, double *unused, double *out_4796309977574196769);
void car_H_27(double *state, double *unused, double *out_6409605849478903769);
void car_h_29(double *state, double *unused, double *out_5769161445381305662);
void car_H_29(double *state, double *unused, double *out_4696243122609352736);
void car_h_28(double *state, double *unused, double *out_8648760828474509202);
void car_H_28(double *state, double *unused, double *out_6659873394174678987);
void car_h_31(double *state, double *unused, double *out_7557901966734023565);
void car_H_31(double *state, double *unused, double *out_4345996687315161050);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}