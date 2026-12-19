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
void err_fun(double *nom_x, double *delta_x, double *out_3951201347338615396) {
   out_3951201347338615396[0] = delta_x[0] + nom_x[0];
   out_3951201347338615396[1] = delta_x[1] + nom_x[1];
   out_3951201347338615396[2] = delta_x[2] + nom_x[2];
   out_3951201347338615396[3] = delta_x[3] + nom_x[3];
   out_3951201347338615396[4] = delta_x[4] + nom_x[4];
   out_3951201347338615396[5] = delta_x[5] + nom_x[5];
   out_3951201347338615396[6] = delta_x[6] + nom_x[6];
   out_3951201347338615396[7] = delta_x[7] + nom_x[7];
   out_3951201347338615396[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_2731339541118982478) {
   out_2731339541118982478[0] = -nom_x[0] + true_x[0];
   out_2731339541118982478[1] = -nom_x[1] + true_x[1];
   out_2731339541118982478[2] = -nom_x[2] + true_x[2];
   out_2731339541118982478[3] = -nom_x[3] + true_x[3];
   out_2731339541118982478[4] = -nom_x[4] + true_x[4];
   out_2731339541118982478[5] = -nom_x[5] + true_x[5];
   out_2731339541118982478[6] = -nom_x[6] + true_x[6];
   out_2731339541118982478[7] = -nom_x[7] + true_x[7];
   out_2731339541118982478[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_1950877382556952333) {
   out_1950877382556952333[0] = 1.0;
   out_1950877382556952333[1] = 0.0;
   out_1950877382556952333[2] = 0.0;
   out_1950877382556952333[3] = 0.0;
   out_1950877382556952333[4] = 0.0;
   out_1950877382556952333[5] = 0.0;
   out_1950877382556952333[6] = 0.0;
   out_1950877382556952333[7] = 0.0;
   out_1950877382556952333[8] = 0.0;
   out_1950877382556952333[9] = 0.0;
   out_1950877382556952333[10] = 1.0;
   out_1950877382556952333[11] = 0.0;
   out_1950877382556952333[12] = 0.0;
   out_1950877382556952333[13] = 0.0;
   out_1950877382556952333[14] = 0.0;
   out_1950877382556952333[15] = 0.0;
   out_1950877382556952333[16] = 0.0;
   out_1950877382556952333[17] = 0.0;
   out_1950877382556952333[18] = 0.0;
   out_1950877382556952333[19] = 0.0;
   out_1950877382556952333[20] = 1.0;
   out_1950877382556952333[21] = 0.0;
   out_1950877382556952333[22] = 0.0;
   out_1950877382556952333[23] = 0.0;
   out_1950877382556952333[24] = 0.0;
   out_1950877382556952333[25] = 0.0;
   out_1950877382556952333[26] = 0.0;
   out_1950877382556952333[27] = 0.0;
   out_1950877382556952333[28] = 0.0;
   out_1950877382556952333[29] = 0.0;
   out_1950877382556952333[30] = 1.0;
   out_1950877382556952333[31] = 0.0;
   out_1950877382556952333[32] = 0.0;
   out_1950877382556952333[33] = 0.0;
   out_1950877382556952333[34] = 0.0;
   out_1950877382556952333[35] = 0.0;
   out_1950877382556952333[36] = 0.0;
   out_1950877382556952333[37] = 0.0;
   out_1950877382556952333[38] = 0.0;
   out_1950877382556952333[39] = 0.0;
   out_1950877382556952333[40] = 1.0;
   out_1950877382556952333[41] = 0.0;
   out_1950877382556952333[42] = 0.0;
   out_1950877382556952333[43] = 0.0;
   out_1950877382556952333[44] = 0.0;
   out_1950877382556952333[45] = 0.0;
   out_1950877382556952333[46] = 0.0;
   out_1950877382556952333[47] = 0.0;
   out_1950877382556952333[48] = 0.0;
   out_1950877382556952333[49] = 0.0;
   out_1950877382556952333[50] = 1.0;
   out_1950877382556952333[51] = 0.0;
   out_1950877382556952333[52] = 0.0;
   out_1950877382556952333[53] = 0.0;
   out_1950877382556952333[54] = 0.0;
   out_1950877382556952333[55] = 0.0;
   out_1950877382556952333[56] = 0.0;
   out_1950877382556952333[57] = 0.0;
   out_1950877382556952333[58] = 0.0;
   out_1950877382556952333[59] = 0.0;
   out_1950877382556952333[60] = 1.0;
   out_1950877382556952333[61] = 0.0;
   out_1950877382556952333[62] = 0.0;
   out_1950877382556952333[63] = 0.0;
   out_1950877382556952333[64] = 0.0;
   out_1950877382556952333[65] = 0.0;
   out_1950877382556952333[66] = 0.0;
   out_1950877382556952333[67] = 0.0;
   out_1950877382556952333[68] = 0.0;
   out_1950877382556952333[69] = 0.0;
   out_1950877382556952333[70] = 1.0;
   out_1950877382556952333[71] = 0.0;
   out_1950877382556952333[72] = 0.0;
   out_1950877382556952333[73] = 0.0;
   out_1950877382556952333[74] = 0.0;
   out_1950877382556952333[75] = 0.0;
   out_1950877382556952333[76] = 0.0;
   out_1950877382556952333[77] = 0.0;
   out_1950877382556952333[78] = 0.0;
   out_1950877382556952333[79] = 0.0;
   out_1950877382556952333[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_5216790665359030873) {
   out_5216790665359030873[0] = state[0];
   out_5216790665359030873[1] = state[1];
   out_5216790665359030873[2] = state[2];
   out_5216790665359030873[3] = state[3];
   out_5216790665359030873[4] = state[4];
   out_5216790665359030873[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_5216790665359030873[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_5216790665359030873[7] = state[7];
   out_5216790665359030873[8] = state[8];
}
void F_fun(double *state, double dt, double *out_4751367056304257529) {
   out_4751367056304257529[0] = 1;
   out_4751367056304257529[1] = 0;
   out_4751367056304257529[2] = 0;
   out_4751367056304257529[3] = 0;
   out_4751367056304257529[4] = 0;
   out_4751367056304257529[5] = 0;
   out_4751367056304257529[6] = 0;
   out_4751367056304257529[7] = 0;
   out_4751367056304257529[8] = 0;
   out_4751367056304257529[9] = 0;
   out_4751367056304257529[10] = 1;
   out_4751367056304257529[11] = 0;
   out_4751367056304257529[12] = 0;
   out_4751367056304257529[13] = 0;
   out_4751367056304257529[14] = 0;
   out_4751367056304257529[15] = 0;
   out_4751367056304257529[16] = 0;
   out_4751367056304257529[17] = 0;
   out_4751367056304257529[18] = 0;
   out_4751367056304257529[19] = 0;
   out_4751367056304257529[20] = 1;
   out_4751367056304257529[21] = 0;
   out_4751367056304257529[22] = 0;
   out_4751367056304257529[23] = 0;
   out_4751367056304257529[24] = 0;
   out_4751367056304257529[25] = 0;
   out_4751367056304257529[26] = 0;
   out_4751367056304257529[27] = 0;
   out_4751367056304257529[28] = 0;
   out_4751367056304257529[29] = 0;
   out_4751367056304257529[30] = 1;
   out_4751367056304257529[31] = 0;
   out_4751367056304257529[32] = 0;
   out_4751367056304257529[33] = 0;
   out_4751367056304257529[34] = 0;
   out_4751367056304257529[35] = 0;
   out_4751367056304257529[36] = 0;
   out_4751367056304257529[37] = 0;
   out_4751367056304257529[38] = 0;
   out_4751367056304257529[39] = 0;
   out_4751367056304257529[40] = 1;
   out_4751367056304257529[41] = 0;
   out_4751367056304257529[42] = 0;
   out_4751367056304257529[43] = 0;
   out_4751367056304257529[44] = 0;
   out_4751367056304257529[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_4751367056304257529[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_4751367056304257529[47] = -dt*stiffness_front*state[0]/state[1];
   out_4751367056304257529[48] = -dt*stiffness_front*state[0]/state[1];
   out_4751367056304257529[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_4751367056304257529[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_4751367056304257529[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_4751367056304257529[52] = dt*stiffness_front*state[0]/state[1];
   out_4751367056304257529[53] = -9.8100000000000005*dt;
   out_4751367056304257529[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_4751367056304257529[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_4751367056304257529[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_4751367056304257529[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_4751367056304257529[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_4751367056304257529[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_4751367056304257529[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_4751367056304257529[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_4751367056304257529[62] = 0;
   out_4751367056304257529[63] = 0;
   out_4751367056304257529[64] = 0;
   out_4751367056304257529[65] = 0;
   out_4751367056304257529[66] = 0;
   out_4751367056304257529[67] = 0;
   out_4751367056304257529[68] = 0;
   out_4751367056304257529[69] = 0;
   out_4751367056304257529[70] = 1;
   out_4751367056304257529[71] = 0;
   out_4751367056304257529[72] = 0;
   out_4751367056304257529[73] = 0;
   out_4751367056304257529[74] = 0;
   out_4751367056304257529[75] = 0;
   out_4751367056304257529[76] = 0;
   out_4751367056304257529[77] = 0;
   out_4751367056304257529[78] = 0;
   out_4751367056304257529[79] = 0;
   out_4751367056304257529[80] = 1;
}
void h_25(double *state, double *unused, double *out_241885420734815008) {
   out_241885420734815008[0] = state[6];
}
void H_25(double *state, double *unused, double *out_2456211824757249045) {
   out_2456211824757249045[0] = 0;
   out_2456211824757249045[1] = 0;
   out_2456211824757249045[2] = 0;
   out_2456211824757249045[3] = 0;
   out_2456211824757249045[4] = 0;
   out_2456211824757249045[5] = 0;
   out_2456211824757249045[6] = 1;
   out_2456211824757249045[7] = 0;
   out_2456211824757249045[8] = 0;
}
void h_24(double *state, double *unused, double *out_4639659732846573112) {
   out_4639659732846573112[0] = state[4];
   out_4639659732846573112[1] = state[5];
}
void H_24(double *state, double *unused, double *out_9031783631348767146) {
   out_9031783631348767146[0] = 0;
   out_9031783631348767146[1] = 0;
   out_9031783631348767146[2] = 0;
   out_9031783631348767146[3] = 0;
   out_9031783631348767146[4] = 1;
   out_9031783631348767146[5] = 0;
   out_9031783631348767146[6] = 0;
   out_9031783631348767146[7] = 0;
   out_9031783631348767146[8] = 0;
   out_9031783631348767146[9] = 0;
   out_9031783631348767146[10] = 0;
   out_9031783631348767146[11] = 0;
   out_9031783631348767146[12] = 0;
   out_9031783631348767146[13] = 0;
   out_9031783631348767146[14] = 1;
   out_9031783631348767146[15] = 0;
   out_9031783631348767146[16] = 0;
   out_9031783631348767146[17] = 0;
}
void h_30(double *state, double *unused, double *out_3856417877544556856) {
   out_3856417877544556856[0] = state[4];
}
void H_30(double *state, double *unused, double *out_9073841907460685816) {
   out_9073841907460685816[0] = 0;
   out_9073841907460685816[1] = 0;
   out_9073841907460685816[2] = 0;
   out_9073841907460685816[3] = 0;
   out_9073841907460685816[4] = 1;
   out_9073841907460685816[5] = 0;
   out_9073841907460685816[6] = 0;
   out_9073841907460685816[7] = 0;
   out_9073841907460685816[8] = 0;
}
void h_26(double *state, double *unused, double *out_5047078750064979095) {
   out_5047078750064979095[0] = state[7];
}
void H_26(double *state, double *unused, double *out_1285291494116807179) {
   out_1285291494116807179[0] = 0;
   out_1285291494116807179[1] = 0;
   out_1285291494116807179[2] = 0;
   out_1285291494116807179[3] = 0;
   out_1285291494116807179[4] = 0;
   out_1285291494116807179[5] = 0;
   out_1285291494116807179[6] = 0;
   out_1285291494116807179[7] = 1;
   out_1285291494116807179[8] = 0;
}
void h_27(double *state, double *unused, double *out_1223969514070113120) {
   out_1223969514070113120[0] = state[3];
}
void H_27(double *state, double *unused, double *out_7198138854448440889) {
   out_7198138854448440889[0] = 0;
   out_7198138854448440889[1] = 0;
   out_7198138854448440889[2] = 0;
   out_7198138854448440889[3] = 1;
   out_7198138854448440889[4] = 0;
   out_7198138854448440889[5] = 0;
   out_7198138854448440889[6] = 0;
   out_7198138854448440889[7] = 0;
   out_7198138854448440889[8] = 0;
}
void h_29(double *state, double *unused, double *out_3253101992868079339) {
   out_3253101992868079339[0] = state[1];
}
void H_29(double *state, double *unused, double *out_8563610563146293632) {
   out_8563610563146293632[0] = 0;
   out_8563610563146293632[1] = 1;
   out_8563610563146293632[2] = 0;
   out_8563610563146293632[3] = 0;
   out_8563610563146293632[4] = 0;
   out_8563610563146293632[5] = 0;
   out_8563610563146293632[6] = 0;
   out_8563610563146293632[7] = 0;
   out_8563610563146293632[8] = 0;
}
void h_28(double *state, double *unused, double *out_6225642781730958765) {
   out_6225642781730958765[0] = state[0];
}
void H_28(double *state, double *unused, double *out_402377110509359282) {
   out_402377110509359282[0] = 1;
   out_402377110509359282[1] = 0;
   out_402377110509359282[2] = 0;
   out_402377110509359282[3] = 0;
   out_402377110509359282[4] = 0;
   out_402377110509359282[5] = 0;
   out_402377110509359282[6] = 0;
   out_402377110509359282[7] = 0;
   out_402377110509359282[8] = 0;
}
void h_31(double *state, double *unused, double *out_7639387230019234177) {
   out_7639387230019234177[0] = state[8];
}
void H_31(double *state, double *unused, double *out_2486857786634209473) {
   out_2486857786634209473[0] = 0;
   out_2486857786634209473[1] = 0;
   out_2486857786634209473[2] = 0;
   out_2486857786634209473[3] = 0;
   out_2486857786634209473[4] = 0;
   out_2486857786634209473[5] = 0;
   out_2486857786634209473[6] = 0;
   out_2486857786634209473[7] = 0;
   out_2486857786634209473[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_3951201347338615396) {
  err_fun(nom_x, delta_x, out_3951201347338615396);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_2731339541118982478) {
  inv_err_fun(nom_x, true_x, out_2731339541118982478);
}
void car_H_mod_fun(double *state, double *out_1950877382556952333) {
  H_mod_fun(state, out_1950877382556952333);
}
void car_f_fun(double *state, double dt, double *out_5216790665359030873) {
  f_fun(state,  dt, out_5216790665359030873);
}
void car_F_fun(double *state, double dt, double *out_4751367056304257529) {
  F_fun(state,  dt, out_4751367056304257529);
}
void car_h_25(double *state, double *unused, double *out_241885420734815008) {
  h_25(state, unused, out_241885420734815008);
}
void car_H_25(double *state, double *unused, double *out_2456211824757249045) {
  H_25(state, unused, out_2456211824757249045);
}
void car_h_24(double *state, double *unused, double *out_4639659732846573112) {
  h_24(state, unused, out_4639659732846573112);
}
void car_H_24(double *state, double *unused, double *out_9031783631348767146) {
  H_24(state, unused, out_9031783631348767146);
}
void car_h_30(double *state, double *unused, double *out_3856417877544556856) {
  h_30(state, unused, out_3856417877544556856);
}
void car_H_30(double *state, double *unused, double *out_9073841907460685816) {
  H_30(state, unused, out_9073841907460685816);
}
void car_h_26(double *state, double *unused, double *out_5047078750064979095) {
  h_26(state, unused, out_5047078750064979095);
}
void car_H_26(double *state, double *unused, double *out_1285291494116807179) {
  H_26(state, unused, out_1285291494116807179);
}
void car_h_27(double *state, double *unused, double *out_1223969514070113120) {
  h_27(state, unused, out_1223969514070113120);
}
void car_H_27(double *state, double *unused, double *out_7198138854448440889) {
  H_27(state, unused, out_7198138854448440889);
}
void car_h_29(double *state, double *unused, double *out_3253101992868079339) {
  h_29(state, unused, out_3253101992868079339);
}
void car_H_29(double *state, double *unused, double *out_8563610563146293632) {
  H_29(state, unused, out_8563610563146293632);
}
void car_h_28(double *state, double *unused, double *out_6225642781730958765) {
  h_28(state, unused, out_6225642781730958765);
}
void car_H_28(double *state, double *unused, double *out_402377110509359282) {
  H_28(state, unused, out_402377110509359282);
}
void car_h_31(double *state, double *unused, double *out_7639387230019234177) {
  h_31(state, unused, out_7639387230019234177);
}
void car_H_31(double *state, double *unused, double *out_2486857786634209473) {
  H_31(state, unused, out_2486857786634209473);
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
