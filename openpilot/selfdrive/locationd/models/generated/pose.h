#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_5769582245341091425);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_6511930123792082588);
void pose_H_mod_fun(double *state, double *out_395487064654085752);
void pose_f_fun(double *state, double dt, double *out_1251761914024600716);
void pose_F_fun(double *state, double dt, double *out_4044101500815094470);
void pose_h_4(double *state, double *unused, double *out_3219747545048360308);
void pose_H_4(double *state, double *unused, double *out_7324009744344806558);
void pose_h_10(double *state, double *unused, double *out_7457400998086649218);
void pose_H_10(double *state, double *unused, double *out_5316857939423959508);
void pose_h_13(double *state, double *unused, double *out_1270360222846112281);
void pose_H_13(double *state, double *unused, double *out_7910460504032412257);
void pose_h_14(double *state, double *unused, double *out_1682712822166971256);
void pose_H_14(double *state, double *unused, double *out_6888893217699922959);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}