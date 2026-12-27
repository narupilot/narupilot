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
void car_err_fun(double *nom_x, double *delta_x, double *out_8474987902139287610);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_8736364294511265944);
void car_H_mod_fun(double *state, double *out_6238098275045203291);
void car_f_fun(double *state, double dt, double *out_8251209874181350247);
void car_F_fun(double *state, double dt, double *out_2028267375487895450);
void car_h_25(double *state, double *unused, double *out_4442844883586242043);
void car_H_25(double *state, double *unused, double *out_4287307765690488520);
void car_h_24(double *state, double *unused, double *out_3276355405391505331);
void car_H_24(double *state, double *unused, double *out_729382166888165384);
void car_h_30(double *state, double *unused, double *out_8186520966081366951);
void car_H_30(double *state, double *unused, double *out_8815004095818096718);
void car_h_26(double *state, double *unused, double *out_2610877934316850323);
void car_H_26(double *state, double *unused, double *out_8028811084564544744);
void car_h_27(double *state, double *unused, double *out_558828384074603602);
void car_H_27(double *state, double *unused, double *out_7456976666091029987);
void car_h_29(double *state, double *unused, double *out_7204436872746068839);
void car_H_29(double *state, double *unused, double *out_8304772751503704534);
void car_h_28(double *state, double *unused, double *out_4984189299372835135);
void car_H_28(double *state, double *unused, double *out_6341142479938378283);
void car_h_31(double *state, double *unused, double *out_2992213490957358876);
void car_H_31(double *state, double *unused, double *out_8655019186797896220);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}