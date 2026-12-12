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
void car_err_fun(double *nom_x, double *delta_x, double *out_1283838298266752204);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_8707214039959893947);
void car_H_mod_fun(double *state, double *out_1255175167951420675);
void car_f_fun(double *state, double dt, double *out_8243455252818347095);
void car_F_fun(double *state, double dt, double *out_5570958764818356132);
void car_h_25(double *state, double *unused, double *out_5528313529108466725);
void car_H_25(double *state, double *unused, double *out_7938013057960816562);
void car_h_24(double *state, double *unused, double *out_480940934248790159);
void car_H_24(double *state, double *unused, double *out_7093016449177121163);
void car_h_30(double *state, double *unused, double *out_5803507591392972614);
void car_H_30(double *state, double *unused, double *out_5419680099453567935);
void car_h_26(double *state, double *unused, double *out_801834323732126969);
void car_H_26(double *state, double *unused, double *out_6767227696874678830);
void car_h_27(double *state, double *unused, double *out_2923908208299769074);
void car_H_27(double *state, double *unused, double *out_3196086028269624718);
void car_h_29(double *state, double *unused, double *out_9079355404140429203);
void car_H_29(double *state, double *unused, double *out_4909448755139175751);
void car_h_28(double *state, double *unused, double *out_2417959027586261489);
void car_H_28(double *state, double *unused, double *out_8454896301500845291);
void car_h_31(double *state, double *unused, double *out_5685500197459595870);
void car_H_31(double *state, double *unused, double *out_7907367096083856134);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}