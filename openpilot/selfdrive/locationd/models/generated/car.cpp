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
void err_fun(double *nom_x, double *delta_x, double *out_37626892765717012) {
   out_37626892765717012[0] = delta_x[0] + nom_x[0];
   out_37626892765717012[1] = delta_x[1] + nom_x[1];
   out_37626892765717012[2] = delta_x[2] + nom_x[2];
   out_37626892765717012[3] = delta_x[3] + nom_x[3];
   out_37626892765717012[4] = delta_x[4] + nom_x[4];
   out_37626892765717012[5] = delta_x[5] + nom_x[5];
   out_37626892765717012[6] = delta_x[6] + nom_x[6];
   out_37626892765717012[7] = delta_x[7] + nom_x[7];
   out_37626892765717012[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_8731799300991942021) {
   out_8731799300991942021[0] = -nom_x[0] + true_x[0];
   out_8731799300991942021[1] = -nom_x[1] + true_x[1];
   out_8731799300991942021[2] = -nom_x[2] + true_x[2];
   out_8731799300991942021[3] = -nom_x[3] + true_x[3];
   out_8731799300991942021[4] = -nom_x[4] + true_x[4];
   out_8731799300991942021[5] = -nom_x[5] + true_x[5];
   out_8731799300991942021[6] = -nom_x[6] + true_x[6];
   out_8731799300991942021[7] = -nom_x[7] + true_x[7];
   out_8731799300991942021[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_8474015251289278257) {
   out_8474015251289278257[0] = 1.0;
   out_8474015251289278257[1] = 0.0;
   out_8474015251289278257[2] = 0.0;
   out_8474015251289278257[3] = 0.0;
   out_8474015251289278257[4] = 0.0;
   out_8474015251289278257[5] = 0.0;
   out_8474015251289278257[6] = 0.0;
   out_8474015251289278257[7] = 0.0;
   out_8474015251289278257[8] = 0.0;
   out_8474015251289278257[9] = 0.0;
   out_8474015251289278257[10] = 1.0;
   out_8474015251289278257[11] = 0.0;
   out_8474015251289278257[12] = 0.0;
   out_8474015251289278257[13] = 0.0;
   out_8474015251289278257[14] = 0.0;
   out_8474015251289278257[15] = 0.0;
   out_8474015251289278257[16] = 0.0;
   out_8474015251289278257[17] = 0.0;
   out_8474015251289278257[18] = 0.0;
   out_8474015251289278257[19] = 0.0;
   out_8474015251289278257[20] = 1.0;
   out_8474015251289278257[21] = 0.0;
   out_8474015251289278257[22] = 0.0;
   out_8474015251289278257[23] = 0.0;
   out_8474015251289278257[24] = 0.0;
   out_8474015251289278257[25] = 0.0;
   out_8474015251289278257[26] = 0.0;
   out_8474015251289278257[27] = 0.0;
   out_8474015251289278257[28] = 0.0;
   out_8474015251289278257[29] = 0.0;
   out_8474015251289278257[30] = 1.0;
   out_8474015251289278257[31] = 0.0;
   out_8474015251289278257[32] = 0.0;
   out_8474015251289278257[33] = 0.0;
   out_8474015251289278257[34] = 0.0;
   out_8474015251289278257[35] = 0.0;
   out_8474015251289278257[36] = 0.0;
   out_8474015251289278257[37] = 0.0;
   out_8474015251289278257[38] = 0.0;
   out_8474015251289278257[39] = 0.0;
   out_8474015251289278257[40] = 1.0;
   out_8474015251289278257[41] = 0.0;
   out_8474015251289278257[42] = 0.0;
   out_8474015251289278257[43] = 0.0;
   out_8474015251289278257[44] = 0.0;
   out_8474015251289278257[45] = 0.0;
   out_8474015251289278257[46] = 0.0;
   out_8474015251289278257[47] = 0.0;
   out_8474015251289278257[48] = 0.0;
   out_8474015251289278257[49] = 0.0;
   out_8474015251289278257[50] = 1.0;
   out_8474015251289278257[51] = 0.0;
   out_8474015251289278257[52] = 0.0;
   out_8474015251289278257[53] = 0.0;
   out_8474015251289278257[54] = 0.0;
   out_8474015251289278257[55] = 0.0;
   out_8474015251289278257[56] = 0.0;
   out_8474015251289278257[57] = 0.0;
   out_8474015251289278257[58] = 0.0;
   out_8474015251289278257[59] = 0.0;
   out_8474015251289278257[60] = 1.0;
   out_8474015251289278257[61] = 0.0;
   out_8474015251289278257[62] = 0.0;
   out_8474015251289278257[63] = 0.0;
   out_8474015251289278257[64] = 0.0;
   out_8474015251289278257[65] = 0.0;
   out_8474015251289278257[66] = 0.0;
   out_8474015251289278257[67] = 0.0;
   out_8474015251289278257[68] = 0.0;
   out_8474015251289278257[69] = 0.0;
   out_8474015251289278257[70] = 1.0;
   out_8474015251289278257[71] = 0.0;
   out_8474015251289278257[72] = 0.0;
   out_8474015251289278257[73] = 0.0;
   out_8474015251289278257[74] = 0.0;
   out_8474015251289278257[75] = 0.0;
   out_8474015251289278257[76] = 0.0;
   out_8474015251289278257[77] = 0.0;
   out_8474015251289278257[78] = 0.0;
   out_8474015251289278257[79] = 0.0;
   out_8474015251289278257[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_8518315555601912187) {
   out_8518315555601912187[0] = state[0];
   out_8518315555601912187[1] = state[1];
   out_8518315555601912187[2] = state[2];
   out_8518315555601912187[3] = state[3];
   out_8518315555601912187[4] = state[4];
   out_8518315555601912187[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_8518315555601912187[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_8518315555601912187[7] = state[7];
   out_8518315555601912187[8] = state[8];
}
void F_fun(double *state, double dt, double *out_2046563181614418306) {
   out_2046563181614418306[0] = 1;
   out_2046563181614418306[1] = 0;
   out_2046563181614418306[2] = 0;
   out_2046563181614418306[3] = 0;
   out_2046563181614418306[4] = 0;
   out_2046563181614418306[5] = 0;
   out_2046563181614418306[6] = 0;
   out_2046563181614418306[7] = 0;
   out_2046563181614418306[8] = 0;
   out_2046563181614418306[9] = 0;
   out_2046563181614418306[10] = 1;
   out_2046563181614418306[11] = 0;
   out_2046563181614418306[12] = 0;
   out_2046563181614418306[13] = 0;
   out_2046563181614418306[14] = 0;
   out_2046563181614418306[15] = 0;
   out_2046563181614418306[16] = 0;
   out_2046563181614418306[17] = 0;
   out_2046563181614418306[18] = 0;
   out_2046563181614418306[19] = 0;
   out_2046563181614418306[20] = 1;
   out_2046563181614418306[21] = 0;
   out_2046563181614418306[22] = 0;
   out_2046563181614418306[23] = 0;
   out_2046563181614418306[24] = 0;
   out_2046563181614418306[25] = 0;
   out_2046563181614418306[26] = 0;
   out_2046563181614418306[27] = 0;
   out_2046563181614418306[28] = 0;
   out_2046563181614418306[29] = 0;
   out_2046563181614418306[30] = 1;
   out_2046563181614418306[31] = 0;
   out_2046563181614418306[32] = 0;
   out_2046563181614418306[33] = 0;
   out_2046563181614418306[34] = 0;
   out_2046563181614418306[35] = 0;
   out_2046563181614418306[36] = 0;
   out_2046563181614418306[37] = 0;
   out_2046563181614418306[38] = 0;
   out_2046563181614418306[39] = 0;
   out_2046563181614418306[40] = 1;
   out_2046563181614418306[41] = 0;
   out_2046563181614418306[42] = 0;
   out_2046563181614418306[43] = 0;
   out_2046563181614418306[44] = 0;
   out_2046563181614418306[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_2046563181614418306[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_2046563181614418306[47] = -dt*stiffness_front*state[0]/state[1];
   out_2046563181614418306[48] = -dt*stiffness_front*state[0]/state[1];
   out_2046563181614418306[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_2046563181614418306[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_2046563181614418306[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_2046563181614418306[52] = dt*stiffness_front*state[0]/state[1];
   out_2046563181614418306[53] = -9.8100000000000005*dt;
   out_2046563181614418306[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_2046563181614418306[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_2046563181614418306[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_2046563181614418306[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_2046563181614418306[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_2046563181614418306[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_2046563181614418306[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_2046563181614418306[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_2046563181614418306[62] = 0;
   out_2046563181614418306[63] = 0;
   out_2046563181614418306[64] = 0;
   out_2046563181614418306[65] = 0;
   out_2046563181614418306[66] = 0;
   out_2046563181614418306[67] = 0;
   out_2046563181614418306[68] = 0;
   out_2046563181614418306[69] = 0;
   out_2046563181614418306[70] = 1;
   out_2046563181614418306[71] = 0;
   out_2046563181614418306[72] = 0;
   out_2046563181614418306[73] = 0;
   out_2046563181614418306[74] = 0;
   out_2046563181614418306[75] = 0;
   out_2046563181614418306[76] = 0;
   out_2046563181614418306[77] = 0;
   out_2046563181614418306[78] = 0;
   out_2046563181614418306[79] = 0;
   out_2046563181614418306[80] = 1;
}
void h_25(double *state, double *unused, double *out_4777687863259560458) {
   out_4777687863259560458[0] = state[6];
}
void H_25(double *state, double *unused, double *out_552677218315418452) {
   out_552677218315418452[0] = 0;
   out_552677218315418452[1] = 0;
   out_552677218315418452[2] = 0;
   out_552677218315418452[3] = 0;
   out_552677218315418452[4] = 0;
   out_552677218315418452[5] = 0;
   out_552677218315418452[6] = 1;
   out_552677218315418452[7] = 0;
   out_552677218315418452[8] = 0;
}
void h_24(double *state, double *unused, double *out_450467393204632125) {
   out_450467393204632125[0] = state[4];
   out_450467393204632125[1] = state[5];
}
void H_24(double *state, double *unused, double *out_3005248380486904684) {
   out_3005248380486904684[0] = 0;
   out_3005248380486904684[1] = 0;
   out_3005248380486904684[2] = 0;
   out_3005248380486904684[3] = 0;
   out_3005248380486904684[4] = 1;
   out_3005248380486904684[5] = 0;
   out_3005248380486904684[6] = 0;
   out_3005248380486904684[7] = 0;
   out_3005248380486904684[8] = 0;
   out_3005248380486904684[9] = 0;
   out_3005248380486904684[10] = 0;
   out_3005248380486904684[11] = 0;
   out_3005248380486904684[12] = 0;
   out_3005248380486904684[13] = 0;
   out_3005248380486904684[14] = 1;
   out_3005248380486904684[15] = 0;
   out_3005248380486904684[16] = 0;
   out_3005248380486904684[17] = 0;
}
void h_30(double *state, double *unused, double *out_4502493800975054569) {
   out_4502493800975054569[0] = state[4];
}
void H_30(double *state, double *unused, double *out_1965655740191830175) {
   out_1965655740191830175[0] = 0;
   out_1965655740191830175[1] = 0;
   out_1965655740191830175[2] = 0;
   out_1965655740191830175[3] = 0;
   out_1965655740191830175[4] = 1;
   out_1965655740191830175[5] = 0;
   out_1965655740191830175[6] = 0;
   out_1965655740191830175[7] = 0;
   out_1965655740191830175[8] = 0;
}
void h_26(double *state, double *unused, double *out_1896547716438794577) {
   out_1896547716438794577[0] = state[7];
}
void H_26(double *state, double *unused, double *out_4294180537189474676) {
   out_4294180537189474676[0] = 0;
   out_4294180537189474676[1] = 0;
   out_4294180537189474676[2] = 0;
   out_4294180537189474676[3] = 0;
   out_4294180537189474676[4] = 0;
   out_4294180537189474676[5] = 0;
   out_4294180537189474676[6] = 0;
   out_4294180537189474676[7] = 1;
   out_4294180537189474676[8] = 0;
}
void h_27(double *state, double *unused, double *out_223985404401285187) {
   out_223985404401285187[0] = state[3];
}
void H_27(double *state, double *unused, double *out_7255136860243451561) {
   out_7255136860243451561[0] = 0;
   out_7255136860243451561[1] = 0;
   out_7255136860243451561[2] = 0;
   out_7255136860243451561[3] = 1;
   out_7255136860243451561[4] = 0;
   out_7255136860243451561[5] = 0;
   out_7255136860243451561[6] = 0;
   out_7255136860243451561[7] = 0;
   out_7255136860243451561[8] = 0;
}
void h_29(double *state, double *unused, double *out_7539279852419387254) {
   out_7539279852419387254[0] = state[1];
}
void H_29(double *state, double *unused, double *out_4570142204128634466) {
   out_4570142204128634466[0] = 0;
   out_4570142204128634466[1] = 1;
   out_4570142204128634466[2] = 0;
   out_4570142204128634466[3] = 0;
   out_4570142204128634466[4] = 0;
   out_4570142204128634466[5] = 0;
   out_4570142204128634466[6] = 0;
   out_4570142204128634466[7] = 0;
   out_4570142204128634466[8] = 0;
}
void h_28(double *state, double *unused, double *out_719524448500377248) {
   out_719524448500377248[0] = state[0];
}
void H_28(double *state, double *unused, double *out_2606511932563308215) {
   out_2606511932563308215[0] = 1;
   out_2606511932563308215[1] = 0;
   out_2606511932563308215[2] = 0;
   out_2606511932563308215[3] = 0;
   out_2606511932563308215[4] = 0;
   out_2606511932563308215[5] = 0;
   out_2606511932563308215[6] = 0;
   out_2606511932563308215[7] = 0;
   out_2606511932563308215[8] = 0;
}
void h_31(double *state, double *unused, double *out_8415137391513582808) {
   out_8415137391513582808[0] = state[8];
}
void H_31(double *state, double *unused, double *out_4920388639422826152) {
   out_4920388639422826152[0] = 0;
   out_4920388639422826152[1] = 0;
   out_4920388639422826152[2] = 0;
   out_4920388639422826152[3] = 0;
   out_4920388639422826152[4] = 0;
   out_4920388639422826152[5] = 0;
   out_4920388639422826152[6] = 0;
   out_4920388639422826152[7] = 0;
   out_4920388639422826152[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_37626892765717012) {
  err_fun(nom_x, delta_x, out_37626892765717012);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_8731799300991942021) {
  inv_err_fun(nom_x, true_x, out_8731799300991942021);
}
void car_H_mod_fun(double *state, double *out_8474015251289278257) {
  H_mod_fun(state, out_8474015251289278257);
}
void car_f_fun(double *state, double dt, double *out_8518315555601912187) {
  f_fun(state,  dt, out_8518315555601912187);
}
void car_F_fun(double *state, double dt, double *out_2046563181614418306) {
  F_fun(state,  dt, out_2046563181614418306);
}
void car_h_25(double *state, double *unused, double *out_4777687863259560458) {
  h_25(state, unused, out_4777687863259560458);
}
void car_H_25(double *state, double *unused, double *out_552677218315418452) {
  H_25(state, unused, out_552677218315418452);
}
void car_h_24(double *state, double *unused, double *out_450467393204632125) {
  h_24(state, unused, out_450467393204632125);
}
void car_H_24(double *state, double *unused, double *out_3005248380486904684) {
  H_24(state, unused, out_3005248380486904684);
}
void car_h_30(double *state, double *unused, double *out_4502493800975054569) {
  h_30(state, unused, out_4502493800975054569);
}
void car_H_30(double *state, double *unused, double *out_1965655740191830175) {
  H_30(state, unused, out_1965655740191830175);
}
void car_h_26(double *state, double *unused, double *out_1896547716438794577) {
  h_26(state, unused, out_1896547716438794577);
}
void car_H_26(double *state, double *unused, double *out_4294180537189474676) {
  H_26(state, unused, out_4294180537189474676);
}
void car_h_27(double *state, double *unused, double *out_223985404401285187) {
  h_27(state, unused, out_223985404401285187);
}
void car_H_27(double *state, double *unused, double *out_7255136860243451561) {
  H_27(state, unused, out_7255136860243451561);
}
void car_h_29(double *state, double *unused, double *out_7539279852419387254) {
  h_29(state, unused, out_7539279852419387254);
}
void car_H_29(double *state, double *unused, double *out_4570142204128634466) {
  H_29(state, unused, out_4570142204128634466);
}
void car_h_28(double *state, double *unused, double *out_719524448500377248) {
  h_28(state, unused, out_719524448500377248);
}
void car_H_28(double *state, double *unused, double *out_2606511932563308215) {
  H_28(state, unused, out_2606511932563308215);
}
void car_h_31(double *state, double *unused, double *out_8415137391513582808) {
  h_31(state, unused, out_8415137391513582808);
}
void car_H_31(double *state, double *unused, double *out_4920388639422826152) {
  H_31(state, unused, out_4920388639422826152);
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
