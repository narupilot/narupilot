#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_1683509385931484428);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_1728687685028474845);
void pose_H_mod_fun(double *state, double *out_6648201149779981348);
void pose_f_fun(double *state, double dt, double *out_4047360428303315914);
void pose_F_fun(double *state, double dt, double *out_2367392283246272583);
void pose_h_4(double *state, double *unused, double *out_4695411759131680794);
void pose_H_4(double *state, double *unused, double *out_2932814909388416582);
void pose_h_10(double *state, double *unused, double *out_3099941036276442254);
void pose_H_10(double *state, double *unused, double *out_4247548256565875186);
void pose_h_13(double *state, double *unused, double *out_1797732272896816676);
void pose_H_13(double *state, double *unused, double *out_7903297956004434105);
void pose_h_14(double *state, double *unused, double *out_5050286489041627101);
void pose_H_14(double *state, double *unused, double *out_6896055765727901111);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}