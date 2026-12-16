#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_7127223549108107455);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_6886611298692944914);
void pose_H_mod_fun(double *state, double *out_7485295890266503584);
void pose_f_fun(double *state, double dt, double *out_4665036107216725204);
void pose_F_fun(double *state, double dt, double *out_5283368177882046741);
void pose_h_4(double *state, double *unused, double *out_3836760809185555226);
void pose_H_4(double *state, double *unused, double *out_1637214083514544863);
void pose_h_10(double *state, double *unused, double *out_8145883059547437443);
void pose_H_10(double *state, double *unused, double *out_7328903073300028279);
void pose_h_13(double *state, double *unused, double *out_7956156380536800283);
void pose_H_13(double *state, double *unused, double *out_4849487908846877664);
void pose_h_14(double *state, double *unused, double *out_1896178452111237841);
void pose_H_14(double *state, double *unused, double *out_5600454939854029392);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}