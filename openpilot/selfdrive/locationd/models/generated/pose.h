#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_1820184599928121934);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_6843856137643336165);
void pose_H_mod_fun(double *state, double *out_8475367882937907780);
void pose_f_fun(double *state, double dt, double *out_4395367096955574907);
void pose_F_fun(double *state, double dt, double *out_416192970212671719);
void pose_h_4(double *state, double *unused, double *out_7610439611422936558);
void pose_H_4(double *state, double *unused, double *out_6963755156496477400);
void pose_h_10(double *state, double *unused, double *out_7692679118672069640);
void pose_H_10(double *state, double *unused, double *out_9025795012627721225);
void pose_h_13(double *state, double *unused, double *out_3024280882074947862);
void pose_H_13(double *state, double *unused, double *out_646876051820223529);
void pose_h_14(double *state, double *unused, double *out_3538186461269376237);
void pose_H_14(double *state, double *unused, double *out_3000514300156992871);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}