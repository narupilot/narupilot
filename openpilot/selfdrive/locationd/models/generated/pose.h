#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_1815425020230448845);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_554352355437978139);
void pose_H_mod_fun(double *state, double *out_4710186225229194827);
void pose_f_fun(double *state, double dt, double *out_6279824333378999346);
void pose_F_fun(double *state, double dt, double *out_6528268115986572816);
void pose_h_4(double *state, double *unused, double *out_5343842603147131320);
void pose_H_4(double *state, double *unused, double *out_2816675321633418737);
void pose_h_10(double *state, double *unused, double *out_7530070331959391804);
void pose_H_10(double *state, double *unused, double *out_4754513373611951421);
void pose_h_13(double *state, double *unused, double *out_6551877495790919444);
void pose_H_13(double *state, double *unused, double *out_6028949146965751538);
void pose_h_14(double *state, double *unused, double *out_1257067311262817417);
void pose_H_14(double *state, double *unused, double *out_6779916177972903266);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}