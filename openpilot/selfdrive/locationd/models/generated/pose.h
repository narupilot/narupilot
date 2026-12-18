#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_3102594283202967119);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_9134747426446697539);
void pose_H_mod_fun(double *state, double *out_905162334337647907);
void pose_f_fun(double *state, double dt, double *out_3882643567008549189);
void pose_F_fun(double *state, double dt, double *out_3951232576626748020);
void pose_h_4(double *state, double *unused, double *out_466308818665099333);
void pose_H_4(double *state, double *unused, double *out_4179384413128597160);
void pose_h_10(double *state, double *unused, double *out_2838711724688825559);
void pose_H_10(double *state, double *unused, double *out_3851400673181539340);
void pose_h_13(double *state, double *unused, double *out_3605811707127408484);
void pose_H_13(double *state, double *unused, double *out_967110587796264359);
void pose_h_14(double *state, double *unused, double *out_2818603409717167197);
void pose_H_14(double *state, double *unused, double *out_216143556789112631);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}