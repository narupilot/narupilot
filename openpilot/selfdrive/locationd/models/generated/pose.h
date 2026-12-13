#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_4086576654110710235);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_2313811691311446672);
void pose_H_mod_fun(double *state, double *out_2818180817553507094);
void pose_f_fun(double *state, double dt, double *out_6792618081935305749);
void pose_F_fun(double *state, double dt, double *out_4468061132135617107);
void pose_h_4(double *state, double *unused, double *out_8537951274355795930);
void pose_H_4(double *state, double *unused, double *out_8666262624305465815);
void pose_h_10(double *state, double *unused, double *out_3938211087776205721);
void pose_H_10(double *state, double *unused, double *out_174742734438696480);
void pose_h_13(double *state, double *unused, double *out_5297089715949622669);
void pose_H_13(double *state, double *unused, double *out_5453988798973133014);
void pose_h_14(double *state, double *unused, double *out_4183689480595321327);
void pose_H_14(double *state, double *unused, double *out_4703021767965981286);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}