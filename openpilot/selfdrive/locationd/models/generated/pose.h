#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_7566785040773826231);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_1826844359417866480);
void pose_H_mod_fun(double *state, double *out_509703437766899377);
void pose_f_fun(double *state, double dt, double *out_8596542661091979041);
void pose_F_fun(double *state, double dt, double *out_3471420682789089881);
void pose_h_4(double *state, double *unused, double *out_5651242551479684432);
void pose_H_4(double *state, double *unused, double *out_3517324472042065813);
void pose_h_10(double *state, double *unused, double *out_4750791957698053443);
void pose_H_10(double *state, double *unused, double *out_4261543653241185253);
void pose_h_13(double *state, double *unused, double *out_5071209468013188648);
void pose_H_13(double *state, double *unused, double *out_6729598297374398614);
void pose_h_14(double *state, double *unused, double *out_170600032958069413);
void pose_H_14(double *state, double *unused, double *out_7480565328381550342);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}