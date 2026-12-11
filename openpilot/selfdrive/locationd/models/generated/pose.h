#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_5518538032065638623);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_5590958098246989244);
void pose_H_mod_fun(double *state, double *out_4480435651531968892);
void pose_f_fun(double *state, double dt, double *out_3567735282031439414);
void pose_F_fun(double *state, double dt, double *out_6259850957698167674);
void pose_h_4(double *state, double *unused, double *out_3098303766082148897);
void pose_H_4(double *state, double *unused, double *out_7754657730322918145);
void pose_h_10(double *state, double *unused, double *out_3780954263502320191);
void pose_H_10(double *state, double *unused, double *out_9201799201373393849);
void pose_h_13(double *state, double *unused, double *out_1458698517197332862);
void pose_H_13(double *state, double *unused, double *out_4542383904990585344);
void pose_h_14(double *state, double *unused, double *out_5569052534086359543);
void pose_H_14(double *state, double *unused, double *out_3791416873983433616);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}