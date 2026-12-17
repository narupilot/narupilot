#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_1238379461206333091);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_4305920598922162900);
void pose_H_mod_fun(double *state, double *out_3073803944124589155);
void pose_f_fun(double *state, double dt, double *out_2040415302563733794);
void pose_F_fun(double *state, double dt, double *out_5632339988251977988);
void pose_h_4(double *state, double *unused, double *out_1626469795642219184);
void pose_H_4(double *state, double *unused, double *out_2078714440914491580);
void pose_h_10(double *state, double *unused, double *out_55903748684044464);
void pose_H_10(double *state, double *unused, double *out_6268991071525744042);
void pose_h_13(double *state, double *unused, double *out_7503537591462324240);
void pose_H_13(double *state, double *unused, double *out_1755041022388032444);
void pose_h_14(double *state, double *unused, double *out_2772033354521973483);
void pose_H_14(double *state, double *unused, double *out_1004073991380880716);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}