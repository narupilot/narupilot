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
void err_fun(double *nom_x, double *delta_x, double *out_5233878685374420811) {
   out_5233878685374420811[0] = delta_x[0] + nom_x[0];
   out_5233878685374420811[1] = delta_x[1] + nom_x[1];
   out_5233878685374420811[2] = delta_x[2] + nom_x[2];
   out_5233878685374420811[3] = delta_x[3] + nom_x[3];
   out_5233878685374420811[4] = delta_x[4] + nom_x[4];
   out_5233878685374420811[5] = delta_x[5] + nom_x[5];
   out_5233878685374420811[6] = delta_x[6] + nom_x[6];
   out_5233878685374420811[7] = delta_x[7] + nom_x[7];
   out_5233878685374420811[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_4219237822105583853) {
   out_4219237822105583853[0] = -nom_x[0] + true_x[0];
   out_4219237822105583853[1] = -nom_x[1] + true_x[1];
   out_4219237822105583853[2] = -nom_x[2] + true_x[2];
   out_4219237822105583853[3] = -nom_x[3] + true_x[3];
   out_4219237822105583853[4] = -nom_x[4] + true_x[4];
   out_4219237822105583853[5] = -nom_x[5] + true_x[5];
   out_4219237822105583853[6] = -nom_x[6] + true_x[6];
   out_4219237822105583853[7] = -nom_x[7] + true_x[7];
   out_4219237822105583853[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_1235377339138635268) {
   out_1235377339138635268[0] = 1.0;
   out_1235377339138635268[1] = 0.0;
   out_1235377339138635268[2] = 0.0;
   out_1235377339138635268[3] = 0.0;
   out_1235377339138635268[4] = 0.0;
   out_1235377339138635268[5] = 0.0;
   out_1235377339138635268[6] = 0.0;
   out_1235377339138635268[7] = 0.0;
   out_1235377339138635268[8] = 0.0;
   out_1235377339138635268[9] = 0.0;
   out_1235377339138635268[10] = 1.0;
   out_1235377339138635268[11] = 0.0;
   out_1235377339138635268[12] = 0.0;
   out_1235377339138635268[13] = 0.0;
   out_1235377339138635268[14] = 0.0;
   out_1235377339138635268[15] = 0.0;
   out_1235377339138635268[16] = 0.0;
   out_1235377339138635268[17] = 0.0;
   out_1235377339138635268[18] = 0.0;
   out_1235377339138635268[19] = 0.0;
   out_1235377339138635268[20] = 1.0;
   out_1235377339138635268[21] = 0.0;
   out_1235377339138635268[22] = 0.0;
   out_1235377339138635268[23] = 0.0;
   out_1235377339138635268[24] = 0.0;
   out_1235377339138635268[25] = 0.0;
   out_1235377339138635268[26] = 0.0;
   out_1235377339138635268[27] = 0.0;
   out_1235377339138635268[28] = 0.0;
   out_1235377339138635268[29] = 0.0;
   out_1235377339138635268[30] = 1.0;
   out_1235377339138635268[31] = 0.0;
   out_1235377339138635268[32] = 0.0;
   out_1235377339138635268[33] = 0.0;
   out_1235377339138635268[34] = 0.0;
   out_1235377339138635268[35] = 0.0;
   out_1235377339138635268[36] = 0.0;
   out_1235377339138635268[37] = 0.0;
   out_1235377339138635268[38] = 0.0;
   out_1235377339138635268[39] = 0.0;
   out_1235377339138635268[40] = 1.0;
   out_1235377339138635268[41] = 0.0;
   out_1235377339138635268[42] = 0.0;
   out_1235377339138635268[43] = 0.0;
   out_1235377339138635268[44] = 0.0;
   out_1235377339138635268[45] = 0.0;
   out_1235377339138635268[46] = 0.0;
   out_1235377339138635268[47] = 0.0;
   out_1235377339138635268[48] = 0.0;
   out_1235377339138635268[49] = 0.0;
   out_1235377339138635268[50] = 1.0;
   out_1235377339138635268[51] = 0.0;
   out_1235377339138635268[52] = 0.0;
   out_1235377339138635268[53] = 0.0;
   out_1235377339138635268[54] = 0.0;
   out_1235377339138635268[55] = 0.0;
   out_1235377339138635268[56] = 0.0;
   out_1235377339138635268[57] = 0.0;
   out_1235377339138635268[58] = 0.0;
   out_1235377339138635268[59] = 0.0;
   out_1235377339138635268[60] = 1.0;
   out_1235377339138635268[61] = 0.0;
   out_1235377339138635268[62] = 0.0;
   out_1235377339138635268[63] = 0.0;
   out_1235377339138635268[64] = 0.0;
   out_1235377339138635268[65] = 0.0;
   out_1235377339138635268[66] = 0.0;
   out_1235377339138635268[67] = 0.0;
   out_1235377339138635268[68] = 0.0;
   out_1235377339138635268[69] = 0.0;
   out_1235377339138635268[70] = 1.0;
   out_1235377339138635268[71] = 0.0;
   out_1235377339138635268[72] = 0.0;
   out_1235377339138635268[73] = 0.0;
   out_1235377339138635268[74] = 0.0;
   out_1235377339138635268[75] = 0.0;
   out_1235377339138635268[76] = 0.0;
   out_1235377339138635268[77] = 0.0;
   out_1235377339138635268[78] = 0.0;
   out_1235377339138635268[79] = 0.0;
   out_1235377339138635268[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_949669297030576653) {
   out_949669297030576653[0] = state[0];
   out_949669297030576653[1] = state[1];
   out_949669297030576653[2] = state[2];
   out_949669297030576653[3] = state[3];
   out_949669297030576653[4] = state[4];
   out_949669297030576653[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_949669297030576653[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_949669297030576653[7] = state[7];
   out_949669297030576653[8] = state[8];
}
void F_fun(double *state, double dt, double *out_8696828308768848184) {
   out_8696828308768848184[0] = 1;
   out_8696828308768848184[1] = 0;
   out_8696828308768848184[2] = 0;
   out_8696828308768848184[3] = 0;
   out_8696828308768848184[4] = 0;
   out_8696828308768848184[5] = 0;
   out_8696828308768848184[6] = 0;
   out_8696828308768848184[7] = 0;
   out_8696828308768848184[8] = 0;
   out_8696828308768848184[9] = 0;
   out_8696828308768848184[10] = 1;
   out_8696828308768848184[11] = 0;
   out_8696828308768848184[12] = 0;
   out_8696828308768848184[13] = 0;
   out_8696828308768848184[14] = 0;
   out_8696828308768848184[15] = 0;
   out_8696828308768848184[16] = 0;
   out_8696828308768848184[17] = 0;
   out_8696828308768848184[18] = 0;
   out_8696828308768848184[19] = 0;
   out_8696828308768848184[20] = 1;
   out_8696828308768848184[21] = 0;
   out_8696828308768848184[22] = 0;
   out_8696828308768848184[23] = 0;
   out_8696828308768848184[24] = 0;
   out_8696828308768848184[25] = 0;
   out_8696828308768848184[26] = 0;
   out_8696828308768848184[27] = 0;
   out_8696828308768848184[28] = 0;
   out_8696828308768848184[29] = 0;
   out_8696828308768848184[30] = 1;
   out_8696828308768848184[31] = 0;
   out_8696828308768848184[32] = 0;
   out_8696828308768848184[33] = 0;
   out_8696828308768848184[34] = 0;
   out_8696828308768848184[35] = 0;
   out_8696828308768848184[36] = 0;
   out_8696828308768848184[37] = 0;
   out_8696828308768848184[38] = 0;
   out_8696828308768848184[39] = 0;
   out_8696828308768848184[40] = 1;
   out_8696828308768848184[41] = 0;
   out_8696828308768848184[42] = 0;
   out_8696828308768848184[43] = 0;
   out_8696828308768848184[44] = 0;
   out_8696828308768848184[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_8696828308768848184[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_8696828308768848184[47] = -dt*stiffness_front*state[0]/state[1];
   out_8696828308768848184[48] = -dt*stiffness_front*state[0]/state[1];
   out_8696828308768848184[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_8696828308768848184[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_8696828308768848184[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_8696828308768848184[52] = dt*stiffness_front*state[0]/state[1];
   out_8696828308768848184[53] = -9.8100000000000005*dt;
   out_8696828308768848184[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_8696828308768848184[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_8696828308768848184[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_8696828308768848184[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_8696828308768848184[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_8696828308768848184[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_8696828308768848184[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_8696828308768848184[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_8696828308768848184[62] = 0;
   out_8696828308768848184[63] = 0;
   out_8696828308768848184[64] = 0;
   out_8696828308768848184[65] = 0;
   out_8696828308768848184[66] = 0;
   out_8696828308768848184[67] = 0;
   out_8696828308768848184[68] = 0;
   out_8696828308768848184[69] = 0;
   out_8696828308768848184[70] = 1;
   out_8696828308768848184[71] = 0;
   out_8696828308768848184[72] = 0;
   out_8696828308768848184[73] = 0;
   out_8696828308768848184[74] = 0;
   out_8696828308768848184[75] = 0;
   out_8696828308768848184[76] = 0;
   out_8696828308768848184[77] = 0;
   out_8696828308768848184[78] = 0;
   out_8696828308768848184[79] = 0;
   out_8696828308768848184[80] = 1;
}
void h_25(double *state, double *unused, double *out_6342233823364852931) {
   out_6342233823364852931[0] = state[6];
}
void H_25(double *state, double *unused, double *out_1401179585876790926) {
   out_1401179585876790926[0] = 0;
   out_1401179585876790926[1] = 0;
   out_1401179585876790926[2] = 0;
   out_1401179585876790926[3] = 0;
   out_1401179585876790926[4] = 0;
   out_1401179585876790926[5] = 0;
   out_1401179585876790926[6] = 1;
   out_1401179585876790926[7] = 0;
   out_1401179585876790926[8] = 0;
}
void h_24(double *state, double *unused, double *out_3953121464506069023) {
   out_3953121464506069023[0] = state[4];
   out_3953121464506069023[1] = state[5];
}
void H_24(double *state, double *unused, double *out_4410206045145986039) {
   out_4410206045145986039[0] = 0;
   out_4410206045145986039[1] = 0;
   out_4410206045145986039[2] = 0;
   out_4410206045145986039[3] = 0;
   out_4410206045145986039[4] = 1;
   out_4410206045145986039[5] = 0;
   out_4410206045145986039[6] = 0;
   out_4410206045145986039[7] = 0;
   out_4410206045145986039[8] = 0;
   out_4410206045145986039[9] = 0;
   out_4410206045145986039[10] = 0;
   out_4410206045145986039[11] = 0;
   out_4410206045145986039[12] = 0;
   out_4410206045145986039[13] = 0;
   out_4410206045145986039[14] = 1;
   out_4410206045145986039[15] = 0;
   out_4410206045145986039[16] = 0;
   out_4410206045145986039[17] = 0;
}
void h_30(double *state, double *unused, double *out_4341244993524026244) {
   out_4341244993524026244[0] = state[4];
}
void H_30(double *state, double *unused, double *out_1117153372630457701) {
   out_1117153372630457701[0] = 0;
   out_1117153372630457701[1] = 0;
   out_1117153372630457701[2] = 0;
   out_1117153372630457701[3] = 0;
   out_1117153372630457701[4] = 1;
   out_1117153372630457701[5] = 0;
   out_1117153372630457701[6] = 0;
   out_1117153372630457701[7] = 0;
   out_1117153372630457701[8] = 0;
}
void h_26(double *state, double *unused, double *out_3737929108847548727) {
   out_3737929108847548727[0] = state[7];
}
void H_26(double *state, double *unused, double *out_5142682904750847150) {
   out_5142682904750847150[0] = 0;
   out_5142682904750847150[1] = 0;
   out_5142682904750847150[2] = 0;
   out_5142682904750847150[3] = 0;
   out_5142682904750847150[4] = 0;
   out_5142682904750847150[5] = 0;
   out_5142682904750847150[6] = 0;
   out_5142682904750847150[7] = 1;
   out_5142682904750847150[8] = 0;
}
void h_27(double *state, double *unused, double *out_3122541078337857920) {
   out_3122541078337857920[0] = state[3];
}
void H_27(double *state, double *unused, double *out_3705281844820455907) {
   out_3705281844820455907[0] = 0;
   out_3705281844820455907[1] = 0;
   out_3705281844820455907[2] = 0;
   out_3705281844820455907[3] = 1;
   out_3705281844820455907[4] = 0;
   out_3705281844820455907[5] = 0;
   out_3705281844820455907[6] = 0;
   out_3705281844820455907[7] = 0;
   out_3705281844820455907[8] = 0;
}
void h_29(double *state, double *unused, double *out_9103825812524679727) {
   out_9103825812524679727[0] = state[1];
}
void H_29(double *state, double *unused, double *out_5418644571690006940) {
   out_5418644571690006940[0] = 0;
   out_5418644571690006940[1] = 1;
   out_5418644571690006940[2] = 0;
   out_5418644571690006940[3] = 0;
   out_5418644571690006940[4] = 0;
   out_5418644571690006940[5] = 0;
   out_5418644571690006940[6] = 0;
   out_5418644571690006940[7] = 0;
   out_5418644571690006940[8] = 0;
}
void h_28(double *state, double *unused, double *out_8124214345998703565) {
   out_8124214345998703565[0] = state[0];
}
void H_28(double *state, double *unused, double *out_3455014300124680689) {
   out_3455014300124680689[0] = 1;
   out_3455014300124680689[1] = 0;
   out_3455014300124680689[2] = 0;
   out_3455014300124680689[3] = 0;
   out_3455014300124680689[4] = 0;
   out_3455014300124680689[5] = 0;
   out_3455014300124680689[6] = 0;
   out_3455014300124680689[7] = 0;
   out_3455014300124680689[8] = 0;
}
void h_31(double *state, double *unused, double *out_428601402985498005) {
   out_428601402985498005[0] = state[8];
}
void H_31(double *state, double *unused, double *out_1370533623999830498) {
   out_1370533623999830498[0] = 0;
   out_1370533623999830498[1] = 0;
   out_1370533623999830498[2] = 0;
   out_1370533623999830498[3] = 0;
   out_1370533623999830498[4] = 0;
   out_1370533623999830498[5] = 0;
   out_1370533623999830498[6] = 0;
   out_1370533623999830498[7] = 0;
   out_1370533623999830498[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_5233878685374420811) {
  err_fun(nom_x, delta_x, out_5233878685374420811);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_4219237822105583853) {
  inv_err_fun(nom_x, true_x, out_4219237822105583853);
}
void car_H_mod_fun(double *state, double *out_1235377339138635268) {
  H_mod_fun(state, out_1235377339138635268);
}
void car_f_fun(double *state, double dt, double *out_949669297030576653) {
  f_fun(state,  dt, out_949669297030576653);
}
void car_F_fun(double *state, double dt, double *out_8696828308768848184) {
  F_fun(state,  dt, out_8696828308768848184);
}
void car_h_25(double *state, double *unused, double *out_6342233823364852931) {
  h_25(state, unused, out_6342233823364852931);
}
void car_H_25(double *state, double *unused, double *out_1401179585876790926) {
  H_25(state, unused, out_1401179585876790926);
}
void car_h_24(double *state, double *unused, double *out_3953121464506069023) {
  h_24(state, unused, out_3953121464506069023);
}
void car_H_24(double *state, double *unused, double *out_4410206045145986039) {
  H_24(state, unused, out_4410206045145986039);
}
void car_h_30(double *state, double *unused, double *out_4341244993524026244) {
  h_30(state, unused, out_4341244993524026244);
}
void car_H_30(double *state, double *unused, double *out_1117153372630457701) {
  H_30(state, unused, out_1117153372630457701);
}
void car_h_26(double *state, double *unused, double *out_3737929108847548727) {
  h_26(state, unused, out_3737929108847548727);
}
void car_H_26(double *state, double *unused, double *out_5142682904750847150) {
  H_26(state, unused, out_5142682904750847150);
}
void car_h_27(double *state, double *unused, double *out_3122541078337857920) {
  h_27(state, unused, out_3122541078337857920);
}
void car_H_27(double *state, double *unused, double *out_3705281844820455907) {
  H_27(state, unused, out_3705281844820455907);
}
void car_h_29(double *state, double *unused, double *out_9103825812524679727) {
  h_29(state, unused, out_9103825812524679727);
}
void car_H_29(double *state, double *unused, double *out_5418644571690006940) {
  H_29(state, unused, out_5418644571690006940);
}
void car_h_28(double *state, double *unused, double *out_8124214345998703565) {
  h_28(state, unused, out_8124214345998703565);
}
void car_H_28(double *state, double *unused, double *out_3455014300124680689) {
  H_28(state, unused, out_3455014300124680689);
}
void car_h_31(double *state, double *unused, double *out_428601402985498005) {
  h_31(state, unused, out_428601402985498005);
}
void car_H_31(double *state, double *unused, double *out_1370533623999830498) {
  H_31(state, unused, out_1370533623999830498);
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
