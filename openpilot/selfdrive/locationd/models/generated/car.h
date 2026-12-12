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
void car_err_fun(double *nom_x, double *delta_x, double *out_7691705335325642286);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_2702623331116085278);
void car_H_mod_fun(double *state, double *out_4884581101504915225);
void car_f_fun(double *state, double dt, double *out_2074708915158033698);
void car_F_fun(double *state, double dt, double *out_4392663271799311294);
void car_h_25(double *state, double *unused, double *out_8428717919017942527);
void car_H_25(double *state, double *unused, double *out_4308607124407322012);
void car_h_24(double *state, double *unused, double *out_8587856141474239916);
void car_H_24(double *state, double *unused, double *out_4919458061661873213);
void car_h_30(double *state, double *unused, double *out_4791268390763920177);
void car_H_30(double *state, double *unused, double *out_8836303454534930210);
void car_h_26(double *state, double *unused, double *out_5435478571042248411);
void car_H_26(double *state, double *unused, double *out_8050110443281378236);
void car_h_27(double *state, double *unused, double *out_2785988047936985692);
void car_H_27(double *state, double *unused, double *out_6612709383350986993);
void car_h_29(double *state, double *unused, double *out_4187952506087442660);
void car_H_29(double *state, double *unused, double *out_8326072110220538026);
void car_h_28(double *state, double *unused, double *out_5290792268511595444);
void car_H_28(double *state, double *unused, double *out_5038272946419483016);
void car_h_31(double *state, double *unused, double *out_968159154769054202);
void car_H_31(double *state, double *unused, double *out_8676318545514729712);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}