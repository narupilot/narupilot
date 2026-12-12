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
void err_fun(double *nom_x, double *delta_x, double *out_8108296026876833523) {
   out_8108296026876833523[0] = delta_x[0] + nom_x[0];
   out_8108296026876833523[1] = delta_x[1] + nom_x[1];
   out_8108296026876833523[2] = delta_x[2] + nom_x[2];
   out_8108296026876833523[3] = delta_x[3] + nom_x[3];
   out_8108296026876833523[4] = delta_x[4] + nom_x[4];
   out_8108296026876833523[5] = delta_x[5] + nom_x[5];
   out_8108296026876833523[6] = delta_x[6] + nom_x[6];
   out_8108296026876833523[7] = delta_x[7] + nom_x[7];
   out_8108296026876833523[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_2792167172076692225) {
   out_2792167172076692225[0] = -nom_x[0] + true_x[0];
   out_2792167172076692225[1] = -nom_x[1] + true_x[1];
   out_2792167172076692225[2] = -nom_x[2] + true_x[2];
   out_2792167172076692225[3] = -nom_x[3] + true_x[3];
   out_2792167172076692225[4] = -nom_x[4] + true_x[4];
   out_2792167172076692225[5] = -nom_x[5] + true_x[5];
   out_2792167172076692225[6] = -nom_x[6] + true_x[6];
   out_2792167172076692225[7] = -nom_x[7] + true_x[7];
   out_2792167172076692225[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_8050302950156419644) {
   out_8050302950156419644[0] = 1.0;
   out_8050302950156419644[1] = 0.0;
   out_8050302950156419644[2] = 0.0;
   out_8050302950156419644[3] = 0.0;
   out_8050302950156419644[4] = 0.0;
   out_8050302950156419644[5] = 0.0;
   out_8050302950156419644[6] = 0.0;
   out_8050302950156419644[7] = 0.0;
   out_8050302950156419644[8] = 0.0;
   out_8050302950156419644[9] = 0.0;
   out_8050302950156419644[10] = 1.0;
   out_8050302950156419644[11] = 0.0;
   out_8050302950156419644[12] = 0.0;
   out_8050302950156419644[13] = 0.0;
   out_8050302950156419644[14] = 0.0;
   out_8050302950156419644[15] = 0.0;
   out_8050302950156419644[16] = 0.0;
   out_8050302950156419644[17] = 0.0;
   out_8050302950156419644[18] = 0.0;
   out_8050302950156419644[19] = 0.0;
   out_8050302950156419644[20] = 1.0;
   out_8050302950156419644[21] = 0.0;
   out_8050302950156419644[22] = 0.0;
   out_8050302950156419644[23] = 0.0;
   out_8050302950156419644[24] = 0.0;
   out_8050302950156419644[25] = 0.0;
   out_8050302950156419644[26] = 0.0;
   out_8050302950156419644[27] = 0.0;
   out_8050302950156419644[28] = 0.0;
   out_8050302950156419644[29] = 0.0;
   out_8050302950156419644[30] = 1.0;
   out_8050302950156419644[31] = 0.0;
   out_8050302950156419644[32] = 0.0;
   out_8050302950156419644[33] = 0.0;
   out_8050302950156419644[34] = 0.0;
   out_8050302950156419644[35] = 0.0;
   out_8050302950156419644[36] = 0.0;
   out_8050302950156419644[37] = 0.0;
   out_8050302950156419644[38] = 0.0;
   out_8050302950156419644[39] = 0.0;
   out_8050302950156419644[40] = 1.0;
   out_8050302950156419644[41] = 0.0;
   out_8050302950156419644[42] = 0.0;
   out_8050302950156419644[43] = 0.0;
   out_8050302950156419644[44] = 0.0;
   out_8050302950156419644[45] = 0.0;
   out_8050302950156419644[46] = 0.0;
   out_8050302950156419644[47] = 0.0;
   out_8050302950156419644[48] = 0.0;
   out_8050302950156419644[49] = 0.0;
   out_8050302950156419644[50] = 1.0;
   out_8050302950156419644[51] = 0.0;
   out_8050302950156419644[52] = 0.0;
   out_8050302950156419644[53] = 0.0;
   out_8050302950156419644[54] = 0.0;
   out_8050302950156419644[55] = 0.0;
   out_8050302950156419644[56] = 0.0;
   out_8050302950156419644[57] = 0.0;
   out_8050302950156419644[58] = 0.0;
   out_8050302950156419644[59] = 0.0;
   out_8050302950156419644[60] = 1.0;
   out_8050302950156419644[61] = 0.0;
   out_8050302950156419644[62] = 0.0;
   out_8050302950156419644[63] = 0.0;
   out_8050302950156419644[64] = 0.0;
   out_8050302950156419644[65] = 0.0;
   out_8050302950156419644[66] = 0.0;
   out_8050302950156419644[67] = 0.0;
   out_8050302950156419644[68] = 0.0;
   out_8050302950156419644[69] = 0.0;
   out_8050302950156419644[70] = 1.0;
   out_8050302950156419644[71] = 0.0;
   out_8050302950156419644[72] = 0.0;
   out_8050302950156419644[73] = 0.0;
   out_8050302950156419644[74] = 0.0;
   out_8050302950156419644[75] = 0.0;
   out_8050302950156419644[76] = 0.0;
   out_8050302950156419644[77] = 0.0;
   out_8050302950156419644[78] = 0.0;
   out_8050302950156419644[79] = 0.0;
   out_8050302950156419644[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_7053446020987664971) {
   out_7053446020987664971[0] = state[0];
   out_7053446020987664971[1] = state[1];
   out_7053446020987664971[2] = state[2];
   out_7053446020987664971[3] = state[3];
   out_7053446020987664971[4] = state[4];
   out_7053446020987664971[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_7053446020987664971[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_7053446020987664971[7] = state[7];
   out_7053446020987664971[8] = state[8];
}
void F_fun(double *state, double dt, double *out_2672317414707976563) {
   out_2672317414707976563[0] = 1;
   out_2672317414707976563[1] = 0;
   out_2672317414707976563[2] = 0;
   out_2672317414707976563[3] = 0;
   out_2672317414707976563[4] = 0;
   out_2672317414707976563[5] = 0;
   out_2672317414707976563[6] = 0;
   out_2672317414707976563[7] = 0;
   out_2672317414707976563[8] = 0;
   out_2672317414707976563[9] = 0;
   out_2672317414707976563[10] = 1;
   out_2672317414707976563[11] = 0;
   out_2672317414707976563[12] = 0;
   out_2672317414707976563[13] = 0;
   out_2672317414707976563[14] = 0;
   out_2672317414707976563[15] = 0;
   out_2672317414707976563[16] = 0;
   out_2672317414707976563[17] = 0;
   out_2672317414707976563[18] = 0;
   out_2672317414707976563[19] = 0;
   out_2672317414707976563[20] = 1;
   out_2672317414707976563[21] = 0;
   out_2672317414707976563[22] = 0;
   out_2672317414707976563[23] = 0;
   out_2672317414707976563[24] = 0;
   out_2672317414707976563[25] = 0;
   out_2672317414707976563[26] = 0;
   out_2672317414707976563[27] = 0;
   out_2672317414707976563[28] = 0;
   out_2672317414707976563[29] = 0;
   out_2672317414707976563[30] = 1;
   out_2672317414707976563[31] = 0;
   out_2672317414707976563[32] = 0;
   out_2672317414707976563[33] = 0;
   out_2672317414707976563[34] = 0;
   out_2672317414707976563[35] = 0;
   out_2672317414707976563[36] = 0;
   out_2672317414707976563[37] = 0;
   out_2672317414707976563[38] = 0;
   out_2672317414707976563[39] = 0;
   out_2672317414707976563[40] = 1;
   out_2672317414707976563[41] = 0;
   out_2672317414707976563[42] = 0;
   out_2672317414707976563[43] = 0;
   out_2672317414707976563[44] = 0;
   out_2672317414707976563[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_2672317414707976563[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_2672317414707976563[47] = -dt*stiffness_front*state[0]/state[1];
   out_2672317414707976563[48] = -dt*stiffness_front*state[0]/state[1];
   out_2672317414707976563[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_2672317414707976563[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_2672317414707976563[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_2672317414707976563[52] = dt*stiffness_front*state[0]/state[1];
   out_2672317414707976563[53] = -9.8100000000000005*dt;
   out_2672317414707976563[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_2672317414707976563[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_2672317414707976563[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_2672317414707976563[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_2672317414707976563[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_2672317414707976563[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_2672317414707976563[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_2672317414707976563[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_2672317414707976563[62] = 0;
   out_2672317414707976563[63] = 0;
   out_2672317414707976563[64] = 0;
   out_2672317414707976563[65] = 0;
   out_2672317414707976563[66] = 0;
   out_2672317414707976563[67] = 0;
   out_2672317414707976563[68] = 0;
   out_2672317414707976563[69] = 0;
   out_2672317414707976563[70] = 1;
   out_2672317414707976563[71] = 0;
   out_2672317414707976563[72] = 0;
   out_2672317414707976563[73] = 0;
   out_2672317414707976563[74] = 0;
   out_2672317414707976563[75] = 0;
   out_2672317414707976563[76] = 0;
   out_2672317414707976563[77] = 0;
   out_2672317414707976563[78] = 0;
   out_2672317414707976563[79] = 0;
   out_2672317414707976563[80] = 1;
}
void h_25(double *state, double *unused, double *out_3597047787365699212) {
   out_3597047787365699212[0] = state[6];
}
void H_25(double *state, double *unused, double *out_5903144012879039232) {
   out_5903144012879039232[0] = 0;
   out_5903144012879039232[1] = 0;
   out_5903144012879039232[2] = 0;
   out_5903144012879039232[3] = 0;
   out_5903144012879039232[4] = 0;
   out_5903144012879039232[5] = 0;
   out_5903144012879039232[6] = 1;
   out_5903144012879039232[7] = 0;
   out_5903144012879039232[8] = 0;
}
void h_24(double *state, double *unused, double *out_7734632832181748334) {
   out_7734632832181748334[0] = state[4];
   out_7734632832181748334[1] = state[5];
}
void H_24(double *state, double *unused, double *out_1082822508223050969) {
   out_1082822508223050969[0] = 0;
   out_1082822508223050969[1] = 0;
   out_1082822508223050969[2] = 0;
   out_1082822508223050969[3] = 0;
   out_1082822508223050969[4] = 1;
   out_1082822508223050969[5] = 0;
   out_1082822508223050969[6] = 0;
   out_1082822508223050969[7] = 0;
   out_1082822508223050969[8] = 0;
   out_1082822508223050969[9] = 0;
   out_1082822508223050969[10] = 0;
   out_1082822508223050969[11] = 0;
   out_1082822508223050969[12] = 0;
   out_1082822508223050969[13] = 0;
   out_1082822508223050969[14] = 1;
   out_1082822508223050969[15] = 0;
   out_1082822508223050969[16] = 0;
   out_1082822508223050969[17] = 0;
}
void h_30(double *state, double *unused, double *out_7086431029523179963) {
   out_7086431029523179963[0] = state[4];
}
void H_30(double *state, double *unused, double *out_5773805065735799162) {
   out_5773805065735799162[0] = 0;
   out_5773805065735799162[1] = 0;
   out_5773805065735799162[2] = 0;
   out_5773805065735799162[3] = 0;
   out_5773805065735799162[4] = 1;
   out_5773805065735799162[5] = 0;
   out_5773805065735799162[6] = 0;
   out_5773805065735799162[7] = 0;
   out_5773805065735799162[8] = 0;
}
void h_26(double *state, double *unused, double *out_1208145541964464875) {
   out_1208145541964464875[0] = state[7];
}
void H_26(double *state, double *unused, double *out_2161640694004983008) {
   out_2161640694004983008[0] = 0;
   out_2161640694004983008[1] = 0;
   out_2161640694004983008[2] = 0;
   out_2161640694004983008[3] = 0;
   out_2161640694004983008[4] = 0;
   out_2161640694004983008[5] = 0;
   out_2161640694004983008[6] = 0;
   out_2161640694004983008[7] = 1;
   out_2161640694004983008[8] = 0;
}
void h_27(double *state, double *unused, double *out_7013321077014769228) {
   out_7013321077014769228[0] = state[3];
}
void H_27(double *state, double *unused, double *out_3599041753935374251) {
   out_3599041753935374251[0] = 0;
   out_3599041753935374251[1] = 0;
   out_3599041753935374251[2] = 0;
   out_3599041753935374251[3] = 1;
   out_3599041753935374251[4] = 0;
   out_3599041753935374251[5] = 0;
   out_3599041753935374251[6] = 0;
   out_3599041753935374251[7] = 0;
   out_3599041753935374251[8] = 0;
}
void h_29(double *state, double *unused, double *out_7689746914199657480) {
   out_7689746914199657480[0] = state[1];
}
void H_29(double *state, double *unused, double *out_6284036410050191346) {
   out_6284036410050191346[0] = 0;
   out_6284036410050191346[1] = 1;
   out_6284036410050191346[2] = 0;
   out_6284036410050191346[3] = 0;
   out_6284036410050191346[4] = 0;
   out_6284036410050191346[5] = 0;
   out_6284036410050191346[6] = 0;
   out_6284036410050191346[7] = 0;
   out_6284036410050191346[8] = 0;
}
void h_28(double *state, double *unused, double *out_5034381479280933242) {
   out_5034381479280933242[0] = state[0];
}
void H_28(double *state, double *unused, double *out_3196719990003707356) {
   out_3196719990003707356[0] = 1;
   out_3196719990003707356[1] = 0;
   out_3196719990003707356[2] = 0;
   out_3196719990003707356[3] = 0;
   out_3196719990003707356[4] = 0;
   out_3196719990003707356[5] = 0;
   out_3196719990003707356[6] = 0;
   out_3196719990003707356[7] = 0;
   out_3196719990003707356[8] = 0;
}
void h_31(double *state, double *unused, double *out_3173787438984651724) {
   out_3173787438984651724[0] = state[8];
}
void H_31(double *state, double *unused, double *out_5933789974755999660) {
   out_5933789974755999660[0] = 0;
   out_5933789974755999660[1] = 0;
   out_5933789974755999660[2] = 0;
   out_5933789974755999660[3] = 0;
   out_5933789974755999660[4] = 0;
   out_5933789974755999660[5] = 0;
   out_5933789974755999660[6] = 0;
   out_5933789974755999660[7] = 0;
   out_5933789974755999660[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_8108296026876833523) {
  err_fun(nom_x, delta_x, out_8108296026876833523);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_2792167172076692225) {
  inv_err_fun(nom_x, true_x, out_2792167172076692225);
}
void car_H_mod_fun(double *state, double *out_8050302950156419644) {
  H_mod_fun(state, out_8050302950156419644);
}
void car_f_fun(double *state, double dt, double *out_7053446020987664971) {
  f_fun(state,  dt, out_7053446020987664971);
}
void car_F_fun(double *state, double dt, double *out_2672317414707976563) {
  F_fun(state,  dt, out_2672317414707976563);
}
void car_h_25(double *state, double *unused, double *out_3597047787365699212) {
  h_25(state, unused, out_3597047787365699212);
}
void car_H_25(double *state, double *unused, double *out_5903144012879039232) {
  H_25(state, unused, out_5903144012879039232);
}
void car_h_24(double *state, double *unused, double *out_7734632832181748334) {
  h_24(state, unused, out_7734632832181748334);
}
void car_H_24(double *state, double *unused, double *out_1082822508223050969) {
  H_24(state, unused, out_1082822508223050969);
}
void car_h_30(double *state, double *unused, double *out_7086431029523179963) {
  h_30(state, unused, out_7086431029523179963);
}
void car_H_30(double *state, double *unused, double *out_5773805065735799162) {
  H_30(state, unused, out_5773805065735799162);
}
void car_h_26(double *state, double *unused, double *out_1208145541964464875) {
  h_26(state, unused, out_1208145541964464875);
}
void car_H_26(double *state, double *unused, double *out_2161640694004983008) {
  H_26(state, unused, out_2161640694004983008);
}
void car_h_27(double *state, double *unused, double *out_7013321077014769228) {
  h_27(state, unused, out_7013321077014769228);
}
void car_H_27(double *state, double *unused, double *out_3599041753935374251) {
  H_27(state, unused, out_3599041753935374251);
}
void car_h_29(double *state, double *unused, double *out_7689746914199657480) {
  h_29(state, unused, out_7689746914199657480);
}
void car_H_29(double *state, double *unused, double *out_6284036410050191346) {
  H_29(state, unused, out_6284036410050191346);
}
void car_h_28(double *state, double *unused, double *out_5034381479280933242) {
  h_28(state, unused, out_5034381479280933242);
}
void car_H_28(double *state, double *unused, double *out_3196719990003707356) {
  H_28(state, unused, out_3196719990003707356);
}
void car_h_31(double *state, double *unused, double *out_3173787438984651724) {
  h_31(state, unused, out_3173787438984651724);
}
void car_H_31(double *state, double *unused, double *out_5933789974755999660) {
  H_31(state, unused, out_5933789974755999660);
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
