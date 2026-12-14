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
void car_err_fun(double *nom_x, double *delta_x, double *out_2780041122828202691);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_2357206057898161314);
void car_H_mod_fun(double *state, double *out_4686045867228007714);
void car_f_fun(double *state, double dt, double *out_8469875044460827544);
void car_F_fun(double *state, double dt, double *out_5570629348350297757);
void car_h_25(double *state, double *unused, double *out_6391045138441808010);
void car_H_25(double *state, double *unused, double *out_6967384604079944497);
void car_h_24(double *state, double *unused, double *out_5490763375861718770);
void car_H_24(double *state, double *unused, double *out_2147063099423956234);
void car_h_30(double *state, double *unused, double *out_5692104956965927745);
void car_H_30(double *state, double *unused, double *out_6838045656936704427);
void car_h_26(double *state, double *unused, double *out_4524361155889786008);
void car_H_26(double *state, double *unused, double *out_3225881285205888273);
void car_h_27(double *state, double *unused, double *out_611717565351257769);
void car_H_27(double *state, double *unused, double *out_4663282345136279516);
void car_h_29(double *state, double *unused, double *out_8504657060235781128);
void car_H_29(double *state, double *unused, double *out_7348277001251096611);
void car_h_28(double *state, double *unused, double *out_4389955702309587876);
void car_H_28(double *state, double *unused, double *out_2265877984181566037);
void car_h_31(double *state, double *unused, double *out_2529361662013306358);
void car_H_31(double *state, double *unused, double *out_6998030565956904925);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}