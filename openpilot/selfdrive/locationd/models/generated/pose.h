#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_1589697277853998242);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_3457364781121344120);
void pose_H_mod_fun(double *state, double *out_3379468287080003591);
void pose_f_fun(double *state, double dt, double *out_2011945001812704732);
void pose_F_fun(double *state, double dt, double *out_6614841611086795745);
void pose_h_4(double *state, double *unused, double *out_3719962410212591294);
void pose_H_4(double *state, double *unused, double *out_1773050097959077144);
void pose_h_10(double *state, double *unused, double *out_5262520570011586669);
void pose_H_10(double *state, double *unused, double *out_3353872335058944553);
void pose_h_13(double *state, double *unused, double *out_7240358083194911393);
void pose_H_13(double *state, double *unused, double *out_2060705365343446880);
void pose_h_14(double *state, double *unused, double *out_7456693343923245582);
void pose_H_14(double *state, double *unused, double *out_1309738334336295152);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}