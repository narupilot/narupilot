#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_8921514170479155055);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_7911547645367653120);
void pose_H_mod_fun(double *state, double *out_3135318078644988717);
void pose_f_fun(double *state, double dt, double *out_9007615071942906172);
void pose_F_fun(double *state, double dt, double *out_3874482977025685510);
void pose_h_4(double *state, double *unused, double *out_1333804363009811473);
void pose_H_4(double *state, double *unused, double *out_4955016804551285578);
void pose_h_10(double *state, double *unused, double *out_5196582197889394339);
void pose_H_10(double *state, double *unused, double *out_9134759620814573652);
void pose_h_13(double *state, double *unused, double *out_3202212757983882531);
void pose_H_13(double *state, double *unused, double *out_1742742979218952777);
void pose_h_14(double *state, double *unused, double *out_7733083646342493289);
void pose_H_14(double *state, double *unused, double *out_991775948211801049);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}