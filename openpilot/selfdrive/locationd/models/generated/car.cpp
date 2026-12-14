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
void err_fun(double *nom_x, double *delta_x, double *out_3190792166518545862) {
   out_3190792166518545862[0] = delta_x[0] + nom_x[0];
   out_3190792166518545862[1] = delta_x[1] + nom_x[1];
   out_3190792166518545862[2] = delta_x[2] + nom_x[2];
   out_3190792166518545862[3] = delta_x[3] + nom_x[3];
   out_3190792166518545862[4] = delta_x[4] + nom_x[4];
   out_3190792166518545862[5] = delta_x[5] + nom_x[5];
   out_3190792166518545862[6] = delta_x[6] + nom_x[6];
   out_3190792166518545862[7] = delta_x[7] + nom_x[7];
   out_3190792166518545862[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_1869675545361676848) {
   out_1869675545361676848[0] = -nom_x[0] + true_x[0];
   out_1869675545361676848[1] = -nom_x[1] + true_x[1];
   out_1869675545361676848[2] = -nom_x[2] + true_x[2];
   out_1869675545361676848[3] = -nom_x[3] + true_x[3];
   out_1869675545361676848[4] = -nom_x[4] + true_x[4];
   out_1869675545361676848[5] = -nom_x[5] + true_x[5];
   out_1869675545361676848[6] = -nom_x[6] + true_x[6];
   out_1869675545361676848[7] = -nom_x[7] + true_x[7];
   out_1869675545361676848[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_3110623936890215833) {
   out_3110623936890215833[0] = 1.0;
   out_3110623936890215833[1] = 0.0;
   out_3110623936890215833[2] = 0.0;
   out_3110623936890215833[3] = 0.0;
   out_3110623936890215833[4] = 0.0;
   out_3110623936890215833[5] = 0.0;
   out_3110623936890215833[6] = 0.0;
   out_3110623936890215833[7] = 0.0;
   out_3110623936890215833[8] = 0.0;
   out_3110623936890215833[9] = 0.0;
   out_3110623936890215833[10] = 1.0;
   out_3110623936890215833[11] = 0.0;
   out_3110623936890215833[12] = 0.0;
   out_3110623936890215833[13] = 0.0;
   out_3110623936890215833[14] = 0.0;
   out_3110623936890215833[15] = 0.0;
   out_3110623936890215833[16] = 0.0;
   out_3110623936890215833[17] = 0.0;
   out_3110623936890215833[18] = 0.0;
   out_3110623936890215833[19] = 0.0;
   out_3110623936890215833[20] = 1.0;
   out_3110623936890215833[21] = 0.0;
   out_3110623936890215833[22] = 0.0;
   out_3110623936890215833[23] = 0.0;
   out_3110623936890215833[24] = 0.0;
   out_3110623936890215833[25] = 0.0;
   out_3110623936890215833[26] = 0.0;
   out_3110623936890215833[27] = 0.0;
   out_3110623936890215833[28] = 0.0;
   out_3110623936890215833[29] = 0.0;
   out_3110623936890215833[30] = 1.0;
   out_3110623936890215833[31] = 0.0;
   out_3110623936890215833[32] = 0.0;
   out_3110623936890215833[33] = 0.0;
   out_3110623936890215833[34] = 0.0;
   out_3110623936890215833[35] = 0.0;
   out_3110623936890215833[36] = 0.0;
   out_3110623936890215833[37] = 0.0;
   out_3110623936890215833[38] = 0.0;
   out_3110623936890215833[39] = 0.0;
   out_3110623936890215833[40] = 1.0;
   out_3110623936890215833[41] = 0.0;
   out_3110623936890215833[42] = 0.0;
   out_3110623936890215833[43] = 0.0;
   out_3110623936890215833[44] = 0.0;
   out_3110623936890215833[45] = 0.0;
   out_3110623936890215833[46] = 0.0;
   out_3110623936890215833[47] = 0.0;
   out_3110623936890215833[48] = 0.0;
   out_3110623936890215833[49] = 0.0;
   out_3110623936890215833[50] = 1.0;
   out_3110623936890215833[51] = 0.0;
   out_3110623936890215833[52] = 0.0;
   out_3110623936890215833[53] = 0.0;
   out_3110623936890215833[54] = 0.0;
   out_3110623936890215833[55] = 0.0;
   out_3110623936890215833[56] = 0.0;
   out_3110623936890215833[57] = 0.0;
   out_3110623936890215833[58] = 0.0;
   out_3110623936890215833[59] = 0.0;
   out_3110623936890215833[60] = 1.0;
   out_3110623936890215833[61] = 0.0;
   out_3110623936890215833[62] = 0.0;
   out_3110623936890215833[63] = 0.0;
   out_3110623936890215833[64] = 0.0;
   out_3110623936890215833[65] = 0.0;
   out_3110623936890215833[66] = 0.0;
   out_3110623936890215833[67] = 0.0;
   out_3110623936890215833[68] = 0.0;
   out_3110623936890215833[69] = 0.0;
   out_3110623936890215833[70] = 1.0;
   out_3110623936890215833[71] = 0.0;
   out_3110623936890215833[72] = 0.0;
   out_3110623936890215833[73] = 0.0;
   out_3110623936890215833[74] = 0.0;
   out_3110623936890215833[75] = 0.0;
   out_3110623936890215833[76] = 0.0;
   out_3110623936890215833[77] = 0.0;
   out_3110623936890215833[78] = 0.0;
   out_3110623936890215833[79] = 0.0;
   out_3110623936890215833[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_4483839259069180598) {
   out_4483839259069180598[0] = state[0];
   out_4483839259069180598[1] = state[1];
   out_4483839259069180598[2] = state[2];
   out_4483839259069180598[3] = state[3];
   out_4483839259069180598[4] = state[4];
   out_4483839259069180598[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_4483839259069180598[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_4483839259069180598[7] = state[7];
   out_4483839259069180598[8] = state[8];
}
void F_fun(double *state, double dt, double *out_958964065210393054) {
   out_958964065210393054[0] = 1;
   out_958964065210393054[1] = 0;
   out_958964065210393054[2] = 0;
   out_958964065210393054[3] = 0;
   out_958964065210393054[4] = 0;
   out_958964065210393054[5] = 0;
   out_958964065210393054[6] = 0;
   out_958964065210393054[7] = 0;
   out_958964065210393054[8] = 0;
   out_958964065210393054[9] = 0;
   out_958964065210393054[10] = 1;
   out_958964065210393054[11] = 0;
   out_958964065210393054[12] = 0;
   out_958964065210393054[13] = 0;
   out_958964065210393054[14] = 0;
   out_958964065210393054[15] = 0;
   out_958964065210393054[16] = 0;
   out_958964065210393054[17] = 0;
   out_958964065210393054[18] = 0;
   out_958964065210393054[19] = 0;
   out_958964065210393054[20] = 1;
   out_958964065210393054[21] = 0;
   out_958964065210393054[22] = 0;
   out_958964065210393054[23] = 0;
   out_958964065210393054[24] = 0;
   out_958964065210393054[25] = 0;
   out_958964065210393054[26] = 0;
   out_958964065210393054[27] = 0;
   out_958964065210393054[28] = 0;
   out_958964065210393054[29] = 0;
   out_958964065210393054[30] = 1;
   out_958964065210393054[31] = 0;
   out_958964065210393054[32] = 0;
   out_958964065210393054[33] = 0;
   out_958964065210393054[34] = 0;
   out_958964065210393054[35] = 0;
   out_958964065210393054[36] = 0;
   out_958964065210393054[37] = 0;
   out_958964065210393054[38] = 0;
   out_958964065210393054[39] = 0;
   out_958964065210393054[40] = 1;
   out_958964065210393054[41] = 0;
   out_958964065210393054[42] = 0;
   out_958964065210393054[43] = 0;
   out_958964065210393054[44] = 0;
   out_958964065210393054[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_958964065210393054[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_958964065210393054[47] = -dt*stiffness_front*state[0]/state[1];
   out_958964065210393054[48] = -dt*stiffness_front*state[0]/state[1];
   out_958964065210393054[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_958964065210393054[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_958964065210393054[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_958964065210393054[52] = dt*stiffness_front*state[0]/state[1];
   out_958964065210393054[53] = -9.8100000000000005*dt;
   out_958964065210393054[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_958964065210393054[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_958964065210393054[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_958964065210393054[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_958964065210393054[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_958964065210393054[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_958964065210393054[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_958964065210393054[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_958964065210393054[62] = 0;
   out_958964065210393054[63] = 0;
   out_958964065210393054[64] = 0;
   out_958964065210393054[65] = 0;
   out_958964065210393054[66] = 0;
   out_958964065210393054[67] = 0;
   out_958964065210393054[68] = 0;
   out_958964065210393054[69] = 0;
   out_958964065210393054[70] = 1;
   out_958964065210393054[71] = 0;
   out_958964065210393054[72] = 0;
   out_958964065210393054[73] = 0;
   out_958964065210393054[74] = 0;
   out_958964065210393054[75] = 0;
   out_958964065210393054[76] = 0;
   out_958964065210393054[77] = 0;
   out_958964065210393054[78] = 0;
   out_958964065210393054[79] = 0;
   out_958964065210393054[80] = 1;
}
void h_25(double *state, double *unused, double *out_3764572394222873951) {
   out_3764572394222873951[0] = state[6];
}
void H_25(double *state, double *unused, double *out_8014315762074880673) {
   out_8014315762074880673[0] = 0;
   out_8014315762074880673[1] = 0;
   out_8014315762074880673[2] = 0;
   out_8014315762074880673[3] = 0;
   out_8014315762074880673[4] = 0;
   out_8014315762074880673[5] = 0;
   out_8014315762074880673[6] = 1;
   out_8014315762074880673[7] = 0;
   out_8014315762074880673[8] = 0;
}
void h_24(double *state, double *unused, double *out_769578719252591488) {
   out_769578719252591488[0] = state[4];
   out_769578719252591488[1] = state[5];
}
void H_24(double *state, double *unused, double *out_3856856505043152842) {
   out_3856856505043152842[0] = 0;
   out_3856856505043152842[1] = 0;
   out_3856856505043152842[2] = 0;
   out_3856856505043152842[3] = 0;
   out_3856856505043152842[4] = 1;
   out_3856856505043152842[5] = 0;
   out_3856856505043152842[6] = 0;
   out_3856856505043152842[7] = 0;
   out_3856856505043152842[8] = 0;
   out_3856856505043152842[9] = 0;
   out_3856856505043152842[10] = 0;
   out_3856856505043152842[11] = 0;
   out_3856856505043152842[12] = 0;
   out_3856856505043152842[13] = 0;
   out_3856856505043152842[14] = 1;
   out_3856856505043152842[15] = 0;
   out_3856856505043152842[16] = 0;
   out_3856856505043152842[17] = 0;
}
void h_30(double *state, double *unused, double *out_908979051046000066) {
   out_908979051046000066[0] = state[4];
}
void H_30(double *state, double *unused, double *out_3515737970143054188) {
   out_3515737970143054188[0] = 0;
   out_3515737970143054188[1] = 0;
   out_3515737970143054188[2] = 0;
   out_3515737970143054188[3] = 0;
   out_3515737970143054188[4] = 1;
   out_3515737970143054188[5] = 0;
   out_3515737970143054188[6] = 0;
   out_3515737970143054188[7] = 0;
   out_3515737970143054188[8] = 0;
}
void h_26(double *state, double *unused, double *out_4092694216614845579) {
   out_4092694216614845579[0] = state[7];
}
void H_26(double *state, double *unused, double *out_4272812443200824449) {
   out_4272812443200824449[0] = 0;
   out_4272812443200824449[1] = 0;
   out_4272812443200824449[2] = 0;
   out_4272812443200824449[3] = 0;
   out_4272812443200824449[4] = 0;
   out_4272812443200824449[5] = 0;
   out_4272812443200824449[6] = 0;
   out_4272812443200824449[7] = 1;
   out_4272812443200824449[8] = 0;
}
void h_27(double *state, double *unused, double *out_1056662845974186783) {
   out_1056662845974186783[0] = state[3];
}
void H_27(double *state, double *unused, double *out_5690501281943479099) {
   out_5690501281943479099[0] = 0;
   out_5690501281943479099[1] = 0;
   out_5690501281943479099[2] = 0;
   out_5690501281943479099[3] = 1;
   out_5690501281943479099[4] = 0;
   out_5690501281943479099[5] = 0;
   out_5690501281943479099[6] = 0;
   out_5690501281943479099[7] = 0;
   out_5690501281943479099[8] = 0;
}
void h_29(double *state, double *unused, double *out_1213849514325315928) {
   out_1213849514325315928[0] = state[1];
}
void H_29(double *state, double *unused, double *out_7403864008813030132) {
   out_7403864008813030132[0] = 0;
   out_7403864008813030132[1] = 1;
   out_7403864008813030132[2] = 0;
   out_7403864008813030132[3] = 0;
   out_7403864008813030132[4] = 0;
   out_7403864008813030132[5] = 0;
   out_7403864008813030132[6] = 0;
   out_7403864008813030132[7] = 0;
   out_7403864008813030132[8] = 0;
}
void h_28(double *state, double *unused, double *out_6019042843655480015) {
   out_6019042843655480015[0] = state[0];
}
void H_28(double *state, double *unused, double *out_5960481047826990910) {
   out_5960481047826990910[0] = 1;
   out_5960481047826990910[1] = 0;
   out_5960481047826990910[2] = 0;
   out_5960481047826990910[3] = 0;
   out_5960481047826990910[4] = 0;
   out_5960481047826990910[5] = 0;
   out_5960481047826990910[6] = 0;
   out_5960481047826990910[7] = 0;
   out_5960481047826990910[8] = 0;
}
void h_31(double *state, double *unused, double *out_4732088287040866041) {
   out_4732088287040866041[0] = state[8];
}
void H_31(double *state, double *unused, double *out_8044961723951841101) {
   out_8044961723951841101[0] = 0;
   out_8044961723951841101[1] = 0;
   out_8044961723951841101[2] = 0;
   out_8044961723951841101[3] = 0;
   out_8044961723951841101[4] = 0;
   out_8044961723951841101[5] = 0;
   out_8044961723951841101[6] = 0;
   out_8044961723951841101[7] = 0;
   out_8044961723951841101[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_3190792166518545862) {
  err_fun(nom_x, delta_x, out_3190792166518545862);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_1869675545361676848) {
  inv_err_fun(nom_x, true_x, out_1869675545361676848);
}
void car_H_mod_fun(double *state, double *out_3110623936890215833) {
  H_mod_fun(state, out_3110623936890215833);
}
void car_f_fun(double *state, double dt, double *out_4483839259069180598) {
  f_fun(state,  dt, out_4483839259069180598);
}
void car_F_fun(double *state, double dt, double *out_958964065210393054) {
  F_fun(state,  dt, out_958964065210393054);
}
void car_h_25(double *state, double *unused, double *out_3764572394222873951) {
  h_25(state, unused, out_3764572394222873951);
}
void car_H_25(double *state, double *unused, double *out_8014315762074880673) {
  H_25(state, unused, out_8014315762074880673);
}
void car_h_24(double *state, double *unused, double *out_769578719252591488) {
  h_24(state, unused, out_769578719252591488);
}
void car_H_24(double *state, double *unused, double *out_3856856505043152842) {
  H_24(state, unused, out_3856856505043152842);
}
void car_h_30(double *state, double *unused, double *out_908979051046000066) {
  h_30(state, unused, out_908979051046000066);
}
void car_H_30(double *state, double *unused, double *out_3515737970143054188) {
  H_30(state, unused, out_3515737970143054188);
}
void car_h_26(double *state, double *unused, double *out_4092694216614845579) {
  h_26(state, unused, out_4092694216614845579);
}
void car_H_26(double *state, double *unused, double *out_4272812443200824449) {
  H_26(state, unused, out_4272812443200824449);
}
void car_h_27(double *state, double *unused, double *out_1056662845974186783) {
  h_27(state, unused, out_1056662845974186783);
}
void car_H_27(double *state, double *unused, double *out_5690501281943479099) {
  H_27(state, unused, out_5690501281943479099);
}
void car_h_29(double *state, double *unused, double *out_1213849514325315928) {
  h_29(state, unused, out_1213849514325315928);
}
void car_H_29(double *state, double *unused, double *out_7403864008813030132) {
  H_29(state, unused, out_7403864008813030132);
}
void car_h_28(double *state, double *unused, double *out_6019042843655480015) {
  h_28(state, unused, out_6019042843655480015);
}
void car_H_28(double *state, double *unused, double *out_5960481047826990910) {
  H_28(state, unused, out_5960481047826990910);
}
void car_h_31(double *state, double *unused, double *out_4732088287040866041) {
  h_31(state, unused, out_4732088287040866041);
}
void car_H_31(double *state, double *unused, double *out_8044961723951841101) {
  H_31(state, unused, out_8044961723951841101);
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
