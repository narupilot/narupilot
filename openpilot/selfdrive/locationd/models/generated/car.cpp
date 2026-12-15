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
void err_fun(double *nom_x, double *delta_x, double *out_356494301180194140) {
   out_356494301180194140[0] = delta_x[0] + nom_x[0];
   out_356494301180194140[1] = delta_x[1] + nom_x[1];
   out_356494301180194140[2] = delta_x[2] + nom_x[2];
   out_356494301180194140[3] = delta_x[3] + nom_x[3];
   out_356494301180194140[4] = delta_x[4] + nom_x[4];
   out_356494301180194140[5] = delta_x[5] + nom_x[5];
   out_356494301180194140[6] = delta_x[6] + nom_x[6];
   out_356494301180194140[7] = delta_x[7] + nom_x[7];
   out_356494301180194140[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_4272084214369343891) {
   out_4272084214369343891[0] = -nom_x[0] + true_x[0];
   out_4272084214369343891[1] = -nom_x[1] + true_x[1];
   out_4272084214369343891[2] = -nom_x[2] + true_x[2];
   out_4272084214369343891[3] = -nom_x[3] + true_x[3];
   out_4272084214369343891[4] = -nom_x[4] + true_x[4];
   out_4272084214369343891[5] = -nom_x[5] + true_x[5];
   out_4272084214369343891[6] = -nom_x[6] + true_x[6];
   out_4272084214369343891[7] = -nom_x[7] + true_x[7];
   out_4272084214369343891[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_2251137998474434236) {
   out_2251137998474434236[0] = 1.0;
   out_2251137998474434236[1] = 0.0;
   out_2251137998474434236[2] = 0.0;
   out_2251137998474434236[3] = 0.0;
   out_2251137998474434236[4] = 0.0;
   out_2251137998474434236[5] = 0.0;
   out_2251137998474434236[6] = 0.0;
   out_2251137998474434236[7] = 0.0;
   out_2251137998474434236[8] = 0.0;
   out_2251137998474434236[9] = 0.0;
   out_2251137998474434236[10] = 1.0;
   out_2251137998474434236[11] = 0.0;
   out_2251137998474434236[12] = 0.0;
   out_2251137998474434236[13] = 0.0;
   out_2251137998474434236[14] = 0.0;
   out_2251137998474434236[15] = 0.0;
   out_2251137998474434236[16] = 0.0;
   out_2251137998474434236[17] = 0.0;
   out_2251137998474434236[18] = 0.0;
   out_2251137998474434236[19] = 0.0;
   out_2251137998474434236[20] = 1.0;
   out_2251137998474434236[21] = 0.0;
   out_2251137998474434236[22] = 0.0;
   out_2251137998474434236[23] = 0.0;
   out_2251137998474434236[24] = 0.0;
   out_2251137998474434236[25] = 0.0;
   out_2251137998474434236[26] = 0.0;
   out_2251137998474434236[27] = 0.0;
   out_2251137998474434236[28] = 0.0;
   out_2251137998474434236[29] = 0.0;
   out_2251137998474434236[30] = 1.0;
   out_2251137998474434236[31] = 0.0;
   out_2251137998474434236[32] = 0.0;
   out_2251137998474434236[33] = 0.0;
   out_2251137998474434236[34] = 0.0;
   out_2251137998474434236[35] = 0.0;
   out_2251137998474434236[36] = 0.0;
   out_2251137998474434236[37] = 0.0;
   out_2251137998474434236[38] = 0.0;
   out_2251137998474434236[39] = 0.0;
   out_2251137998474434236[40] = 1.0;
   out_2251137998474434236[41] = 0.0;
   out_2251137998474434236[42] = 0.0;
   out_2251137998474434236[43] = 0.0;
   out_2251137998474434236[44] = 0.0;
   out_2251137998474434236[45] = 0.0;
   out_2251137998474434236[46] = 0.0;
   out_2251137998474434236[47] = 0.0;
   out_2251137998474434236[48] = 0.0;
   out_2251137998474434236[49] = 0.0;
   out_2251137998474434236[50] = 1.0;
   out_2251137998474434236[51] = 0.0;
   out_2251137998474434236[52] = 0.0;
   out_2251137998474434236[53] = 0.0;
   out_2251137998474434236[54] = 0.0;
   out_2251137998474434236[55] = 0.0;
   out_2251137998474434236[56] = 0.0;
   out_2251137998474434236[57] = 0.0;
   out_2251137998474434236[58] = 0.0;
   out_2251137998474434236[59] = 0.0;
   out_2251137998474434236[60] = 1.0;
   out_2251137998474434236[61] = 0.0;
   out_2251137998474434236[62] = 0.0;
   out_2251137998474434236[63] = 0.0;
   out_2251137998474434236[64] = 0.0;
   out_2251137998474434236[65] = 0.0;
   out_2251137998474434236[66] = 0.0;
   out_2251137998474434236[67] = 0.0;
   out_2251137998474434236[68] = 0.0;
   out_2251137998474434236[69] = 0.0;
   out_2251137998474434236[70] = 1.0;
   out_2251137998474434236[71] = 0.0;
   out_2251137998474434236[72] = 0.0;
   out_2251137998474434236[73] = 0.0;
   out_2251137998474434236[74] = 0.0;
   out_2251137998474434236[75] = 0.0;
   out_2251137998474434236[76] = 0.0;
   out_2251137998474434236[77] = 0.0;
   out_2251137998474434236[78] = 0.0;
   out_2251137998474434236[79] = 0.0;
   out_2251137998474434236[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_6158569066060984324) {
   out_6158569066060984324[0] = state[0];
   out_6158569066060984324[1] = state[1];
   out_6158569066060984324[2] = state[2];
   out_6158569066060984324[3] = state[3];
   out_6158569066060984324[4] = state[4];
   out_6158569066060984324[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_6158569066060984324[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_6158569066060984324[7] = state[7];
   out_6158569066060984324[8] = state[8];
}
void F_fun(double *state, double dt, double *out_2924022950507612763) {
   out_2924022950507612763[0] = 1;
   out_2924022950507612763[1] = 0;
   out_2924022950507612763[2] = 0;
   out_2924022950507612763[3] = 0;
   out_2924022950507612763[4] = 0;
   out_2924022950507612763[5] = 0;
   out_2924022950507612763[6] = 0;
   out_2924022950507612763[7] = 0;
   out_2924022950507612763[8] = 0;
   out_2924022950507612763[9] = 0;
   out_2924022950507612763[10] = 1;
   out_2924022950507612763[11] = 0;
   out_2924022950507612763[12] = 0;
   out_2924022950507612763[13] = 0;
   out_2924022950507612763[14] = 0;
   out_2924022950507612763[15] = 0;
   out_2924022950507612763[16] = 0;
   out_2924022950507612763[17] = 0;
   out_2924022950507612763[18] = 0;
   out_2924022950507612763[19] = 0;
   out_2924022950507612763[20] = 1;
   out_2924022950507612763[21] = 0;
   out_2924022950507612763[22] = 0;
   out_2924022950507612763[23] = 0;
   out_2924022950507612763[24] = 0;
   out_2924022950507612763[25] = 0;
   out_2924022950507612763[26] = 0;
   out_2924022950507612763[27] = 0;
   out_2924022950507612763[28] = 0;
   out_2924022950507612763[29] = 0;
   out_2924022950507612763[30] = 1;
   out_2924022950507612763[31] = 0;
   out_2924022950507612763[32] = 0;
   out_2924022950507612763[33] = 0;
   out_2924022950507612763[34] = 0;
   out_2924022950507612763[35] = 0;
   out_2924022950507612763[36] = 0;
   out_2924022950507612763[37] = 0;
   out_2924022950507612763[38] = 0;
   out_2924022950507612763[39] = 0;
   out_2924022950507612763[40] = 1;
   out_2924022950507612763[41] = 0;
   out_2924022950507612763[42] = 0;
   out_2924022950507612763[43] = 0;
   out_2924022950507612763[44] = 0;
   out_2924022950507612763[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_2924022950507612763[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_2924022950507612763[47] = -dt*stiffness_front*state[0]/state[1];
   out_2924022950507612763[48] = -dt*stiffness_front*state[0]/state[1];
   out_2924022950507612763[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_2924022950507612763[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_2924022950507612763[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_2924022950507612763[52] = dt*stiffness_front*state[0]/state[1];
   out_2924022950507612763[53] = -9.8100000000000005*dt;
   out_2924022950507612763[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_2924022950507612763[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_2924022950507612763[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_2924022950507612763[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_2924022950507612763[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_2924022950507612763[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_2924022950507612763[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_2924022950507612763[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_2924022950507612763[62] = 0;
   out_2924022950507612763[63] = 0;
   out_2924022950507612763[64] = 0;
   out_2924022950507612763[65] = 0;
   out_2924022950507612763[66] = 0;
   out_2924022950507612763[67] = 0;
   out_2924022950507612763[68] = 0;
   out_2924022950507612763[69] = 0;
   out_2924022950507612763[70] = 1;
   out_2924022950507612763[71] = 0;
   out_2924022950507612763[72] = 0;
   out_2924022950507612763[73] = 0;
   out_2924022950507612763[74] = 0;
   out_2924022950507612763[75] = 0;
   out_2924022950507612763[76] = 0;
   out_2924022950507612763[77] = 0;
   out_2924022950507612763[78] = 0;
   out_2924022950507612763[79] = 0;
   out_2924022950507612763[80] = 1;
}
void h_25(double *state, double *unused, double *out_6430317116152525900) {
   out_6430317116152525900[0] = state[6];
}
void H_25(double *state, double *unused, double *out_1271842651515057441) {
   out_1271842651515057441[0] = 0;
   out_1271842651515057441[1] = 0;
   out_1271842651515057441[2] = 0;
   out_1271842651515057441[3] = 0;
   out_1271842651515057441[4] = 0;
   out_1271842651515057441[5] = 0;
   out_1271842651515057441[6] = 1;
   out_1271842651515057441[7] = 0;
   out_1271842651515057441[8] = 0;
}
void h_24(double *state, double *unused, double *out_4801699207422417331) {
   out_4801699207422417331[0] = state[4];
   out_4801699207422417331[1] = state[5];
}
void H_24(double *state, double *unused, double *out_3474666675451451593) {
   out_3474666675451451593[0] = 0;
   out_3474666675451451593[1] = 0;
   out_3474666675451451593[2] = 0;
   out_3474666675451451593[3] = 0;
   out_3474666675451451593[4] = 1;
   out_3474666675451451593[5] = 0;
   out_3474666675451451593[6] = 0;
   out_3474666675451451593[7] = 0;
   out_3474666675451451593[8] = 0;
   out_3474666675451451593[9] = 0;
   out_3474666675451451593[10] = 0;
   out_3474666675451451593[11] = 0;
   out_3474666675451451593[12] = 0;
   out_3474666675451451593[13] = 0;
   out_3474666675451451593[14] = 1;
   out_3474666675451451593[15] = 0;
   out_3474666675451451593[16] = 0;
   out_3474666675451451593[17] = 0;
}
void h_30(double *state, double *unused, double *out_4253161700736353275) {
   out_4253161700736353275[0] = state[4];
}
void H_30(double *state, double *unused, double *out_8188532993006674196) {
   out_8188532993006674196[0] = 0;
   out_8188532993006674196[1] = 0;
   out_8188532993006674196[2] = 0;
   out_8188532993006674196[3] = 0;
   out_8188532993006674196[4] = 1;
   out_8188532993006674196[5] = 0;
   out_8188532993006674196[6] = 0;
   out_8188532993006674196[7] = 0;
   out_8188532993006674196[8] = 0;
}
void h_26(double *state, double *unused, double *out_3550717733059322360) {
   out_3550717733059322360[0] = state[7];
}
void H_26(double *state, double *unused, double *out_2469660667358998783) {
   out_2469660667358998783[0] = 0;
   out_2469660667358998783[1] = 0;
   out_2469660667358998783[2] = 0;
   out_2469660667358998783[3] = 0;
   out_2469660667358998783[4] = 0;
   out_2469660667358998783[5] = 0;
   out_2469660667358998783[6] = 0;
   out_2469660667358998783[7] = 1;
   out_2469660667358998783[8] = 0;
}
void h_27(double *state, double *unused, double *out_9203874854287172333) {
   out_9203874854287172333[0] = state[3];
}
void H_27(double *state, double *unused, double *out_6013769681206249285) {
   out_6013769681206249285[0] = 0;
   out_6013769681206249285[1] = 0;
   out_6013769681206249285[2] = 0;
   out_6013769681206249285[3] = 1;
   out_6013769681206249285[4] = 0;
   out_6013769681206249285[5] = 0;
   out_6013769681206249285[6] = 0;
   out_6013769681206249285[7] = 0;
   out_6013769681206249285[8] = 0;
}
void h_29(double *state, double *unused, double *out_2433039627936821397) {
   out_2433039627936821397[0] = state[1];
}
void H_29(double *state, double *unused, double *out_8698764337321066380) {
   out_8698764337321066380[0] = 0;
   out_8698764337321066380[1] = 1;
   out_8698764337321066380[2] = 0;
   out_8698764337321066380[3] = 0;
   out_8698764337321066380[4] = 0;
   out_8698764337321066380[5] = 0;
   out_8698764337321066380[6] = 0;
   out_8698764337321066380[7] = 0;
   out_8698764337321066380[8] = 0;
}
void h_28(double *state, double *unused, double *out_3637773670226662468) {
   out_3637773670226662468[0] = state[0];
}
void H_28(double *state, double *unused, double *out_781992062732832322) {
   out_781992062732832322[0] = 1;
   out_781992062732832322[1] = 0;
   out_781992062732832322[2] = 0;
   out_781992062732832322[3] = 0;
   out_781992062732832322[4] = 0;
   out_781992062732832322[5] = 0;
   out_781992062732832322[6] = 0;
   out_781992062732832322[7] = 0;
   out_781992062732832322[8] = 0;
}
void h_31(double *state, double *unused, double *out_340518110197825036) {
   out_340518110197825036[0] = state[8];
}
void H_31(double *state, double *unused, double *out_1302488613392017869) {
   out_1302488613392017869[0] = 0;
   out_1302488613392017869[1] = 0;
   out_1302488613392017869[2] = 0;
   out_1302488613392017869[3] = 0;
   out_1302488613392017869[4] = 0;
   out_1302488613392017869[5] = 0;
   out_1302488613392017869[6] = 0;
   out_1302488613392017869[7] = 0;
   out_1302488613392017869[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_356494301180194140) {
  err_fun(nom_x, delta_x, out_356494301180194140);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_4272084214369343891) {
  inv_err_fun(nom_x, true_x, out_4272084214369343891);
}
void car_H_mod_fun(double *state, double *out_2251137998474434236) {
  H_mod_fun(state, out_2251137998474434236);
}
void car_f_fun(double *state, double dt, double *out_6158569066060984324) {
  f_fun(state,  dt, out_6158569066060984324);
}
void car_F_fun(double *state, double dt, double *out_2924022950507612763) {
  F_fun(state,  dt, out_2924022950507612763);
}
void car_h_25(double *state, double *unused, double *out_6430317116152525900) {
  h_25(state, unused, out_6430317116152525900);
}
void car_H_25(double *state, double *unused, double *out_1271842651515057441) {
  H_25(state, unused, out_1271842651515057441);
}
void car_h_24(double *state, double *unused, double *out_4801699207422417331) {
  h_24(state, unused, out_4801699207422417331);
}
void car_H_24(double *state, double *unused, double *out_3474666675451451593) {
  H_24(state, unused, out_3474666675451451593);
}
void car_h_30(double *state, double *unused, double *out_4253161700736353275) {
  h_30(state, unused, out_4253161700736353275);
}
void car_H_30(double *state, double *unused, double *out_8188532993006674196) {
  H_30(state, unused, out_8188532993006674196);
}
void car_h_26(double *state, double *unused, double *out_3550717733059322360) {
  h_26(state, unused, out_3550717733059322360);
}
void car_H_26(double *state, double *unused, double *out_2469660667358998783) {
  H_26(state, unused, out_2469660667358998783);
}
void car_h_27(double *state, double *unused, double *out_9203874854287172333) {
  h_27(state, unused, out_9203874854287172333);
}
void car_H_27(double *state, double *unused, double *out_6013769681206249285) {
  H_27(state, unused, out_6013769681206249285);
}
void car_h_29(double *state, double *unused, double *out_2433039627936821397) {
  h_29(state, unused, out_2433039627936821397);
}
void car_H_29(double *state, double *unused, double *out_8698764337321066380) {
  H_29(state, unused, out_8698764337321066380);
}
void car_h_28(double *state, double *unused, double *out_3637773670226662468) {
  h_28(state, unused, out_3637773670226662468);
}
void car_H_28(double *state, double *unused, double *out_781992062732832322) {
  H_28(state, unused, out_781992062732832322);
}
void car_h_31(double *state, double *unused, double *out_340518110197825036) {
  h_31(state, unused, out_340518110197825036);
}
void car_H_31(double *state, double *unused, double *out_1302488613392017869) {
  H_31(state, unused, out_1302488613392017869);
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
