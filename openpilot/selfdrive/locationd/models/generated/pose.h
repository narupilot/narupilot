#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_1047835083163524999);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_6178636040404027364);
void pose_H_mod_fun(double *state, double *out_8112518122659687687);
void pose_f_fun(double *state, double dt, double *out_7367964351014181462);
void pose_F_fun(double *state, double dt, double *out_6880794432536001661);
void pose_h_4(double *state, double *unused, double *out_9036437147975180659);
void pose_H_4(double *state, double *unused, double *out_3405703271359143123);
void pose_h_10(double *state, double *unused, double *out_1830971771362818292);
void pose_H_10(double *state, double *unused, double *out_8579283686614738609);
void pose_h_13(double *state, double *unused, double *out_2884346219082340034);
void pose_H_13(double *state, double *unused, double *out_7239458734661667147);
void pose_h_14(double *state, double *unused, double *out_5519604347041240237);
void pose_H_14(double *state, double *unused, double *out_6488491703654515419);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}