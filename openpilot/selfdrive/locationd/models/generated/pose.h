#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_2418858679402390254);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_4489011675704747967);
void pose_H_mod_fun(double *state, double *out_2801159033030961951);
void pose_f_fun(double *state, double dt, double *out_3818361091335750514);
void pose_F_fun(double *state, double dt, double *out_632396403080427959);
void pose_h_4(double *state, double *unused, double *out_4556889594660187584);
void pose_H_4(double *state, double *unused, double *out_8649240839782920672);
void pose_h_10(double *state, double *unused, double *out_5236116393342167716);
void pose_H_10(double *state, double *unused, double *out_8651976508797861293);
void pose_h_13(double *state, double *unused, double *out_7086272772221719879);
void pose_H_13(double *state, double *unused, double *out_5436967014450587871);
void pose_h_14(double *state, double *unused, double *out_4679548760161401267);
void pose_H_14(double *state, double *unused, double *out_4685999983443436143);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}