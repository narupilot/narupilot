#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_5739773789850553586);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_7952521156971530901);
void pose_H_mod_fun(double *state, double *out_4157267903049661859);
void pose_f_fun(double *state, double dt, double *out_134056387165890825);
void pose_F_fun(double *state, double dt, double *out_4412463880987151555);
void pose_h_4(double *state, double *unused, double *out_3683975828565439346);
void pose_H_4(double *state, double *unused, double *out_3944273935922750691);
void pose_h_10(double *state, double *unused, double *out_6947736293403550602);
void pose_H_10(double *state, double *unused, double *out_1879751171382999424);
void pose_h_13(double *state, double *unused, double *out_8671982276493529351);
void pose_H_13(double *state, double *unused, double *out_732000110590417890);
void pose_h_14(double *state, double *unused, double *out_6023294985553620560);
void pose_H_14(double *state, double *unused, double *out_18966920416733838);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}