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
void car_err_fun(double *nom_x, double *delta_x, double *out_873865951364236480);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_7396670725618495881);
void car_H_mod_fun(double *state, double *out_8084292320994085648);
void car_f_fun(double *state, double dt, double *out_3345636138739485666);
void car_F_fun(double *state, double dt, double *out_5300612024212585440);
void car_h_25(double *state, double *unused, double *out_2274000096154205241);
void car_H_25(double *state, double *unused, double *out_3180600495809420808);
void car_h_24(double *state, double *unused, double *out_2139801647761800854);
void car_H_24(double *state, double *unused, double *out_7823468984911414488);
void car_h_30(double *state, double *unused, double *out_2352714220108029572);
void car_H_30(double *state, double *unused, double *out_7708296825937029006);
void car_h_26(double *state, double *unused, double *out_6856547679803565919);
void car_H_26(double *state, double *unused, double *out_6922103814683477032);
void car_h_27(double *state, double *unused, double *out_3368729774926751594);
void car_H_27(double *state, double *unused, double *out_8563683935972097699);
void car_h_29(double *state, double *unused, double *out_7196741648028750837);
void car_H_29(double *state, double *unused, double *out_7198065481622636822);
void car_h_28(double *state, double *unused, double *out_8370403042587597239);
void car_H_28(double *state, double *unused, double *out_5234435210057310571);
void car_h_31(double *state, double *unused, double *out_4890905782783379070);
void car_H_31(double *state, double *unused, double *out_7548311916916828508);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}