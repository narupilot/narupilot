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
void err_fun(double *nom_x, double *delta_x, double *out_2780041122828202691) {
   out_2780041122828202691[0] = delta_x[0] + nom_x[0];
   out_2780041122828202691[1] = delta_x[1] + nom_x[1];
   out_2780041122828202691[2] = delta_x[2] + nom_x[2];
   out_2780041122828202691[3] = delta_x[3] + nom_x[3];
   out_2780041122828202691[4] = delta_x[4] + nom_x[4];
   out_2780041122828202691[5] = delta_x[5] + nom_x[5];
   out_2780041122828202691[6] = delta_x[6] + nom_x[6];
   out_2780041122828202691[7] = delta_x[7] + nom_x[7];
   out_2780041122828202691[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_2357206057898161314) {
   out_2357206057898161314[0] = -nom_x[0] + true_x[0];
   out_2357206057898161314[1] = -nom_x[1] + true_x[1];
   out_2357206057898161314[2] = -nom_x[2] + true_x[2];
   out_2357206057898161314[3] = -nom_x[3] + true_x[3];
   out_2357206057898161314[4] = -nom_x[4] + true_x[4];
   out_2357206057898161314[5] = -nom_x[5] + true_x[5];
   out_2357206057898161314[6] = -nom_x[6] + true_x[6];
   out_2357206057898161314[7] = -nom_x[7] + true_x[7];
   out_2357206057898161314[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_4686045867228007714) {
   out_4686045867228007714[0] = 1.0;
   out_4686045867228007714[1] = 0.0;
   out_4686045867228007714[2] = 0.0;
   out_4686045867228007714[3] = 0.0;
   out_4686045867228007714[4] = 0.0;
   out_4686045867228007714[5] = 0.0;
   out_4686045867228007714[6] = 0.0;
   out_4686045867228007714[7] = 0.0;
   out_4686045867228007714[8] = 0.0;
   out_4686045867228007714[9] = 0.0;
   out_4686045867228007714[10] = 1.0;
   out_4686045867228007714[11] = 0.0;
   out_4686045867228007714[12] = 0.0;
   out_4686045867228007714[13] = 0.0;
   out_4686045867228007714[14] = 0.0;
   out_4686045867228007714[15] = 0.0;
   out_4686045867228007714[16] = 0.0;
   out_4686045867228007714[17] = 0.0;
   out_4686045867228007714[18] = 0.0;
   out_4686045867228007714[19] = 0.0;
   out_4686045867228007714[20] = 1.0;
   out_4686045867228007714[21] = 0.0;
   out_4686045867228007714[22] = 0.0;
   out_4686045867228007714[23] = 0.0;
   out_4686045867228007714[24] = 0.0;
   out_4686045867228007714[25] = 0.0;
   out_4686045867228007714[26] = 0.0;
   out_4686045867228007714[27] = 0.0;
   out_4686045867228007714[28] = 0.0;
   out_4686045867228007714[29] = 0.0;
   out_4686045867228007714[30] = 1.0;
   out_4686045867228007714[31] = 0.0;
   out_4686045867228007714[32] = 0.0;
   out_4686045867228007714[33] = 0.0;
   out_4686045867228007714[34] = 0.0;
   out_4686045867228007714[35] = 0.0;
   out_4686045867228007714[36] = 0.0;
   out_4686045867228007714[37] = 0.0;
   out_4686045867228007714[38] = 0.0;
   out_4686045867228007714[39] = 0.0;
   out_4686045867228007714[40] = 1.0;
   out_4686045867228007714[41] = 0.0;
   out_4686045867228007714[42] = 0.0;
   out_4686045867228007714[43] = 0.0;
   out_4686045867228007714[44] = 0.0;
   out_4686045867228007714[45] = 0.0;
   out_4686045867228007714[46] = 0.0;
   out_4686045867228007714[47] = 0.0;
   out_4686045867228007714[48] = 0.0;
   out_4686045867228007714[49] = 0.0;
   out_4686045867228007714[50] = 1.0;
   out_4686045867228007714[51] = 0.0;
   out_4686045867228007714[52] = 0.0;
   out_4686045867228007714[53] = 0.0;
   out_4686045867228007714[54] = 0.0;
   out_4686045867228007714[55] = 0.0;
   out_4686045867228007714[56] = 0.0;
   out_4686045867228007714[57] = 0.0;
   out_4686045867228007714[58] = 0.0;
   out_4686045867228007714[59] = 0.0;
   out_4686045867228007714[60] = 1.0;
   out_4686045867228007714[61] = 0.0;
   out_4686045867228007714[62] = 0.0;
   out_4686045867228007714[63] = 0.0;
   out_4686045867228007714[64] = 0.0;
   out_4686045867228007714[65] = 0.0;
   out_4686045867228007714[66] = 0.0;
   out_4686045867228007714[67] = 0.0;
   out_4686045867228007714[68] = 0.0;
   out_4686045867228007714[69] = 0.0;
   out_4686045867228007714[70] = 1.0;
   out_4686045867228007714[71] = 0.0;
   out_4686045867228007714[72] = 0.0;
   out_4686045867228007714[73] = 0.0;
   out_4686045867228007714[74] = 0.0;
   out_4686045867228007714[75] = 0.0;
   out_4686045867228007714[76] = 0.0;
   out_4686045867228007714[77] = 0.0;
   out_4686045867228007714[78] = 0.0;
   out_4686045867228007714[79] = 0.0;
   out_4686045867228007714[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_8469875044460827544) {
   out_8469875044460827544[0] = state[0];
   out_8469875044460827544[1] = state[1];
   out_8469875044460827544[2] = state[2];
   out_8469875044460827544[3] = state[3];
   out_8469875044460827544[4] = state[4];
   out_8469875044460827544[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_8469875044460827544[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_8469875044460827544[7] = state[7];
   out_8469875044460827544[8] = state[8];
}
void F_fun(double *state, double dt, double *out_5570629348350297757) {
   out_5570629348350297757[0] = 1;
   out_5570629348350297757[1] = 0;
   out_5570629348350297757[2] = 0;
   out_5570629348350297757[3] = 0;
   out_5570629348350297757[4] = 0;
   out_5570629348350297757[5] = 0;
   out_5570629348350297757[6] = 0;
   out_5570629348350297757[7] = 0;
   out_5570629348350297757[8] = 0;
   out_5570629348350297757[9] = 0;
   out_5570629348350297757[10] = 1;
   out_5570629348350297757[11] = 0;
   out_5570629348350297757[12] = 0;
   out_5570629348350297757[13] = 0;
   out_5570629348350297757[14] = 0;
   out_5570629348350297757[15] = 0;
   out_5570629348350297757[16] = 0;
   out_5570629348350297757[17] = 0;
   out_5570629348350297757[18] = 0;
   out_5570629348350297757[19] = 0;
   out_5570629348350297757[20] = 1;
   out_5570629348350297757[21] = 0;
   out_5570629348350297757[22] = 0;
   out_5570629348350297757[23] = 0;
   out_5570629348350297757[24] = 0;
   out_5570629348350297757[25] = 0;
   out_5570629348350297757[26] = 0;
   out_5570629348350297757[27] = 0;
   out_5570629348350297757[28] = 0;
   out_5570629348350297757[29] = 0;
   out_5570629348350297757[30] = 1;
   out_5570629348350297757[31] = 0;
   out_5570629348350297757[32] = 0;
   out_5570629348350297757[33] = 0;
   out_5570629348350297757[34] = 0;
   out_5570629348350297757[35] = 0;
   out_5570629348350297757[36] = 0;
   out_5570629348350297757[37] = 0;
   out_5570629348350297757[38] = 0;
   out_5570629348350297757[39] = 0;
   out_5570629348350297757[40] = 1;
   out_5570629348350297757[41] = 0;
   out_5570629348350297757[42] = 0;
   out_5570629348350297757[43] = 0;
   out_5570629348350297757[44] = 0;
   out_5570629348350297757[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_5570629348350297757[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_5570629348350297757[47] = -dt*stiffness_front*state[0]/state[1];
   out_5570629348350297757[48] = -dt*stiffness_front*state[0]/state[1];
   out_5570629348350297757[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_5570629348350297757[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_5570629348350297757[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_5570629348350297757[52] = dt*stiffness_front*state[0]/state[1];
   out_5570629348350297757[53] = -9.8100000000000005*dt;
   out_5570629348350297757[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_5570629348350297757[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_5570629348350297757[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_5570629348350297757[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_5570629348350297757[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_5570629348350297757[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_5570629348350297757[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_5570629348350297757[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_5570629348350297757[62] = 0;
   out_5570629348350297757[63] = 0;
   out_5570629348350297757[64] = 0;
   out_5570629348350297757[65] = 0;
   out_5570629348350297757[66] = 0;
   out_5570629348350297757[67] = 0;
   out_5570629348350297757[68] = 0;
   out_5570629348350297757[69] = 0;
   out_5570629348350297757[70] = 1;
   out_5570629348350297757[71] = 0;
   out_5570629348350297757[72] = 0;
   out_5570629348350297757[73] = 0;
   out_5570629348350297757[74] = 0;
   out_5570629348350297757[75] = 0;
   out_5570629348350297757[76] = 0;
   out_5570629348350297757[77] = 0;
   out_5570629348350297757[78] = 0;
   out_5570629348350297757[79] = 0;
   out_5570629348350297757[80] = 1;
}
void h_25(double *state, double *unused, double *out_6391045138441808010) {
   out_6391045138441808010[0] = state[6];
}
void H_25(double *state, double *unused, double *out_6967384604079944497) {
   out_6967384604079944497[0] = 0;
   out_6967384604079944497[1] = 0;
   out_6967384604079944497[2] = 0;
   out_6967384604079944497[3] = 0;
   out_6967384604079944497[4] = 0;
   out_6967384604079944497[5] = 0;
   out_6967384604079944497[6] = 1;
   out_6967384604079944497[7] = 0;
   out_6967384604079944497[8] = 0;
}
void h_24(double *state, double *unused, double *out_5490763375861718770) {
   out_5490763375861718770[0] = state[4];
   out_5490763375861718770[1] = state[5];
}
void H_24(double *state, double *unused, double *out_2147063099423956234) {
   out_2147063099423956234[0] = 0;
   out_2147063099423956234[1] = 0;
   out_2147063099423956234[2] = 0;
   out_2147063099423956234[3] = 0;
   out_2147063099423956234[4] = 1;
   out_2147063099423956234[5] = 0;
   out_2147063099423956234[6] = 0;
   out_2147063099423956234[7] = 0;
   out_2147063099423956234[8] = 0;
   out_2147063099423956234[9] = 0;
   out_2147063099423956234[10] = 0;
   out_2147063099423956234[11] = 0;
   out_2147063099423956234[12] = 0;
   out_2147063099423956234[13] = 0;
   out_2147063099423956234[14] = 1;
   out_2147063099423956234[15] = 0;
   out_2147063099423956234[16] = 0;
   out_2147063099423956234[17] = 0;
}
void h_30(double *state, double *unused, double *out_5692104956965927745) {
   out_5692104956965927745[0] = state[4];
}
void H_30(double *state, double *unused, double *out_6838045656936704427) {
   out_6838045656936704427[0] = 0;
   out_6838045656936704427[1] = 0;
   out_6838045656936704427[2] = 0;
   out_6838045656936704427[3] = 0;
   out_6838045656936704427[4] = 1;
   out_6838045656936704427[5] = 0;
   out_6838045656936704427[6] = 0;
   out_6838045656936704427[7] = 0;
   out_6838045656936704427[8] = 0;
}
void h_26(double *state, double *unused, double *out_4524361155889786008) {
   out_4524361155889786008[0] = state[7];
}
void H_26(double *state, double *unused, double *out_3225881285205888273) {
   out_3225881285205888273[0] = 0;
   out_3225881285205888273[1] = 0;
   out_3225881285205888273[2] = 0;
   out_3225881285205888273[3] = 0;
   out_3225881285205888273[4] = 0;
   out_3225881285205888273[5] = 0;
   out_3225881285205888273[6] = 0;
   out_3225881285205888273[7] = 1;
   out_3225881285205888273[8] = 0;
}
void h_27(double *state, double *unused, double *out_611717565351257769) {
   out_611717565351257769[0] = state[3];
}
void H_27(double *state, double *unused, double *out_4663282345136279516) {
   out_4663282345136279516[0] = 0;
   out_4663282345136279516[1] = 0;
   out_4663282345136279516[2] = 0;
   out_4663282345136279516[3] = 1;
   out_4663282345136279516[4] = 0;
   out_4663282345136279516[5] = 0;
   out_4663282345136279516[6] = 0;
   out_4663282345136279516[7] = 0;
   out_4663282345136279516[8] = 0;
}
void h_29(double *state, double *unused, double *out_8504657060235781128) {
   out_8504657060235781128[0] = state[1];
}
void H_29(double *state, double *unused, double *out_7348277001251096611) {
   out_7348277001251096611[0] = 0;
   out_7348277001251096611[1] = 1;
   out_7348277001251096611[2] = 0;
   out_7348277001251096611[3] = 0;
   out_7348277001251096611[4] = 0;
   out_7348277001251096611[5] = 0;
   out_7348277001251096611[6] = 0;
   out_7348277001251096611[7] = 0;
   out_7348277001251096611[8] = 0;
}
void h_28(double *state, double *unused, double *out_4389955702309587876) {
   out_4389955702309587876[0] = state[0];
}
void H_28(double *state, double *unused, double *out_2265877984181566037) {
   out_2265877984181566037[0] = 1;
   out_2265877984181566037[1] = 0;
   out_2265877984181566037[2] = 0;
   out_2265877984181566037[3] = 0;
   out_2265877984181566037[4] = 0;
   out_2265877984181566037[5] = 0;
   out_2265877984181566037[6] = 0;
   out_2265877984181566037[7] = 0;
   out_2265877984181566037[8] = 0;
}
void h_31(double *state, double *unused, double *out_2529361662013306358) {
   out_2529361662013306358[0] = state[8];
}
void H_31(double *state, double *unused, double *out_6998030565956904925) {
   out_6998030565956904925[0] = 0;
   out_6998030565956904925[1] = 0;
   out_6998030565956904925[2] = 0;
   out_6998030565956904925[3] = 0;
   out_6998030565956904925[4] = 0;
   out_6998030565956904925[5] = 0;
   out_6998030565956904925[6] = 0;
   out_6998030565956904925[7] = 0;
   out_6998030565956904925[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_2780041122828202691) {
  err_fun(nom_x, delta_x, out_2780041122828202691);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_2357206057898161314) {
  inv_err_fun(nom_x, true_x, out_2357206057898161314);
}
void car_H_mod_fun(double *state, double *out_4686045867228007714) {
  H_mod_fun(state, out_4686045867228007714);
}
void car_f_fun(double *state, double dt, double *out_8469875044460827544) {
  f_fun(state,  dt, out_8469875044460827544);
}
void car_F_fun(double *state, double dt, double *out_5570629348350297757) {
  F_fun(state,  dt, out_5570629348350297757);
}
void car_h_25(double *state, double *unused, double *out_6391045138441808010) {
  h_25(state, unused, out_6391045138441808010);
}
void car_H_25(double *state, double *unused, double *out_6967384604079944497) {
  H_25(state, unused, out_6967384604079944497);
}
void car_h_24(double *state, double *unused, double *out_5490763375861718770) {
  h_24(state, unused, out_5490763375861718770);
}
void car_H_24(double *state, double *unused, double *out_2147063099423956234) {
  H_24(state, unused, out_2147063099423956234);
}
void car_h_30(double *state, double *unused, double *out_5692104956965927745) {
  h_30(state, unused, out_5692104956965927745);
}
void car_H_30(double *state, double *unused, double *out_6838045656936704427) {
  H_30(state, unused, out_6838045656936704427);
}
void car_h_26(double *state, double *unused, double *out_4524361155889786008) {
  h_26(state, unused, out_4524361155889786008);
}
void car_H_26(double *state, double *unused, double *out_3225881285205888273) {
  H_26(state, unused, out_3225881285205888273);
}
void car_h_27(double *state, double *unused, double *out_611717565351257769) {
  h_27(state, unused, out_611717565351257769);
}
void car_H_27(double *state, double *unused, double *out_4663282345136279516) {
  H_27(state, unused, out_4663282345136279516);
}
void car_h_29(double *state, double *unused, double *out_8504657060235781128) {
  h_29(state, unused, out_8504657060235781128);
}
void car_H_29(double *state, double *unused, double *out_7348277001251096611) {
  H_29(state, unused, out_7348277001251096611);
}
void car_h_28(double *state, double *unused, double *out_4389955702309587876) {
  h_28(state, unused, out_4389955702309587876);
}
void car_H_28(double *state, double *unused, double *out_2265877984181566037) {
  H_28(state, unused, out_2265877984181566037);
}
void car_h_31(double *state, double *unused, double *out_2529361662013306358) {
  h_31(state, unused, out_2529361662013306358);
}
void car_H_31(double *state, double *unused, double *out_6998030565956904925) {
  H_31(state, unused, out_6998030565956904925);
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
