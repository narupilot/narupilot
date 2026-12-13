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
void err_fun(double *nom_x, double *delta_x, double *out_1497174525277075198) {
   out_1497174525277075198[0] = delta_x[0] + nom_x[0];
   out_1497174525277075198[1] = delta_x[1] + nom_x[1];
   out_1497174525277075198[2] = delta_x[2] + nom_x[2];
   out_1497174525277075198[3] = delta_x[3] + nom_x[3];
   out_1497174525277075198[4] = delta_x[4] + nom_x[4];
   out_1497174525277075198[5] = delta_x[5] + nom_x[5];
   out_1497174525277075198[6] = delta_x[6] + nom_x[6];
   out_1497174525277075198[7] = delta_x[7] + nom_x[7];
   out_1497174525277075198[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_8487686080788604555) {
   out_8487686080788604555[0] = -nom_x[0] + true_x[0];
   out_8487686080788604555[1] = -nom_x[1] + true_x[1];
   out_8487686080788604555[2] = -nom_x[2] + true_x[2];
   out_8487686080788604555[3] = -nom_x[3] + true_x[3];
   out_8487686080788604555[4] = -nom_x[4] + true_x[4];
   out_8487686080788604555[5] = -nom_x[5] + true_x[5];
   out_8487686080788604555[6] = -nom_x[6] + true_x[6];
   out_8487686080788604555[7] = -nom_x[7] + true_x[7];
   out_8487686080788604555[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_7420381421412530379) {
   out_7420381421412530379[0] = 1.0;
   out_7420381421412530379[1] = 0.0;
   out_7420381421412530379[2] = 0.0;
   out_7420381421412530379[3] = 0.0;
   out_7420381421412530379[4] = 0.0;
   out_7420381421412530379[5] = 0.0;
   out_7420381421412530379[6] = 0.0;
   out_7420381421412530379[7] = 0.0;
   out_7420381421412530379[8] = 0.0;
   out_7420381421412530379[9] = 0.0;
   out_7420381421412530379[10] = 1.0;
   out_7420381421412530379[11] = 0.0;
   out_7420381421412530379[12] = 0.0;
   out_7420381421412530379[13] = 0.0;
   out_7420381421412530379[14] = 0.0;
   out_7420381421412530379[15] = 0.0;
   out_7420381421412530379[16] = 0.0;
   out_7420381421412530379[17] = 0.0;
   out_7420381421412530379[18] = 0.0;
   out_7420381421412530379[19] = 0.0;
   out_7420381421412530379[20] = 1.0;
   out_7420381421412530379[21] = 0.0;
   out_7420381421412530379[22] = 0.0;
   out_7420381421412530379[23] = 0.0;
   out_7420381421412530379[24] = 0.0;
   out_7420381421412530379[25] = 0.0;
   out_7420381421412530379[26] = 0.0;
   out_7420381421412530379[27] = 0.0;
   out_7420381421412530379[28] = 0.0;
   out_7420381421412530379[29] = 0.0;
   out_7420381421412530379[30] = 1.0;
   out_7420381421412530379[31] = 0.0;
   out_7420381421412530379[32] = 0.0;
   out_7420381421412530379[33] = 0.0;
   out_7420381421412530379[34] = 0.0;
   out_7420381421412530379[35] = 0.0;
   out_7420381421412530379[36] = 0.0;
   out_7420381421412530379[37] = 0.0;
   out_7420381421412530379[38] = 0.0;
   out_7420381421412530379[39] = 0.0;
   out_7420381421412530379[40] = 1.0;
   out_7420381421412530379[41] = 0.0;
   out_7420381421412530379[42] = 0.0;
   out_7420381421412530379[43] = 0.0;
   out_7420381421412530379[44] = 0.0;
   out_7420381421412530379[45] = 0.0;
   out_7420381421412530379[46] = 0.0;
   out_7420381421412530379[47] = 0.0;
   out_7420381421412530379[48] = 0.0;
   out_7420381421412530379[49] = 0.0;
   out_7420381421412530379[50] = 1.0;
   out_7420381421412530379[51] = 0.0;
   out_7420381421412530379[52] = 0.0;
   out_7420381421412530379[53] = 0.0;
   out_7420381421412530379[54] = 0.0;
   out_7420381421412530379[55] = 0.0;
   out_7420381421412530379[56] = 0.0;
   out_7420381421412530379[57] = 0.0;
   out_7420381421412530379[58] = 0.0;
   out_7420381421412530379[59] = 0.0;
   out_7420381421412530379[60] = 1.0;
   out_7420381421412530379[61] = 0.0;
   out_7420381421412530379[62] = 0.0;
   out_7420381421412530379[63] = 0.0;
   out_7420381421412530379[64] = 0.0;
   out_7420381421412530379[65] = 0.0;
   out_7420381421412530379[66] = 0.0;
   out_7420381421412530379[67] = 0.0;
   out_7420381421412530379[68] = 0.0;
   out_7420381421412530379[69] = 0.0;
   out_7420381421412530379[70] = 1.0;
   out_7420381421412530379[71] = 0.0;
   out_7420381421412530379[72] = 0.0;
   out_7420381421412530379[73] = 0.0;
   out_7420381421412530379[74] = 0.0;
   out_7420381421412530379[75] = 0.0;
   out_7420381421412530379[76] = 0.0;
   out_7420381421412530379[77] = 0.0;
   out_7420381421412530379[78] = 0.0;
   out_7420381421412530379[79] = 0.0;
   out_7420381421412530379[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_8808735201850729803) {
   out_8808735201850729803[0] = state[0];
   out_8808735201850729803[1] = state[1];
   out_8808735201850729803[2] = state[2];
   out_8808735201850729803[3] = state[3];
   out_8808735201850729803[4] = state[4];
   out_8808735201850729803[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_8808735201850729803[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_8808735201850729803[7] = state[7];
   out_8808735201850729803[8] = state[8];
}
void F_fun(double *state, double dt, double *out_720588711489723360) {
   out_720588711489723360[0] = 1;
   out_720588711489723360[1] = 0;
   out_720588711489723360[2] = 0;
   out_720588711489723360[3] = 0;
   out_720588711489723360[4] = 0;
   out_720588711489723360[5] = 0;
   out_720588711489723360[6] = 0;
   out_720588711489723360[7] = 0;
   out_720588711489723360[8] = 0;
   out_720588711489723360[9] = 0;
   out_720588711489723360[10] = 1;
   out_720588711489723360[11] = 0;
   out_720588711489723360[12] = 0;
   out_720588711489723360[13] = 0;
   out_720588711489723360[14] = 0;
   out_720588711489723360[15] = 0;
   out_720588711489723360[16] = 0;
   out_720588711489723360[17] = 0;
   out_720588711489723360[18] = 0;
   out_720588711489723360[19] = 0;
   out_720588711489723360[20] = 1;
   out_720588711489723360[21] = 0;
   out_720588711489723360[22] = 0;
   out_720588711489723360[23] = 0;
   out_720588711489723360[24] = 0;
   out_720588711489723360[25] = 0;
   out_720588711489723360[26] = 0;
   out_720588711489723360[27] = 0;
   out_720588711489723360[28] = 0;
   out_720588711489723360[29] = 0;
   out_720588711489723360[30] = 1;
   out_720588711489723360[31] = 0;
   out_720588711489723360[32] = 0;
   out_720588711489723360[33] = 0;
   out_720588711489723360[34] = 0;
   out_720588711489723360[35] = 0;
   out_720588711489723360[36] = 0;
   out_720588711489723360[37] = 0;
   out_720588711489723360[38] = 0;
   out_720588711489723360[39] = 0;
   out_720588711489723360[40] = 1;
   out_720588711489723360[41] = 0;
   out_720588711489723360[42] = 0;
   out_720588711489723360[43] = 0;
   out_720588711489723360[44] = 0;
   out_720588711489723360[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_720588711489723360[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_720588711489723360[47] = -dt*stiffness_front*state[0]/state[1];
   out_720588711489723360[48] = -dt*stiffness_front*state[0]/state[1];
   out_720588711489723360[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_720588711489723360[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_720588711489723360[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_720588711489723360[52] = dt*stiffness_front*state[0]/state[1];
   out_720588711489723360[53] = -9.8100000000000005*dt;
   out_720588711489723360[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_720588711489723360[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_720588711489723360[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_720588711489723360[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_720588711489723360[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_720588711489723360[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_720588711489723360[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_720588711489723360[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_720588711489723360[62] = 0;
   out_720588711489723360[63] = 0;
   out_720588711489723360[64] = 0;
   out_720588711489723360[65] = 0;
   out_720588711489723360[66] = 0;
   out_720588711489723360[67] = 0;
   out_720588711489723360[68] = 0;
   out_720588711489723360[69] = 0;
   out_720588711489723360[70] = 1;
   out_720588711489723360[71] = 0;
   out_720588711489723360[72] = 0;
   out_720588711489723360[73] = 0;
   out_720588711489723360[74] = 0;
   out_720588711489723360[75] = 0;
   out_720588711489723360[76] = 0;
   out_720588711489723360[77] = 0;
   out_720588711489723360[78] = 0;
   out_720588711489723360[79] = 0;
   out_720588711489723360[80] = 1;
}
void h_25(double *state, double *unused, double *out_2688332040827221291) {
   out_2688332040827221291[0] = state[6];
}
void H_25(double *state, double *unused, double *out_6116042311220558759) {
   out_6116042311220558759[0] = 0;
   out_6116042311220558759[1] = 0;
   out_6116042311220558759[2] = 0;
   out_6116042311220558759[3] = 0;
   out_6116042311220558759[4] = 0;
   out_6116042311220558759[5] = 0;
   out_6116042311220558759[6] = 1;
   out_6116042311220558759[7] = 0;
   out_6116042311220558759[8] = 0;
}
void h_24(double *state, double *unused, double *out_8189922283026686553) {
   out_8189922283026686553[0] = state[4];
   out_8189922283026686553[1] = state[5];
}
void H_24(double *state, double *unused, double *out_6519316131466215892) {
   out_6519316131466215892[0] = 0;
   out_6519316131466215892[1] = 0;
   out_6519316131466215892[2] = 0;
   out_6519316131466215892[3] = 0;
   out_6519316131466215892[4] = 1;
   out_6519316131466215892[5] = 0;
   out_6519316131466215892[6] = 0;
   out_6519316131466215892[7] = 0;
   out_6519316131466215892[8] = 0;
   out_6519316131466215892[9] = 0;
   out_6519316131466215892[10] = 0;
   out_6519316131466215892[11] = 0;
   out_6519316131466215892[12] = 0;
   out_6519316131466215892[13] = 0;
   out_6519316131466215892[14] = 1;
   out_6519316131466215892[15] = 0;
   out_6519316131466215892[16] = 0;
   out_6519316131466215892[17] = 0;
}
void h_30(double *state, double *unused, double *out_7865472537997806966) {
   out_7865472537997806966[0] = state[4];
}
void H_30(double *state, double *unused, double *out_5986703364077318689) {
   out_5986703364077318689[0] = 0;
   out_5986703364077318689[1] = 0;
   out_5986703364077318689[2] = 0;
   out_5986703364077318689[3] = 0;
   out_5986703364077318689[4] = 1;
   out_5986703364077318689[5] = 0;
   out_5986703364077318689[6] = 0;
   out_5986703364077318689[7] = 0;
   out_5986703364077318689[8] = 0;
}
void h_26(double *state, double *unused, double *out_4589624725250350377) {
   out_4589624725250350377[0] = state[7];
}
void H_26(double *state, double *unused, double *out_2374538992346502535) {
   out_2374538992346502535[0] = 0;
   out_2374538992346502535[1] = 0;
   out_2374538992346502535[2] = 0;
   out_2374538992346502535[3] = 0;
   out_2374538992346502535[4] = 0;
   out_2374538992346502535[5] = 0;
   out_2374538992346502535[6] = 0;
   out_2374538992346502535[7] = 1;
   out_2374538992346502535[8] = 0;
}
void h_27(double *state, double *unused, double *out_7576989161412582974) {
   out_7576989161412582974[0] = state[3];
}
void H_27(double *state, double *unused, double *out_3811940052276893778) {
   out_3811940052276893778[0] = 0;
   out_3811940052276893778[1] = 0;
   out_3811940052276893778[2] = 0;
   out_3811940052276893778[3] = 1;
   out_3811940052276893778[4] = 0;
   out_3811940052276893778[5] = 0;
   out_3811940052276893778[6] = 0;
   out_3811940052276893778[7] = 0;
   out_3811940052276893778[8] = 0;
}
void h_29(double *state, double *unused, double *out_6175024703262126006) {
   out_6175024703262126006[0] = state[1];
}
void H_29(double *state, double *unused, double *out_2098577325407342745) {
   out_2098577325407342745[0] = 0;
   out_2098577325407342745[1] = 1;
   out_2098577325407342745[2] = 0;
   out_2098577325407342745[3] = 0;
   out_2098577325407342745[4] = 0;
   out_2098577325407342745[5] = 0;
   out_2098577325407342745[6] = 0;
   out_2098577325407342745[7] = 0;
   out_2098577325407342745[8] = 0;
}
void h_28(double *state, double *unused, double *out_6668627945173216411) {
   out_6668627945173216411[0] = state[0];
}
void H_28(double *state, double *unused, double *out_4062207596972668996) {
   out_4062207596972668996[0] = 1;
   out_4062207596972668996[1] = 0;
   out_4062207596972668996[2] = 0;
   out_4062207596972668996[3] = 0;
   out_4062207596972668996[4] = 0;
   out_4062207596972668996[5] = 0;
   out_4062207596972668996[6] = 0;
   out_4062207596972668996[7] = 0;
   out_4062207596972668996[8] = 0;
}
void h_31(double *state, double *unused, double *out_4082503185523129645) {
   out_4082503185523129645[0] = state[8];
}
void H_31(double *state, double *unused, double *out_6146688273097519187) {
   out_6146688273097519187[0] = 0;
   out_6146688273097519187[1] = 0;
   out_6146688273097519187[2] = 0;
   out_6146688273097519187[3] = 0;
   out_6146688273097519187[4] = 0;
   out_6146688273097519187[5] = 0;
   out_6146688273097519187[6] = 0;
   out_6146688273097519187[7] = 0;
   out_6146688273097519187[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_1497174525277075198) {
  err_fun(nom_x, delta_x, out_1497174525277075198);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_8487686080788604555) {
  inv_err_fun(nom_x, true_x, out_8487686080788604555);
}
void car_H_mod_fun(double *state, double *out_7420381421412530379) {
  H_mod_fun(state, out_7420381421412530379);
}
void car_f_fun(double *state, double dt, double *out_8808735201850729803) {
  f_fun(state,  dt, out_8808735201850729803);
}
void car_F_fun(double *state, double dt, double *out_720588711489723360) {
  F_fun(state,  dt, out_720588711489723360);
}
void car_h_25(double *state, double *unused, double *out_2688332040827221291) {
  h_25(state, unused, out_2688332040827221291);
}
void car_H_25(double *state, double *unused, double *out_6116042311220558759) {
  H_25(state, unused, out_6116042311220558759);
}
void car_h_24(double *state, double *unused, double *out_8189922283026686553) {
  h_24(state, unused, out_8189922283026686553);
}
void car_H_24(double *state, double *unused, double *out_6519316131466215892) {
  H_24(state, unused, out_6519316131466215892);
}
void car_h_30(double *state, double *unused, double *out_7865472537997806966) {
  h_30(state, unused, out_7865472537997806966);
}
void car_H_30(double *state, double *unused, double *out_5986703364077318689) {
  H_30(state, unused, out_5986703364077318689);
}
void car_h_26(double *state, double *unused, double *out_4589624725250350377) {
  h_26(state, unused, out_4589624725250350377);
}
void car_H_26(double *state, double *unused, double *out_2374538992346502535) {
  H_26(state, unused, out_2374538992346502535);
}
void car_h_27(double *state, double *unused, double *out_7576989161412582974) {
  h_27(state, unused, out_7576989161412582974);
}
void car_H_27(double *state, double *unused, double *out_3811940052276893778) {
  H_27(state, unused, out_3811940052276893778);
}
void car_h_29(double *state, double *unused, double *out_6175024703262126006) {
  h_29(state, unused, out_6175024703262126006);
}
void car_H_29(double *state, double *unused, double *out_2098577325407342745) {
  H_29(state, unused, out_2098577325407342745);
}
void car_h_28(double *state, double *unused, double *out_6668627945173216411) {
  h_28(state, unused, out_6668627945173216411);
}
void car_H_28(double *state, double *unused, double *out_4062207596972668996) {
  H_28(state, unused, out_4062207596972668996);
}
void car_h_31(double *state, double *unused, double *out_4082503185523129645) {
  h_31(state, unused, out_4082503185523129645);
}
void car_H_31(double *state, double *unused, double *out_6146688273097519187) {
  H_31(state, unused, out_6146688273097519187);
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
