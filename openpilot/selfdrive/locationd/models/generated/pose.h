#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_5166055530169340855);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_5941644565655746980);
void pose_H_mod_fun(double *state, double *out_2718791375783431140);
void pose_f_fun(double *state, double dt, double *out_1211815389012508863);
void pose_F_fun(double *state, double dt, double *out_8643315439228149675);
void pose_h_4(double *state, double *unused, double *out_7462015641826867957);
void pose_H_4(double *state, double *unused, double *out_1895835661145885224);
void pose_h_10(double *state, double *unused, double *out_1696253695475413038);
void pose_H_10(double *state, double *unused, double *out_529424968241057016);
void pose_h_13(double *state, double *unused, double *out_200685566485109395);
void pose_H_13(double *state, double *unused, double *out_5108109486478218025);
void pose_h_14(double *state, double *unused, double *out_7219077911193344521);
void pose_H_14(double *state, double *unused, double *out_1186952771149487072);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}