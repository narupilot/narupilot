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
void err_fun(double *nom_x, double *delta_x, double *out_7841566855680709977) {
   out_7841566855680709977[0] = delta_x[0] + nom_x[0];
   out_7841566855680709977[1] = delta_x[1] + nom_x[1];
   out_7841566855680709977[2] = delta_x[2] + nom_x[2];
   out_7841566855680709977[3] = delta_x[3] + nom_x[3];
   out_7841566855680709977[4] = delta_x[4] + nom_x[4];
   out_7841566855680709977[5] = delta_x[5] + nom_x[5];
   out_7841566855680709977[6] = delta_x[6] + nom_x[6];
   out_7841566855680709977[7] = delta_x[7] + nom_x[7];
   out_7841566855680709977[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_5826258594864861450) {
   out_5826258594864861450[0] = -nom_x[0] + true_x[0];
   out_5826258594864861450[1] = -nom_x[1] + true_x[1];
   out_5826258594864861450[2] = -nom_x[2] + true_x[2];
   out_5826258594864861450[3] = -nom_x[3] + true_x[3];
   out_5826258594864861450[4] = -nom_x[4] + true_x[4];
   out_5826258594864861450[5] = -nom_x[5] + true_x[5];
   out_5826258594864861450[6] = -nom_x[6] + true_x[6];
   out_5826258594864861450[7] = -nom_x[7] + true_x[7];
   out_5826258594864861450[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_6782341200439595010) {
   out_6782341200439595010[0] = 1.0;
   out_6782341200439595010[1] = 0.0;
   out_6782341200439595010[2] = 0.0;
   out_6782341200439595010[3] = 0.0;
   out_6782341200439595010[4] = 0.0;
   out_6782341200439595010[5] = 0.0;
   out_6782341200439595010[6] = 0.0;
   out_6782341200439595010[7] = 0.0;
   out_6782341200439595010[8] = 0.0;
   out_6782341200439595010[9] = 0.0;
   out_6782341200439595010[10] = 1.0;
   out_6782341200439595010[11] = 0.0;
   out_6782341200439595010[12] = 0.0;
   out_6782341200439595010[13] = 0.0;
   out_6782341200439595010[14] = 0.0;
   out_6782341200439595010[15] = 0.0;
   out_6782341200439595010[16] = 0.0;
   out_6782341200439595010[17] = 0.0;
   out_6782341200439595010[18] = 0.0;
   out_6782341200439595010[19] = 0.0;
   out_6782341200439595010[20] = 1.0;
   out_6782341200439595010[21] = 0.0;
   out_6782341200439595010[22] = 0.0;
   out_6782341200439595010[23] = 0.0;
   out_6782341200439595010[24] = 0.0;
   out_6782341200439595010[25] = 0.0;
   out_6782341200439595010[26] = 0.0;
   out_6782341200439595010[27] = 0.0;
   out_6782341200439595010[28] = 0.0;
   out_6782341200439595010[29] = 0.0;
   out_6782341200439595010[30] = 1.0;
   out_6782341200439595010[31] = 0.0;
   out_6782341200439595010[32] = 0.0;
   out_6782341200439595010[33] = 0.0;
   out_6782341200439595010[34] = 0.0;
   out_6782341200439595010[35] = 0.0;
   out_6782341200439595010[36] = 0.0;
   out_6782341200439595010[37] = 0.0;
   out_6782341200439595010[38] = 0.0;
   out_6782341200439595010[39] = 0.0;
   out_6782341200439595010[40] = 1.0;
   out_6782341200439595010[41] = 0.0;
   out_6782341200439595010[42] = 0.0;
   out_6782341200439595010[43] = 0.0;
   out_6782341200439595010[44] = 0.0;
   out_6782341200439595010[45] = 0.0;
   out_6782341200439595010[46] = 0.0;
   out_6782341200439595010[47] = 0.0;
   out_6782341200439595010[48] = 0.0;
   out_6782341200439595010[49] = 0.0;
   out_6782341200439595010[50] = 1.0;
   out_6782341200439595010[51] = 0.0;
   out_6782341200439595010[52] = 0.0;
   out_6782341200439595010[53] = 0.0;
   out_6782341200439595010[54] = 0.0;
   out_6782341200439595010[55] = 0.0;
   out_6782341200439595010[56] = 0.0;
   out_6782341200439595010[57] = 0.0;
   out_6782341200439595010[58] = 0.0;
   out_6782341200439595010[59] = 0.0;
   out_6782341200439595010[60] = 1.0;
   out_6782341200439595010[61] = 0.0;
   out_6782341200439595010[62] = 0.0;
   out_6782341200439595010[63] = 0.0;
   out_6782341200439595010[64] = 0.0;
   out_6782341200439595010[65] = 0.0;
   out_6782341200439595010[66] = 0.0;
   out_6782341200439595010[67] = 0.0;
   out_6782341200439595010[68] = 0.0;
   out_6782341200439595010[69] = 0.0;
   out_6782341200439595010[70] = 1.0;
   out_6782341200439595010[71] = 0.0;
   out_6782341200439595010[72] = 0.0;
   out_6782341200439595010[73] = 0.0;
   out_6782341200439595010[74] = 0.0;
   out_6782341200439595010[75] = 0.0;
   out_6782341200439595010[76] = 0.0;
   out_6782341200439595010[77] = 0.0;
   out_6782341200439595010[78] = 0.0;
   out_6782341200439595010[79] = 0.0;
   out_6782341200439595010[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_5809578435940711501) {
   out_5809578435940711501[0] = state[0];
   out_5809578435940711501[1] = state[1];
   out_5809578435940711501[2] = state[2];
   out_5809578435940711501[3] = state[3];
   out_5809578435940711501[4] = state[4];
   out_5809578435940711501[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_5809578435940711501[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_5809578435940711501[7] = state[7];
   out_5809578435940711501[8] = state[8];
}
void F_fun(double *state, double dt, double *out_4280016076129541200) {
   out_4280016076129541200[0] = 1;
   out_4280016076129541200[1] = 0;
   out_4280016076129541200[2] = 0;
   out_4280016076129541200[3] = 0;
   out_4280016076129541200[4] = 0;
   out_4280016076129541200[5] = 0;
   out_4280016076129541200[6] = 0;
   out_4280016076129541200[7] = 0;
   out_4280016076129541200[8] = 0;
   out_4280016076129541200[9] = 0;
   out_4280016076129541200[10] = 1;
   out_4280016076129541200[11] = 0;
   out_4280016076129541200[12] = 0;
   out_4280016076129541200[13] = 0;
   out_4280016076129541200[14] = 0;
   out_4280016076129541200[15] = 0;
   out_4280016076129541200[16] = 0;
   out_4280016076129541200[17] = 0;
   out_4280016076129541200[18] = 0;
   out_4280016076129541200[19] = 0;
   out_4280016076129541200[20] = 1;
   out_4280016076129541200[21] = 0;
   out_4280016076129541200[22] = 0;
   out_4280016076129541200[23] = 0;
   out_4280016076129541200[24] = 0;
   out_4280016076129541200[25] = 0;
   out_4280016076129541200[26] = 0;
   out_4280016076129541200[27] = 0;
   out_4280016076129541200[28] = 0;
   out_4280016076129541200[29] = 0;
   out_4280016076129541200[30] = 1;
   out_4280016076129541200[31] = 0;
   out_4280016076129541200[32] = 0;
   out_4280016076129541200[33] = 0;
   out_4280016076129541200[34] = 0;
   out_4280016076129541200[35] = 0;
   out_4280016076129541200[36] = 0;
   out_4280016076129541200[37] = 0;
   out_4280016076129541200[38] = 0;
   out_4280016076129541200[39] = 0;
   out_4280016076129541200[40] = 1;
   out_4280016076129541200[41] = 0;
   out_4280016076129541200[42] = 0;
   out_4280016076129541200[43] = 0;
   out_4280016076129541200[44] = 0;
   out_4280016076129541200[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_4280016076129541200[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_4280016076129541200[47] = -dt*stiffness_front*state[0]/state[1];
   out_4280016076129541200[48] = -dt*stiffness_front*state[0]/state[1];
   out_4280016076129541200[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_4280016076129541200[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_4280016076129541200[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_4280016076129541200[52] = dt*stiffness_front*state[0]/state[1];
   out_4280016076129541200[53] = -9.8100000000000005*dt;
   out_4280016076129541200[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_4280016076129541200[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_4280016076129541200[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_4280016076129541200[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_4280016076129541200[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_4280016076129541200[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_4280016076129541200[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_4280016076129541200[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_4280016076129541200[62] = 0;
   out_4280016076129541200[63] = 0;
   out_4280016076129541200[64] = 0;
   out_4280016076129541200[65] = 0;
   out_4280016076129541200[66] = 0;
   out_4280016076129541200[67] = 0;
   out_4280016076129541200[68] = 0;
   out_4280016076129541200[69] = 0;
   out_4280016076129541200[70] = 1;
   out_4280016076129541200[71] = 0;
   out_4280016076129541200[72] = 0;
   out_4280016076129541200[73] = 0;
   out_4280016076129541200[74] = 0;
   out_4280016076129541200[75] = 0;
   out_4280016076129541200[76] = 0;
   out_4280016076129541200[77] = 0;
   out_4280016076129541200[78] = 0;
   out_4280016076129541200[79] = 0;
   out_4280016076129541200[80] = 1;
}
void h_25(double *state, double *unused, double *out_8117246331824227098) {
   out_8117246331824227098[0] = state[6];
}
void H_25(double *state, double *unused, double *out_2471214647357719369) {
   out_2471214647357719369[0] = 0;
   out_2471214647357719369[1] = 0;
   out_2471214647357719369[2] = 0;
   out_2471214647357719369[3] = 0;
   out_2471214647357719369[4] = 0;
   out_2471214647357719369[5] = 0;
   out_2471214647357719369[6] = 1;
   out_2471214647357719369[7] = 0;
   out_2471214647357719369[8] = 0;
}
void h_24(double *state, double *unused, double *out_6261898642068829024) {
   out_6261898642068829024[0] = state[4];
   out_6261898642068829024[1] = state[5];
}
void H_24(double *state, double *unused, double *out_4696922431336587931) {
   out_4696922431336587931[0] = 0;
   out_4696922431336587931[1] = 0;
   out_4696922431336587931[2] = 0;
   out_4696922431336587931[3] = 0;
   out_4696922431336587931[4] = 1;
   out_4696922431336587931[5] = 0;
   out_4696922431336587931[6] = 0;
   out_4696922431336587931[7] = 0;
   out_4696922431336587931[8] = 0;
   out_4696922431336587931[9] = 0;
   out_4696922431336587931[10] = 0;
   out_4696922431336587931[11] = 0;
   out_4696922431336587931[12] = 0;
   out_4696922431336587931[13] = 0;
   out_4696922431336587931[14] = 1;
   out_4696922431336587931[15] = 0;
   out_4696922431336587931[16] = 0;
   out_4696922431336587931[17] = 0;
}
void h_30(double *state, double *unused, double *out_235973681070177913) {
   out_235973681070177913[0] = state[4];
}
void H_30(double *state, double *unused, double *out_9058839084860215492) {
   out_9058839084860215492[0] = 0;
   out_9058839084860215492[1] = 0;
   out_9058839084860215492[2] = 0;
   out_9058839084860215492[3] = 0;
   out_9058839084860215492[4] = 1;
   out_9058839084860215492[5] = 0;
   out_9058839084860215492[6] = 0;
   out_9058839084860215492[7] = 0;
   out_9058839084860215492[8] = 0;
}
void h_26(double *state, double *unused, double *out_5237646948731023558) {
   out_5237646948731023558[0] = state[7];
}
void H_26(double *state, double *unused, double *out_1270288671516336855) {
   out_1270288671516336855[0] = 0;
   out_1270288671516336855[1] = 0;
   out_1270288671516336855[2] = 0;
   out_1270288671516336855[3] = 0;
   out_1270288671516336855[4] = 0;
   out_1270288671516336855[5] = 0;
   out_1270288671516336855[6] = 0;
   out_1270288671516336855[7] = 1;
   out_1270288671516336855[8] = 0;
}
void h_27(double *state, double *unused, double *out_5367117744204031286) {
   out_5367117744204031286[0] = state[3];
}
void H_27(double *state, double *unused, double *out_167112388414054388) {
   out_167112388414054388[0] = 0;
   out_167112388414054388[1] = 0;
   out_167112388414054388[2] = 0;
   out_167112388414054388[3] = 1;
   out_167112388414054388[4] = 0;
   out_167112388414054388[5] = 0;
   out_167112388414054388[6] = 0;
   out_167112388414054388[7] = 0;
   out_167112388414054388[8] = 0;
}
void h_29(double *state, double *unused, double *out_521876464090640897) {
   out_521876464090640897[0] = state[1];
}
void H_29(double *state, double *unused, double *out_2852107044528871483) {
   out_2852107044528871483[0] = 0;
   out_2852107044528871483[1] = 1;
   out_2852107044528871483[2] = 0;
   out_2852107044528871483[3] = 0;
   out_2852107044528871483[4] = 0;
   out_2852107044528871483[5] = 0;
   out_2852107044528871483[6] = 0;
   out_2852107044528871483[7] = 0;
   out_2852107044528871483[8] = 0;
}
void h_28(double *state, double *unused, double *out_8457440300049412016) {
   out_8457440300049412016[0] = state[0];
}
void H_28(double *state, double *unused, double *out_417379933109829606) {
   out_417379933109829606[0] = 1;
   out_417379933109829606[1] = 0;
   out_417379933109829606[2] = 0;
   out_417379933109829606[3] = 0;
   out_417379933109829606[4] = 0;
   out_417379933109829606[5] = 0;
   out_417379933109829606[6] = 0;
   out_417379933109829606[7] = 0;
   out_417379933109829606[8] = 0;
}
void h_31(double *state, double *unused, double *out_353981075003554657) {
   out_353981075003554657[0] = state[8];
}
void H_31(double *state, double *unused, double *out_2501860609234679797) {
   out_2501860609234679797[0] = 0;
   out_2501860609234679797[1] = 0;
   out_2501860609234679797[2] = 0;
   out_2501860609234679797[3] = 0;
   out_2501860609234679797[4] = 0;
   out_2501860609234679797[5] = 0;
   out_2501860609234679797[6] = 0;
   out_2501860609234679797[7] = 0;
   out_2501860609234679797[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_7841566855680709977) {
  err_fun(nom_x, delta_x, out_7841566855680709977);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_5826258594864861450) {
  inv_err_fun(nom_x, true_x, out_5826258594864861450);
}
void car_H_mod_fun(double *state, double *out_6782341200439595010) {
  H_mod_fun(state, out_6782341200439595010);
}
void car_f_fun(double *state, double dt, double *out_5809578435940711501) {
  f_fun(state,  dt, out_5809578435940711501);
}
void car_F_fun(double *state, double dt, double *out_4280016076129541200) {
  F_fun(state,  dt, out_4280016076129541200);
}
void car_h_25(double *state, double *unused, double *out_8117246331824227098) {
  h_25(state, unused, out_8117246331824227098);
}
void car_H_25(double *state, double *unused, double *out_2471214647357719369) {
  H_25(state, unused, out_2471214647357719369);
}
void car_h_24(double *state, double *unused, double *out_6261898642068829024) {
  h_24(state, unused, out_6261898642068829024);
}
void car_H_24(double *state, double *unused, double *out_4696922431336587931) {
  H_24(state, unused, out_4696922431336587931);
}
void car_h_30(double *state, double *unused, double *out_235973681070177913) {
  h_30(state, unused, out_235973681070177913);
}
void car_H_30(double *state, double *unused, double *out_9058839084860215492) {
  H_30(state, unused, out_9058839084860215492);
}
void car_h_26(double *state, double *unused, double *out_5237646948731023558) {
  h_26(state, unused, out_5237646948731023558);
}
void car_H_26(double *state, double *unused, double *out_1270288671516336855) {
  H_26(state, unused, out_1270288671516336855);
}
void car_h_27(double *state, double *unused, double *out_5367117744204031286) {
  h_27(state, unused, out_5367117744204031286);
}
void car_H_27(double *state, double *unused, double *out_167112388414054388) {
  H_27(state, unused, out_167112388414054388);
}
void car_h_29(double *state, double *unused, double *out_521876464090640897) {
  h_29(state, unused, out_521876464090640897);
}
void car_H_29(double *state, double *unused, double *out_2852107044528871483) {
  H_29(state, unused, out_2852107044528871483);
}
void car_h_28(double *state, double *unused, double *out_8457440300049412016) {
  h_28(state, unused, out_8457440300049412016);
}
void car_H_28(double *state, double *unused, double *out_417379933109829606) {
  H_28(state, unused, out_417379933109829606);
}
void car_h_31(double *state, double *unused, double *out_353981075003554657) {
  h_31(state, unused, out_353981075003554657);
}
void car_H_31(double *state, double *unused, double *out_2501860609234679797) {
  H_31(state, unused, out_2501860609234679797);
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
