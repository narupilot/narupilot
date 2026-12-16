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
void err_fun(double *nom_x, double *delta_x, double *out_873865951364236480) {
   out_873865951364236480[0] = delta_x[0] + nom_x[0];
   out_873865951364236480[1] = delta_x[1] + nom_x[1];
   out_873865951364236480[2] = delta_x[2] + nom_x[2];
   out_873865951364236480[3] = delta_x[3] + nom_x[3];
   out_873865951364236480[4] = delta_x[4] + nom_x[4];
   out_873865951364236480[5] = delta_x[5] + nom_x[5];
   out_873865951364236480[6] = delta_x[6] + nom_x[6];
   out_873865951364236480[7] = delta_x[7] + nom_x[7];
   out_873865951364236480[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_7396670725618495881) {
   out_7396670725618495881[0] = -nom_x[0] + true_x[0];
   out_7396670725618495881[1] = -nom_x[1] + true_x[1];
   out_7396670725618495881[2] = -nom_x[2] + true_x[2];
   out_7396670725618495881[3] = -nom_x[3] + true_x[3];
   out_7396670725618495881[4] = -nom_x[4] + true_x[4];
   out_7396670725618495881[5] = -nom_x[5] + true_x[5];
   out_7396670725618495881[6] = -nom_x[6] + true_x[6];
   out_7396670725618495881[7] = -nom_x[7] + true_x[7];
   out_7396670725618495881[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_8084292320994085648) {
   out_8084292320994085648[0] = 1.0;
   out_8084292320994085648[1] = 0.0;
   out_8084292320994085648[2] = 0.0;
   out_8084292320994085648[3] = 0.0;
   out_8084292320994085648[4] = 0.0;
   out_8084292320994085648[5] = 0.0;
   out_8084292320994085648[6] = 0.0;
   out_8084292320994085648[7] = 0.0;
   out_8084292320994085648[8] = 0.0;
   out_8084292320994085648[9] = 0.0;
   out_8084292320994085648[10] = 1.0;
   out_8084292320994085648[11] = 0.0;
   out_8084292320994085648[12] = 0.0;
   out_8084292320994085648[13] = 0.0;
   out_8084292320994085648[14] = 0.0;
   out_8084292320994085648[15] = 0.0;
   out_8084292320994085648[16] = 0.0;
   out_8084292320994085648[17] = 0.0;
   out_8084292320994085648[18] = 0.0;
   out_8084292320994085648[19] = 0.0;
   out_8084292320994085648[20] = 1.0;
   out_8084292320994085648[21] = 0.0;
   out_8084292320994085648[22] = 0.0;
   out_8084292320994085648[23] = 0.0;
   out_8084292320994085648[24] = 0.0;
   out_8084292320994085648[25] = 0.0;
   out_8084292320994085648[26] = 0.0;
   out_8084292320994085648[27] = 0.0;
   out_8084292320994085648[28] = 0.0;
   out_8084292320994085648[29] = 0.0;
   out_8084292320994085648[30] = 1.0;
   out_8084292320994085648[31] = 0.0;
   out_8084292320994085648[32] = 0.0;
   out_8084292320994085648[33] = 0.0;
   out_8084292320994085648[34] = 0.0;
   out_8084292320994085648[35] = 0.0;
   out_8084292320994085648[36] = 0.0;
   out_8084292320994085648[37] = 0.0;
   out_8084292320994085648[38] = 0.0;
   out_8084292320994085648[39] = 0.0;
   out_8084292320994085648[40] = 1.0;
   out_8084292320994085648[41] = 0.0;
   out_8084292320994085648[42] = 0.0;
   out_8084292320994085648[43] = 0.0;
   out_8084292320994085648[44] = 0.0;
   out_8084292320994085648[45] = 0.0;
   out_8084292320994085648[46] = 0.0;
   out_8084292320994085648[47] = 0.0;
   out_8084292320994085648[48] = 0.0;
   out_8084292320994085648[49] = 0.0;
   out_8084292320994085648[50] = 1.0;
   out_8084292320994085648[51] = 0.0;
   out_8084292320994085648[52] = 0.0;
   out_8084292320994085648[53] = 0.0;
   out_8084292320994085648[54] = 0.0;
   out_8084292320994085648[55] = 0.0;
   out_8084292320994085648[56] = 0.0;
   out_8084292320994085648[57] = 0.0;
   out_8084292320994085648[58] = 0.0;
   out_8084292320994085648[59] = 0.0;
   out_8084292320994085648[60] = 1.0;
   out_8084292320994085648[61] = 0.0;
   out_8084292320994085648[62] = 0.0;
   out_8084292320994085648[63] = 0.0;
   out_8084292320994085648[64] = 0.0;
   out_8084292320994085648[65] = 0.0;
   out_8084292320994085648[66] = 0.0;
   out_8084292320994085648[67] = 0.0;
   out_8084292320994085648[68] = 0.0;
   out_8084292320994085648[69] = 0.0;
   out_8084292320994085648[70] = 1.0;
   out_8084292320994085648[71] = 0.0;
   out_8084292320994085648[72] = 0.0;
   out_8084292320994085648[73] = 0.0;
   out_8084292320994085648[74] = 0.0;
   out_8084292320994085648[75] = 0.0;
   out_8084292320994085648[76] = 0.0;
   out_8084292320994085648[77] = 0.0;
   out_8084292320994085648[78] = 0.0;
   out_8084292320994085648[79] = 0.0;
   out_8084292320994085648[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_3345636138739485666) {
   out_3345636138739485666[0] = state[0];
   out_3345636138739485666[1] = state[1];
   out_3345636138739485666[2] = state[2];
   out_3345636138739485666[3] = state[3];
   out_3345636138739485666[4] = state[4];
   out_3345636138739485666[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_3345636138739485666[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_3345636138739485666[7] = state[7];
   out_3345636138739485666[8] = state[8];
}
void F_fun(double *state, double dt, double *out_5300612024212585440) {
   out_5300612024212585440[0] = 1;
   out_5300612024212585440[1] = 0;
   out_5300612024212585440[2] = 0;
   out_5300612024212585440[3] = 0;
   out_5300612024212585440[4] = 0;
   out_5300612024212585440[5] = 0;
   out_5300612024212585440[6] = 0;
   out_5300612024212585440[7] = 0;
   out_5300612024212585440[8] = 0;
   out_5300612024212585440[9] = 0;
   out_5300612024212585440[10] = 1;
   out_5300612024212585440[11] = 0;
   out_5300612024212585440[12] = 0;
   out_5300612024212585440[13] = 0;
   out_5300612024212585440[14] = 0;
   out_5300612024212585440[15] = 0;
   out_5300612024212585440[16] = 0;
   out_5300612024212585440[17] = 0;
   out_5300612024212585440[18] = 0;
   out_5300612024212585440[19] = 0;
   out_5300612024212585440[20] = 1;
   out_5300612024212585440[21] = 0;
   out_5300612024212585440[22] = 0;
   out_5300612024212585440[23] = 0;
   out_5300612024212585440[24] = 0;
   out_5300612024212585440[25] = 0;
   out_5300612024212585440[26] = 0;
   out_5300612024212585440[27] = 0;
   out_5300612024212585440[28] = 0;
   out_5300612024212585440[29] = 0;
   out_5300612024212585440[30] = 1;
   out_5300612024212585440[31] = 0;
   out_5300612024212585440[32] = 0;
   out_5300612024212585440[33] = 0;
   out_5300612024212585440[34] = 0;
   out_5300612024212585440[35] = 0;
   out_5300612024212585440[36] = 0;
   out_5300612024212585440[37] = 0;
   out_5300612024212585440[38] = 0;
   out_5300612024212585440[39] = 0;
   out_5300612024212585440[40] = 1;
   out_5300612024212585440[41] = 0;
   out_5300612024212585440[42] = 0;
   out_5300612024212585440[43] = 0;
   out_5300612024212585440[44] = 0;
   out_5300612024212585440[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_5300612024212585440[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_5300612024212585440[47] = -dt*stiffness_front*state[0]/state[1];
   out_5300612024212585440[48] = -dt*stiffness_front*state[0]/state[1];
   out_5300612024212585440[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_5300612024212585440[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_5300612024212585440[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_5300612024212585440[52] = dt*stiffness_front*state[0]/state[1];
   out_5300612024212585440[53] = -9.8100000000000005*dt;
   out_5300612024212585440[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_5300612024212585440[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_5300612024212585440[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_5300612024212585440[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_5300612024212585440[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_5300612024212585440[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_5300612024212585440[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_5300612024212585440[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_5300612024212585440[62] = 0;
   out_5300612024212585440[63] = 0;
   out_5300612024212585440[64] = 0;
   out_5300612024212585440[65] = 0;
   out_5300612024212585440[66] = 0;
   out_5300612024212585440[67] = 0;
   out_5300612024212585440[68] = 0;
   out_5300612024212585440[69] = 0;
   out_5300612024212585440[70] = 1;
   out_5300612024212585440[71] = 0;
   out_5300612024212585440[72] = 0;
   out_5300612024212585440[73] = 0;
   out_5300612024212585440[74] = 0;
   out_5300612024212585440[75] = 0;
   out_5300612024212585440[76] = 0;
   out_5300612024212585440[77] = 0;
   out_5300612024212585440[78] = 0;
   out_5300612024212585440[79] = 0;
   out_5300612024212585440[80] = 1;
}
void h_25(double *state, double *unused, double *out_2274000096154205241) {
   out_2274000096154205241[0] = state[6];
}
void H_25(double *state, double *unused, double *out_3180600495809420808) {
   out_3180600495809420808[0] = 0;
   out_3180600495809420808[1] = 0;
   out_3180600495809420808[2] = 0;
   out_3180600495809420808[3] = 0;
   out_3180600495809420808[4] = 0;
   out_3180600495809420808[5] = 0;
   out_3180600495809420808[6] = 1;
   out_3180600495809420808[7] = 0;
   out_3180600495809420808[8] = 0;
}
void h_24(double *state, double *unused, double *out_2139801647761800854) {
   out_2139801647761800854[0] = state[4];
   out_2139801647761800854[1] = state[5];
}
void H_24(double *state, double *unused, double *out_7823468984911414488) {
   out_7823468984911414488[0] = 0;
   out_7823468984911414488[1] = 0;
   out_7823468984911414488[2] = 0;
   out_7823468984911414488[3] = 0;
   out_7823468984911414488[4] = 1;
   out_7823468984911414488[5] = 0;
   out_7823468984911414488[6] = 0;
   out_7823468984911414488[7] = 0;
   out_7823468984911414488[8] = 0;
   out_7823468984911414488[9] = 0;
   out_7823468984911414488[10] = 0;
   out_7823468984911414488[11] = 0;
   out_7823468984911414488[12] = 0;
   out_7823468984911414488[13] = 0;
   out_7823468984911414488[14] = 1;
   out_7823468984911414488[15] = 0;
   out_7823468984911414488[16] = 0;
   out_7823468984911414488[17] = 0;
}
void h_30(double *state, double *unused, double *out_2352714220108029572) {
   out_2352714220108029572[0] = state[4];
}
void H_30(double *state, double *unused, double *out_7708296825937029006) {
   out_7708296825937029006[0] = 0;
   out_7708296825937029006[1] = 0;
   out_7708296825937029006[2] = 0;
   out_7708296825937029006[3] = 0;
   out_7708296825937029006[4] = 1;
   out_7708296825937029006[5] = 0;
   out_7708296825937029006[6] = 0;
   out_7708296825937029006[7] = 0;
   out_7708296825937029006[8] = 0;
}
void h_26(double *state, double *unused, double *out_6856547679803565919) {
   out_6856547679803565919[0] = state[7];
}
void H_26(double *state, double *unused, double *out_6922103814683477032) {
   out_6922103814683477032[0] = 0;
   out_6922103814683477032[1] = 0;
   out_6922103814683477032[2] = 0;
   out_6922103814683477032[3] = 0;
   out_6922103814683477032[4] = 0;
   out_6922103814683477032[5] = 0;
   out_6922103814683477032[6] = 0;
   out_6922103814683477032[7] = 1;
   out_6922103814683477032[8] = 0;
}
void h_27(double *state, double *unused, double *out_3368729774926751594) {
   out_3368729774926751594[0] = state[3];
}
void H_27(double *state, double *unused, double *out_8563683935972097699) {
   out_8563683935972097699[0] = 0;
   out_8563683935972097699[1] = 0;
   out_8563683935972097699[2] = 0;
   out_8563683935972097699[3] = 1;
   out_8563683935972097699[4] = 0;
   out_8563683935972097699[5] = 0;
   out_8563683935972097699[6] = 0;
   out_8563683935972097699[7] = 0;
   out_8563683935972097699[8] = 0;
}
void h_29(double *state, double *unused, double *out_7196741648028750837) {
   out_7196741648028750837[0] = state[1];
}
void H_29(double *state, double *unused, double *out_7198065481622636822) {
   out_7198065481622636822[0] = 0;
   out_7198065481622636822[1] = 1;
   out_7198065481622636822[2] = 0;
   out_7198065481622636822[3] = 0;
   out_7198065481622636822[4] = 0;
   out_7198065481622636822[5] = 0;
   out_7198065481622636822[6] = 0;
   out_7198065481622636822[7] = 0;
   out_7198065481622636822[8] = 0;
}
void h_28(double *state, double *unused, double *out_8370403042587597239) {
   out_8370403042587597239[0] = state[0];
}
void H_28(double *state, double *unused, double *out_5234435210057310571) {
   out_5234435210057310571[0] = 1;
   out_5234435210057310571[1] = 0;
   out_5234435210057310571[2] = 0;
   out_5234435210057310571[3] = 0;
   out_5234435210057310571[4] = 0;
   out_5234435210057310571[5] = 0;
   out_5234435210057310571[6] = 0;
   out_5234435210057310571[7] = 0;
   out_5234435210057310571[8] = 0;
}
void h_31(double *state, double *unused, double *out_4890905782783379070) {
   out_4890905782783379070[0] = state[8];
}
void H_31(double *state, double *unused, double *out_7548311916916828508) {
   out_7548311916916828508[0] = 0;
   out_7548311916916828508[1] = 0;
   out_7548311916916828508[2] = 0;
   out_7548311916916828508[3] = 0;
   out_7548311916916828508[4] = 0;
   out_7548311916916828508[5] = 0;
   out_7548311916916828508[6] = 0;
   out_7548311916916828508[7] = 0;
   out_7548311916916828508[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_873865951364236480) {
  err_fun(nom_x, delta_x, out_873865951364236480);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_7396670725618495881) {
  inv_err_fun(nom_x, true_x, out_7396670725618495881);
}
void car_H_mod_fun(double *state, double *out_8084292320994085648) {
  H_mod_fun(state, out_8084292320994085648);
}
void car_f_fun(double *state, double dt, double *out_3345636138739485666) {
  f_fun(state,  dt, out_3345636138739485666);
}
void car_F_fun(double *state, double dt, double *out_5300612024212585440) {
  F_fun(state,  dt, out_5300612024212585440);
}
void car_h_25(double *state, double *unused, double *out_2274000096154205241) {
  h_25(state, unused, out_2274000096154205241);
}
void car_H_25(double *state, double *unused, double *out_3180600495809420808) {
  H_25(state, unused, out_3180600495809420808);
}
void car_h_24(double *state, double *unused, double *out_2139801647761800854) {
  h_24(state, unused, out_2139801647761800854);
}
void car_H_24(double *state, double *unused, double *out_7823468984911414488) {
  H_24(state, unused, out_7823468984911414488);
}
void car_h_30(double *state, double *unused, double *out_2352714220108029572) {
  h_30(state, unused, out_2352714220108029572);
}
void car_H_30(double *state, double *unused, double *out_7708296825937029006) {
  H_30(state, unused, out_7708296825937029006);
}
void car_h_26(double *state, double *unused, double *out_6856547679803565919) {
  h_26(state, unused, out_6856547679803565919);
}
void car_H_26(double *state, double *unused, double *out_6922103814683477032) {
  H_26(state, unused, out_6922103814683477032);
}
void car_h_27(double *state, double *unused, double *out_3368729774926751594) {
  h_27(state, unused, out_3368729774926751594);
}
void car_H_27(double *state, double *unused, double *out_8563683935972097699) {
  H_27(state, unused, out_8563683935972097699);
}
void car_h_29(double *state, double *unused, double *out_7196741648028750837) {
  h_29(state, unused, out_7196741648028750837);
}
void car_H_29(double *state, double *unused, double *out_7198065481622636822) {
  H_29(state, unused, out_7198065481622636822);
}
void car_h_28(double *state, double *unused, double *out_8370403042587597239) {
  h_28(state, unused, out_8370403042587597239);
}
void car_H_28(double *state, double *unused, double *out_5234435210057310571) {
  H_28(state, unused, out_5234435210057310571);
}
void car_h_31(double *state, double *unused, double *out_4890905782783379070) {
  h_31(state, unused, out_4890905782783379070);
}
void car_H_31(double *state, double *unused, double *out_7548311916916828508) {
  H_31(state, unused, out_7548311916916828508);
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
