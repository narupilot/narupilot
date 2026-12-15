#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_8910608859228771614);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_8687137488372292916);
void pose_H_mod_fun(double *state, double *out_617853756814449547);
void pose_f_fun(double *state, double dt, double *out_4170047847073633431);
void pose_F_fun(double *state, double dt, double *out_6017131485704821305);
void pose_h_4(double *state, double *unused, double *out_3037492560973354732);
void pose_H_4(double *state, double *unused, double *out_5230228049937509174);
void pose_h_10(double *state, double *unused, double *out_8591364972271128512);
void pose_H_10(double *state, double *unused, double *out_1434457605498907319);
void pose_h_13(double *state, double *unused, double *out_2618454718850776065);
void pose_H_13(double *state, double *unused, double *out_2017954224605176373);
void pose_h_14(double *state, double *unused, double *out_1551342955337979390);
void pose_H_14(double *state, double *unused, double *out_1266987193598024645);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}