#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_6705013030222066122);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_4957628118064432280);
void pose_H_mod_fun(double *state, double *out_6379878568986691961);
void pose_f_fun(double *state, double dt, double *out_4653236079524416200);
void pose_F_fun(double *state, double dt, double *out_4679187539924506332);
void pose_h_4(double *state, double *unused, double *out_6302854792028730619);
void pose_H_4(double *state, double *unused, double *out_7577826050869590065);
void pose_h_10(double *state, double *unused, double *out_3859245835407653307);
void pose_H_10(double *state, double *unused, double *out_3562441126355049097);
void pose_h_13(double *state, double *unused, double *out_1801363886957492976);
void pose_H_13(double *state, double *unused, double *out_7656644197507628750);
void pose_h_14(double *state, double *unused, double *out_2751889217425676836);
void pose_H_14(double *state, double *unused, double *out_6905677166500477022);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}