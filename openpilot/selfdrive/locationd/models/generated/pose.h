#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_4613210162036569257);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_7447749999087069054);
void pose_H_mod_fun(double *state, double *out_4128614604960497918);
void pose_f_fun(double *state, double dt, double *out_5988790790535860293);
void pose_F_fun(double *state, double dt, double *out_2172268469831557481);
void pose_h_4(double *state, double *unused, double *out_2368109395889333198);
void pose_H_4(double *state, double *unused, double *out_4884369814953186574);
void pose_h_10(double *state, double *unused, double *out_8131447758466526908);
void pose_H_10(double *state, double *unused, double *out_6049438623309071577);
void pose_h_13(double *state, double *unused, double *out_77039546014042536);
void pose_H_13(double *state, double *unused, double *out_8096643640285519375);
void pose_h_14(double *state, double *unused, double *out_547629921559867843);
void pose_H_14(double *state, double *unused, double *out_8847610671292671103);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}