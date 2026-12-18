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
void car_err_fun(double *nom_x, double *delta_x, double *out_8716857260326638235);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_5081240063605188863);
void car_H_mod_fun(double *state, double *out_7908704883844487747);
void car_f_fun(double *state, double dt, double *out_6264596459606371295);
void car_F_fun(double *state, double dt, double *out_471744364345137371);
void car_h_25(double *state, double *unused, double *out_8422225537255327243);
void car_H_25(double *state, double *unused, double *out_7142257121762280498);
void car_h_24(double *state, double *unused, double *out_3277909998713694964);
void car_H_24(double *state, double *unused, double *out_941224441911119072);
void car_h_30(double *state, double *unused, double *out_8573887143825341206);
void car_H_30(double *state, double *unused, double *out_2614560791634672300);
void car_h_26(double *state, double *unused, double *out_7060304826614357027);
void car_H_26(double *state, double *unused, double *out_3400753802888224274);
void car_h_27(double *state, double *unused, double *out_3768693814495177119);
void car_H_27(double *state, double *unused, double *out_4838154862818615517);
void car_h_29(double *state, double *unused, double *out_4871183662223364765);
void car_H_29(double *state, double *unused, double *out_3124792135949064484);
void car_h_28(double *state, double *unused, double *out_1645865249123861125);
void car_H_28(double *state, double *unused, double *out_1957606881120466090);
void car_h_31(double *state, double *unused, double *out_2143245885700175188);
void car_H_31(double *state, double *unused, double *out_7172903083639240926);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}