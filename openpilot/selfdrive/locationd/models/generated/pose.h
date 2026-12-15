#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_2692441494163980892);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_7287541536946416109);
void pose_H_mod_fun(double *state, double *out_6815634595070329850);
void pose_f_fun(double *state, double dt, double *out_8747140964592593259);
void pose_F_fun(double *state, double dt, double *out_405932609408357986);
void pose_h_4(double *state, double *unused, double *out_1101654267632295351);
void pose_H_4(double *state, double *unused, double *out_6478591093600141031);
void pose_h_10(double *state, double *unused, double *out_6891784684366072894);
void pose_H_10(double *state, double *unused, double *out_4737891820136727024);
void pose_h_13(double *state, double *unused, double *out_4887552861545207202);
void pose_H_13(double *state, double *unused, double *out_3266317268267808230);
void pose_h_14(double *state, double *unused, double *out_5670709793951633179);
void pose_H_14(double *state, double *unused, double *out_2515350237260656502);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}