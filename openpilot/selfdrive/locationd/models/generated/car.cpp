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
void err_fun(double *nom_x, double *delta_x, double *out_2685517527161542265) {
   out_2685517527161542265[0] = delta_x[0] + nom_x[0];
   out_2685517527161542265[1] = delta_x[1] + nom_x[1];
   out_2685517527161542265[2] = delta_x[2] + nom_x[2];
   out_2685517527161542265[3] = delta_x[3] + nom_x[3];
   out_2685517527161542265[4] = delta_x[4] + nom_x[4];
   out_2685517527161542265[5] = delta_x[5] + nom_x[5];
   out_2685517527161542265[6] = delta_x[6] + nom_x[6];
   out_2685517527161542265[7] = delta_x[7] + nom_x[7];
   out_2685517527161542265[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_6008589780658484223) {
   out_6008589780658484223[0] = -nom_x[0] + true_x[0];
   out_6008589780658484223[1] = -nom_x[1] + true_x[1];
   out_6008589780658484223[2] = -nom_x[2] + true_x[2];
   out_6008589780658484223[3] = -nom_x[3] + true_x[3];
   out_6008589780658484223[4] = -nom_x[4] + true_x[4];
   out_6008589780658484223[5] = -nom_x[5] + true_x[5];
   out_6008589780658484223[6] = -nom_x[6] + true_x[6];
   out_6008589780658484223[7] = -nom_x[7] + true_x[7];
   out_6008589780658484223[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_4060010063326870975) {
   out_4060010063326870975[0] = 1.0;
   out_4060010063326870975[1] = 0.0;
   out_4060010063326870975[2] = 0.0;
   out_4060010063326870975[3] = 0.0;
   out_4060010063326870975[4] = 0.0;
   out_4060010063326870975[5] = 0.0;
   out_4060010063326870975[6] = 0.0;
   out_4060010063326870975[7] = 0.0;
   out_4060010063326870975[8] = 0.0;
   out_4060010063326870975[9] = 0.0;
   out_4060010063326870975[10] = 1.0;
   out_4060010063326870975[11] = 0.0;
   out_4060010063326870975[12] = 0.0;
   out_4060010063326870975[13] = 0.0;
   out_4060010063326870975[14] = 0.0;
   out_4060010063326870975[15] = 0.0;
   out_4060010063326870975[16] = 0.0;
   out_4060010063326870975[17] = 0.0;
   out_4060010063326870975[18] = 0.0;
   out_4060010063326870975[19] = 0.0;
   out_4060010063326870975[20] = 1.0;
   out_4060010063326870975[21] = 0.0;
   out_4060010063326870975[22] = 0.0;
   out_4060010063326870975[23] = 0.0;
   out_4060010063326870975[24] = 0.0;
   out_4060010063326870975[25] = 0.0;
   out_4060010063326870975[26] = 0.0;
   out_4060010063326870975[27] = 0.0;
   out_4060010063326870975[28] = 0.0;
   out_4060010063326870975[29] = 0.0;
   out_4060010063326870975[30] = 1.0;
   out_4060010063326870975[31] = 0.0;
   out_4060010063326870975[32] = 0.0;
   out_4060010063326870975[33] = 0.0;
   out_4060010063326870975[34] = 0.0;
   out_4060010063326870975[35] = 0.0;
   out_4060010063326870975[36] = 0.0;
   out_4060010063326870975[37] = 0.0;
   out_4060010063326870975[38] = 0.0;
   out_4060010063326870975[39] = 0.0;
   out_4060010063326870975[40] = 1.0;
   out_4060010063326870975[41] = 0.0;
   out_4060010063326870975[42] = 0.0;
   out_4060010063326870975[43] = 0.0;
   out_4060010063326870975[44] = 0.0;
   out_4060010063326870975[45] = 0.0;
   out_4060010063326870975[46] = 0.0;
   out_4060010063326870975[47] = 0.0;
   out_4060010063326870975[48] = 0.0;
   out_4060010063326870975[49] = 0.0;
   out_4060010063326870975[50] = 1.0;
   out_4060010063326870975[51] = 0.0;
   out_4060010063326870975[52] = 0.0;
   out_4060010063326870975[53] = 0.0;
   out_4060010063326870975[54] = 0.0;
   out_4060010063326870975[55] = 0.0;
   out_4060010063326870975[56] = 0.0;
   out_4060010063326870975[57] = 0.0;
   out_4060010063326870975[58] = 0.0;
   out_4060010063326870975[59] = 0.0;
   out_4060010063326870975[60] = 1.0;
   out_4060010063326870975[61] = 0.0;
   out_4060010063326870975[62] = 0.0;
   out_4060010063326870975[63] = 0.0;
   out_4060010063326870975[64] = 0.0;
   out_4060010063326870975[65] = 0.0;
   out_4060010063326870975[66] = 0.0;
   out_4060010063326870975[67] = 0.0;
   out_4060010063326870975[68] = 0.0;
   out_4060010063326870975[69] = 0.0;
   out_4060010063326870975[70] = 1.0;
   out_4060010063326870975[71] = 0.0;
   out_4060010063326870975[72] = 0.0;
   out_4060010063326870975[73] = 0.0;
   out_4060010063326870975[74] = 0.0;
   out_4060010063326870975[75] = 0.0;
   out_4060010063326870975[76] = 0.0;
   out_4060010063326870975[77] = 0.0;
   out_4060010063326870975[78] = 0.0;
   out_4060010063326870975[79] = 0.0;
   out_4060010063326870975[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_4382641615516782574) {
   out_4382641615516782574[0] = state[0];
   out_4382641615516782574[1] = state[1];
   out_4382641615516782574[2] = state[2];
   out_4382641615516782574[3] = state[3];
   out_4382641615516782574[4] = state[4];
   out_4382641615516782574[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_4382641615516782574[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_4382641615516782574[7] = state[7];
   out_4382641615516782574[8] = state[8];
}
void F_fun(double *state, double dt, double *out_8418829827125769143) {
   out_8418829827125769143[0] = 1;
   out_8418829827125769143[1] = 0;
   out_8418829827125769143[2] = 0;
   out_8418829827125769143[3] = 0;
   out_8418829827125769143[4] = 0;
   out_8418829827125769143[5] = 0;
   out_8418829827125769143[6] = 0;
   out_8418829827125769143[7] = 0;
   out_8418829827125769143[8] = 0;
   out_8418829827125769143[9] = 0;
   out_8418829827125769143[10] = 1;
   out_8418829827125769143[11] = 0;
   out_8418829827125769143[12] = 0;
   out_8418829827125769143[13] = 0;
   out_8418829827125769143[14] = 0;
   out_8418829827125769143[15] = 0;
   out_8418829827125769143[16] = 0;
   out_8418829827125769143[17] = 0;
   out_8418829827125769143[18] = 0;
   out_8418829827125769143[19] = 0;
   out_8418829827125769143[20] = 1;
   out_8418829827125769143[21] = 0;
   out_8418829827125769143[22] = 0;
   out_8418829827125769143[23] = 0;
   out_8418829827125769143[24] = 0;
   out_8418829827125769143[25] = 0;
   out_8418829827125769143[26] = 0;
   out_8418829827125769143[27] = 0;
   out_8418829827125769143[28] = 0;
   out_8418829827125769143[29] = 0;
   out_8418829827125769143[30] = 1;
   out_8418829827125769143[31] = 0;
   out_8418829827125769143[32] = 0;
   out_8418829827125769143[33] = 0;
   out_8418829827125769143[34] = 0;
   out_8418829827125769143[35] = 0;
   out_8418829827125769143[36] = 0;
   out_8418829827125769143[37] = 0;
   out_8418829827125769143[38] = 0;
   out_8418829827125769143[39] = 0;
   out_8418829827125769143[40] = 1;
   out_8418829827125769143[41] = 0;
   out_8418829827125769143[42] = 0;
   out_8418829827125769143[43] = 0;
   out_8418829827125769143[44] = 0;
   out_8418829827125769143[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_8418829827125769143[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_8418829827125769143[47] = -dt*stiffness_front*state[0]/state[1];
   out_8418829827125769143[48] = -dt*stiffness_front*state[0]/state[1];
   out_8418829827125769143[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_8418829827125769143[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_8418829827125769143[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_8418829827125769143[52] = dt*stiffness_front*state[0]/state[1];
   out_8418829827125769143[53] = -9.8100000000000005*dt;
   out_8418829827125769143[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_8418829827125769143[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_8418829827125769143[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_8418829827125769143[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_8418829827125769143[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_8418829827125769143[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_8418829827125769143[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_8418829827125769143[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_8418829827125769143[62] = 0;
   out_8418829827125769143[63] = 0;
   out_8418829827125769143[64] = 0;
   out_8418829827125769143[65] = 0;
   out_8418829827125769143[66] = 0;
   out_8418829827125769143[67] = 0;
   out_8418829827125769143[68] = 0;
   out_8418829827125769143[69] = 0;
   out_8418829827125769143[70] = 1;
   out_8418829827125769143[71] = 0;
   out_8418829827125769143[72] = 0;
   out_8418829827125769143[73] = 0;
   out_8418829827125769143[74] = 0;
   out_8418829827125769143[75] = 0;
   out_8418829827125769143[76] = 0;
   out_8418829827125769143[77] = 0;
   out_8418829827125769143[78] = 0;
   out_8418829827125769143[79] = 0;
   out_8418829827125769143[80] = 1;
}
void h_25(double *state, double *unused, double *out_4379083550471085291) {
   out_4379083550471085291[0] = state[6];
}
void H_25(double *state, double *unused, double *out_6574256959665616567) {
   out_6574256959665616567[0] = 0;
   out_6574256959665616567[1] = 0;
   out_6574256959665616567[2] = 0;
   out_6574256959665616567[3] = 0;
   out_6574256959665616567[4] = 0;
   out_6574256959665616567[5] = 0;
   out_6574256959665616567[6] = 1;
   out_6574256959665616567[7] = 0;
   out_6574256959665616567[8] = 0;
}
void h_24(double *state, double *unused, double *out_5110257422323924985) {
   out_5110257422323924985[0] = state[4];
   out_5110257422323924985[1] = state[5];
}
void H_24(double *state, double *unused, double *out_447036457503934370) {
   out_447036457503934370[0] = 0;
   out_447036457503934370[1] = 0;
   out_447036457503934370[2] = 0;
   out_447036457503934370[3] = 0;
   out_447036457503934370[4] = 1;
   out_447036457503934370[5] = 0;
   out_447036457503934370[6] = 0;
   out_447036457503934370[7] = 0;
   out_447036457503934370[8] = 0;
   out_447036457503934370[9] = 0;
   out_447036457503934370[10] = 0;
   out_447036457503934370[11] = 0;
   out_447036457503934370[12] = 0;
   out_447036457503934370[13] = 0;
   out_447036457503934370[14] = 1;
   out_447036457503934370[15] = 0;
   out_447036457503934370[16] = 0;
   out_447036457503934370[17] = 0;
}
void h_30(double *state, double *unused, double *out_2588231614209947203) {
   out_2588231614209947203[0] = state[4];
}
void H_30(double *state, double *unused, double *out_9092589918172865194) {
   out_9092589918172865194[0] = 0;
   out_9092589918172865194[1] = 0;
   out_9092589918172865194[2] = 0;
   out_9092589918172865194[3] = 0;
   out_9092589918172865194[4] = 1;
   out_9092589918172865194[5] = 0;
   out_9092589918172865194[6] = 0;
   out_9092589918172865194[7] = 0;
   out_9092589918172865194[8] = 0;
}
void h_26(double *state, double *unused, double *out_2413441653450898442) {
   out_2413441653450898442[0] = state[7];
}
void H_26(double *state, double *unused, double *out_2832753640791560343) {
   out_2832753640791560343[0] = 0;
   out_2832753640791560343[1] = 0;
   out_2832753640791560343[2] = 0;
   out_2832753640791560343[3] = 0;
   out_2832753640791560343[4] = 0;
   out_2832753640791560343[5] = 0;
   out_2832753640791560343[6] = 0;
   out_2832753640791560343[7] = 1;
   out_2832753640791560343[8] = 0;
}
void h_27(double *state, double *unused, double *out_1499201937087629797) {
   out_1499201937087629797[0] = state[3];
}
void H_27(double *state, double *unused, double *out_6917826606372440283) {
   out_6917826606372440283[0] = 0;
   out_6917826606372440283[1] = 0;
   out_6917826606372440283[2] = 0;
   out_6917826606372440283[3] = 1;
   out_6917826606372440283[4] = 0;
   out_6917826606372440283[5] = 0;
   out_6917826606372440283[6] = 0;
   out_6917826606372440283[7] = 0;
   out_6917826606372440283[8] = 0;
}
void h_29(double *state, double *unused, double *out_897783779474266243) {
   out_897783779474266243[0] = state[1];
}
void H_29(double *state, double *unused, double *out_8843922811222294238) {
   out_8843922811222294238[0] = 0;
   out_8843922811222294238[1] = 1;
   out_8843922811222294238[2] = 0;
   out_8843922811222294238[3] = 0;
   out_8843922811222294238[4] = 0;
   out_8843922811222294238[5] = 0;
   out_8843922811222294238[6] = 0;
   out_8843922811222294238[7] = 0;
   out_8843922811222294238[8] = 0;
}
void h_28(double *state, double *unused, double *out_6500875204748475442) {
   out_6500875204748475442[0] = state[0];
}
void H_28(double *state, double *unused, double *out_4520422245417726804) {
   out_4520422245417726804[0] = 1;
   out_4520422245417726804[1] = 0;
   out_4520422245417726804[2] = 0;
   out_4520422245417726804[3] = 0;
   out_4520422245417726804[4] = 0;
   out_4520422245417726804[5] = 0;
   out_4520422245417726804[6] = 0;
   out_4520422245417726804[7] = 0;
   out_4520422245417726804[8] = 0;
}
void h_31(double *state, double *unused, double *out_8016533078725107641) {
   out_8016533078725107641[0] = state[8];
}
void H_31(double *state, double *unused, double *out_2206545538558208867) {
   out_2206545538558208867[0] = 0;
   out_2206545538558208867[1] = 0;
   out_2206545538558208867[2] = 0;
   out_2206545538558208867[3] = 0;
   out_2206545538558208867[4] = 0;
   out_2206545538558208867[5] = 0;
   out_2206545538558208867[6] = 0;
   out_2206545538558208867[7] = 0;
   out_2206545538558208867[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_2685517527161542265) {
  err_fun(nom_x, delta_x, out_2685517527161542265);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_6008589780658484223) {
  inv_err_fun(nom_x, true_x, out_6008589780658484223);
}
void car_H_mod_fun(double *state, double *out_4060010063326870975) {
  H_mod_fun(state, out_4060010063326870975);
}
void car_f_fun(double *state, double dt, double *out_4382641615516782574) {
  f_fun(state,  dt, out_4382641615516782574);
}
void car_F_fun(double *state, double dt, double *out_8418829827125769143) {
  F_fun(state,  dt, out_8418829827125769143);
}
void car_h_25(double *state, double *unused, double *out_4379083550471085291) {
  h_25(state, unused, out_4379083550471085291);
}
void car_H_25(double *state, double *unused, double *out_6574256959665616567) {
  H_25(state, unused, out_6574256959665616567);
}
void car_h_24(double *state, double *unused, double *out_5110257422323924985) {
  h_24(state, unused, out_5110257422323924985);
}
void car_H_24(double *state, double *unused, double *out_447036457503934370) {
  H_24(state, unused, out_447036457503934370);
}
void car_h_30(double *state, double *unused, double *out_2588231614209947203) {
  h_30(state, unused, out_2588231614209947203);
}
void car_H_30(double *state, double *unused, double *out_9092589918172865194) {
  H_30(state, unused, out_9092589918172865194);
}
void car_h_26(double *state, double *unused, double *out_2413441653450898442) {
  h_26(state, unused, out_2413441653450898442);
}
void car_H_26(double *state, double *unused, double *out_2832753640791560343) {
  H_26(state, unused, out_2832753640791560343);
}
void car_h_27(double *state, double *unused, double *out_1499201937087629797) {
  h_27(state, unused, out_1499201937087629797);
}
void car_H_27(double *state, double *unused, double *out_6917826606372440283) {
  H_27(state, unused, out_6917826606372440283);
}
void car_h_29(double *state, double *unused, double *out_897783779474266243) {
  h_29(state, unused, out_897783779474266243);
}
void car_H_29(double *state, double *unused, double *out_8843922811222294238) {
  H_29(state, unused, out_8843922811222294238);
}
void car_h_28(double *state, double *unused, double *out_6500875204748475442) {
  h_28(state, unused, out_6500875204748475442);
}
void car_H_28(double *state, double *unused, double *out_4520422245417726804) {
  H_28(state, unused, out_4520422245417726804);
}
void car_h_31(double *state, double *unused, double *out_8016533078725107641) {
  h_31(state, unused, out_8016533078725107641);
}
void car_H_31(double *state, double *unused, double *out_2206545538558208867) {
  H_31(state, unused, out_2206545538558208867);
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
