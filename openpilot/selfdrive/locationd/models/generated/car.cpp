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
void err_fun(double *nom_x, double *delta_x, double *out_2509070839209712549) {
   out_2509070839209712549[0] = delta_x[0] + nom_x[0];
   out_2509070839209712549[1] = delta_x[1] + nom_x[1];
   out_2509070839209712549[2] = delta_x[2] + nom_x[2];
   out_2509070839209712549[3] = delta_x[3] + nom_x[3];
   out_2509070839209712549[4] = delta_x[4] + nom_x[4];
   out_2509070839209712549[5] = delta_x[5] + nom_x[5];
   out_2509070839209712549[6] = delta_x[6] + nom_x[6];
   out_2509070839209712549[7] = delta_x[7] + nom_x[7];
   out_2509070839209712549[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_3768952991866458458) {
   out_3768952991866458458[0] = -nom_x[0] + true_x[0];
   out_3768952991866458458[1] = -nom_x[1] + true_x[1];
   out_3768952991866458458[2] = -nom_x[2] + true_x[2];
   out_3768952991866458458[3] = -nom_x[3] + true_x[3];
   out_3768952991866458458[4] = -nom_x[4] + true_x[4];
   out_3768952991866458458[5] = -nom_x[5] + true_x[5];
   out_3768952991866458458[6] = -nom_x[6] + true_x[6];
   out_3768952991866458458[7] = -nom_x[7] + true_x[7];
   out_3768952991866458458[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_3810016283237903910) {
   out_3810016283237903910[0] = 1.0;
   out_3810016283237903910[1] = 0.0;
   out_3810016283237903910[2] = 0.0;
   out_3810016283237903910[3] = 0.0;
   out_3810016283237903910[4] = 0.0;
   out_3810016283237903910[5] = 0.0;
   out_3810016283237903910[6] = 0.0;
   out_3810016283237903910[7] = 0.0;
   out_3810016283237903910[8] = 0.0;
   out_3810016283237903910[9] = 0.0;
   out_3810016283237903910[10] = 1.0;
   out_3810016283237903910[11] = 0.0;
   out_3810016283237903910[12] = 0.0;
   out_3810016283237903910[13] = 0.0;
   out_3810016283237903910[14] = 0.0;
   out_3810016283237903910[15] = 0.0;
   out_3810016283237903910[16] = 0.0;
   out_3810016283237903910[17] = 0.0;
   out_3810016283237903910[18] = 0.0;
   out_3810016283237903910[19] = 0.0;
   out_3810016283237903910[20] = 1.0;
   out_3810016283237903910[21] = 0.0;
   out_3810016283237903910[22] = 0.0;
   out_3810016283237903910[23] = 0.0;
   out_3810016283237903910[24] = 0.0;
   out_3810016283237903910[25] = 0.0;
   out_3810016283237903910[26] = 0.0;
   out_3810016283237903910[27] = 0.0;
   out_3810016283237903910[28] = 0.0;
   out_3810016283237903910[29] = 0.0;
   out_3810016283237903910[30] = 1.0;
   out_3810016283237903910[31] = 0.0;
   out_3810016283237903910[32] = 0.0;
   out_3810016283237903910[33] = 0.0;
   out_3810016283237903910[34] = 0.0;
   out_3810016283237903910[35] = 0.0;
   out_3810016283237903910[36] = 0.0;
   out_3810016283237903910[37] = 0.0;
   out_3810016283237903910[38] = 0.0;
   out_3810016283237903910[39] = 0.0;
   out_3810016283237903910[40] = 1.0;
   out_3810016283237903910[41] = 0.0;
   out_3810016283237903910[42] = 0.0;
   out_3810016283237903910[43] = 0.0;
   out_3810016283237903910[44] = 0.0;
   out_3810016283237903910[45] = 0.0;
   out_3810016283237903910[46] = 0.0;
   out_3810016283237903910[47] = 0.0;
   out_3810016283237903910[48] = 0.0;
   out_3810016283237903910[49] = 0.0;
   out_3810016283237903910[50] = 1.0;
   out_3810016283237903910[51] = 0.0;
   out_3810016283237903910[52] = 0.0;
   out_3810016283237903910[53] = 0.0;
   out_3810016283237903910[54] = 0.0;
   out_3810016283237903910[55] = 0.0;
   out_3810016283237903910[56] = 0.0;
   out_3810016283237903910[57] = 0.0;
   out_3810016283237903910[58] = 0.0;
   out_3810016283237903910[59] = 0.0;
   out_3810016283237903910[60] = 1.0;
   out_3810016283237903910[61] = 0.0;
   out_3810016283237903910[62] = 0.0;
   out_3810016283237903910[63] = 0.0;
   out_3810016283237903910[64] = 0.0;
   out_3810016283237903910[65] = 0.0;
   out_3810016283237903910[66] = 0.0;
   out_3810016283237903910[67] = 0.0;
   out_3810016283237903910[68] = 0.0;
   out_3810016283237903910[69] = 0.0;
   out_3810016283237903910[70] = 1.0;
   out_3810016283237903910[71] = 0.0;
   out_3810016283237903910[72] = 0.0;
   out_3810016283237903910[73] = 0.0;
   out_3810016283237903910[74] = 0.0;
   out_3810016283237903910[75] = 0.0;
   out_3810016283237903910[76] = 0.0;
   out_3810016283237903910[77] = 0.0;
   out_3810016283237903910[78] = 0.0;
   out_3810016283237903910[79] = 0.0;
   out_3810016283237903910[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_8681376032615430998) {
   out_8681376032615430998[0] = state[0];
   out_8681376032615430998[1] = state[1];
   out_8681376032615430998[2] = state[2];
   out_8681376032615430998[3] = state[3];
   out_8681376032615430998[4] = state[4];
   out_8681376032615430998[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_8681376032615430998[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_8681376032615430998[7] = state[7];
   out_8681376032615430998[8] = state[8];
}
void F_fun(double *state, double dt, double *out_9145078260975385589) {
   out_9145078260975385589[0] = 1;
   out_9145078260975385589[1] = 0;
   out_9145078260975385589[2] = 0;
   out_9145078260975385589[3] = 0;
   out_9145078260975385589[4] = 0;
   out_9145078260975385589[5] = 0;
   out_9145078260975385589[6] = 0;
   out_9145078260975385589[7] = 0;
   out_9145078260975385589[8] = 0;
   out_9145078260975385589[9] = 0;
   out_9145078260975385589[10] = 1;
   out_9145078260975385589[11] = 0;
   out_9145078260975385589[12] = 0;
   out_9145078260975385589[13] = 0;
   out_9145078260975385589[14] = 0;
   out_9145078260975385589[15] = 0;
   out_9145078260975385589[16] = 0;
   out_9145078260975385589[17] = 0;
   out_9145078260975385589[18] = 0;
   out_9145078260975385589[19] = 0;
   out_9145078260975385589[20] = 1;
   out_9145078260975385589[21] = 0;
   out_9145078260975385589[22] = 0;
   out_9145078260975385589[23] = 0;
   out_9145078260975385589[24] = 0;
   out_9145078260975385589[25] = 0;
   out_9145078260975385589[26] = 0;
   out_9145078260975385589[27] = 0;
   out_9145078260975385589[28] = 0;
   out_9145078260975385589[29] = 0;
   out_9145078260975385589[30] = 1;
   out_9145078260975385589[31] = 0;
   out_9145078260975385589[32] = 0;
   out_9145078260975385589[33] = 0;
   out_9145078260975385589[34] = 0;
   out_9145078260975385589[35] = 0;
   out_9145078260975385589[36] = 0;
   out_9145078260975385589[37] = 0;
   out_9145078260975385589[38] = 0;
   out_9145078260975385589[39] = 0;
   out_9145078260975385589[40] = 1;
   out_9145078260975385589[41] = 0;
   out_9145078260975385589[42] = 0;
   out_9145078260975385589[43] = 0;
   out_9145078260975385589[44] = 0;
   out_9145078260975385589[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_9145078260975385589[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_9145078260975385589[47] = -dt*stiffness_front*state[0]/state[1];
   out_9145078260975385589[48] = -dt*stiffness_front*state[0]/state[1];
   out_9145078260975385589[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_9145078260975385589[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_9145078260975385589[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_9145078260975385589[52] = dt*stiffness_front*state[0]/state[1];
   out_9145078260975385589[53] = -9.8100000000000005*dt;
   out_9145078260975385589[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_9145078260975385589[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_9145078260975385589[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_9145078260975385589[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_9145078260975385589[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_9145078260975385589[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_9145078260975385589[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_9145078260975385589[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_9145078260975385589[62] = 0;
   out_9145078260975385589[63] = 0;
   out_9145078260975385589[64] = 0;
   out_9145078260975385589[65] = 0;
   out_9145078260975385589[66] = 0;
   out_9145078260975385589[67] = 0;
   out_9145078260975385589[68] = 0;
   out_9145078260975385589[69] = 0;
   out_9145078260975385589[70] = 1;
   out_9145078260975385589[71] = 0;
   out_9145078260975385589[72] = 0;
   out_9145078260975385589[73] = 0;
   out_9145078260975385589[74] = 0;
   out_9145078260975385589[75] = 0;
   out_9145078260975385589[76] = 0;
   out_9145078260975385589[77] = 0;
   out_9145078260975385589[78] = 0;
   out_9145078260975385589[79] = 0;
   out_9145078260975385589[80] = 1;
}
void h_25(double *state, double *unused, double *out_1390787926762889262) {
   out_1390787926762889262[0] = state[6];
}
void H_25(double *state, double *unused, double *out_8713708108422568750) {
   out_8713708108422568750[0] = 0;
   out_8713708108422568750[1] = 0;
   out_8713708108422568750[2] = 0;
   out_8713708108422568750[3] = 0;
   out_8713708108422568750[4] = 0;
   out_8713708108422568750[5] = 0;
   out_8713708108422568750[6] = 1;
   out_8713708108422568750[7] = 0;
   out_8713708108422568750[8] = 0;
}
void h_24(double *state, double *unused, double *out_4870722044135288047) {
   out_4870722044135288047[0] = state[4];
   out_4870722044135288047[1] = state[5];
}
void H_24(double *state, double *unused, double *out_1271033515433852430) {
   out_1271033515433852430[0] = 0;
   out_1271033515433852430[1] = 0;
   out_1271033515433852430[2] = 0;
   out_1271033515433852430[3] = 0;
   out_1271033515433852430[4] = 1;
   out_1271033515433852430[5] = 0;
   out_1271033515433852430[6] = 0;
   out_1271033515433852430[7] = 0;
   out_1271033515433852430[8] = 0;
   out_1271033515433852430[9] = 0;
   out_1271033515433852430[10] = 0;
   out_1271033515433852430[11] = 0;
   out_1271033515433852430[12] = 0;
   out_1271033515433852430[13] = 0;
   out_1271033515433852430[14] = 1;
   out_1271033515433852430[15] = 0;
   out_1271033515433852430[16] = 0;
   out_1271033515433852430[17] = 0;
}
void h_30(double *state, double *unused, double *out_6372477330057783179) {
   out_6372477330057783179[0] = state[4];
}
void H_30(double *state, double *unused, double *out_4186011778294960552) {
   out_4186011778294960552[0] = 0;
   out_4186011778294960552[1] = 0;
   out_4186011778294960552[2] = 0;
   out_4186011778294960552[3] = 0;
   out_4186011778294960552[4] = 1;
   out_4186011778294960552[5] = 0;
   out_4186011778294960552[6] = 0;
   out_4186011778294960552[7] = 0;
   out_4186011778294960552[8] = 0;
}
void h_26(double *state, double *unused, double *out_5971747307918574047) {
   out_5971747307918574047[0] = state[7];
}
void H_26(double *state, double *unused, double *out_4972204789548512526) {
   out_4972204789548512526[0] = 0;
   out_4972204789548512526[1] = 0;
   out_4972204789548512526[2] = 0;
   out_4972204789548512526[3] = 0;
   out_4972204789548512526[4] = 0;
   out_4972204789548512526[5] = 0;
   out_4972204789548512526[6] = 0;
   out_4972204789548512526[7] = 1;
   out_4972204789548512526[8] = 0;
}
void h_27(double *state, double *unused, double *out_4796309977574196769) {
   out_4796309977574196769[0] = state[3];
}
void H_27(double *state, double *unused, double *out_6409605849478903769) {
   out_6409605849478903769[0] = 0;
   out_6409605849478903769[1] = 0;
   out_6409605849478903769[2] = 0;
   out_6409605849478903769[3] = 1;
   out_6409605849478903769[4] = 0;
   out_6409605849478903769[5] = 0;
   out_6409605849478903769[6] = 0;
   out_6409605849478903769[7] = 0;
   out_6409605849478903769[8] = 0;
}
void h_29(double *state, double *unused, double *out_5769161445381305662) {
   out_5769161445381305662[0] = state[1];
}
void H_29(double *state, double *unused, double *out_4696243122609352736) {
   out_4696243122609352736[0] = 0;
   out_4696243122609352736[1] = 1;
   out_4696243122609352736[2] = 0;
   out_4696243122609352736[3] = 0;
   out_4696243122609352736[4] = 0;
   out_4696243122609352736[5] = 0;
   out_4696243122609352736[6] = 0;
   out_4696243122609352736[7] = 0;
   out_4696243122609352736[8] = 0;
}
void h_28(double *state, double *unused, double *out_8648760828474509202) {
   out_8648760828474509202[0] = state[0];
}
void H_28(double *state, double *unused, double *out_6659873394174678987) {
   out_6659873394174678987[0] = 1;
   out_6659873394174678987[1] = 0;
   out_6659873394174678987[2] = 0;
   out_6659873394174678987[3] = 0;
   out_6659873394174678987[4] = 0;
   out_6659873394174678987[5] = 0;
   out_6659873394174678987[6] = 0;
   out_6659873394174678987[7] = 0;
   out_6659873394174678987[8] = 0;
}
void h_31(double *state, double *unused, double *out_7557901966734023565) {
   out_7557901966734023565[0] = state[8];
}
void H_31(double *state, double *unused, double *out_4345996687315161050) {
   out_4345996687315161050[0] = 0;
   out_4345996687315161050[1] = 0;
   out_4345996687315161050[2] = 0;
   out_4345996687315161050[3] = 0;
   out_4345996687315161050[4] = 0;
   out_4345996687315161050[5] = 0;
   out_4345996687315161050[6] = 0;
   out_4345996687315161050[7] = 0;
   out_4345996687315161050[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_2509070839209712549) {
  err_fun(nom_x, delta_x, out_2509070839209712549);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_3768952991866458458) {
  inv_err_fun(nom_x, true_x, out_3768952991866458458);
}
void car_H_mod_fun(double *state, double *out_3810016283237903910) {
  H_mod_fun(state, out_3810016283237903910);
}
void car_f_fun(double *state, double dt, double *out_8681376032615430998) {
  f_fun(state,  dt, out_8681376032615430998);
}
void car_F_fun(double *state, double dt, double *out_9145078260975385589) {
  F_fun(state,  dt, out_9145078260975385589);
}
void car_h_25(double *state, double *unused, double *out_1390787926762889262) {
  h_25(state, unused, out_1390787926762889262);
}
void car_H_25(double *state, double *unused, double *out_8713708108422568750) {
  H_25(state, unused, out_8713708108422568750);
}
void car_h_24(double *state, double *unused, double *out_4870722044135288047) {
  h_24(state, unused, out_4870722044135288047);
}
void car_H_24(double *state, double *unused, double *out_1271033515433852430) {
  H_24(state, unused, out_1271033515433852430);
}
void car_h_30(double *state, double *unused, double *out_6372477330057783179) {
  h_30(state, unused, out_6372477330057783179);
}
void car_H_30(double *state, double *unused, double *out_4186011778294960552) {
  H_30(state, unused, out_4186011778294960552);
}
void car_h_26(double *state, double *unused, double *out_5971747307918574047) {
  h_26(state, unused, out_5971747307918574047);
}
void car_H_26(double *state, double *unused, double *out_4972204789548512526) {
  H_26(state, unused, out_4972204789548512526);
}
void car_h_27(double *state, double *unused, double *out_4796309977574196769) {
  h_27(state, unused, out_4796309977574196769);
}
void car_H_27(double *state, double *unused, double *out_6409605849478903769) {
  H_27(state, unused, out_6409605849478903769);
}
void car_h_29(double *state, double *unused, double *out_5769161445381305662) {
  h_29(state, unused, out_5769161445381305662);
}
void car_H_29(double *state, double *unused, double *out_4696243122609352736) {
  H_29(state, unused, out_4696243122609352736);
}
void car_h_28(double *state, double *unused, double *out_8648760828474509202) {
  h_28(state, unused, out_8648760828474509202);
}
void car_H_28(double *state, double *unused, double *out_6659873394174678987) {
  H_28(state, unused, out_6659873394174678987);
}
void car_h_31(double *state, double *unused, double *out_7557901966734023565) {
  h_31(state, unused, out_7557901966734023565);
}
void car_H_31(double *state, double *unused, double *out_4345996687315161050) {
  H_31(state, unused, out_4345996687315161050);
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
