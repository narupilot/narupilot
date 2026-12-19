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
void car_err_fun(double *nom_x, double *delta_x, double *out_993648137783254005);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_7865385127722026296);
void car_H_mod_fun(double *state, double *out_6362360244461651133);
void car_f_fun(double *state, double dt, double *out_9018429233374203136);
void car_F_fun(double *state, double dt, double *out_3133880506173295804);
void car_h_25(double *state, double *unused, double *out_6758716959820024383);
void car_H_25(double *state, double *unused, double *out_4163045796274040678);
void car_h_24(double *state, double *unused, double *out_3706794100348763956);
void car_H_24(double *state, double *unused, double *out_6335695395279540244);
void car_h_30(double *state, double *unused, double *out_170889033343729220);
void car_H_30(double *state, double *unused, double *out_1644712837766792051);
void car_h_26(double *state, double *unused, double *out_774204918020206737);
void car_H_26(double *state, double *unused, double *out_7904549115148096902);
void car_h_27(double *state, double *unused, double *out_7702226812721686818);
void car_H_27(double *state, double *unused, double *out_7581238635507477829);
void car_h_29(double *state, double *unused, double *out_2104639784269322914);
void car_H_29(double *state, double *unused, double *out_8180510782087256692);
void car_h_28(double *state, double *unused, double *out_2700553545060841173);
void car_H_28(double *state, double *unused, double *out_6216880510521930441);
void car_h_31(double *state, double *unused, double *out_2105394465072996803);
void car_H_31(double *state, double *unused, double *out_8530757217381448378);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}