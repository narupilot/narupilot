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
void car_err_fun(double *nom_x, double *delta_x, double *out_1497174525277075198);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_8487686080788604555);
void car_H_mod_fun(double *state, double *out_7420381421412530379);
void car_f_fun(double *state, double dt, double *out_8808735201850729803);
void car_F_fun(double *state, double dt, double *out_720588711489723360);
void car_h_25(double *state, double *unused, double *out_2688332040827221291);
void car_H_25(double *state, double *unused, double *out_6116042311220558759);
void car_h_24(double *state, double *unused, double *out_8189922283026686553);
void car_H_24(double *state, double *unused, double *out_6519316131466215892);
void car_h_30(double *state, double *unused, double *out_7865472537997806966);
void car_H_30(double *state, double *unused, double *out_5986703364077318689);
void car_h_26(double *state, double *unused, double *out_4589624725250350377);
void car_H_26(double *state, double *unused, double *out_2374538992346502535);
void car_h_27(double *state, double *unused, double *out_7576989161412582974);
void car_H_27(double *state, double *unused, double *out_3811940052276893778);
void car_h_29(double *state, double *unused, double *out_6175024703262126006);
void car_H_29(double *state, double *unused, double *out_2098577325407342745);
void car_h_28(double *state, double *unused, double *out_6668627945173216411);
void car_H_28(double *state, double *unused, double *out_4062207596972668996);
void car_h_31(double *state, double *unused, double *out_4082503185523129645);
void car_H_31(double *state, double *unused, double *out_6146688273097519187);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}