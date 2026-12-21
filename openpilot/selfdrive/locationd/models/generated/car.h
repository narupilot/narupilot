#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void car_update_25(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_24(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_30(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_26(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_27(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_29(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_28(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_31(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_err_fun(double *nom_x, double *delta_x, double *out_3135776570064121239);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_3690625294317265753);
void car_H_mod_fun(double *state, double *out_7014925284732311275);
void car_f_fun(double *state, double dt, double *out_1699048819769621190);
void car_F_fun(double *state, double dt, double *out_186503174711750544);
void car_h_25(double *state, double *unused, double *out_7074446802812447529);
void car_H_25(double *state, double *unused, double *out_7964046206760793484);
void car_h_24(double *state, double *unused, double *out_258351115541958389);
void car_H_24(double *state, double *unused, double *out_8256990082969889570);
void car_h_30(double *state, double *unused, double *out_6799252740527941640);
void car_H_30(double *state, double *unused, double *out_3566007525457141377);
void car_h_26(double *state, double *unused, double *out_7402568625204419157);
void car_H_26(double *state, double *unused, double *out_4222542887886737260);
void car_h_27(double *state, double *unused, double *out_8764894637548128489);
void car_H_27(double *state, double *unused, double *out_5740770837257566288);
void car_h_29(double *state, double *unused, double *out_1788909941276899768);
void car_H_29(double *state, double *unused, double *out_3055776181142749193);
void car_h_28(double *state, double *unused, double *out_4029745900581592506);
void car_H_28(double *state, double *unused, double *out_8138175198212279767);
void car_h_31(double *state, double *unused, double *out_6917260134461318384);
void car_H_31(double *state, double *unused, double *out_7994692168637753912);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}