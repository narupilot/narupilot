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
void car_err_fun(double *nom_x, double *delta_x, double *out_883880447166929449);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_8482804516960215997);
void car_H_mod_fun(double *state, double *out_705863562485755068);
void car_f_fun(double *state, double dt, double *out_6682984729571819023);
void car_F_fun(double *state, double dt, double *out_4291446349494515033);
void car_h_25(double *state, double *unused, double *out_2985043947065497332);
void car_H_25(double *state, double *unused, double *out_5791159397404274883);
void car_h_24(double *state, double *unused, double *out_6717232363212460449);
void car_H_24(double *state, double *unused, double *out_6261616879447613607);
void car_h_30(double *state, double *unused, double *out_9205421129912511301);
void car_H_30(double *state, double *unused, double *out_8127888346177668535);
void car_h_26(double *state, double *unused, double *out_6636917622988342664);
void car_H_26(double *state, double *unused, double *out_8914081357431220509);
void car_h_27(double *state, double *unused, double *out_7986717214726342977);
void car_H_27(double *state, double *unused, double *out_8095261656347939864);
void car_h_29(double *state, double *unused, double *out_8261911277010848866);
void car_H_29(double *state, double *unused, double *out_8638119690492060719);
void car_h_28(double *state, double *unused, double *out_1587675697312493831);
void car_H_28(double *state, double *unused, double *out_3555720673422530145);
void car_h_31(double *state, double *unused, double *out_6965039445380314292);
void car_H_31(double *state, double *unused, double *out_5760513435527314455);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}