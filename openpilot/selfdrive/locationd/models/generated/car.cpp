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
void err_fun(double *nom_x, double *delta_x, double *out_4888013682468311803) {
   out_4888013682468311803[0] = delta_x[0] + nom_x[0];
   out_4888013682468311803[1] = delta_x[1] + nom_x[1];
   out_4888013682468311803[2] = delta_x[2] + nom_x[2];
   out_4888013682468311803[3] = delta_x[3] + nom_x[3];
   out_4888013682468311803[4] = delta_x[4] + nom_x[4];
   out_4888013682468311803[5] = delta_x[5] + nom_x[5];
   out_4888013682468311803[6] = delta_x[6] + nom_x[6];
   out_4888013682468311803[7] = delta_x[7] + nom_x[7];
   out_4888013682468311803[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_6454218169865570125) {
   out_6454218169865570125[0] = -nom_x[0] + true_x[0];
   out_6454218169865570125[1] = -nom_x[1] + true_x[1];
   out_6454218169865570125[2] = -nom_x[2] + true_x[2];
   out_6454218169865570125[3] = -nom_x[3] + true_x[3];
   out_6454218169865570125[4] = -nom_x[4] + true_x[4];
   out_6454218169865570125[5] = -nom_x[5] + true_x[5];
   out_6454218169865570125[6] = -nom_x[6] + true_x[6];
   out_6454218169865570125[7] = -nom_x[7] + true_x[7];
   out_6454218169865570125[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_100743835149869268) {
   out_100743835149869268[0] = 1.0;
   out_100743835149869268[1] = 0.0;
   out_100743835149869268[2] = 0.0;
   out_100743835149869268[3] = 0.0;
   out_100743835149869268[4] = 0.0;
   out_100743835149869268[5] = 0.0;
   out_100743835149869268[6] = 0.0;
   out_100743835149869268[7] = 0.0;
   out_100743835149869268[8] = 0.0;
   out_100743835149869268[9] = 0.0;
   out_100743835149869268[10] = 1.0;
   out_100743835149869268[11] = 0.0;
   out_100743835149869268[12] = 0.0;
   out_100743835149869268[13] = 0.0;
   out_100743835149869268[14] = 0.0;
   out_100743835149869268[15] = 0.0;
   out_100743835149869268[16] = 0.0;
   out_100743835149869268[17] = 0.0;
   out_100743835149869268[18] = 0.0;
   out_100743835149869268[19] = 0.0;
   out_100743835149869268[20] = 1.0;
   out_100743835149869268[21] = 0.0;
   out_100743835149869268[22] = 0.0;
   out_100743835149869268[23] = 0.0;
   out_100743835149869268[24] = 0.0;
   out_100743835149869268[25] = 0.0;
   out_100743835149869268[26] = 0.0;
   out_100743835149869268[27] = 0.0;
   out_100743835149869268[28] = 0.0;
   out_100743835149869268[29] = 0.0;
   out_100743835149869268[30] = 1.0;
   out_100743835149869268[31] = 0.0;
   out_100743835149869268[32] = 0.0;
   out_100743835149869268[33] = 0.0;
   out_100743835149869268[34] = 0.0;
   out_100743835149869268[35] = 0.0;
   out_100743835149869268[36] = 0.0;
   out_100743835149869268[37] = 0.0;
   out_100743835149869268[38] = 0.0;
   out_100743835149869268[39] = 0.0;
   out_100743835149869268[40] = 1.0;
   out_100743835149869268[41] = 0.0;
   out_100743835149869268[42] = 0.0;
   out_100743835149869268[43] = 0.0;
   out_100743835149869268[44] = 0.0;
   out_100743835149869268[45] = 0.0;
   out_100743835149869268[46] = 0.0;
   out_100743835149869268[47] = 0.0;
   out_100743835149869268[48] = 0.0;
   out_100743835149869268[49] = 0.0;
   out_100743835149869268[50] = 1.0;
   out_100743835149869268[51] = 0.0;
   out_100743835149869268[52] = 0.0;
   out_100743835149869268[53] = 0.0;
   out_100743835149869268[54] = 0.0;
   out_100743835149869268[55] = 0.0;
   out_100743835149869268[56] = 0.0;
   out_100743835149869268[57] = 0.0;
   out_100743835149869268[58] = 0.0;
   out_100743835149869268[59] = 0.0;
   out_100743835149869268[60] = 1.0;
   out_100743835149869268[61] = 0.0;
   out_100743835149869268[62] = 0.0;
   out_100743835149869268[63] = 0.0;
   out_100743835149869268[64] = 0.0;
   out_100743835149869268[65] = 0.0;
   out_100743835149869268[66] = 0.0;
   out_100743835149869268[67] = 0.0;
   out_100743835149869268[68] = 0.0;
   out_100743835149869268[69] = 0.0;
   out_100743835149869268[70] = 1.0;
   out_100743835149869268[71] = 0.0;
   out_100743835149869268[72] = 0.0;
   out_100743835149869268[73] = 0.0;
   out_100743835149869268[74] = 0.0;
   out_100743835149869268[75] = 0.0;
   out_100743835149869268[76] = 0.0;
   out_100743835149869268[77] = 0.0;
   out_100743835149869268[78] = 0.0;
   out_100743835149869268[79] = 0.0;
   out_100743835149869268[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_9002003084228691107) {
   out_9002003084228691107[0] = state[0];
   out_9002003084228691107[1] = state[1];
   out_9002003084228691107[2] = state[2];
   out_9002003084228691107[3] = state[3];
   out_9002003084228691107[4] = state[4];
   out_9002003084228691107[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_9002003084228691107[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_9002003084228691107[7] = state[7];
   out_9002003084228691107[8] = state[8];
}
void F_fun(double *state, double dt, double *out_7120784845353798762) {
   out_7120784845353798762[0] = 1;
   out_7120784845353798762[1] = 0;
   out_7120784845353798762[2] = 0;
   out_7120784845353798762[3] = 0;
   out_7120784845353798762[4] = 0;
   out_7120784845353798762[5] = 0;
   out_7120784845353798762[6] = 0;
   out_7120784845353798762[7] = 0;
   out_7120784845353798762[8] = 0;
   out_7120784845353798762[9] = 0;
   out_7120784845353798762[10] = 1;
   out_7120784845353798762[11] = 0;
   out_7120784845353798762[12] = 0;
   out_7120784845353798762[13] = 0;
   out_7120784845353798762[14] = 0;
   out_7120784845353798762[15] = 0;
   out_7120784845353798762[16] = 0;
   out_7120784845353798762[17] = 0;
   out_7120784845353798762[18] = 0;
   out_7120784845353798762[19] = 0;
   out_7120784845353798762[20] = 1;
   out_7120784845353798762[21] = 0;
   out_7120784845353798762[22] = 0;
   out_7120784845353798762[23] = 0;
   out_7120784845353798762[24] = 0;
   out_7120784845353798762[25] = 0;
   out_7120784845353798762[26] = 0;
   out_7120784845353798762[27] = 0;
   out_7120784845353798762[28] = 0;
   out_7120784845353798762[29] = 0;
   out_7120784845353798762[30] = 1;
   out_7120784845353798762[31] = 0;
   out_7120784845353798762[32] = 0;
   out_7120784845353798762[33] = 0;
   out_7120784845353798762[34] = 0;
   out_7120784845353798762[35] = 0;
   out_7120784845353798762[36] = 0;
   out_7120784845353798762[37] = 0;
   out_7120784845353798762[38] = 0;
   out_7120784845353798762[39] = 0;
   out_7120784845353798762[40] = 1;
   out_7120784845353798762[41] = 0;
   out_7120784845353798762[42] = 0;
   out_7120784845353798762[43] = 0;
   out_7120784845353798762[44] = 0;
   out_7120784845353798762[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_7120784845353798762[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_7120784845353798762[47] = -dt*stiffness_front*state[0]/state[1];
   out_7120784845353798762[48] = -dt*stiffness_front*state[0]/state[1];
   out_7120784845353798762[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_7120784845353798762[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_7120784845353798762[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_7120784845353798762[52] = dt*stiffness_front*state[0]/state[1];
   out_7120784845353798762[53] = -9.8100000000000005*dt;
   out_7120784845353798762[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_7120784845353798762[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_7120784845353798762[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_7120784845353798762[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_7120784845353798762[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_7120784845353798762[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_7120784845353798762[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_7120784845353798762[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_7120784845353798762[62] = 0;
   out_7120784845353798762[63] = 0;
   out_7120784845353798762[64] = 0;
   out_7120784845353798762[65] = 0;
   out_7120784845353798762[66] = 0;
   out_7120784845353798762[67] = 0;
   out_7120784845353798762[68] = 0;
   out_7120784845353798762[69] = 0;
   out_7120784845353798762[70] = 1;
   out_7120784845353798762[71] = 0;
   out_7120784845353798762[72] = 0;
   out_7120784845353798762[73] = 0;
   out_7120784845353798762[74] = 0;
   out_7120784845353798762[75] = 0;
   out_7120784845353798762[76] = 0;
   out_7120784845353798762[77] = 0;
   out_7120784845353798762[78] = 0;
   out_7120784845353798762[79] = 0;
   out_7120784845353798762[80] = 1;
}
void h_25(double *state, double *unused, double *out_6496016192657216273) {
   out_6496016192657216273[0] = state[6];
}
void H_25(double *state, double *unused, double *out_9092444390762367969) {
   out_9092444390762367969[0] = 0;
   out_9092444390762367969[1] = 0;
   out_9092444390762367969[2] = 0;
   out_9092444390762367969[3] = 0;
   out_9092444390762367969[4] = 0;
   out_9092444390762367969[5] = 0;
   out_9092444390762367969[6] = 1;
   out_9092444390762367969[7] = 0;
   out_9092444390762367969[8] = 0;
}
void h_24(double *state, double *unused, double *out_35701426115870994) {
   out_35701426115870994[0] = state[4];
   out_35701426115870994[1] = state[5];
}
void H_24(double *state, double *unused, double *out_2438238932654182212) {
   out_2438238932654182212[0] = 0;
   out_2438238932654182212[1] = 0;
   out_2438238932654182212[2] = 0;
   out_2438238932654182212[3] = 0;
   out_2438238932654182212[4] = 1;
   out_2438238932654182212[5] = 0;
   out_2438238932654182212[6] = 0;
   out_2438238932654182212[7] = 0;
   out_2438238932654182212[8] = 0;
   out_2438238932654182212[9] = 0;
   out_2438238932654182212[10] = 0;
   out_2438238932654182212[11] = 0;
   out_2438238932654182212[12] = 0;
   out_2438238932654182212[13] = 0;
   out_2438238932654182212[14] = 1;
   out_2438238932654182212[15] = 0;
   out_2438238932654182212[16] = 0;
   out_2438238932654182212[17] = 0;
}
void h_30(double *state, double *unused, double *out_8313278352798312993) {
   out_8313278352798312993[0] = state[4];
}
void H_30(double *state, double *unused, double *out_4826603352819575449) {
   out_4826603352819575449[0] = 0;
   out_4826603352819575449[1] = 0;
   out_4826603352819575449[2] = 0;
   out_4826603352819575449[3] = 0;
   out_4826603352819575449[4] = 1;
   out_4826603352819575449[5] = 0;
   out_4826603352819575449[6] = 0;
   out_4826603352819575449[7] = 0;
   out_4826603352819575449[8] = 0;
}
void h_26(double *state, double *unused, double *out_5276492301353980308) {
   out_5276492301353980308[0] = state[7];
}
void H_26(double *state, double *unused, double *out_5612796364073127423) {
   out_5612796364073127423[0] = 0;
   out_5612796364073127423[1] = 0;
   out_5612796364073127423[2] = 0;
   out_5612796364073127423[3] = 0;
   out_5612796364073127423[4] = 0;
   out_5612796364073127423[5] = 0;
   out_5612796364073127423[6] = 0;
   out_5612796364073127423[7] = 1;
   out_5612796364073127423[8] = 0;
}
void h_27(double *state, double *unused, double *out_995683140913993689) {
   out_995683140913993689[0] = state[3];
}
void H_27(double *state, double *unused, double *out_7050197424003518666) {
   out_7050197424003518666[0] = 0;
   out_7050197424003518666[1] = 0;
   out_7050197424003518666[2] = 0;
   out_7050197424003518666[3] = 1;
   out_7050197424003518666[4] = 0;
   out_7050197424003518666[5] = 0;
   out_7050197424003518666[6] = 0;
   out_7050197424003518666[7] = 0;
   out_7050197424003518666[8] = 0;
}
void h_29(double *state, double *unused, double *out_3087371136962988046) {
   out_3087371136962988046[0] = state[1];
}
void H_29(double *state, double *unused, double *out_5336834697133967633) {
   out_5336834697133967633[0] = 0;
   out_5336834697133967633[1] = 1;
   out_5336834697133967633[2] = 0;
   out_5336834697133967633[3] = 0;
   out_5336834697133967633[4] = 0;
   out_5336834697133967633[5] = 0;
   out_5336834697133967633[6] = 0;
   out_5336834697133967633[7] = 0;
   out_5336834697133967633[8] = 0;
}
void h_28(double *state, double *unused, double *out_4032469192358326374) {
   out_4032469192358326374[0] = state[0];
}
void H_28(double *state, double *unused, double *out_7300464968699293884) {
   out_7300464968699293884[0] = 1;
   out_7300464968699293884[1] = 0;
   out_7300464968699293884[2] = 0;
   out_7300464968699293884[3] = 0;
   out_7300464968699293884[4] = 0;
   out_7300464968699293884[5] = 0;
   out_7300464968699293884[6] = 0;
   out_7300464968699293884[7] = 0;
   out_7300464968699293884[8] = 0;
}
void h_31(double *state, double *unused, double *out_3927058410960551907) {
   out_3927058410960551907[0] = state[8];
}
void H_31(double *state, double *unused, double *out_4986588261839775947) {
   out_4986588261839775947[0] = 0;
   out_4986588261839775947[1] = 0;
   out_4986588261839775947[2] = 0;
   out_4986588261839775947[3] = 0;
   out_4986588261839775947[4] = 0;
   out_4986588261839775947[5] = 0;
   out_4986588261839775947[6] = 0;
   out_4986588261839775947[7] = 0;
   out_4986588261839775947[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_4888013682468311803) {
  err_fun(nom_x, delta_x, out_4888013682468311803);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_6454218169865570125) {
  inv_err_fun(nom_x, true_x, out_6454218169865570125);
}
void car_H_mod_fun(double *state, double *out_100743835149869268) {
  H_mod_fun(state, out_100743835149869268);
}
void car_f_fun(double *state, double dt, double *out_9002003084228691107) {
  f_fun(state,  dt, out_9002003084228691107);
}
void car_F_fun(double *state, double dt, double *out_7120784845353798762) {
  F_fun(state,  dt, out_7120784845353798762);
}
void car_h_25(double *state, double *unused, double *out_6496016192657216273) {
  h_25(state, unused, out_6496016192657216273);
}
void car_H_25(double *state, double *unused, double *out_9092444390762367969) {
  H_25(state, unused, out_9092444390762367969);
}
void car_h_24(double *state, double *unused, double *out_35701426115870994) {
  h_24(state, unused, out_35701426115870994);
}
void car_H_24(double *state, double *unused, double *out_2438238932654182212) {
  H_24(state, unused, out_2438238932654182212);
}
void car_h_30(double *state, double *unused, double *out_8313278352798312993) {
  h_30(state, unused, out_8313278352798312993);
}
void car_H_30(double *state, double *unused, double *out_4826603352819575449) {
  H_30(state, unused, out_4826603352819575449);
}
void car_h_26(double *state, double *unused, double *out_5276492301353980308) {
  h_26(state, unused, out_5276492301353980308);
}
void car_H_26(double *state, double *unused, double *out_5612796364073127423) {
  H_26(state, unused, out_5612796364073127423);
}
void car_h_27(double *state, double *unused, double *out_995683140913993689) {
  h_27(state, unused, out_995683140913993689);
}
void car_H_27(double *state, double *unused, double *out_7050197424003518666) {
  H_27(state, unused, out_7050197424003518666);
}
void car_h_29(double *state, double *unused, double *out_3087371136962988046) {
  h_29(state, unused, out_3087371136962988046);
}
void car_H_29(double *state, double *unused, double *out_5336834697133967633) {
  H_29(state, unused, out_5336834697133967633);
}
void car_h_28(double *state, double *unused, double *out_4032469192358326374) {
  h_28(state, unused, out_4032469192358326374);
}
void car_H_28(double *state, double *unused, double *out_7300464968699293884) {
  H_28(state, unused, out_7300464968699293884);
}
void car_h_31(double *state, double *unused, double *out_3927058410960551907) {
  h_31(state, unused, out_3927058410960551907);
}
void car_H_31(double *state, double *unused, double *out_4986588261839775947) {
  H_31(state, unused, out_4986588261839775947);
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
