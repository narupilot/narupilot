#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_3237550773111334520);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_3063973759008196969);
void pose_H_mod_fun(double *state, double *out_6750804425115130763);
void pose_f_fun(double *state, double dt, double *out_6512684348627369644);
void pose_F_fun(double *state, double dt, double *out_284419392202089544);
void pose_h_4(double *state, double *unused, double *out_3919461643364784045);
void pose_H_4(double *state, double *unused, double *out_2751577982536599511);
void pose_h_10(double *state, double *unused, double *out_5937450005415768379);
void pose_H_10(double *state, double *unused, double *out_9169829939804023644);
void pose_h_13(double *state, double *unused, double *out_1237041105437169656);
void pose_H_13(double *state, double *unused, double *out_5963851807868932312);
void pose_h_14(double *state, double *unused, double *out_5217098553752413804);
void pose_H_14(double *state, double *unused, double *out_6714818838876084040);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}