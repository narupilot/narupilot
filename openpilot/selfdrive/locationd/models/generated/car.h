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
void car_err_fun(double *nom_x, double *delta_x, double *out_2967480805352123401);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_8799378767627234249);
void car_H_mod_fun(double *state, double *out_4616216842486704388);
void car_f_fun(double *state, double dt, double *out_6621064343419494053);
void car_F_fun(double *state, double dt, double *out_6678324851717211807);
void car_h_25(double *state, double *unused, double *out_4941034651013243308);
void car_H_25(double *state, double *unused, double *out_2767297831033264517);
void car_h_24(double *state, double *unused, double *out_7691421782389614991);
void car_H_24(double *state, double *unused, double *out_6749620982431032415);
void car_h_30(double *state, double *unused, double *out_5624436771942259123);
void car_H_30(double *state, double *unused, double *out_4149392510458352238);
void car_h_26(double *state, double *unused, double *out_6227752656618736640);
void car_H_26(double *state, double *unused, double *out_6508801149907320741);
void car_h_27(double *state, double *unused, double *out_8504036155035462663);
void car_H_27(double *state, double *unused, double *out_1974629198657927327);
void car_h_29(double *state, double *unused, double *out_8661222823386591808);
void car_H_29(double *state, double *unused, double *out_261266471788376294);
void car_h_28(double *state, double *unused, double *out_960738746667248188);
void car_H_28(double *state, double *unused, double *out_4821132545281154280);
void car_h_31(double *state, double *unused, double *out_5009048741432568316);
void car_H_31(double *state, double *unused, double *out_2736651869156304089);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}