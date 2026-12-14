#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_7236967904243192221);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_9222999015402735206);
void pose_H_mod_fun(double *state, double *out_7742197686374262343);
void pose_f_fun(double *state, double dt, double *out_2614093972001040279);
void pose_F_fun(double *state, double dt, double *out_3214632900700400864);
void pose_h_4(double *state, double *unused, double *out_685101237073851099);
void pose_H_4(double *state, double *unused, double *out_2589679301335181608);
void pose_h_10(double *state, double *unused, double *out_935185416193354525);
void pose_H_10(double *state, double *unused, double *out_2672792037235231643);
void pose_h_13(double *state, double *unused, double *out_3706234674744712966);
void pose_H_13(double *state, double *unused, double *out_622594523997151193);
void pose_h_14(double *state, double *unused, double *out_4466074311757982578);
void pose_H_14(double *state, double *unused, double *out_1373561555004302921);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}