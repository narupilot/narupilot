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
void car_err_fun(double *nom_x, double *delta_x, double *out_1318375511767136276);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_8267434889440345591);
void car_H_mod_fun(double *state, double *out_989224247152912242);
void car_f_fun(double *state, double dt, double *out_3792429085616139485);
void car_F_fun(double *state, double dt, double *out_4848901655704637932);
void car_h_25(double *state, double *unused, double *out_3261671476445844864);
void car_H_25(double *state, double *unused, double *out_3805606595774956867);
void car_h_24(double *state, double *unused, double *out_563945835299592924);
void car_H_24(double *state, double *unused, double *out_5422458590294238358);
void car_h_30(double *state, double *unused, double *out_7292133102379183393);
void car_H_30(double *state, double *unused, double *out_8333302925902565065);
void car_h_26(double *state, double *unused, double *out_4016285289631726804);
void car_H_26(double *state, double *unused, double *out_7547109914649013091);
void car_h_27(double *state, double *unused, double *out_4205181329347507299);
void car_H_27(double *state, double *unused, double *out_7938677836006561640);
void car_h_29(double *state, double *unused, double *out_2358301507064371083);
void car_H_29(double *state, double *unused, double *out_7823071581588172881);
void car_h_28(double *state, double *unused, double *out_7241967380791839984);
void car_H_28(double *state, double *unused, double *out_5541273475051848161);
void car_h_31(double *state, double *unused, double *out_3536865538730350753);
void car_H_31(double *state, double *unused, double *out_8173318016882364567);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}