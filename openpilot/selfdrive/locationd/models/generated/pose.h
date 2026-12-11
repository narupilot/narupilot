#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_6183796699544871779);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_2133679636927199807);
void pose_H_mod_fun(double *state, double *out_4163772747828227652);
void pose_f_fun(double *state, double dt, double *out_7581982275064585671);
void pose_F_fun(double *state, double dt, double *out_3970097750128812618);
void pose_h_4(double *state, double *unused, double *out_6076762688764814902);
void pose_H_4(double *state, double *unused, double *out_5338609659823502622);
void pose_h_10(double *state, double *unused, double *out_5614349297616994424);
void pose_H_10(double *state, double *unused, double *out_9053819756427383878);
void pose_h_13(double *state, double *unused, double *out_825797254032903095);
void pose_H_13(double *state, double *unused, double *out_8550883485155835423);
void pose_h_14(double *state, double *unused, double *out_8018826241392629137);
void pose_H_14(double *state, double *unused, double *out_9144893557546564465);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}