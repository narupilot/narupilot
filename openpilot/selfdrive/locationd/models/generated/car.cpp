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
void err_fun(double *nom_x, double *delta_x, double *out_3594975780453675664) {
   out_3594975780453675664[0] = delta_x[0] + nom_x[0];
   out_3594975780453675664[1] = delta_x[1] + nom_x[1];
   out_3594975780453675664[2] = delta_x[2] + nom_x[2];
   out_3594975780453675664[3] = delta_x[3] + nom_x[3];
   out_3594975780453675664[4] = delta_x[4] + nom_x[4];
   out_3594975780453675664[5] = delta_x[5] + nom_x[5];
   out_3594975780453675664[6] = delta_x[6] + nom_x[6];
   out_3594975780453675664[7] = delta_x[7] + nom_x[7];
   out_3594975780453675664[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_4524688877995815509) {
   out_4524688877995815509[0] = -nom_x[0] + true_x[0];
   out_4524688877995815509[1] = -nom_x[1] + true_x[1];
   out_4524688877995815509[2] = -nom_x[2] + true_x[2];
   out_4524688877995815509[3] = -nom_x[3] + true_x[3];
   out_4524688877995815509[4] = -nom_x[4] + true_x[4];
   out_4524688877995815509[5] = -nom_x[5] + true_x[5];
   out_4524688877995815509[6] = -nom_x[6] + true_x[6];
   out_4524688877995815509[7] = -nom_x[7] + true_x[7];
   out_4524688877995815509[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_3037247980644637471) {
   out_3037247980644637471[0] = 1.0;
   out_3037247980644637471[1] = 0.0;
   out_3037247980644637471[2] = 0.0;
   out_3037247980644637471[3] = 0.0;
   out_3037247980644637471[4] = 0.0;
   out_3037247980644637471[5] = 0.0;
   out_3037247980644637471[6] = 0.0;
   out_3037247980644637471[7] = 0.0;
   out_3037247980644637471[8] = 0.0;
   out_3037247980644637471[9] = 0.0;
   out_3037247980644637471[10] = 1.0;
   out_3037247980644637471[11] = 0.0;
   out_3037247980644637471[12] = 0.0;
   out_3037247980644637471[13] = 0.0;
   out_3037247980644637471[14] = 0.0;
   out_3037247980644637471[15] = 0.0;
   out_3037247980644637471[16] = 0.0;
   out_3037247980644637471[17] = 0.0;
   out_3037247980644637471[18] = 0.0;
   out_3037247980644637471[19] = 0.0;
   out_3037247980644637471[20] = 1.0;
   out_3037247980644637471[21] = 0.0;
   out_3037247980644637471[22] = 0.0;
   out_3037247980644637471[23] = 0.0;
   out_3037247980644637471[24] = 0.0;
   out_3037247980644637471[25] = 0.0;
   out_3037247980644637471[26] = 0.0;
   out_3037247980644637471[27] = 0.0;
   out_3037247980644637471[28] = 0.0;
   out_3037247980644637471[29] = 0.0;
   out_3037247980644637471[30] = 1.0;
   out_3037247980644637471[31] = 0.0;
   out_3037247980644637471[32] = 0.0;
   out_3037247980644637471[33] = 0.0;
   out_3037247980644637471[34] = 0.0;
   out_3037247980644637471[35] = 0.0;
   out_3037247980644637471[36] = 0.0;
   out_3037247980644637471[37] = 0.0;
   out_3037247980644637471[38] = 0.0;
   out_3037247980644637471[39] = 0.0;
   out_3037247980644637471[40] = 1.0;
   out_3037247980644637471[41] = 0.0;
   out_3037247980644637471[42] = 0.0;
   out_3037247980644637471[43] = 0.0;
   out_3037247980644637471[44] = 0.0;
   out_3037247980644637471[45] = 0.0;
   out_3037247980644637471[46] = 0.0;
   out_3037247980644637471[47] = 0.0;
   out_3037247980644637471[48] = 0.0;
   out_3037247980644637471[49] = 0.0;
   out_3037247980644637471[50] = 1.0;
   out_3037247980644637471[51] = 0.0;
   out_3037247980644637471[52] = 0.0;
   out_3037247980644637471[53] = 0.0;
   out_3037247980644637471[54] = 0.0;
   out_3037247980644637471[55] = 0.0;
   out_3037247980644637471[56] = 0.0;
   out_3037247980644637471[57] = 0.0;
   out_3037247980644637471[58] = 0.0;
   out_3037247980644637471[59] = 0.0;
   out_3037247980644637471[60] = 1.0;
   out_3037247980644637471[61] = 0.0;
   out_3037247980644637471[62] = 0.0;
   out_3037247980644637471[63] = 0.0;
   out_3037247980644637471[64] = 0.0;
   out_3037247980644637471[65] = 0.0;
   out_3037247980644637471[66] = 0.0;
   out_3037247980644637471[67] = 0.0;
   out_3037247980644637471[68] = 0.0;
   out_3037247980644637471[69] = 0.0;
   out_3037247980644637471[70] = 1.0;
   out_3037247980644637471[71] = 0.0;
   out_3037247980644637471[72] = 0.0;
   out_3037247980644637471[73] = 0.0;
   out_3037247980644637471[74] = 0.0;
   out_3037247980644637471[75] = 0.0;
   out_3037247980644637471[76] = 0.0;
   out_3037247980644637471[77] = 0.0;
   out_3037247980644637471[78] = 0.0;
   out_3037247980644637471[79] = 0.0;
   out_3037247980644637471[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_1323276279169332884) {
   out_1323276279169332884[0] = state[0];
   out_1323276279169332884[1] = state[1];
   out_1323276279169332884[2] = state[2];
   out_1323276279169332884[3] = state[3];
   out_1323276279169332884[4] = state[4];
   out_1323276279169332884[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_1323276279169332884[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_1323276279169332884[7] = state[7];
   out_1323276279169332884[8] = state[8];
}
void F_fun(double *state, double dt, double *out_934108353075012070) {
   out_934108353075012070[0] = 1;
   out_934108353075012070[1] = 0;
   out_934108353075012070[2] = 0;
   out_934108353075012070[3] = 0;
   out_934108353075012070[4] = 0;
   out_934108353075012070[5] = 0;
   out_934108353075012070[6] = 0;
   out_934108353075012070[7] = 0;
   out_934108353075012070[8] = 0;
   out_934108353075012070[9] = 0;
   out_934108353075012070[10] = 1;
   out_934108353075012070[11] = 0;
   out_934108353075012070[12] = 0;
   out_934108353075012070[13] = 0;
   out_934108353075012070[14] = 0;
   out_934108353075012070[15] = 0;
   out_934108353075012070[16] = 0;
   out_934108353075012070[17] = 0;
   out_934108353075012070[18] = 0;
   out_934108353075012070[19] = 0;
   out_934108353075012070[20] = 1;
   out_934108353075012070[21] = 0;
   out_934108353075012070[22] = 0;
   out_934108353075012070[23] = 0;
   out_934108353075012070[24] = 0;
   out_934108353075012070[25] = 0;
   out_934108353075012070[26] = 0;
   out_934108353075012070[27] = 0;
   out_934108353075012070[28] = 0;
   out_934108353075012070[29] = 0;
   out_934108353075012070[30] = 1;
   out_934108353075012070[31] = 0;
   out_934108353075012070[32] = 0;
   out_934108353075012070[33] = 0;
   out_934108353075012070[34] = 0;
   out_934108353075012070[35] = 0;
   out_934108353075012070[36] = 0;
   out_934108353075012070[37] = 0;
   out_934108353075012070[38] = 0;
   out_934108353075012070[39] = 0;
   out_934108353075012070[40] = 1;
   out_934108353075012070[41] = 0;
   out_934108353075012070[42] = 0;
   out_934108353075012070[43] = 0;
   out_934108353075012070[44] = 0;
   out_934108353075012070[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_934108353075012070[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_934108353075012070[47] = -dt*stiffness_front*state[0]/state[1];
   out_934108353075012070[48] = -dt*stiffness_front*state[0]/state[1];
   out_934108353075012070[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_934108353075012070[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_934108353075012070[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_934108353075012070[52] = dt*stiffness_front*state[0]/state[1];
   out_934108353075012070[53] = -9.8100000000000005*dt;
   out_934108353075012070[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_934108353075012070[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_934108353075012070[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_934108353075012070[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_934108353075012070[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_934108353075012070[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_934108353075012070[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_934108353075012070[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_934108353075012070[62] = 0;
   out_934108353075012070[63] = 0;
   out_934108353075012070[64] = 0;
   out_934108353075012070[65] = 0;
   out_934108353075012070[66] = 0;
   out_934108353075012070[67] = 0;
   out_934108353075012070[68] = 0;
   out_934108353075012070[69] = 0;
   out_934108353075012070[70] = 1;
   out_934108353075012070[71] = 0;
   out_934108353075012070[72] = 0;
   out_934108353075012070[73] = 0;
   out_934108353075012070[74] = 0;
   out_934108353075012070[75] = 0;
   out_934108353075012070[76] = 0;
   out_934108353075012070[77] = 0;
   out_934108353075012070[78] = 0;
   out_934108353075012070[79] = 0;
   out_934108353075012070[80] = 1;
}
void h_25(double *state, double *unused, double *out_7430164153475585795) {
   out_7430164153475585795[0] = state[6];
}
void H_25(double *state, double *unused, double *out_6560228630634129148) {
   out_6560228630634129148[0] = 0;
   out_6560228630634129148[1] = 0;
   out_6560228630634129148[2] = 0;
   out_6560228630634129148[3] = 0;
   out_6560228630634129148[4] = 0;
   out_6560228630634129148[5] = 0;
   out_6560228630634129148[6] = 1;
   out_6560228630634129148[7] = 0;
   out_6560228630634129148[8] = 0;
}
void h_24(double *state, double *unused, double *out_4531134469958086585) {
   out_4531134469958086585[0] = state[4];
   out_4531134469958086585[1] = state[5];
}
void H_24(double *state, double *unused, double *out_7544294501475442816) {
   out_7544294501475442816[0] = 0;
   out_7544294501475442816[1] = 0;
   out_7544294501475442816[2] = 0;
   out_7544294501475442816[3] = 0;
   out_7544294501475442816[4] = 1;
   out_7544294501475442816[5] = 0;
   out_7544294501475442816[6] = 0;
   out_7544294501475442816[7] = 0;
   out_7544294501475442816[8] = 0;
   out_7544294501475442816[9] = 0;
   out_7544294501475442816[10] = 0;
   out_7544294501475442816[11] = 0;
   out_7544294501475442816[12] = 0;
   out_7544294501475442816[13] = 0;
   out_7544294501475442816[14] = 1;
   out_7544294501475442816[15] = 0;
   out_7544294501475442816[16] = 0;
   out_7544294501475442816[17] = 0;
}
void h_30(double *state, double *unused, double *out_1878862635550114639) {
   out_1878862635550114639[0] = state[4];
}
void H_30(double *state, double *unused, double *out_6430889683490889078) {
   out_6430889683490889078[0] = 0;
   out_6430889683490889078[1] = 0;
   out_6430889683490889078[2] = 0;
   out_6430889683490889078[3] = 0;
   out_6430889683490889078[4] = 1;
   out_6430889683490889078[5] = 0;
   out_6430889683490889078[6] = 0;
   out_6430889683490889078[7] = 0;
   out_6430889683490889078[8] = 0;
}
void h_26(double *state, double *unused, double *out_3122810632110731006) {
   out_3122810632110731006[0] = state[7];
}
void H_26(double *state, double *unused, double *out_7217082694744441052) {
   out_7217082694744441052[0] = 0;
   out_7217082694744441052[1] = 0;
   out_7217082694744441052[2] = 0;
   out_7217082694744441052[3] = 0;
   out_7217082694744441052[4] = 0;
   out_7217082694744441052[5] = 0;
   out_7217082694744441052[6] = 0;
   out_7217082694744441052[7] = 1;
   out_7217082694744441052[8] = 0;
}
void h_27(double *state, double *unused, double *out_6959250027164784615) {
   out_6959250027164784615[0] = state[3];
}
void H_27(double *state, double *unused, double *out_4256126371690464167) {
   out_4256126371690464167[0] = 0;
   out_4256126371690464167[1] = 0;
   out_4256126371690464167[2] = 0;
   out_4256126371690464167[3] = 1;
   out_4256126371690464167[4] = 0;
   out_4256126371690464167[5] = 0;
   out_4256126371690464167[6] = 0;
   out_4256126371690464167[7] = 0;
   out_4256126371690464167[8] = 0;
}
void h_29(double *state, double *unused, double *out_1433192590613761502) {
   out_1433192590613761502[0] = state[1];
}
void H_29(double *state, double *unused, double *out_6941121027805281262) {
   out_6941121027805281262[0] = 0;
   out_6941121027805281262[1] = 1;
   out_6941121027805281262[2] = 0;
   out_6941121027805281262[3] = 0;
   out_6941121027805281262[4] = 0;
   out_6941121027805281262[5] = 0;
   out_6941121027805281262[6] = 0;
   out_6941121027805281262[7] = 0;
   out_6941121027805281262[8] = 0;
}
void h_28(double *state, double *unused, double *out_1996870029483491383) {
   out_1996870029483491383[0] = state[0];
}
void H_28(double *state, double *unused, double *out_8904751299370607513) {
   out_8904751299370607513[0] = 1;
   out_8904751299370607513[1] = 0;
   out_8904751299370607513[2] = 0;
   out_8904751299370607513[3] = 0;
   out_8904751299370607513[4] = 0;
   out_8904751299370607513[5] = 0;
   out_8904751299370607513[6] = 0;
   out_8904751299370607513[7] = 0;
   out_8904751299370607513[8] = 0;
}
void h_31(double *state, double *unused, double *out_3408208152132822137) {
   out_3408208152132822137[0] = state[8];
}
void H_31(double *state, double *unused, double *out_6590874592511089576) {
   out_6590874592511089576[0] = 0;
   out_6590874592511089576[1] = 0;
   out_6590874592511089576[2] = 0;
   out_6590874592511089576[3] = 0;
   out_6590874592511089576[4] = 0;
   out_6590874592511089576[5] = 0;
   out_6590874592511089576[6] = 0;
   out_6590874592511089576[7] = 0;
   out_6590874592511089576[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_3594975780453675664) {
  err_fun(nom_x, delta_x, out_3594975780453675664);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_4524688877995815509) {
  inv_err_fun(nom_x, true_x, out_4524688877995815509);
}
void car_H_mod_fun(double *state, double *out_3037247980644637471) {
  H_mod_fun(state, out_3037247980644637471);
}
void car_f_fun(double *state, double dt, double *out_1323276279169332884) {
  f_fun(state,  dt, out_1323276279169332884);
}
void car_F_fun(double *state, double dt, double *out_934108353075012070) {
  F_fun(state,  dt, out_934108353075012070);
}
void car_h_25(double *state, double *unused, double *out_7430164153475585795) {
  h_25(state, unused, out_7430164153475585795);
}
void car_H_25(double *state, double *unused, double *out_6560228630634129148) {
  H_25(state, unused, out_6560228630634129148);
}
void car_h_24(double *state, double *unused, double *out_4531134469958086585) {
  h_24(state, unused, out_4531134469958086585);
}
void car_H_24(double *state, double *unused, double *out_7544294501475442816) {
  H_24(state, unused, out_7544294501475442816);
}
void car_h_30(double *state, double *unused, double *out_1878862635550114639) {
  h_30(state, unused, out_1878862635550114639);
}
void car_H_30(double *state, double *unused, double *out_6430889683490889078) {
  H_30(state, unused, out_6430889683490889078);
}
void car_h_26(double *state, double *unused, double *out_3122810632110731006) {
  h_26(state, unused, out_3122810632110731006);
}
void car_H_26(double *state, double *unused, double *out_7217082694744441052) {
  H_26(state, unused, out_7217082694744441052);
}
void car_h_27(double *state, double *unused, double *out_6959250027164784615) {
  h_27(state, unused, out_6959250027164784615);
}
void car_H_27(double *state, double *unused, double *out_4256126371690464167) {
  H_27(state, unused, out_4256126371690464167);
}
void car_h_29(double *state, double *unused, double *out_1433192590613761502) {
  h_29(state, unused, out_1433192590613761502);
}
void car_H_29(double *state, double *unused, double *out_6941121027805281262) {
  H_29(state, unused, out_6941121027805281262);
}
void car_h_28(double *state, double *unused, double *out_1996870029483491383) {
  h_28(state, unused, out_1996870029483491383);
}
void car_H_28(double *state, double *unused, double *out_8904751299370607513) {
  H_28(state, unused, out_8904751299370607513);
}
void car_h_31(double *state, double *unused, double *out_3408208152132822137) {
  h_31(state, unused, out_3408208152132822137);
}
void car_H_31(double *state, double *unused, double *out_6590874592511089576) {
  H_31(state, unused, out_6590874592511089576);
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
