#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_8836267823777294652);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_8510600172715604024);
void pose_H_mod_fun(double *state, double *out_1910080218988305774);
void pose_f_fun(double *state, double dt, double *out_5557128831516604694);
void pose_F_fun(double *state, double dt, double *out_4022285813374726247);
void pose_h_4(double *state, double *unused, double *out_4549683365654769465);
void pose_H_4(double *state, double *unused, double *out_7523679434807561350);
void pose_h_10(double *state, double *unused, double *out_1888263685558288539);
void pose_H_10(double *state, double *unused, double *out_6760192383215279875);
void pose_h_13(double *state, double *unused, double *out_7273120736712960615);
void pose_H_13(double *state, double *unused, double *out_4311405609475228549);
void pose_h_14(double *state, double *unused, double *out_6386865286358338515);
void pose_H_14(double *state, double *unused, double *out_3560438578468076821);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}