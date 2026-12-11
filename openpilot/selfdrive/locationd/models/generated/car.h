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
void car_err_fun(double *nom_x, double *delta_x, double *out_3594975780453675664);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_4524688877995815509);
void car_H_mod_fun(double *state, double *out_3037247980644637471);
void car_f_fun(double *state, double dt, double *out_1323276279169332884);
void car_F_fun(double *state, double dt, double *out_934108353075012070);
void car_h_25(double *state, double *unused, double *out_7430164153475585795);
void car_H_25(double *state, double *unused, double *out_6560228630634129148);
void car_h_24(double *state, double *unused, double *out_4531134469958086585);
void car_H_24(double *state, double *unused, double *out_7544294501475442816);
void car_h_30(double *state, double *unused, double *out_1878862635550114639);
void car_H_30(double *state, double *unused, double *out_6430889683490889078);
void car_h_26(double *state, double *unused, double *out_3122810632110731006);
void car_H_26(double *state, double *unused, double *out_7217082694744441052);
void car_h_27(double *state, double *unused, double *out_6959250027164784615);
void car_H_27(double *state, double *unused, double *out_4256126371690464167);
void car_h_29(double *state, double *unused, double *out_1433192590613761502);
void car_H_29(double *state, double *unused, double *out_6941121027805281262);
void car_h_28(double *state, double *unused, double *out_1996870029483491383);
void car_H_28(double *state, double *unused, double *out_8904751299370607513);
void car_h_31(double *state, double *unused, double *out_3408208152132822137);
void car_H_31(double *state, double *unused, double *out_6590874592511089576);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}