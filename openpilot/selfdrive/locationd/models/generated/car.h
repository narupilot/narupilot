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
void car_err_fun(double *nom_x, double *delta_x, double *out_3951201347338615396);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_2731339541118982478);
void car_H_mod_fun(double *state, double *out_1950877382556952333);
void car_f_fun(double *state, double dt, double *out_5216790665359030873);
void car_F_fun(double *state, double dt, double *out_4751367056304257529);
void car_h_25(double *state, double *unused, double *out_241885420734815008);
void car_H_25(double *state, double *unused, double *out_2456211824757249045);
void car_h_24(double *state, double *unused, double *out_4639659732846573112);
void car_H_24(double *state, double *unused, double *out_9031783631348767146);
void car_h_30(double *state, double *unused, double *out_3856417877544556856);
void car_H_30(double *state, double *unused, double *out_9073841907460685816);
void car_h_26(double *state, double *unused, double *out_5047078750064979095);
void car_H_26(double *state, double *unused, double *out_1285291494116807179);
void car_h_27(double *state, double *unused, double *out_1223969514070113120);
void car_H_27(double *state, double *unused, double *out_7198138854448440889);
void car_h_29(double *state, double *unused, double *out_3253101992868079339);
void car_H_29(double *state, double *unused, double *out_8563610563146293632);
void car_h_28(double *state, double *unused, double *out_6225642781730958765);
void car_H_28(double *state, double *unused, double *out_402377110509359282);
void car_h_31(double *state, double *unused, double *out_7639387230019234177);
void car_H_31(double *state, double *unused, double *out_2486857786634209473);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}