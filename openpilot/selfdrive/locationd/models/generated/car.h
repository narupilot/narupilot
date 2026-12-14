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
void car_err_fun(double *nom_x, double *delta_x, double *out_3190792166518545862);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_1869675545361676848);
void car_H_mod_fun(double *state, double *out_3110623936890215833);
void car_f_fun(double *state, double dt, double *out_4483839259069180598);
void car_F_fun(double *state, double dt, double *out_958964065210393054);
void car_h_25(double *state, double *unused, double *out_3764572394222873951);
void car_H_25(double *state, double *unused, double *out_8014315762074880673);
void car_h_24(double *state, double *unused, double *out_769578719252591488);
void car_H_24(double *state, double *unused, double *out_3856856505043152842);
void car_h_30(double *state, double *unused, double *out_908979051046000066);
void car_H_30(double *state, double *unused, double *out_3515737970143054188);
void car_h_26(double *state, double *unused, double *out_4092694216614845579);
void car_H_26(double *state, double *unused, double *out_4272812443200824449);
void car_h_27(double *state, double *unused, double *out_1056662845974186783);
void car_H_27(double *state, double *unused, double *out_5690501281943479099);
void car_h_29(double *state, double *unused, double *out_1213849514325315928);
void car_H_29(double *state, double *unused, double *out_7403864008813030132);
void car_h_28(double *state, double *unused, double *out_6019042843655480015);
void car_H_28(double *state, double *unused, double *out_5960481047826990910);
void car_h_31(double *state, double *unused, double *out_4732088287040866041);
void car_H_31(double *state, double *unused, double *out_8044961723951841101);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}