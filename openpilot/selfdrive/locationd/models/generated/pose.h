#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_2287629690128253903);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_5112917670223829612);
void pose_H_mod_fun(double *state, double *out_2070511115891261812);
void pose_f_fun(double *state, double dt, double *out_3255886105337486855);
void pose_F_fun(double *state, double dt, double *out_5400023632689666761);
void pose_h_4(double *state, double *unused, double *out_5904997821135056972);
void pose_H_4(double *state, double *unused, double *out_2445352876037242335);
void pose_h_10(double *state, double *unused, double *out_4552857672609264868);
void pose_H_10(double *state, double *unused, double *out_2564072530968029288);
void pose_h_13(double *state, double *unused, double *out_6487836223269687028);
void pose_H_13(double *state, double *unused, double *out_5165278332279458594);
void pose_h_14(double *state, double *unused, double *out_7750287675568422149);
void pose_H_14(double *state, double *unused, double *out_1517887980302242194);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}