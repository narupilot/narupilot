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
void car_err_fun(double *nom_x, double *delta_x, double *out_7111899011045734060);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_9086114906476066855);
void car_H_mod_fun(double *state, double *out_2581589080508053436);
void car_f_fun(double *state, double dt, double *out_644005628067949189);
void car_F_fun(double *state, double dt, double *out_7169217509030640563);
void car_h_25(double *state, double *unused, double *out_3572588718817372445);
void car_H_25(double *state, double *unused, double *out_7376419923435922545);
void car_h_24(double *state, double *unused, double *out_195903384158764338);
void car_H_24(double *state, double *unused, double *out_8897674551268129505);
void car_h_30(double *state, double *unused, double *out_3847782781101878334);
void car_H_30(double *state, double *unused, double *out_4858086964928673918);
void car_h_26(double *state, double *unused, double *out_3244466896425400817);
void car_H_26(double *state, double *unused, double *out_7328820831399572847);
void car_h_27(double *state, double *unused, double *out_2629078865915710010);
void car_H_27(double *state, double *unused, double *out_4367864508345595962);
void car_h_29(double *state, double *unused, double *out_2904272928200215899);
void car_H_29(double *state, double *unused, double *out_7052859164460413057);
void car_h_28(double *state, double *unused, double *out_7630752133576555655);
void car_H_28(double *state, double *unused, double *out_9016489436025739308);
void car_h_31(double *state, double *unused, double *out_6234277878173637287);
void car_H_31(double *state, double *unused, double *out_6702612729166221371);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}