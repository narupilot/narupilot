#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_7903346755016164896);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_6715046022658457181);
void pose_H_mod_fun(double *state, double *out_2482477466230203495);
void pose_f_fun(double *state, double dt, double *out_6111875696452436231);
void pose_F_fun(double *state, double dt, double *out_1710485008141393867);
void pose_h_4(double *state, double *unused, double *out_3495588722712777571);
void pose_H_4(double *state, double *unused, double *out_3809390820349940723);
void pose_h_10(double *state, double *unused, double *out_6014912245565201652);
void pose_H_10(double *state, double *unused, double *out_8130427277184084409);
void pose_h_13(double *state, double *unused, double *out_8708295660516134750);
void pose_H_13(double *state, double *unused, double *out_597116995017607922);
void pose_h_14(double *state, double *unused, double *out_6170884841742085617);
void pose_H_14(double *state, double *unused, double *out_153850035989543806);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}