#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_1228029917312513661);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_5797681368415840645);
void pose_H_mod_fun(double *state, double *out_4339840105360460524);
void pose_f_fun(double *state, double dt, double *out_2409366203922984952);
void pose_F_fun(double *state, double dt, double *out_5195421205735266431);
void pose_h_4(double *state, double *unused, double *out_1786236727973920695);
void pose_H_4(double *state, double *unused, double *out_8954385583310010357);
void pose_h_10(double *state, double *unused, double *out_7143053268540141775);
void pose_H_10(double *state, double *unused, double *out_5993477435300446600);
void pose_h_13(double *state, double *unused, double *out_496758055709492925);
void pose_H_13(double *state, double *unused, double *out_5742111757977677556);
void pose_h_14(double *state, double *unused, double *out_5913871176754086513);
void pose_H_14(double *state, double *unused, double *out_4991144726970525828);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}