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
void err_fun(double *nom_x, double *delta_x, double *out_883880447166929449) {
   out_883880447166929449[0] = delta_x[0] + nom_x[0];
   out_883880447166929449[1] = delta_x[1] + nom_x[1];
   out_883880447166929449[2] = delta_x[2] + nom_x[2];
   out_883880447166929449[3] = delta_x[3] + nom_x[3];
   out_883880447166929449[4] = delta_x[4] + nom_x[4];
   out_883880447166929449[5] = delta_x[5] + nom_x[5];
   out_883880447166929449[6] = delta_x[6] + nom_x[6];
   out_883880447166929449[7] = delta_x[7] + nom_x[7];
   out_883880447166929449[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_8482804516960215997) {
   out_8482804516960215997[0] = -nom_x[0] + true_x[0];
   out_8482804516960215997[1] = -nom_x[1] + true_x[1];
   out_8482804516960215997[2] = -nom_x[2] + true_x[2];
   out_8482804516960215997[3] = -nom_x[3] + true_x[3];
   out_8482804516960215997[4] = -nom_x[4] + true_x[4];
   out_8482804516960215997[5] = -nom_x[5] + true_x[5];
   out_8482804516960215997[6] = -nom_x[6] + true_x[6];
   out_8482804516960215997[7] = -nom_x[7] + true_x[7];
   out_8482804516960215997[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_705863562485755068) {
   out_705863562485755068[0] = 1.0;
   out_705863562485755068[1] = 0.0;
   out_705863562485755068[2] = 0.0;
   out_705863562485755068[3] = 0.0;
   out_705863562485755068[4] = 0.0;
   out_705863562485755068[5] = 0.0;
   out_705863562485755068[6] = 0.0;
   out_705863562485755068[7] = 0.0;
   out_705863562485755068[8] = 0.0;
   out_705863562485755068[9] = 0.0;
   out_705863562485755068[10] = 1.0;
   out_705863562485755068[11] = 0.0;
   out_705863562485755068[12] = 0.0;
   out_705863562485755068[13] = 0.0;
   out_705863562485755068[14] = 0.0;
   out_705863562485755068[15] = 0.0;
   out_705863562485755068[16] = 0.0;
   out_705863562485755068[17] = 0.0;
   out_705863562485755068[18] = 0.0;
   out_705863562485755068[19] = 0.0;
   out_705863562485755068[20] = 1.0;
   out_705863562485755068[21] = 0.0;
   out_705863562485755068[22] = 0.0;
   out_705863562485755068[23] = 0.0;
   out_705863562485755068[24] = 0.0;
   out_705863562485755068[25] = 0.0;
   out_705863562485755068[26] = 0.0;
   out_705863562485755068[27] = 0.0;
   out_705863562485755068[28] = 0.0;
   out_705863562485755068[29] = 0.0;
   out_705863562485755068[30] = 1.0;
   out_705863562485755068[31] = 0.0;
   out_705863562485755068[32] = 0.0;
   out_705863562485755068[33] = 0.0;
   out_705863562485755068[34] = 0.0;
   out_705863562485755068[35] = 0.0;
   out_705863562485755068[36] = 0.0;
   out_705863562485755068[37] = 0.0;
   out_705863562485755068[38] = 0.0;
   out_705863562485755068[39] = 0.0;
   out_705863562485755068[40] = 1.0;
   out_705863562485755068[41] = 0.0;
   out_705863562485755068[42] = 0.0;
   out_705863562485755068[43] = 0.0;
   out_705863562485755068[44] = 0.0;
   out_705863562485755068[45] = 0.0;
   out_705863562485755068[46] = 0.0;
   out_705863562485755068[47] = 0.0;
   out_705863562485755068[48] = 0.0;
   out_705863562485755068[49] = 0.0;
   out_705863562485755068[50] = 1.0;
   out_705863562485755068[51] = 0.0;
   out_705863562485755068[52] = 0.0;
   out_705863562485755068[53] = 0.0;
   out_705863562485755068[54] = 0.0;
   out_705863562485755068[55] = 0.0;
   out_705863562485755068[56] = 0.0;
   out_705863562485755068[57] = 0.0;
   out_705863562485755068[58] = 0.0;
   out_705863562485755068[59] = 0.0;
   out_705863562485755068[60] = 1.0;
   out_705863562485755068[61] = 0.0;
   out_705863562485755068[62] = 0.0;
   out_705863562485755068[63] = 0.0;
   out_705863562485755068[64] = 0.0;
   out_705863562485755068[65] = 0.0;
   out_705863562485755068[66] = 0.0;
   out_705863562485755068[67] = 0.0;
   out_705863562485755068[68] = 0.0;
   out_705863562485755068[69] = 0.0;
   out_705863562485755068[70] = 1.0;
   out_705863562485755068[71] = 0.0;
   out_705863562485755068[72] = 0.0;
   out_705863562485755068[73] = 0.0;
   out_705863562485755068[74] = 0.0;
   out_705863562485755068[75] = 0.0;
   out_705863562485755068[76] = 0.0;
   out_705863562485755068[77] = 0.0;
   out_705863562485755068[78] = 0.0;
   out_705863562485755068[79] = 0.0;
   out_705863562485755068[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_6682984729571819023) {
   out_6682984729571819023[0] = state[0];
   out_6682984729571819023[1] = state[1];
   out_6682984729571819023[2] = state[2];
   out_6682984729571819023[3] = state[3];
   out_6682984729571819023[4] = state[4];
   out_6682984729571819023[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_6682984729571819023[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_6682984729571819023[7] = state[7];
   out_6682984729571819023[8] = state[8];
}
void F_fun(double *state, double dt, double *out_4291446349494515033) {
   out_4291446349494515033[0] = 1;
   out_4291446349494515033[1] = 0;
   out_4291446349494515033[2] = 0;
   out_4291446349494515033[3] = 0;
   out_4291446349494515033[4] = 0;
   out_4291446349494515033[5] = 0;
   out_4291446349494515033[6] = 0;
   out_4291446349494515033[7] = 0;
   out_4291446349494515033[8] = 0;
   out_4291446349494515033[9] = 0;
   out_4291446349494515033[10] = 1;
   out_4291446349494515033[11] = 0;
   out_4291446349494515033[12] = 0;
   out_4291446349494515033[13] = 0;
   out_4291446349494515033[14] = 0;
   out_4291446349494515033[15] = 0;
   out_4291446349494515033[16] = 0;
   out_4291446349494515033[17] = 0;
   out_4291446349494515033[18] = 0;
   out_4291446349494515033[19] = 0;
   out_4291446349494515033[20] = 1;
   out_4291446349494515033[21] = 0;
   out_4291446349494515033[22] = 0;
   out_4291446349494515033[23] = 0;
   out_4291446349494515033[24] = 0;
   out_4291446349494515033[25] = 0;
   out_4291446349494515033[26] = 0;
   out_4291446349494515033[27] = 0;
   out_4291446349494515033[28] = 0;
   out_4291446349494515033[29] = 0;
   out_4291446349494515033[30] = 1;
   out_4291446349494515033[31] = 0;
   out_4291446349494515033[32] = 0;
   out_4291446349494515033[33] = 0;
   out_4291446349494515033[34] = 0;
   out_4291446349494515033[35] = 0;
   out_4291446349494515033[36] = 0;
   out_4291446349494515033[37] = 0;
   out_4291446349494515033[38] = 0;
   out_4291446349494515033[39] = 0;
   out_4291446349494515033[40] = 1;
   out_4291446349494515033[41] = 0;
   out_4291446349494515033[42] = 0;
   out_4291446349494515033[43] = 0;
   out_4291446349494515033[44] = 0;
   out_4291446349494515033[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_4291446349494515033[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_4291446349494515033[47] = -dt*stiffness_front*state[0]/state[1];
   out_4291446349494515033[48] = -dt*stiffness_front*state[0]/state[1];
   out_4291446349494515033[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_4291446349494515033[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_4291446349494515033[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_4291446349494515033[52] = dt*stiffness_front*state[0]/state[1];
   out_4291446349494515033[53] = -9.8100000000000005*dt;
   out_4291446349494515033[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_4291446349494515033[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_4291446349494515033[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_4291446349494515033[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_4291446349494515033[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_4291446349494515033[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_4291446349494515033[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_4291446349494515033[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_4291446349494515033[62] = 0;
   out_4291446349494515033[63] = 0;
   out_4291446349494515033[64] = 0;
   out_4291446349494515033[65] = 0;
   out_4291446349494515033[66] = 0;
   out_4291446349494515033[67] = 0;
   out_4291446349494515033[68] = 0;
   out_4291446349494515033[69] = 0;
   out_4291446349494515033[70] = 1;
   out_4291446349494515033[71] = 0;
   out_4291446349494515033[72] = 0;
   out_4291446349494515033[73] = 0;
   out_4291446349494515033[74] = 0;
   out_4291446349494515033[75] = 0;
   out_4291446349494515033[76] = 0;
   out_4291446349494515033[77] = 0;
   out_4291446349494515033[78] = 0;
   out_4291446349494515033[79] = 0;
   out_4291446349494515033[80] = 1;
}
void h_25(double *state, double *unused, double *out_2985043947065497332) {
   out_2985043947065497332[0] = state[6];
}
void H_25(double *state, double *unused, double *out_5791159397404274883) {
   out_5791159397404274883[0] = 0;
   out_5791159397404274883[1] = 0;
   out_5791159397404274883[2] = 0;
   out_5791159397404274883[3] = 0;
   out_5791159397404274883[4] = 0;
   out_5791159397404274883[5] = 0;
   out_5791159397404274883[6] = 1;
   out_5791159397404274883[7] = 0;
   out_5791159397404274883[8] = 0;
}
void h_24(double *state, double *unused, double *out_6717232363212460449) {
   out_6717232363212460449[0] = state[4];
   out_6717232363212460449[1] = state[5];
}
void H_24(double *state, double *unused, double *out_6261616879447613607) {
   out_6261616879447613607[0] = 0;
   out_6261616879447613607[1] = 0;
   out_6261616879447613607[2] = 0;
   out_6261616879447613607[3] = 0;
   out_6261616879447613607[4] = 1;
   out_6261616879447613607[5] = 0;
   out_6261616879447613607[6] = 0;
   out_6261616879447613607[7] = 0;
   out_6261616879447613607[8] = 0;
   out_6261616879447613607[9] = 0;
   out_6261616879447613607[10] = 0;
   out_6261616879447613607[11] = 0;
   out_6261616879447613607[12] = 0;
   out_6261616879447613607[13] = 0;
   out_6261616879447613607[14] = 1;
   out_6261616879447613607[15] = 0;
   out_6261616879447613607[16] = 0;
   out_6261616879447613607[17] = 0;
}
void h_30(double *state, double *unused, double *out_9205421129912511301) {
   out_9205421129912511301[0] = state[4];
}
void H_30(double *state, double *unused, double *out_8127888346177668535) {
   out_8127888346177668535[0] = 0;
   out_8127888346177668535[1] = 0;
   out_8127888346177668535[2] = 0;
   out_8127888346177668535[3] = 0;
   out_8127888346177668535[4] = 1;
   out_8127888346177668535[5] = 0;
   out_8127888346177668535[6] = 0;
   out_8127888346177668535[7] = 0;
   out_8127888346177668535[8] = 0;
}
void h_26(double *state, double *unused, double *out_6636917622988342664) {
   out_6636917622988342664[0] = state[7];
}
void H_26(double *state, double *unused, double *out_8914081357431220509) {
   out_8914081357431220509[0] = 0;
   out_8914081357431220509[1] = 0;
   out_8914081357431220509[2] = 0;
   out_8914081357431220509[3] = 0;
   out_8914081357431220509[4] = 0;
   out_8914081357431220509[5] = 0;
   out_8914081357431220509[6] = 0;
   out_8914081357431220509[7] = 1;
   out_8914081357431220509[8] = 0;
}
void h_27(double *state, double *unused, double *out_7986717214726342977) {
   out_7986717214726342977[0] = state[3];
}
void H_27(double *state, double *unused, double *out_8095261656347939864) {
   out_8095261656347939864[0] = 0;
   out_8095261656347939864[1] = 0;
   out_8095261656347939864[2] = 0;
   out_8095261656347939864[3] = 1;
   out_8095261656347939864[4] = 0;
   out_8095261656347939864[5] = 0;
   out_8095261656347939864[6] = 0;
   out_8095261656347939864[7] = 0;
   out_8095261656347939864[8] = 0;
}
void h_29(double *state, double *unused, double *out_8261911277010848866) {
   out_8261911277010848866[0] = state[1];
}
void H_29(double *state, double *unused, double *out_8638119690492060719) {
   out_8638119690492060719[0] = 0;
   out_8638119690492060719[1] = 1;
   out_8638119690492060719[2] = 0;
   out_8638119690492060719[3] = 0;
   out_8638119690492060719[4] = 0;
   out_8638119690492060719[5] = 0;
   out_8638119690492060719[6] = 0;
   out_8638119690492060719[7] = 0;
   out_8638119690492060719[8] = 0;
}
void h_28(double *state, double *unused, double *out_1587675697312493831) {
   out_1587675697312493831[0] = state[0];
}
void H_28(double *state, double *unused, double *out_3555720673422530145) {
   out_3555720673422530145[0] = 1;
   out_3555720673422530145[1] = 0;
   out_3555720673422530145[2] = 0;
   out_3555720673422530145[3] = 0;
   out_3555720673422530145[4] = 0;
   out_3555720673422530145[5] = 0;
   out_3555720673422530145[6] = 0;
   out_3555720673422530145[7] = 0;
   out_3555720673422530145[8] = 0;
}
void h_31(double *state, double *unused, double *out_6965039445380314292) {
   out_6965039445380314292[0] = state[8];
}
void H_31(double *state, double *unused, double *out_5760513435527314455) {
   out_5760513435527314455[0] = 0;
   out_5760513435527314455[1] = 0;
   out_5760513435527314455[2] = 0;
   out_5760513435527314455[3] = 0;
   out_5760513435527314455[4] = 0;
   out_5760513435527314455[5] = 0;
   out_5760513435527314455[6] = 0;
   out_5760513435527314455[7] = 0;
   out_5760513435527314455[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_883880447166929449) {
  err_fun(nom_x, delta_x, out_883880447166929449);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_8482804516960215997) {
  inv_err_fun(nom_x, true_x, out_8482804516960215997);
}
void car_H_mod_fun(double *state, double *out_705863562485755068) {
  H_mod_fun(state, out_705863562485755068);
}
void car_f_fun(double *state, double dt, double *out_6682984729571819023) {
  f_fun(state,  dt, out_6682984729571819023);
}
void car_F_fun(double *state, double dt, double *out_4291446349494515033) {
  F_fun(state,  dt, out_4291446349494515033);
}
void car_h_25(double *state, double *unused, double *out_2985043947065497332) {
  h_25(state, unused, out_2985043947065497332);
}
void car_H_25(double *state, double *unused, double *out_5791159397404274883) {
  H_25(state, unused, out_5791159397404274883);
}
void car_h_24(double *state, double *unused, double *out_6717232363212460449) {
  h_24(state, unused, out_6717232363212460449);
}
void car_H_24(double *state, double *unused, double *out_6261616879447613607) {
  H_24(state, unused, out_6261616879447613607);
}
void car_h_30(double *state, double *unused, double *out_9205421129912511301) {
  h_30(state, unused, out_9205421129912511301);
}
void car_H_30(double *state, double *unused, double *out_8127888346177668535) {
  H_30(state, unused, out_8127888346177668535);
}
void car_h_26(double *state, double *unused, double *out_6636917622988342664) {
  h_26(state, unused, out_6636917622988342664);
}
void car_H_26(double *state, double *unused, double *out_8914081357431220509) {
  H_26(state, unused, out_8914081357431220509);
}
void car_h_27(double *state, double *unused, double *out_7986717214726342977) {
  h_27(state, unused, out_7986717214726342977);
}
void car_H_27(double *state, double *unused, double *out_8095261656347939864) {
  H_27(state, unused, out_8095261656347939864);
}
void car_h_29(double *state, double *unused, double *out_8261911277010848866) {
  h_29(state, unused, out_8261911277010848866);
}
void car_H_29(double *state, double *unused, double *out_8638119690492060719) {
  H_29(state, unused, out_8638119690492060719);
}
void car_h_28(double *state, double *unused, double *out_1587675697312493831) {
  h_28(state, unused, out_1587675697312493831);
}
void car_H_28(double *state, double *unused, double *out_3555720673422530145) {
  H_28(state, unused, out_3555720673422530145);
}
void car_h_31(double *state, double *unused, double *out_6965039445380314292) {
  h_31(state, unused, out_6965039445380314292);
}
void car_H_31(double *state, double *unused, double *out_5760513435527314455) {
  H_31(state, unused, out_5760513435527314455);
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
