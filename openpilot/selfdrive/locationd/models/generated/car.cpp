#include "car.h"

namespace {
#define DIM 9
#define EDIM 9
#define MEDIM 9
typedef void (*Hfun)(double *, double *, double *);

double rotational_inertia;

void set_rotational_inertia(double x){ rotational_inertia = x;}

double center_to_front;

void set_center_to_front(double x){ center_to_front = x;}

double center_to_rear;

void set_center_to_rear(double x){ center_to_rear = x;}

double stiffness_front;

void set_stiffness_front(double x){ stiffness_front = x;}

double stiffness_rear;

void set_stiffness_rear(double x){ stiffness_rear = x;}
const static double MAHA_THRESH_25 = 3.8414588206941227;
const static double MAHA_THRESH_24 = 5.991464547107981;
const static double MAHA_THRESH_30 = 3.8414588206941227;
const static double MAHA_THRESH_26 = 3.8414588206941227;
const static double MAHA_THRESH_27 = 3.8414588206941227;
const static double MAHA_THRESH_29 = 3.8414588206941227;
const static double MAHA_THRESH_28 = 3.8414588206941227;
const static double MAHA_THRESH_31 = 3.8414588206941227;

/******************************************************************************
 *                      Code generated with SymPy 1.14.0                      *
 *                                                                            *
 *              See http://www.sympy.org/ for more information.               *
 *                                                                            *
 *                         This file is part of 'ekf'                         *
 ******************************************************************************/
void err_fun(double *nom_x, double *delta_x, double *out_7111899011045734060) {
   out_7111899011045734060[0] = delta_x[0] + nom_x[0];
   out_7111899011045734060[1] = delta_x[1] + nom_x[1];
   out_7111899011045734060[2] = delta_x[2] + nom_x[2];
   out_7111899011045734060[3] = delta_x[3] + nom_x[3];
   out_7111899011045734060[4] = delta_x[4] + nom_x[4];
   out_7111899011045734060[5] = delta_x[5] + nom_x[5];
   out_7111899011045734060[6] = delta_x[6] + nom_x[6];
   out_7111899011045734060[7] = delta_x[7] + nom_x[7];
   out_7111899011045734060[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_9086114906476066855) {
   out_9086114906476066855[0] = -nom_x[0] + true_x[0];
   out_9086114906476066855[1] = -nom_x[1] + true_x[1];
   out_9086114906476066855[2] = -nom_x[2] + true_x[2];
   out_9086114906476066855[3] = -nom_x[3] + true_x[3];
   out_9086114906476066855[4] = -nom_x[4] + true_x[4];
   out_9086114906476066855[5] = -nom_x[5] + true_x[5];
   out_9086114906476066855[6] = -nom_x[6] + true_x[6];
   out_9086114906476066855[7] = -nom_x[7] + true_x[7];
   out_9086114906476066855[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_2581589080508053436) {
   out_2581589080508053436[0] = 1.0;
   out_2581589080508053436[1] = 0.0;
   out_2581589080508053436[2] = 0.0;
   out_2581589080508053436[3] = 0.0;
   out_2581589080508053436[4] = 0.0;
   out_2581589080508053436[5] = 0.0;
   out_2581589080508053436[6] = 0.0;
   out_2581589080508053436[7] = 0.0;
   out_2581589080508053436[8] = 0.0;
   out_2581589080508053436[9] = 0.0;
   out_2581589080508053436[10] = 1.0;
   out_2581589080508053436[11] = 0.0;
   out_2581589080508053436[12] = 0.0;
   out_2581589080508053436[13] = 0.0;
   out_2581589080508053436[14] = 0.0;
   out_2581589080508053436[15] = 0.0;
   out_2581589080508053436[16] = 0.0;
   out_2581589080508053436[17] = 0.0;
   out_2581589080508053436[18] = 0.0;
   out_2581589080508053436[19] = 0.0;
   out_2581589080508053436[20] = 1.0;
   out_2581589080508053436[21] = 0.0;
   out_2581589080508053436[22] = 0.0;
   out_2581589080508053436[23] = 0.0;
   out_2581589080508053436[24] = 0.0;
   out_2581589080508053436[25] = 0.0;
   out_2581589080508053436[26] = 0.0;
   out_2581589080508053436[27] = 0.0;
   out_2581589080508053436[28] = 0.0;
   out_2581589080508053436[29] = 0.0;
   out_2581589080508053436[30] = 1.0;
   out_2581589080508053436[31] = 0.0;
   out_2581589080508053436[32] = 0.0;
   out_2581589080508053436[33] = 0.0;
   out_2581589080508053436[34] = 0.0;
   out_2581589080508053436[35] = 0.0;
   out_2581589080508053436[36] = 0.0;
   out_2581589080508053436[37] = 0.0;
   out_2581589080508053436[38] = 0.0;
   out_2581589080508053436[39] = 0.0;
   out_2581589080508053436[40] = 1.0;
   out_2581589080508053436[41] = 0.0;
   out_2581589080508053436[42] = 0.0;
   out_2581589080508053436[43] = 0.0;
   out_2581589080508053436[44] = 0.0;
   out_2581589080508053436[45] = 0.0;
   out_2581589080508053436[46] = 0.0;
   out_2581589080508053436[47] = 0.0;
   out_2581589080508053436[48] = 0.0;
   out_2581589080508053436[49] = 0.0;
   out_2581589080508053436[50] = 1.0;
   out_2581589080508053436[51] = 0.0;
   out_2581589080508053436[52] = 0.0;
   out_2581589080508053436[53] = 0.0;
   out_2581589080508053436[54] = 0.0;
   out_2581589080508053436[55] = 0.0;
   out_2581589080508053436[56] = 0.0;
   out_2581589080508053436[57] = 0.0;
   out_2581589080508053436[58] = 0.0;
   out_2581589080508053436[59] = 0.0;
   out_2581589080508053436[60] = 1.0;
   out_2581589080508053436[61] = 0.0;
   out_2581589080508053436[62] = 0.0;
   out_2581589080508053436[63] = 0.0;
   out_2581589080508053436[64] = 0.0;
   out_2581589080508053436[65] = 0.0;
   out_2581589080508053436[66] = 0.0;
   out_2581589080508053436[67] = 0.0;
   out_2581589080508053436[68] = 0.0;
   out_2581589080508053436[69] = 0.0;
   out_2581589080508053436[70] = 1.0;
   out_2581589080508053436[71] = 0.0;
   out_2581589080508053436[72] = 0.0;
   out_2581589080508053436[73] = 0.0;
   out_2581589080508053436[74] = 0.0;
   out_2581589080508053436[75] = 0.0;
   out_2581589080508053436[76] = 0.0;
   out_2581589080508053436[77] = 0.0;
   out_2581589080508053436[78] = 0.0;
   out_2581589080508053436[79] = 0.0;
   out_2581589080508053436[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_644005628067949189) {
   out_644005628067949189[0] = state[0];
   out_644005628067949189[1] = state[1];
   out_644005628067949189[2] = state[2];
   out_644005628067949189[3] = state[3];
   out_644005628067949189[4] = state[4];
   out_644005628067949189[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_644005628067949189[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_644005628067949189[7] = state[7];
   out_644005628067949189[8] = state[8];
}
void F_fun(double *state, double dt, double *out_7169217509030640563) {
   out_7169217509030640563[0] = 1;
   out_7169217509030640563[1] = 0;
   out_7169217509030640563[2] = 0;
   out_7169217509030640563[3] = 0;
   out_7169217509030640563[4] = 0;
   out_7169217509030640563[5] = 0;
   out_7169217509030640563[6] = 0;
   out_7169217509030640563[7] = 0;
   out_7169217509030640563[8] = 0;
   out_7169217509030640563[9] = 0;
   out_7169217509030640563[10] = 1;
   out_7169217509030640563[11] = 0;
   out_7169217509030640563[12] = 0;
   out_7169217509030640563[13] = 0;
   out_7169217509030640563[14] = 0;
   out_7169217509030640563[15] = 0;
   out_7169217509030640563[16] = 0;
   out_7169217509030640563[17] = 0;
   out_7169217509030640563[18] = 0;
   out_7169217509030640563[19] = 0;
   out_7169217509030640563[20] = 1;
   out_7169217509030640563[21] = 0;
   out_7169217509030640563[22] = 0;
   out_7169217509030640563[23] = 0;
   out_7169217509030640563[24] = 0;
   out_7169217509030640563[25] = 0;
   out_7169217509030640563[26] = 0;
   out_7169217509030640563[27] = 0;
   out_7169217509030640563[28] = 0;
   out_7169217509030640563[29] = 0;
   out_7169217509030640563[30] = 1;
   out_7169217509030640563[31] = 0;
   out_7169217509030640563[32] = 0;
   out_7169217509030640563[33] = 0;
   out_7169217509030640563[34] = 0;
   out_7169217509030640563[35] = 0;
   out_7169217509030640563[36] = 0;
   out_7169217509030640563[37] = 0;
   out_7169217509030640563[38] = 0;
   out_7169217509030640563[39] = 0;
   out_7169217509030640563[40] = 1;
   out_7169217509030640563[41] = 0;
   out_7169217509030640563[42] = 0;
   out_7169217509030640563[43] = 0;
   out_7169217509030640563[44] = 0;
   out_7169217509030640563[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_7169217509030640563[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_7169217509030640563[47] = -dt*stiffness_front*state[0]/state[1];
   out_7169217509030640563[48] = -dt*stiffness_front*state[0]/state[1];
   out_7169217509030640563[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_7169217509030640563[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_7169217509030640563[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_7169217509030640563[52] = dt*stiffness_front*state[0]/state[1];
   out_7169217509030640563[53] = -9.8100000000000005*dt;
   out_7169217509030640563[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_7169217509030640563[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_7169217509030640563[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_7169217509030640563[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_7169217509030640563[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_7169217509030640563[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_7169217509030640563[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_7169217509030640563[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_7169217509030640563[62] = 0;
   out_7169217509030640563[63] = 0;
   out_7169217509030640563[64] = 0;
   out_7169217509030640563[65] = 0;
   out_7169217509030640563[66] = 0;
   out_7169217509030640563[67] = 0;
   out_7169217509030640563[68] = 0;
   out_7169217509030640563[69] = 0;
   out_7169217509030640563[70] = 1;
   out_7169217509030640563[71] = 0;
   out_7169217509030640563[72] = 0;
   out_7169217509030640563[73] = 0;
   out_7169217509030640563[74] = 0;
   out_7169217509030640563[75] = 0;
   out_7169217509030640563[76] = 0;
   out_7169217509030640563[77] = 0;
   out_7169217509030640563[78] = 0;
   out_7169217509030640563[79] = 0;
   out_7169217509030640563[80] = 1;
}
void h_25(double *state, double *unused, double *out_3572588718817372445) {
   out_3572588718817372445[0] = state[6];
}
void H_25(double *state, double *unused, double *out_7376419923435922545) {
   out_7376419923435922545[0] = 0;
   out_7376419923435922545[1] = 0;
   out_7376419923435922545[2] = 0;
   out_7376419923435922545[3] = 0;
   out_7376419923435922545[4] = 0;
   out_7376419923435922545[5] = 0;
   out_7376419923435922545[6] = 1;
   out_7376419923435922545[7] = 0;
   out_7376419923435922545[8] = 0;
}
void h_24(double *state, double *unused, double *out_195903384158764338) {
   out_195903384158764338[0] = state[4];
   out_195903384158764338[1] = state[5];
}
void H_24(double *state, double *unused, double *out_8897674551268129505) {
   out_8897674551268129505[0] = 0;
   out_8897674551268129505[1] = 0;
   out_8897674551268129505[2] = 0;
   out_8897674551268129505[3] = 0;
   out_8897674551268129505[4] = 1;
   out_8897674551268129505[5] = 0;
   out_8897674551268129505[6] = 0;
   out_8897674551268129505[7] = 0;
   out_8897674551268129505[8] = 0;
   out_8897674551268129505[9] = 0;
   out_8897674551268129505[10] = 0;
   out_8897674551268129505[11] = 0;
   out_8897674551268129505[12] = 0;
   out_8897674551268129505[13] = 0;
   out_8897674551268129505[14] = 1;
   out_8897674551268129505[15] = 0;
   out_8897674551268129505[16] = 0;
   out_8897674551268129505[17] = 0;
}
void h_30(double *state, double *unused, double *out_3847782781101878334) {
   out_3847782781101878334[0] = state[4];
}
void H_30(double *state, double *unused, double *out_4858086964928673918) {
   out_4858086964928673918[0] = 0;
   out_4858086964928673918[1] = 0;
   out_4858086964928673918[2] = 0;
   out_4858086964928673918[3] = 0;
   out_4858086964928673918[4] = 1;
   out_4858086964928673918[5] = 0;
   out_4858086964928673918[6] = 0;
   out_4858086964928673918[7] = 0;
   out_4858086964928673918[8] = 0;
}
void h_26(double *state, double *unused, double *out_3244466896425400817) {
   out_3244466896425400817[0] = state[7];
}
void H_26(double *state, double *unused, double *out_7328820831399572847) {
   out_7328820831399572847[0] = 0;
   out_7328820831399572847[1] = 0;
   out_7328820831399572847[2] = 0;
   out_7328820831399572847[3] = 0;
   out_7328820831399572847[4] = 0;
   out_7328820831399572847[5] = 0;
   out_7328820831399572847[6] = 0;
   out_7328820831399572847[7] = 1;
   out_7328820831399572847[8] = 0;
}
void h_27(double *state, double *unused, double *out_2629078865915710010) {
   out_2629078865915710010[0] = state[3];
}
void H_27(double *state, double *unused, double *out_4367864508345595962) {
   out_4367864508345595962[0] = 0;
   out_4367864508345595962[1] = 0;
   out_4367864508345595962[2] = 0;
   out_4367864508345595962[3] = 1;
   out_4367864508345595962[4] = 0;
   out_4367864508345595962[5] = 0;
   out_4367864508345595962[6] = 0;
   out_4367864508345595962[7] = 0;
   out_4367864508345595962[8] = 0;
}
void h_29(double *state, double *unused, double *out_2904272928200215899) {
   out_2904272928200215899[0] = state[1];
}
void H_29(double *state, double *unused, double *out_7052859164460413057) {
   out_7052859164460413057[0] = 0;
   out_7052859164460413057[1] = 1;
   out_7052859164460413057[2] = 0;
   out_7052859164460413057[3] = 0;
   out_7052859164460413057[4] = 0;
   out_7052859164460413057[5] = 0;
   out_7052859164460413057[6] = 0;
   out_7052859164460413057[7] = 0;
   out_7052859164460413057[8] = 0;
}
void h_28(double *state, double *unused, double *out_7630752133576555655) {
   out_7630752133576555655[0] = state[0];
}
void H_28(double *state, double *unused, double *out_9016489436025739308) {
   out_9016489436025739308[0] = 1;
   out_9016489436025739308[1] = 0;
   out_9016489436025739308[2] = 0;
   out_9016489436025739308[3] = 0;
   out_9016489436025739308[4] = 0;
   out_9016489436025739308[5] = 0;
   out_9016489436025739308[6] = 0;
   out_9016489436025739308[7] = 0;
   out_9016489436025739308[8] = 0;
}
void h_31(double *state, double *unused, double *out_6234277878173637287) {
   out_6234277878173637287[0] = state[8];
}
void H_31(double *state, double *unused, double *out_6702612729166221371) {
   out_6702612729166221371[0] = 0;
   out_6702612729166221371[1] = 0;
   out_6702612729166221371[2] = 0;
   out_6702612729166221371[3] = 0;
   out_6702612729166221371[4] = 0;
   out_6702612729166221371[5] = 0;
   out_6702612729166221371[6] = 0;
   out_6702612729166221371[7] = 0;
   out_6702612729166221371[8] = 1;
}
#include <eigen3/Eigen/Dense>
#include <iostream>

typedef Eigen::Matrix<double, DIM, DIM, Eigen::RowMajor> DDM;
typedef Eigen::Matrix<double, EDIM, EDIM, Eigen::RowMajor> EEM;
typedef Eigen::Matrix<double, DIM, EDIM, Eigen::RowMajor> DEM;

void predict(double *in_x, double *in_P, double *in_Q, double dt) {
  typedef Eigen::Matrix<double, MEDIM, MEDIM, Eigen::RowMajor> RRM;

  double nx[DIM] = {0};
  double in_F[EDIM*EDIM] = {0};

  // functions from sympy
  f_fun(in_x, dt, nx);
  F_fun(in_x, dt, in_F);


  EEM F(in_F);
  EEM P(in_P);
  EEM Q(in_Q);

  RRM F_main = F.topLeftCorner(MEDIM, MEDIM);
  P.topLeftCorner(MEDIM, MEDIM) = (F_main * P.topLeftCorner(MEDIM, MEDIM)) * F_main.transpose();
  P.topRightCorner(MEDIM, EDIM - MEDIM) = F_main * P.topRightCorner(MEDIM, EDIM - MEDIM);
  P.bottomLeftCorner(EDIM - MEDIM, MEDIM) = P.bottomLeftCorner(EDIM - MEDIM, MEDIM) * F_main.transpose();

  P = P + dt*Q;

  // copy out state
  memcpy(in_x, nx, DIM * sizeof(double));
  memcpy(in_P, P.data(), EDIM * EDIM * sizeof(double));
}

// note: extra_args dim only correct when null space projecting
// otherwise 1
template <int ZDIM, int EADIM, bool MAHA_TEST>
void update(double *in_x, double *in_P, Hfun h_fun, Hfun H_fun, Hfun Hea_fun, double *in_z, double *in_R, double *in_ea, double MAHA_THRESHOLD) {
  typedef Eigen::Matrix<double, ZDIM, ZDIM, Eigen::RowMajor> ZZM;
  typedef Eigen::Matrix<double, ZDIM, DIM, Eigen::RowMajor> ZDM;
  typedef Eigen::Matrix<double, Eigen::Dynamic, EDIM, Eigen::RowMajor> XEM;
  //typedef Eigen::Matrix<double, EDIM, ZDIM, Eigen::RowMajor> EZM;
  typedef Eigen::Matrix<double, Eigen::Dynamic, 1> X1M;
  typedef Eigen::Matrix<double, Eigen::Dynamic, Eigen::Dynamic, Eigen::RowMajor> XXM;

  double in_hx[ZDIM] = {0};
  double in_H[ZDIM * DIM] = {0};
  double in_H_mod[EDIM * DIM] = {0};
  double delta_x[EDIM] = {0};
  double x_new[DIM] = {0};


  // state x, P
  Eigen::Matrix<double, ZDIM, 1> z(in_z);
  EEM P(in_P);
  ZZM pre_R(in_R);

  // functions from sympy
  h_fun(in_x, in_ea, in_hx);
  H_fun(in_x, in_ea, in_H);
  ZDM pre_H(in_H);

  // get y (y = z - hx)
  Eigen::Matrix<double, ZDIM, 1> pre_y(in_hx); pre_y = z - pre_y;
  X1M y; XXM H; XXM R;
  if (Hea_fun){
    typedef Eigen::Matrix<double, ZDIM, EADIM, Eigen::RowMajor> ZAM;
    double in_Hea[ZDIM * EADIM] = {0};
    Hea_fun(in_x, in_ea, in_Hea);
    ZAM Hea(in_Hea);
    XXM A = Hea.transpose().fullPivLu().kernel();


    y = A.transpose() * pre_y;
    H = A.transpose() * pre_H;
    R = A.transpose() * pre_R * A;
  } else {
    y = pre_y;
    H = pre_H;
    R = pre_R;
  }
  // get modified H
  H_mod_fun(in_x, in_H_mod);
  DEM H_mod(in_H_mod);
  XEM H_err = H * H_mod;

  // Do mahalobis distance test
  if (MAHA_TEST){
    XXM a = (H_err * P * H_err.transpose() + R).inverse();
    double maha_dist = y.transpose() * a * y;
    if (maha_dist > MAHA_THRESHOLD){
      R = 1.0e16 * R;
    }
  }

  // Outlier resilient weighting
  double weight = 1;//(1.5)/(1 + y.squaredNorm()/R.sum());

  // kalman gains and I_KH
  XXM S = ((H_err * P) * H_err.transpose()) + R/weight;
  XEM KT = S.fullPivLu().solve(H_err * P.transpose());
  //EZM K = KT.transpose(); TODO: WHY DOES THIS NOT COMPILE?
  //EZM K = S.fullPivLu().solve(H_err * P.transpose()).transpose();
  //std::cout << "Here is the matrix rot:\n" << K << std::endl;
  EEM I_KH = Eigen::Matrix<double, EDIM, EDIM>::Identity() - (KT.transpose() * H_err);

  // update state by injecting dx
  Eigen::Matrix<double, EDIM, 1> dx(delta_x);
  dx  = (KT.transpose() * y);
  memcpy(delta_x, dx.data(), EDIM * sizeof(double));
  err_fun(in_x, delta_x, x_new);
  Eigen::Matrix<double, DIM, 1> x(x_new);

  // update cov
  P = ((I_KH * P) * I_KH.transpose()) + ((KT.transpose() * R) * KT);

  // copy out state
  memcpy(in_x, x.data(), DIM * sizeof(double));
  memcpy(in_P, P.data(), EDIM * EDIM * sizeof(double));
  memcpy(in_z, y.data(), y.rows() * sizeof(double));
}




}
extern "C" {

void car_update_25(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_25, H_25, NULL, in_z, in_R, in_ea, MAHA_THRESH_25);
}
void car_update_24(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<2, 3, 0>(in_x, in_P, h_24, H_24, NULL, in_z, in_R, in_ea, MAHA_THRESH_24);
}
void car_update_30(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_30, H_30, NULL, in_z, in_R, in_ea, MAHA_THRESH_30);
}
void car_update_26(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_26, H_26, NULL, in_z, in_R, in_ea, MAHA_THRESH_26);
}
void car_update_27(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_27, H_27, NULL, in_z, in_R, in_ea, MAHA_THRESH_27);
}
void car_update_29(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_29, H_29, NULL, in_z, in_R, in_ea, MAHA_THRESH_29);
}
void car_update_28(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_28, H_28, NULL, in_z, in_R, in_ea, MAHA_THRESH_28);
}
void car_update_31(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_31, H_31, NULL, in_z, in_R, in_ea, MAHA_THRESH_31);
}
void car_err_fun(double *nom_x, double *delta_x, double *out_7111899011045734060) {
  err_fun(nom_x, delta_x, out_7111899011045734060);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_9086114906476066855) {
  inv_err_fun(nom_x, true_x, out_9086114906476066855);
}
void car_H_mod_fun(double *state, double *out_2581589080508053436) {
  H_mod_fun(state, out_2581589080508053436);
}
void car_f_fun(double *state, double dt, double *out_644005628067949189) {
  f_fun(state,  dt, out_644005628067949189);
}
void car_F_fun(double *state, double dt, double *out_7169217509030640563) {
  F_fun(state,  dt, out_7169217509030640563);
}
void car_h_25(double *state, double *unused, double *out_3572588718817372445) {
  h_25(state, unused, out_3572588718817372445);
}
void car_H_25(double *state, double *unused, double *out_7376419923435922545) {
  H_25(state, unused, out_7376419923435922545);
}
void car_h_24(double *state, double *unused, double *out_195903384158764338) {
  h_24(state, unused, out_195903384158764338);
}
void car_H_24(double *state, double *unused, double *out_8897674551268129505) {
  H_24(state, unused, out_8897674551268129505);
}
void car_h_30(double *state, double *unused, double *out_3847782781101878334) {
  h_30(state, unused, out_3847782781101878334);
}
void car_H_30(double *state, double *unused, double *out_4858086964928673918) {
  H_30(state, unused, out_4858086964928673918);
}
void car_h_26(double *state, double *unused, double *out_3244466896425400817) {
  h_26(state, unused, out_3244466896425400817);
}
void car_H_26(double *state, double *unused, double *out_7328820831399572847) {
  H_26(state, unused, out_7328820831399572847);
}
void car_h_27(double *state, double *unused, double *out_2629078865915710010) {
  h_27(state, unused, out_2629078865915710010);
}
void car_H_27(double *state, double *unused, double *out_4367864508345595962) {
  H_27(state, unused, out_4367864508345595962);
}
void car_h_29(double *state, double *unused, double *out_2904272928200215899) {
  h_29(state, unused, out_2904272928200215899);
}
void car_H_29(double *state, double *unused, double *out_7052859164460413057) {
  H_29(state, unused, out_7052859164460413057);
}
void car_h_28(double *state, double *unused, double *out_7630752133576555655) {
  h_28(state, unused, out_7630752133576555655);
}
void car_H_28(double *state, double *unused, double *out_9016489436025739308) {
  H_28(state, unused, out_9016489436025739308);
}
void car_h_31(double *state, double *unused, double *out_6234277878173637287) {
  h_31(state, unused, out_6234277878173637287);
}
void car_H_31(double *state, double *unused, double *out_6702612729166221371) {
  H_31(state, unused, out_6702612729166221371);
}
void car_predict(double *in_x, double *in_P, double *in_Q, double dt) {
  predict(in_x, in_P, in_Q, dt);
}
void car_set_rotational_inertia(double x) {
  set_rotational_inertia(x);
}
void car_set_center_to_front(double x) {
  set_center_to_front(x);
}
void car_set_center_to_rear(double x) {
  set_center_to_rear(x);
}
void car_set_stiffness_front(double x) {
  set_stiffness_front(x);
}
void car_set_stiffness_rear(double x) {
  set_stiffness_rear(x);
}
}

const EKF car = {
  .name = "car",
  .kinds = { 25, 24, 30, 26, 27, 29, 28, 31 },
  .feature_kinds = {  },
  .f_fun = car_f_fun,
  .F_fun = car_F_fun,
  .err_fun = car_err_fun,
  .inv_err_fun = car_inv_err_fun,
  .H_mod_fun = car_H_mod_fun,
  .predict = car_predict,
  .hs = {
    { 25, car_h_25 },
    { 24, car_h_24 },
    { 30, car_h_30 },
    { 26, car_h_26 },
    { 27, car_h_27 },
    { 29, car_h_29 },
    { 28, car_h_28 },
    { 31, car_h_31 },
  },
  .Hs = {
    { 25, car_H_25 },
    { 24, car_H_24 },
    { 30, car_H_30 },
    { 26, car_H_26 },
    { 27, car_H_27 },
    { 29, car_H_29 },
    { 28, car_H_28 },
    { 31, car_H_31 },
  },
  .updates = {
    { 25, car_update_25 },
    { 24, car_update_24 },
    { 30, car_update_30 },
    { 26, car_update_26 },
    { 27, car_update_27 },
    { 29, car_update_29 },
    { 28, car_update_28 },
    { 31, car_update_31 },
  },
  .Hes = {
  },
  .sets = {
    { "rotational_inertia", car_set_rotational_inertia },
    { "center_to_front", car_set_center_to_front },
    { "center_to_rear", car_set_center_to_rear },
    { "stiffness_front", car_set_stiffness_front },
    { "stiffness_rear", car_set_stiffness_rear },
  },
  .extra_routines = {
  },
};

ekf_lib_init(car)
