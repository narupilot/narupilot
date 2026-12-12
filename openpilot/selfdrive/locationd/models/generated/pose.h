#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_2074355473587177947);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_8479713805919659249);
void pose_H_mod_fun(double *state, double *out_6813480799754656653);
void pose_f_fun(double *state, double dt, double *out_7668001848431592148);
void pose_F_fun(double *state, double dt, double *out_6359455112014411434);
void pose_h_4(double *state, double *unused, double *out_6396964554167135976);
void pose_H_4(double *state, double *unused, double *out_2130880866303164689);
void pose_h_10(double *state, double *unused, double *out_6118498189227468590);
void pose_H_10(double *state, double *unused, double *out_3790834448149329816);
void pose_h_13(double *state, double *unused, double *out_8662195490701305961);
void pose_H_13(double *state, double *unused, double *out_1081392959029168112);
void pose_h_14(double *state, double *unused, double *out_6562021725077403942);
void pose_H_14(double *state, double *unused, double *out_5213669298598536985);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}