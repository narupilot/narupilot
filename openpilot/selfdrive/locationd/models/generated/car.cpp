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
void err_fun(double *nom_x, double *delta_x, double *out_1318375511767136276) {
   out_1318375511767136276[0] = delta_x[0] + nom_x[0];
   out_1318375511767136276[1] = delta_x[1] + nom_x[1];
   out_1318375511767136276[2] = delta_x[2] + nom_x[2];
   out_1318375511767136276[3] = delta_x[3] + nom_x[3];
   out_1318375511767136276[4] = delta_x[4] + nom_x[4];
   out_1318375511767136276[5] = delta_x[5] + nom_x[5];
   out_1318375511767136276[6] = delta_x[6] + nom_x[6];
   out_1318375511767136276[7] = delta_x[7] + nom_x[7];
   out_1318375511767136276[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_8267434889440345591) {
   out_8267434889440345591[0] = -nom_x[0] + true_x[0];
   out_8267434889440345591[1] = -nom_x[1] + true_x[1];
   out_8267434889440345591[2] = -nom_x[2] + true_x[2];
   out_8267434889440345591[3] = -nom_x[3] + true_x[3];
   out_8267434889440345591[4] = -nom_x[4] + true_x[4];
   out_8267434889440345591[5] = -nom_x[5] + true_x[5];
   out_8267434889440345591[6] = -nom_x[6] + true_x[6];
   out_8267434889440345591[7] = -nom_x[7] + true_x[7];
   out_8267434889440345591[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_989224247152912242) {
   out_989224247152912242[0] = 1.0;
   out_989224247152912242[1] = 0.0;
   out_989224247152912242[2] = 0.0;
   out_989224247152912242[3] = 0.0;
   out_989224247152912242[4] = 0.0;
   out_989224247152912242[5] = 0.0;
   out_989224247152912242[6] = 0.0;
   out_989224247152912242[7] = 0.0;
   out_989224247152912242[8] = 0.0;
   out_989224247152912242[9] = 0.0;
   out_989224247152912242[10] = 1.0;
   out_989224247152912242[11] = 0.0;
   out_989224247152912242[12] = 0.0;
   out_989224247152912242[13] = 0.0;
   out_989224247152912242[14] = 0.0;
   out_989224247152912242[15] = 0.0;
   out_989224247152912242[16] = 0.0;
   out_989224247152912242[17] = 0.0;
   out_989224247152912242[18] = 0.0;
   out_989224247152912242[19] = 0.0;
   out_989224247152912242[20] = 1.0;
   out_989224247152912242[21] = 0.0;
   out_989224247152912242[22] = 0.0;
   out_989224247152912242[23] = 0.0;
   out_989224247152912242[24] = 0.0;
   out_989224247152912242[25] = 0.0;
   out_989224247152912242[26] = 0.0;
   out_989224247152912242[27] = 0.0;
   out_989224247152912242[28] = 0.0;
   out_989224247152912242[29] = 0.0;
   out_989224247152912242[30] = 1.0;
   out_989224247152912242[31] = 0.0;
   out_989224247152912242[32] = 0.0;
   out_989224247152912242[33] = 0.0;
   out_989224247152912242[34] = 0.0;
   out_989224247152912242[35] = 0.0;
   out_989224247152912242[36] = 0.0;
   out_989224247152912242[37] = 0.0;
   out_989224247152912242[38] = 0.0;
   out_989224247152912242[39] = 0.0;
   out_989224247152912242[40] = 1.0;
   out_989224247152912242[41] = 0.0;
   out_989224247152912242[42] = 0.0;
   out_989224247152912242[43] = 0.0;
   out_989224247152912242[44] = 0.0;
   out_989224247152912242[45] = 0.0;
   out_989224247152912242[46] = 0.0;
   out_989224247152912242[47] = 0.0;
   out_989224247152912242[48] = 0.0;
   out_989224247152912242[49] = 0.0;
   out_989224247152912242[50] = 1.0;
   out_989224247152912242[51] = 0.0;
   out_989224247152912242[52] = 0.0;
   out_989224247152912242[53] = 0.0;
   out_989224247152912242[54] = 0.0;
   out_989224247152912242[55] = 0.0;
   out_989224247152912242[56] = 0.0;
   out_989224247152912242[57] = 0.0;
   out_989224247152912242[58] = 0.0;
   out_989224247152912242[59] = 0.0;
   out_989224247152912242[60] = 1.0;
   out_989224247152912242[61] = 0.0;
   out_989224247152912242[62] = 0.0;
   out_989224247152912242[63] = 0.0;
   out_989224247152912242[64] = 0.0;
   out_989224247152912242[65] = 0.0;
   out_989224247152912242[66] = 0.0;
   out_989224247152912242[67] = 0.0;
   out_989224247152912242[68] = 0.0;
   out_989224247152912242[69] = 0.0;
   out_989224247152912242[70] = 1.0;
   out_989224247152912242[71] = 0.0;
   out_989224247152912242[72] = 0.0;
   out_989224247152912242[73] = 0.0;
   out_989224247152912242[74] = 0.0;
   out_989224247152912242[75] = 0.0;
   out_989224247152912242[76] = 0.0;
   out_989224247152912242[77] = 0.0;
   out_989224247152912242[78] = 0.0;
   out_989224247152912242[79] = 0.0;
   out_989224247152912242[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_3792429085616139485) {
   out_3792429085616139485[0] = state[0];
   out_3792429085616139485[1] = state[1];
   out_3792429085616139485[2] = state[2];
   out_3792429085616139485[3] = state[3];
   out_3792429085616139485[4] = state[4];
   out_3792429085616139485[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_3792429085616139485[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_3792429085616139485[7] = state[7];
   out_3792429085616139485[8] = state[8];
}
void F_fun(double *state, double dt, double *out_4848901655704637932) {
   out_4848901655704637932[0] = 1;
   out_4848901655704637932[1] = 0;
   out_4848901655704637932[2] = 0;
   out_4848901655704637932[3] = 0;
   out_4848901655704637932[4] = 0;
   out_4848901655704637932[5] = 0;
   out_4848901655704637932[6] = 0;
   out_4848901655704637932[7] = 0;
   out_4848901655704637932[8] = 0;
   out_4848901655704637932[9] = 0;
   out_4848901655704637932[10] = 1;
   out_4848901655704637932[11] = 0;
   out_4848901655704637932[12] = 0;
   out_4848901655704637932[13] = 0;
   out_4848901655704637932[14] = 0;
   out_4848901655704637932[15] = 0;
   out_4848901655704637932[16] = 0;
   out_4848901655704637932[17] = 0;
   out_4848901655704637932[18] = 0;
   out_4848901655704637932[19] = 0;
   out_4848901655704637932[20] = 1;
   out_4848901655704637932[21] = 0;
   out_4848901655704637932[22] = 0;
   out_4848901655704637932[23] = 0;
   out_4848901655704637932[24] = 0;
   out_4848901655704637932[25] = 0;
   out_4848901655704637932[26] = 0;
   out_4848901655704637932[27] = 0;
   out_4848901655704637932[28] = 0;
   out_4848901655704637932[29] = 0;
   out_4848901655704637932[30] = 1;
   out_4848901655704637932[31] = 0;
   out_4848901655704637932[32] = 0;
   out_4848901655704637932[33] = 0;
   out_4848901655704637932[34] = 0;
   out_4848901655704637932[35] = 0;
   out_4848901655704637932[36] = 0;
   out_4848901655704637932[37] = 0;
   out_4848901655704637932[38] = 0;
   out_4848901655704637932[39] = 0;
   out_4848901655704637932[40] = 1;
   out_4848901655704637932[41] = 0;
   out_4848901655704637932[42] = 0;
   out_4848901655704637932[43] = 0;
   out_4848901655704637932[44] = 0;
   out_4848901655704637932[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_4848901655704637932[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_4848901655704637932[47] = -dt*stiffness_front*state[0]/state[1];
   out_4848901655704637932[48] = -dt*stiffness_front*state[0]/state[1];
   out_4848901655704637932[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_4848901655704637932[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_4848901655704637932[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_4848901655704637932[52] = dt*stiffness_front*state[0]/state[1];
   out_4848901655704637932[53] = -9.8100000000000005*dt;
   out_4848901655704637932[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_4848901655704637932[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_4848901655704637932[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_4848901655704637932[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_4848901655704637932[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_4848901655704637932[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_4848901655704637932[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_4848901655704637932[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_4848901655704637932[62] = 0;
   out_4848901655704637932[63] = 0;
   out_4848901655704637932[64] = 0;
   out_4848901655704637932[65] = 0;
   out_4848901655704637932[66] = 0;
   out_4848901655704637932[67] = 0;
   out_4848901655704637932[68] = 0;
   out_4848901655704637932[69] = 0;
   out_4848901655704637932[70] = 1;
   out_4848901655704637932[71] = 0;
   out_4848901655704637932[72] = 0;
   out_4848901655704637932[73] = 0;
   out_4848901655704637932[74] = 0;
   out_4848901655704637932[75] = 0;
   out_4848901655704637932[76] = 0;
   out_4848901655704637932[77] = 0;
   out_4848901655704637932[78] = 0;
   out_4848901655704637932[79] = 0;
   out_4848901655704637932[80] = 1;
}
void h_25(double *state, double *unused, double *out_3261671476445844864) {
   out_3261671476445844864[0] = state[6];
}
void H_25(double *state, double *unused, double *out_3805606595774956867) {
   out_3805606595774956867[0] = 0;
   out_3805606595774956867[1] = 0;
   out_3805606595774956867[2] = 0;
   out_3805606595774956867[3] = 0;
   out_3805606595774956867[4] = 0;
   out_3805606595774956867[5] = 0;
   out_3805606595774956867[6] = 1;
   out_3805606595774956867[7] = 0;
   out_3805606595774956867[8] = 0;
}
void h_24(double *state, double *unused, double *out_563945835299592924) {
   out_563945835299592924[0] = state[4];
   out_563945835299592924[1] = state[5];
}
void H_24(double *state, double *unused, double *out_5422458590294238358) {
   out_5422458590294238358[0] = 0;
   out_5422458590294238358[1] = 0;
   out_5422458590294238358[2] = 0;
   out_5422458590294238358[3] = 0;
   out_5422458590294238358[4] = 1;
   out_5422458590294238358[5] = 0;
   out_5422458590294238358[6] = 0;
   out_5422458590294238358[7] = 0;
   out_5422458590294238358[8] = 0;
   out_5422458590294238358[9] = 0;
   out_5422458590294238358[10] = 0;
   out_5422458590294238358[11] = 0;
   out_5422458590294238358[12] = 0;
   out_5422458590294238358[13] = 0;
   out_5422458590294238358[14] = 1;
   out_5422458590294238358[15] = 0;
   out_5422458590294238358[16] = 0;
   out_5422458590294238358[17] = 0;
}
void h_30(double *state, double *unused, double *out_7292133102379183393) {
   out_7292133102379183393[0] = state[4];
}
void H_30(double *state, double *unused, double *out_8333302925902565065) {
   out_8333302925902565065[0] = 0;
   out_8333302925902565065[1] = 0;
   out_8333302925902565065[2] = 0;
   out_8333302925902565065[3] = 0;
   out_8333302925902565065[4] = 1;
   out_8333302925902565065[5] = 0;
   out_8333302925902565065[6] = 0;
   out_8333302925902565065[7] = 0;
   out_8333302925902565065[8] = 0;
}
void h_26(double *state, double *unused, double *out_4016285289631726804) {
   out_4016285289631726804[0] = state[7];
}
void H_26(double *state, double *unused, double *out_7547109914649013091) {
   out_7547109914649013091[0] = 0;
   out_7547109914649013091[1] = 0;
   out_7547109914649013091[2] = 0;
   out_7547109914649013091[3] = 0;
   out_7547109914649013091[4] = 0;
   out_7547109914649013091[5] = 0;
   out_7547109914649013091[6] = 0;
   out_7547109914649013091[7] = 1;
   out_7547109914649013091[8] = 0;
}
void h_27(double *state, double *unused, double *out_4205181329347507299) {
   out_4205181329347507299[0] = state[3];
}
void H_27(double *state, double *unused, double *out_7938677836006561640) {
   out_7938677836006561640[0] = 0;
   out_7938677836006561640[1] = 0;
   out_7938677836006561640[2] = 0;
   out_7938677836006561640[3] = 1;
   out_7938677836006561640[4] = 0;
   out_7938677836006561640[5] = 0;
   out_7938677836006561640[6] = 0;
   out_7938677836006561640[7] = 0;
   out_7938677836006561640[8] = 0;
}
void h_29(double *state, double *unused, double *out_2358301507064371083) {
   out_2358301507064371083[0] = state[1];
}
void H_29(double *state, double *unused, double *out_7823071581588172881) {
   out_7823071581588172881[0] = 0;
   out_7823071581588172881[1] = 1;
   out_7823071581588172881[2] = 0;
   out_7823071581588172881[3] = 0;
   out_7823071581588172881[4] = 0;
   out_7823071581588172881[5] = 0;
   out_7823071581588172881[6] = 0;
   out_7823071581588172881[7] = 0;
   out_7823071581588172881[8] = 0;
}
void h_28(double *state, double *unused, double *out_7241967380791839984) {
   out_7241967380791839984[0] = state[0];
}
void H_28(double *state, double *unused, double *out_5541273475051848161) {
   out_5541273475051848161[0] = 1;
   out_5541273475051848161[1] = 0;
   out_5541273475051848161[2] = 0;
   out_5541273475051848161[3] = 0;
   out_5541273475051848161[4] = 0;
   out_5541273475051848161[5] = 0;
   out_5541273475051848161[6] = 0;
   out_5541273475051848161[7] = 0;
   out_5541273475051848161[8] = 0;
}
void h_31(double *state, double *unused, double *out_3536865538730350753) {
   out_3536865538730350753[0] = state[8];
}
void H_31(double *state, double *unused, double *out_8173318016882364567) {
   out_8173318016882364567[0] = 0;
   out_8173318016882364567[1] = 0;
   out_8173318016882364567[2] = 0;
   out_8173318016882364567[3] = 0;
   out_8173318016882364567[4] = 0;
   out_8173318016882364567[5] = 0;
   out_8173318016882364567[6] = 0;
   out_8173318016882364567[7] = 0;
   out_8173318016882364567[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_1318375511767136276) {
  err_fun(nom_x, delta_x, out_1318375511767136276);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_8267434889440345591) {
  inv_err_fun(nom_x, true_x, out_8267434889440345591);
}
void car_H_mod_fun(double *state, double *out_989224247152912242) {
  H_mod_fun(state, out_989224247152912242);
}
void car_f_fun(double *state, double dt, double *out_3792429085616139485) {
  f_fun(state,  dt, out_3792429085616139485);
}
void car_F_fun(double *state, double dt, double *out_4848901655704637932) {
  F_fun(state,  dt, out_4848901655704637932);
}
void car_h_25(double *state, double *unused, double *out_3261671476445844864) {
  h_25(state, unused, out_3261671476445844864);
}
void car_H_25(double *state, double *unused, double *out_3805606595774956867) {
  H_25(state, unused, out_3805606595774956867);
}
void car_h_24(double *state, double *unused, double *out_563945835299592924) {
  h_24(state, unused, out_563945835299592924);
}
void car_H_24(double *state, double *unused, double *out_5422458590294238358) {
  H_24(state, unused, out_5422458590294238358);
}
void car_h_30(double *state, double *unused, double *out_7292133102379183393) {
  h_30(state, unused, out_7292133102379183393);
}
void car_H_30(double *state, double *unused, double *out_8333302925902565065) {
  H_30(state, unused, out_8333302925902565065);
}
void car_h_26(double *state, double *unused, double *out_4016285289631726804) {
  h_26(state, unused, out_4016285289631726804);
}
void car_H_26(double *state, double *unused, double *out_7547109914649013091) {
  H_26(state, unused, out_7547109914649013091);
}
void car_h_27(double *state, double *unused, double *out_4205181329347507299) {
  h_27(state, unused, out_4205181329347507299);
}
void car_H_27(double *state, double *unused, double *out_7938677836006561640) {
  H_27(state, unused, out_7938677836006561640);
}
void car_h_29(double *state, double *unused, double *out_2358301507064371083) {
  h_29(state, unused, out_2358301507064371083);
}
void car_H_29(double *state, double *unused, double *out_7823071581588172881) {
  H_29(state, unused, out_7823071581588172881);
}
void car_h_28(double *state, double *unused, double *out_7241967380791839984) {
  h_28(state, unused, out_7241967380791839984);
}
void car_H_28(double *state, double *unused, double *out_5541273475051848161) {
  H_28(state, unused, out_5541273475051848161);
}
void car_h_31(double *state, double *unused, double *out_3536865538730350753) {
  h_31(state, unused, out_3536865538730350753);
}
void car_H_31(double *state, double *unused, double *out_8173318016882364567) {
  H_31(state, unused, out_8173318016882364567);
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
