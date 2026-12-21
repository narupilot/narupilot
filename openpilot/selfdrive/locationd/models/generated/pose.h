#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_8894239327667045058);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_209033784852755589);
void pose_H_mod_fun(double *state, double *out_4244796271207231996);
void pose_f_fun(double *state, double dt, double *out_3181674439865676717);
void pose_F_fun(double *state, double dt, double *out_4006367869255590431);
void pose_h_4(double *state, double *unused, double *out_9076835210232515653);
void pose_H_4(double *state, double *unused, double *out_2351285367611455906);
void pose_h_10(double *state, double *unused, double *out_9121688699159486496);
void pose_H_10(double *state, double *unused, double *out_8564583453205971163);
void pose_h_13(double *state, double *unused, double *out_4099168786328838370);
void pose_H_13(double *state, double *unused, double *out_5563559192943788707);
void pose_h_14(double *state, double *unused, double *out_5292866037937330696);
void pose_H_14(double *state, double *unused, double *out_6314526223950940435);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}