#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_492273600512734908);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_8407281318931278159);
void pose_H_mod_fun(double *state, double *out_6723437536627768986);
void pose_f_fun(double *state, double dt, double *out_4296598753248623051);
void pose_F_fun(double *state, double dt, double *out_8300217792148995060);
void pose_h_4(double *state, double *unused, double *out_3817639530133459314);
void pose_H_4(double *state, double *unused, double *out_2220924129430052356);
void pose_h_10(double *state, double *unused, double *out_2816111016099942292);
void pose_H_10(double *state, double *unused, double *out_7265272081507440162);
void pose_h_13(double *state, double *unused, double *out_6358790570682522076);
void pose_H_13(double *state, double *unused, double *out_991349695902280445);
void pose_h_14(double *state, double *unused, double *out_4875917183654411249);
void pose_H_14(double *state, double *unused, double *out_1742316726909432173);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}