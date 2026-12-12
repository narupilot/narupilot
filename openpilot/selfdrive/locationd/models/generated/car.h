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
void car_err_fun(double *nom_x, double *delta_x, double *out_8108296026876833523);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_2792167172076692225);
void car_H_mod_fun(double *state, double *out_8050302950156419644);
void car_f_fun(double *state, double dt, double *out_7053446020987664971);
void car_F_fun(double *state, double dt, double *out_2672317414707976563);
void car_h_25(double *state, double *unused, double *out_3597047787365699212);
void car_H_25(double *state, double *unused, double *out_5903144012879039232);
void car_h_24(double *state, double *unused, double *out_7734632832181748334);
void car_H_24(double *state, double *unused, double *out_1082822508223050969);
void car_h_30(double *state, double *unused, double *out_7086431029523179963);
void car_H_30(double *state, double *unused, double *out_5773805065735799162);
void car_h_26(double *state, double *unused, double *out_1208145541964464875);
void car_H_26(double *state, double *unused, double *out_2161640694004983008);
void car_h_27(double *state, double *unused, double *out_7013321077014769228);
void car_H_27(double *state, double *unused, double *out_3599041753935374251);
void car_h_29(double *state, double *unused, double *out_7689746914199657480);
void car_H_29(double *state, double *unused, double *out_6284036410050191346);
void car_h_28(double *state, double *unused, double *out_5034381479280933242);
void car_H_28(double *state, double *unused, double *out_3196719990003707356);
void car_h_31(double *state, double *unused, double *out_3173787438984651724);
void car_H_31(double *state, double *unused, double *out_5933789974755999660);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}