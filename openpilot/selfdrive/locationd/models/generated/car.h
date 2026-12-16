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
void car_err_fun(double *nom_x, double *delta_x, double *out_7794589300824606592);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_6524974622896966785);
void car_H_mod_fun(double *state, double *out_7241446563071138156);
void car_f_fun(double *state, double dt, double *out_6655823260699430338);
void car_F_fun(double *state, double dt, double *out_5824487522042971605);
void car_h_25(double *state, double *unused, double *out_7924053897492147072);
void car_H_25(double *state, double *unused, double *out_5094287625793757744);
void car_h_24(double *state, double *unused, double *out_5994745403741343002);
void car_H_24(double *state, double *unused, double *out_4124391261846598647);
void car_h_30(double *state, double *unused, double *out_2641417525463355359);
void car_H_30(double *state, double *unused, double *out_4964948678650517674);
void car_h_26(double *state, double *unused, double *out_8390028774958219529);
void car_H_26(double *state, double *unused, double *out_1352784306919701520);
void car_h_27(double *state, double *unused, double *out_2438969866151314617);
void car_H_27(double *state, double *unused, double *out_2790185366850092763);
void car_h_29(double *state, double *unused, double *out_6076419394405336967);
void car_H_29(double *state, double *unused, double *out_1076822639980541730);
void car_h_28(double *state, double *unused, double *out_8081699737232271452);
void car_H_28(double *state, double *unused, double *out_4005576377088988844);
void car_h_31(double *state, double *unused, double *out_4976327907136662111);
void car_H_31(double *state, double *unused, double *out_5124933587670718172);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}