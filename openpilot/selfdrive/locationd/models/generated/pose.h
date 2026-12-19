#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_1275247134684248613);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_4833818178346226065);
void pose_H_mod_fun(double *state, double *out_5788905121898378462);
void pose_f_fun(double *state, double dt, double *out_1273477125474368124);
void pose_F_fun(double *state, double dt, double *out_2456521405459876388);
void pose_h_4(double *state, double *unused, double *out_1443871871263512241);
void pose_H_4(double *state, double *unused, double *out_5034744119843665855);
void pose_h_10(double *state, double *unused, double *out_4954285993902252844);
void pose_H_10(double *state, double *unused, double *out_4131724620586597219);
void pose_h_13(double *state, double *unused, double *out_456194144531048951);
void pose_H_13(double *state, double *unused, double *out_2575887088473035074);
void pose_h_14(double *state, double *unused, double *out_7867934908533828210);
void pose_H_14(double *state, double *unused, double *out_1071503263504181326);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}