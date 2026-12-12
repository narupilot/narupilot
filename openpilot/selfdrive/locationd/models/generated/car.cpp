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
void err_fun(double *nom_x, double *delta_x, double *out_1283838298266752204) {
   out_1283838298266752204[0] = delta_x[0] + nom_x[0];
   out_1283838298266752204[1] = delta_x[1] + nom_x[1];
   out_1283838298266752204[2] = delta_x[2] + nom_x[2];
   out_1283838298266752204[3] = delta_x[3] + nom_x[3];
   out_1283838298266752204[4] = delta_x[4] + nom_x[4];
   out_1283838298266752204[5] = delta_x[5] + nom_x[5];
   out_1283838298266752204[6] = delta_x[6] + nom_x[6];
   out_1283838298266752204[7] = delta_x[7] + nom_x[7];
   out_1283838298266752204[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_8707214039959893947) {
   out_8707214039959893947[0] = -nom_x[0] + true_x[0];
   out_8707214039959893947[1] = -nom_x[1] + true_x[1];
   out_8707214039959893947[2] = -nom_x[2] + true_x[2];
   out_8707214039959893947[3] = -nom_x[3] + true_x[3];
   out_8707214039959893947[4] = -nom_x[4] + true_x[4];
   out_8707214039959893947[5] = -nom_x[5] + true_x[5];
   out_8707214039959893947[6] = -nom_x[6] + true_x[6];
   out_8707214039959893947[7] = -nom_x[7] + true_x[7];
   out_8707214039959893947[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_1255175167951420675) {
   out_1255175167951420675[0] = 1.0;
   out_1255175167951420675[1] = 0.0;
   out_1255175167951420675[2] = 0.0;
   out_1255175167951420675[3] = 0.0;
   out_1255175167951420675[4] = 0.0;
   out_1255175167951420675[5] = 0.0;
   out_1255175167951420675[6] = 0.0;
   out_1255175167951420675[7] = 0.0;
   out_1255175167951420675[8] = 0.0;
   out_1255175167951420675[9] = 0.0;
   out_1255175167951420675[10] = 1.0;
   out_1255175167951420675[11] = 0.0;
   out_1255175167951420675[12] = 0.0;
   out_1255175167951420675[13] = 0.0;
   out_1255175167951420675[14] = 0.0;
   out_1255175167951420675[15] = 0.0;
   out_1255175167951420675[16] = 0.0;
   out_1255175167951420675[17] = 0.0;
   out_1255175167951420675[18] = 0.0;
   out_1255175167951420675[19] = 0.0;
   out_1255175167951420675[20] = 1.0;
   out_1255175167951420675[21] = 0.0;
   out_1255175167951420675[22] = 0.0;
   out_1255175167951420675[23] = 0.0;
   out_1255175167951420675[24] = 0.0;
   out_1255175167951420675[25] = 0.0;
   out_1255175167951420675[26] = 0.0;
   out_1255175167951420675[27] = 0.0;
   out_1255175167951420675[28] = 0.0;
   out_1255175167951420675[29] = 0.0;
   out_1255175167951420675[30] = 1.0;
   out_1255175167951420675[31] = 0.0;
   out_1255175167951420675[32] = 0.0;
   out_1255175167951420675[33] = 0.0;
   out_1255175167951420675[34] = 0.0;
   out_1255175167951420675[35] = 0.0;
   out_1255175167951420675[36] = 0.0;
   out_1255175167951420675[37] = 0.0;
   out_1255175167951420675[38] = 0.0;
   out_1255175167951420675[39] = 0.0;
   out_1255175167951420675[40] = 1.0;
   out_1255175167951420675[41] = 0.0;
   out_1255175167951420675[42] = 0.0;
   out_1255175167951420675[43] = 0.0;
   out_1255175167951420675[44] = 0.0;
   out_1255175167951420675[45] = 0.0;
   out_1255175167951420675[46] = 0.0;
   out_1255175167951420675[47] = 0.0;
   out_1255175167951420675[48] = 0.0;
   out_1255175167951420675[49] = 0.0;
   out_1255175167951420675[50] = 1.0;
   out_1255175167951420675[51] = 0.0;
   out_1255175167951420675[52] = 0.0;
   out_1255175167951420675[53] = 0.0;
   out_1255175167951420675[54] = 0.0;
   out_1255175167951420675[55] = 0.0;
   out_1255175167951420675[56] = 0.0;
   out_1255175167951420675[57] = 0.0;
   out_1255175167951420675[58] = 0.0;
   out_1255175167951420675[59] = 0.0;
   out_1255175167951420675[60] = 1.0;
   out_1255175167951420675[61] = 0.0;
   out_1255175167951420675[62] = 0.0;
   out_1255175167951420675[63] = 0.0;
   out_1255175167951420675[64] = 0.0;
   out_1255175167951420675[65] = 0.0;
   out_1255175167951420675[66] = 0.0;
   out_1255175167951420675[67] = 0.0;
   out_1255175167951420675[68] = 0.0;
   out_1255175167951420675[69] = 0.0;
   out_1255175167951420675[70] = 1.0;
   out_1255175167951420675[71] = 0.0;
   out_1255175167951420675[72] = 0.0;
   out_1255175167951420675[73] = 0.0;
   out_1255175167951420675[74] = 0.0;
   out_1255175167951420675[75] = 0.0;
   out_1255175167951420675[76] = 0.0;
   out_1255175167951420675[77] = 0.0;
   out_1255175167951420675[78] = 0.0;
   out_1255175167951420675[79] = 0.0;
   out_1255175167951420675[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_8243455252818347095) {
   out_8243455252818347095[0] = state[0];
   out_8243455252818347095[1] = state[1];
   out_8243455252818347095[2] = state[2];
   out_8243455252818347095[3] = state[3];
   out_8243455252818347095[4] = state[4];
   out_8243455252818347095[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_8243455252818347095[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_8243455252818347095[7] = state[7];
   out_8243455252818347095[8] = state[8];
}
void F_fun(double *state, double dt, double *out_5570958764818356132) {
   out_5570958764818356132[0] = 1;
   out_5570958764818356132[1] = 0;
   out_5570958764818356132[2] = 0;
   out_5570958764818356132[3] = 0;
   out_5570958764818356132[4] = 0;
   out_5570958764818356132[5] = 0;
   out_5570958764818356132[6] = 0;
   out_5570958764818356132[7] = 0;
   out_5570958764818356132[8] = 0;
   out_5570958764818356132[9] = 0;
   out_5570958764818356132[10] = 1;
   out_5570958764818356132[11] = 0;
   out_5570958764818356132[12] = 0;
   out_5570958764818356132[13] = 0;
   out_5570958764818356132[14] = 0;
   out_5570958764818356132[15] = 0;
   out_5570958764818356132[16] = 0;
   out_5570958764818356132[17] = 0;
   out_5570958764818356132[18] = 0;
   out_5570958764818356132[19] = 0;
   out_5570958764818356132[20] = 1;
   out_5570958764818356132[21] = 0;
   out_5570958764818356132[22] = 0;
   out_5570958764818356132[23] = 0;
   out_5570958764818356132[24] = 0;
   out_5570958764818356132[25] = 0;
   out_5570958764818356132[26] = 0;
   out_5570958764818356132[27] = 0;
   out_5570958764818356132[28] = 0;
   out_5570958764818356132[29] = 0;
   out_5570958764818356132[30] = 1;
   out_5570958764818356132[31] = 0;
   out_5570958764818356132[32] = 0;
   out_5570958764818356132[33] = 0;
   out_5570958764818356132[34] = 0;
   out_5570958764818356132[35] = 0;
   out_5570958764818356132[36] = 0;
   out_5570958764818356132[37] = 0;
   out_5570958764818356132[38] = 0;
   out_5570958764818356132[39] = 0;
   out_5570958764818356132[40] = 1;
   out_5570958764818356132[41] = 0;
   out_5570958764818356132[42] = 0;
   out_5570958764818356132[43] = 0;
   out_5570958764818356132[44] = 0;
   out_5570958764818356132[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_5570958764818356132[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_5570958764818356132[47] = -dt*stiffness_front*state[0]/state[1];
   out_5570958764818356132[48] = -dt*stiffness_front*state[0]/state[1];
   out_5570958764818356132[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_5570958764818356132[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_5570958764818356132[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_5570958764818356132[52] = dt*stiffness_front*state[0]/state[1];
   out_5570958764818356132[53] = -9.8100000000000005*dt;
   out_5570958764818356132[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_5570958764818356132[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_5570958764818356132[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_5570958764818356132[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_5570958764818356132[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_5570958764818356132[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_5570958764818356132[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_5570958764818356132[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_5570958764818356132[62] = 0;
   out_5570958764818356132[63] = 0;
   out_5570958764818356132[64] = 0;
   out_5570958764818356132[65] = 0;
   out_5570958764818356132[66] = 0;
   out_5570958764818356132[67] = 0;
   out_5570958764818356132[68] = 0;
   out_5570958764818356132[69] = 0;
   out_5570958764818356132[70] = 1;
   out_5570958764818356132[71] = 0;
   out_5570958764818356132[72] = 0;
   out_5570958764818356132[73] = 0;
   out_5570958764818356132[74] = 0;
   out_5570958764818356132[75] = 0;
   out_5570958764818356132[76] = 0;
   out_5570958764818356132[77] = 0;
   out_5570958764818356132[78] = 0;
   out_5570958764818356132[79] = 0;
   out_5570958764818356132[80] = 1;
}
void h_25(double *state, double *unused, double *out_5528313529108466725) {
   out_5528313529108466725[0] = state[6];
}
void H_25(double *state, double *unused, double *out_7938013057960816562) {
   out_7938013057960816562[0] = 0;
   out_7938013057960816562[1] = 0;
   out_7938013057960816562[2] = 0;
   out_7938013057960816562[3] = 0;
   out_7938013057960816562[4] = 0;
   out_7938013057960816562[5] = 0;
   out_7938013057960816562[6] = 1;
   out_7938013057960816562[7] = 0;
   out_7938013057960816562[8] = 0;
}
void h_24(double *state, double *unused, double *out_480940934248790159) {
   out_480940934248790159[0] = state[4];
   out_480940934248790159[1] = state[5];
}
void H_24(double *state, double *unused, double *out_7093016449177121163) {
   out_7093016449177121163[0] = 0;
   out_7093016449177121163[1] = 0;
   out_7093016449177121163[2] = 0;
   out_7093016449177121163[3] = 0;
   out_7093016449177121163[4] = 1;
   out_7093016449177121163[5] = 0;
   out_7093016449177121163[6] = 0;
   out_7093016449177121163[7] = 0;
   out_7093016449177121163[8] = 0;
   out_7093016449177121163[9] = 0;
   out_7093016449177121163[10] = 0;
   out_7093016449177121163[11] = 0;
   out_7093016449177121163[12] = 0;
   out_7093016449177121163[13] = 0;
   out_7093016449177121163[14] = 1;
   out_7093016449177121163[15] = 0;
   out_7093016449177121163[16] = 0;
   out_7093016449177121163[17] = 0;
}
void h_30(double *state, double *unused, double *out_5803507591392972614) {
   out_5803507591392972614[0] = state[4];
}
void H_30(double *state, double *unused, double *out_5419680099453567935) {
   out_5419680099453567935[0] = 0;
   out_5419680099453567935[1] = 0;
   out_5419680099453567935[2] = 0;
   out_5419680099453567935[3] = 0;
   out_5419680099453567935[4] = 1;
   out_5419680099453567935[5] = 0;
   out_5419680099453567935[6] = 0;
   out_5419680099453567935[7] = 0;
   out_5419680099453567935[8] = 0;
}
void h_26(double *state, double *unused, double *out_801834323732126969) {
   out_801834323732126969[0] = state[7];
}
void H_26(double *state, double *unused, double *out_6767227696874678830) {
   out_6767227696874678830[0] = 0;
   out_6767227696874678830[1] = 0;
   out_6767227696874678830[2] = 0;
   out_6767227696874678830[3] = 0;
   out_6767227696874678830[4] = 0;
   out_6767227696874678830[5] = 0;
   out_6767227696874678830[6] = 0;
   out_6767227696874678830[7] = 1;
   out_6767227696874678830[8] = 0;
}
void h_27(double *state, double *unused, double *out_2923908208299769074) {
   out_2923908208299769074[0] = state[3];
}
void H_27(double *state, double *unused, double *out_3196086028269624718) {
   out_3196086028269624718[0] = 0;
   out_3196086028269624718[1] = 0;
   out_3196086028269624718[2] = 0;
   out_3196086028269624718[3] = 1;
   out_3196086028269624718[4] = 0;
   out_3196086028269624718[5] = 0;
   out_3196086028269624718[6] = 0;
   out_3196086028269624718[7] = 0;
   out_3196086028269624718[8] = 0;
}
void h_29(double *state, double *unused, double *out_9079355404140429203) {
   out_9079355404140429203[0] = state[1];
}
void H_29(double *state, double *unused, double *out_4909448755139175751) {
   out_4909448755139175751[0] = 0;
   out_4909448755139175751[1] = 1;
   out_4909448755139175751[2] = 0;
   out_4909448755139175751[3] = 0;
   out_4909448755139175751[4] = 0;
   out_4909448755139175751[5] = 0;
   out_4909448755139175751[6] = 0;
   out_4909448755139175751[7] = 0;
   out_4909448755139175751[8] = 0;
}
void h_28(double *state, double *unused, double *out_2417959027586261489) {
   out_2417959027586261489[0] = state[0];
}
void H_28(double *state, double *unused, double *out_8454896301500845291) {
   out_8454896301500845291[0] = 1;
   out_8454896301500845291[1] = 0;
   out_8454896301500845291[2] = 0;
   out_8454896301500845291[3] = 0;
   out_8454896301500845291[4] = 0;
   out_8454896301500845291[5] = 0;
   out_8454896301500845291[6] = 0;
   out_8454896301500845291[7] = 0;
   out_8454896301500845291[8] = 0;
}
void h_31(double *state, double *unused, double *out_5685500197459595870) {
   out_5685500197459595870[0] = state[8];
}
void H_31(double *state, double *unused, double *out_7907367096083856134) {
   out_7907367096083856134[0] = 0;
   out_7907367096083856134[1] = 0;
   out_7907367096083856134[2] = 0;
   out_7907367096083856134[3] = 0;
   out_7907367096083856134[4] = 0;
   out_7907367096083856134[5] = 0;
   out_7907367096083856134[6] = 0;
   out_7907367096083856134[7] = 0;
   out_7907367096083856134[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_1283838298266752204) {
  err_fun(nom_x, delta_x, out_1283838298266752204);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_8707214039959893947) {
  inv_err_fun(nom_x, true_x, out_8707214039959893947);
}
void car_H_mod_fun(double *state, double *out_1255175167951420675) {
  H_mod_fun(state, out_1255175167951420675);
}
void car_f_fun(double *state, double dt, double *out_8243455252818347095) {
  f_fun(state,  dt, out_8243455252818347095);
}
void car_F_fun(double *state, double dt, double *out_5570958764818356132) {
  F_fun(state,  dt, out_5570958764818356132);
}
void car_h_25(double *state, double *unused, double *out_5528313529108466725) {
  h_25(state, unused, out_5528313529108466725);
}
void car_H_25(double *state, double *unused, double *out_7938013057960816562) {
  H_25(state, unused, out_7938013057960816562);
}
void car_h_24(double *state, double *unused, double *out_480940934248790159) {
  h_24(state, unused, out_480940934248790159);
}
void car_H_24(double *state, double *unused, double *out_7093016449177121163) {
  H_24(state, unused, out_7093016449177121163);
}
void car_h_30(double *state, double *unused, double *out_5803507591392972614) {
  h_30(state, unused, out_5803507591392972614);
}
void car_H_30(double *state, double *unused, double *out_5419680099453567935) {
  H_30(state, unused, out_5419680099453567935);
}
void car_h_26(double *state, double *unused, double *out_801834323732126969) {
  h_26(state, unused, out_801834323732126969);
}
void car_H_26(double *state, double *unused, double *out_6767227696874678830) {
  H_26(state, unused, out_6767227696874678830);
}
void car_h_27(double *state, double *unused, double *out_2923908208299769074) {
  h_27(state, unused, out_2923908208299769074);
}
void car_H_27(double *state, double *unused, double *out_3196086028269624718) {
  H_27(state, unused, out_3196086028269624718);
}
void car_h_29(double *state, double *unused, double *out_9079355404140429203) {
  h_29(state, unused, out_9079355404140429203);
}
void car_H_29(double *state, double *unused, double *out_4909448755139175751) {
  H_29(state, unused, out_4909448755139175751);
}
void car_h_28(double *state, double *unused, double *out_2417959027586261489) {
  h_28(state, unused, out_2417959027586261489);
}
void car_H_28(double *state, double *unused, double *out_8454896301500845291) {
  H_28(state, unused, out_8454896301500845291);
}
void car_h_31(double *state, double *unused, double *out_5685500197459595870) {
  h_31(state, unused, out_5685500197459595870);
}
void car_H_31(double *state, double *unused, double *out_7907367096083856134) {
  H_31(state, unused, out_7907367096083856134);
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
