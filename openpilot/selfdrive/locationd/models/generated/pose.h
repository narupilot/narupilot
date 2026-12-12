#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_2501099261638894042);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_3713610157029937745);
void pose_H_mod_fun(double *state, double *out_4652431624155897906);
void pose_f_fun(double *state, double dt, double *out_6357374974627678679);
void pose_F_fun(double *state, double dt, double *out_4675095858530254124);
void pose_h_4(double *state, double *unused, double *out_4901226430866123246);
void pose_H_4(double *state, double *unused, double *out_8641794064514572975);
void pose_h_10(double *state, double *unused, double *out_294084899807659839);
void pose_H_10(double *state, double *unused, double *out_6985333873524200170);
void pose_h_13(double *state, double *unused, double *out_1907979608778405234);
void pose_H_13(double *state, double *unused, double *out_5429520239182240174);
void pose_h_14(double *state, double *unused, double *out_4361710518698395519);
void pose_H_14(double *state, double *unused, double *out_4678553208175088446);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}