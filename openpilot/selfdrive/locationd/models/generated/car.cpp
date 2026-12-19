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
void err_fun(double *nom_x, double *delta_x, double *out_3837337663638781288) {
   out_3837337663638781288[0] = delta_x[0] + nom_x[0];
   out_3837337663638781288[1] = delta_x[1] + nom_x[1];
   out_3837337663638781288[2] = delta_x[2] + nom_x[2];
   out_3837337663638781288[3] = delta_x[3] + nom_x[3];
   out_3837337663638781288[4] = delta_x[4] + nom_x[4];
   out_3837337663638781288[5] = delta_x[5] + nom_x[5];
   out_3837337663638781288[6] = delta_x[6] + nom_x[6];
   out_3837337663638781288[7] = delta_x[7] + nom_x[7];
   out_3837337663638781288[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_1315673874081891031) {
   out_1315673874081891031[0] = -nom_x[0] + true_x[0];
   out_1315673874081891031[1] = -nom_x[1] + true_x[1];
   out_1315673874081891031[2] = -nom_x[2] + true_x[2];
   out_1315673874081891031[3] = -nom_x[3] + true_x[3];
   out_1315673874081891031[4] = -nom_x[4] + true_x[4];
   out_1315673874081891031[5] = -nom_x[5] + true_x[5];
   out_1315673874081891031[6] = -nom_x[6] + true_x[6];
   out_1315673874081891031[7] = -nom_x[7] + true_x[7];
   out_1315673874081891031[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_847884466417318797) {
   out_847884466417318797[0] = 1.0;
   out_847884466417318797[1] = 0.0;
   out_847884466417318797[2] = 0.0;
   out_847884466417318797[3] = 0.0;
   out_847884466417318797[4] = 0.0;
   out_847884466417318797[5] = 0.0;
   out_847884466417318797[6] = 0.0;
   out_847884466417318797[7] = 0.0;
   out_847884466417318797[8] = 0.0;
   out_847884466417318797[9] = 0.0;
   out_847884466417318797[10] = 1.0;
   out_847884466417318797[11] = 0.0;
   out_847884466417318797[12] = 0.0;
   out_847884466417318797[13] = 0.0;
   out_847884466417318797[14] = 0.0;
   out_847884466417318797[15] = 0.0;
   out_847884466417318797[16] = 0.0;
   out_847884466417318797[17] = 0.0;
   out_847884466417318797[18] = 0.0;
   out_847884466417318797[19] = 0.0;
   out_847884466417318797[20] = 1.0;
   out_847884466417318797[21] = 0.0;
   out_847884466417318797[22] = 0.0;
   out_847884466417318797[23] = 0.0;
   out_847884466417318797[24] = 0.0;
   out_847884466417318797[25] = 0.0;
   out_847884466417318797[26] = 0.0;
   out_847884466417318797[27] = 0.0;
   out_847884466417318797[28] = 0.0;
   out_847884466417318797[29] = 0.0;
   out_847884466417318797[30] = 1.0;
   out_847884466417318797[31] = 0.0;
   out_847884466417318797[32] = 0.0;
   out_847884466417318797[33] = 0.0;
   out_847884466417318797[34] = 0.0;
   out_847884466417318797[35] = 0.0;
   out_847884466417318797[36] = 0.0;
   out_847884466417318797[37] = 0.0;
   out_847884466417318797[38] = 0.0;
   out_847884466417318797[39] = 0.0;
   out_847884466417318797[40] = 1.0;
   out_847884466417318797[41] = 0.0;
   out_847884466417318797[42] = 0.0;
   out_847884466417318797[43] = 0.0;
   out_847884466417318797[44] = 0.0;
   out_847884466417318797[45] = 0.0;
   out_847884466417318797[46] = 0.0;
   out_847884466417318797[47] = 0.0;
   out_847884466417318797[48] = 0.0;
   out_847884466417318797[49] = 0.0;
   out_847884466417318797[50] = 1.0;
   out_847884466417318797[51] = 0.0;
   out_847884466417318797[52] = 0.0;
   out_847884466417318797[53] = 0.0;
   out_847884466417318797[54] = 0.0;
   out_847884466417318797[55] = 0.0;
   out_847884466417318797[56] = 0.0;
   out_847884466417318797[57] = 0.0;
   out_847884466417318797[58] = 0.0;
   out_847884466417318797[59] = 0.0;
   out_847884466417318797[60] = 1.0;
   out_847884466417318797[61] = 0.0;
   out_847884466417318797[62] = 0.0;
   out_847884466417318797[63] = 0.0;
   out_847884466417318797[64] = 0.0;
   out_847884466417318797[65] = 0.0;
   out_847884466417318797[66] = 0.0;
   out_847884466417318797[67] = 0.0;
   out_847884466417318797[68] = 0.0;
   out_847884466417318797[69] = 0.0;
   out_847884466417318797[70] = 1.0;
   out_847884466417318797[71] = 0.0;
   out_847884466417318797[72] = 0.0;
   out_847884466417318797[73] = 0.0;
   out_847884466417318797[74] = 0.0;
   out_847884466417318797[75] = 0.0;
   out_847884466417318797[76] = 0.0;
   out_847884466417318797[77] = 0.0;
   out_847884466417318797[78] = 0.0;
   out_847884466417318797[79] = 0.0;
   out_847884466417318797[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_2573053143897575716) {
   out_2573053143897575716[0] = state[0];
   out_2573053143897575716[1] = state[1];
   out_2573053143897575716[2] = state[2];
   out_2573053143897575716[3] = state[3];
   out_2573053143897575716[4] = state[4];
   out_2573053143897575716[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_2573053143897575716[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_2573053143897575716[7] = state[7];
   out_2573053143897575716[8] = state[8];
}
void F_fun(double *state, double dt, double *out_74348140556855402) {
   out_74348140556855402[0] = 1;
   out_74348140556855402[1] = 0;
   out_74348140556855402[2] = 0;
   out_74348140556855402[3] = 0;
   out_74348140556855402[4] = 0;
   out_74348140556855402[5] = 0;
   out_74348140556855402[6] = 0;
   out_74348140556855402[7] = 0;
   out_74348140556855402[8] = 0;
   out_74348140556855402[9] = 0;
   out_74348140556855402[10] = 1;
   out_74348140556855402[11] = 0;
   out_74348140556855402[12] = 0;
   out_74348140556855402[13] = 0;
   out_74348140556855402[14] = 0;
   out_74348140556855402[15] = 0;
   out_74348140556855402[16] = 0;
   out_74348140556855402[17] = 0;
   out_74348140556855402[18] = 0;
   out_74348140556855402[19] = 0;
   out_74348140556855402[20] = 1;
   out_74348140556855402[21] = 0;
   out_74348140556855402[22] = 0;
   out_74348140556855402[23] = 0;
   out_74348140556855402[24] = 0;
   out_74348140556855402[25] = 0;
   out_74348140556855402[26] = 0;
   out_74348140556855402[27] = 0;
   out_74348140556855402[28] = 0;
   out_74348140556855402[29] = 0;
   out_74348140556855402[30] = 1;
   out_74348140556855402[31] = 0;
   out_74348140556855402[32] = 0;
   out_74348140556855402[33] = 0;
   out_74348140556855402[34] = 0;
   out_74348140556855402[35] = 0;
   out_74348140556855402[36] = 0;
   out_74348140556855402[37] = 0;
   out_74348140556855402[38] = 0;
   out_74348140556855402[39] = 0;
   out_74348140556855402[40] = 1;
   out_74348140556855402[41] = 0;
   out_74348140556855402[42] = 0;
   out_74348140556855402[43] = 0;
   out_74348140556855402[44] = 0;
   out_74348140556855402[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_74348140556855402[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_74348140556855402[47] = -dt*stiffness_front*state[0]/state[1];
   out_74348140556855402[48] = -dt*stiffness_front*state[0]/state[1];
   out_74348140556855402[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_74348140556855402[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_74348140556855402[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_74348140556855402[52] = dt*stiffness_front*state[0]/state[1];
   out_74348140556855402[53] = -9.8100000000000005*dt;
   out_74348140556855402[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_74348140556855402[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_74348140556855402[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_74348140556855402[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_74348140556855402[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_74348140556855402[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_74348140556855402[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_74348140556855402[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_74348140556855402[62] = 0;
   out_74348140556855402[63] = 0;
   out_74348140556855402[64] = 0;
   out_74348140556855402[65] = 0;
   out_74348140556855402[66] = 0;
   out_74348140556855402[67] = 0;
   out_74348140556855402[68] = 0;
   out_74348140556855402[69] = 0;
   out_74348140556855402[70] = 1;
   out_74348140556855402[71] = 0;
   out_74348140556855402[72] = 0;
   out_74348140556855402[73] = 0;
   out_74348140556855402[74] = 0;
   out_74348140556855402[75] = 0;
   out_74348140556855402[76] = 0;
   out_74348140556855402[77] = 0;
   out_74348140556855402[78] = 0;
   out_74348140556855402[79] = 0;
   out_74348140556855402[80] = 1;
}
void h_25(double *state, double *unused, double *out_908382568105201992) {
   out_908382568105201992[0] = state[6];
}
void H_25(double *state, double *unused, double *out_4370865116406810474) {
   out_4370865116406810474[0] = 0;
   out_4370865116406810474[1] = 0;
   out_4370865116406810474[2] = 0;
   out_4370865116406810474[3] = 0;
   out_4370865116406810474[4] = 0;
   out_4370865116406810474[5] = 0;
   out_4370865116406810474[6] = 1;
   out_4370865116406810474[7] = 0;
   out_4370865116406810474[8] = 0;
}
void h_24(double *state, double *unused, double *out_7727357569211020082) {
   out_7727357569211020082[0] = state[4];
   out_7727357569211020082[1] = state[5];
}
void H_24(double *state, double *unused, double *out_2198215517401310908) {
   out_2198215517401310908[0] = 0;
   out_2198215517401310908[1] = 0;
   out_2198215517401310908[2] = 0;
   out_2198215517401310908[3] = 0;
   out_2198215517401310908[4] = 1;
   out_2198215517401310908[5] = 0;
   out_2198215517401310908[6] = 0;
   out_2198215517401310908[7] = 0;
   out_2198215517401310908[8] = 0;
   out_2198215517401310908[9] = 0;
   out_2198215517401310908[10] = 0;
   out_2198215517401310908[11] = 0;
   out_2198215517401310908[12] = 0;
   out_2198215517401310908[13] = 0;
   out_2198215517401310908[14] = 1;
   out_2198215517401310908[15] = 0;
   out_2198215517401310908[16] = 0;
   out_2198215517401310908[17] = 0;
}
void h_30(double *state, double *unused, double *out_2729066960148820358) {
   out_2729066960148820358[0] = state[4];
}
void H_30(double *state, double *unused, double *out_6889198074914059101) {
   out_6889198074914059101[0] = 0;
   out_6889198074914059101[1] = 0;
   out_6889198074914059101[2] = 0;
   out_6889198074914059101[3] = 0;
   out_6889198074914059101[4] = 1;
   out_6889198074914059101[5] = 0;
   out_6889198074914059101[6] = 0;
   out_6889198074914059101[7] = 0;
   out_6889198074914059101[8] = 0;
}
void h_26(double *state, double *unused, double *out_8059616731005311520) {
   out_8059616731005311520[0] = state[7];
}
void H_26(double *state, double *unused, double *out_629361797532754250) {
   out_629361797532754250[0] = 0;
   out_629361797532754250[1] = 0;
   out_629361797532754250[2] = 0;
   out_629361797532754250[3] = 0;
   out_629361797532754250[4] = 0;
   out_629361797532754250[5] = 0;
   out_629361797532754250[6] = 0;
   out_629361797532754250[7] = 1;
   out_629361797532754250[8] = 0;
}
void h_27(double *state, double *unused, double *out_6474483752165711857) {
   out_6474483752165711857[0] = state[3];
}
void H_27(double *state, double *unused, double *out_9112792146098002318) {
   out_9112792146098002318[0] = 0;
   out_9112792146098002318[1] = 0;
   out_9112792146098002318[2] = 0;
   out_9112792146098002318[3] = 1;
   out_9112792146098002318[4] = 0;
   out_9112792146098002318[5] = 0;
   out_9112792146098002318[6] = 0;
   out_9112792146098002318[7] = 0;
   out_9112792146098002318[8] = 0;
}
void h_29(double *state, double *unused, double *out_2612800275737210205) {
   out_2612800275737210205[0] = state[1];
}
void H_29(double *state, double *unused, double *out_7399429419228451285) {
   out_7399429419228451285[0] = 0;
   out_7399429419228451285[1] = 1;
   out_7399429419228451285[2] = 0;
   out_7399429419228451285[3] = 0;
   out_7399429419228451285[4] = 0;
   out_7399429419228451285[5] = 0;
   out_7399429419228451285[6] = 0;
   out_7399429419228451285[7] = 0;
   out_7399429419228451285[8] = 0;
}
void h_28(double *state, double *unused, double *out_9159708218273986376) {
   out_9159708218273986376[0] = state[0];
}
void H_28(double *state, double *unused, double *out_2317030402158920711) {
   out_2317030402158920711[0] = 1;
   out_2317030402158920711[1] = 0;
   out_2317030402158920711[2] = 0;
   out_2317030402158920711[3] = 0;
   out_2317030402158920711[4] = 0;
   out_2317030402158920711[5] = 0;
   out_2317030402158920711[6] = 0;
   out_2317030402158920711[7] = 0;
   out_2317030402158920711[8] = 0;
}
void h_31(double *state, double *unused, double *out_7352993699126695263) {
   out_7352993699126695263[0] = state[8];
}
void H_31(double *state, double *unused, double *out_4401511078283770902) {
   out_4401511078283770902[0] = 0;
   out_4401511078283770902[1] = 0;
   out_4401511078283770902[2] = 0;
   out_4401511078283770902[3] = 0;
   out_4401511078283770902[4] = 0;
   out_4401511078283770902[5] = 0;
   out_4401511078283770902[6] = 0;
   out_4401511078283770902[7] = 0;
   out_4401511078283770902[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_3837337663638781288) {
  err_fun(nom_x, delta_x, out_3837337663638781288);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_1315673874081891031) {
  inv_err_fun(nom_x, true_x, out_1315673874081891031);
}
void car_H_mod_fun(double *state, double *out_847884466417318797) {
  H_mod_fun(state, out_847884466417318797);
}
void car_f_fun(double *state, double dt, double *out_2573053143897575716) {
  f_fun(state,  dt, out_2573053143897575716);
}
void car_F_fun(double *state, double dt, double *out_74348140556855402) {
  F_fun(state,  dt, out_74348140556855402);
}
void car_h_25(double *state, double *unused, double *out_908382568105201992) {
  h_25(state, unused, out_908382568105201992);
}
void car_H_25(double *state, double *unused, double *out_4370865116406810474) {
  H_25(state, unused, out_4370865116406810474);
}
void car_h_24(double *state, double *unused, double *out_7727357569211020082) {
  h_24(state, unused, out_7727357569211020082);
}
void car_H_24(double *state, double *unused, double *out_2198215517401310908) {
  H_24(state, unused, out_2198215517401310908);
}
void car_h_30(double *state, double *unused, double *out_2729066960148820358) {
  h_30(state, unused, out_2729066960148820358);
}
void car_H_30(double *state, double *unused, double *out_6889198074914059101) {
  H_30(state, unused, out_6889198074914059101);
}
void car_h_26(double *state, double *unused, double *out_8059616731005311520) {
  h_26(state, unused, out_8059616731005311520);
}
void car_H_26(double *state, double *unused, double *out_629361797532754250) {
  H_26(state, unused, out_629361797532754250);
}
void car_h_27(double *state, double *unused, double *out_6474483752165711857) {
  h_27(state, unused, out_6474483752165711857);
}
void car_H_27(double *state, double *unused, double *out_9112792146098002318) {
  H_27(state, unused, out_9112792146098002318);
}
void car_h_29(double *state, double *unused, double *out_2612800275737210205) {
  h_29(state, unused, out_2612800275737210205);
}
void car_H_29(double *state, double *unused, double *out_7399429419228451285) {
  H_29(state, unused, out_7399429419228451285);
}
void car_h_28(double *state, double *unused, double *out_9159708218273986376) {
  h_28(state, unused, out_9159708218273986376);
}
void car_H_28(double *state, double *unused, double *out_2317030402158920711) {
  H_28(state, unused, out_2317030402158920711);
}
void car_h_31(double *state, double *unused, double *out_7352993699126695263) {
  h_31(state, unused, out_7352993699126695263);
}
void car_H_31(double *state, double *unused, double *out_4401511078283770902) {
  H_31(state, unused, out_4401511078283770902);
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
