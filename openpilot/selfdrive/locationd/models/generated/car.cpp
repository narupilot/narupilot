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
void err_fun(double *nom_x, double *delta_x, double *out_7324670813288011875) {
   out_7324670813288011875[0] = delta_x[0] + nom_x[0];
   out_7324670813288011875[1] = delta_x[1] + nom_x[1];
   out_7324670813288011875[2] = delta_x[2] + nom_x[2];
   out_7324670813288011875[3] = delta_x[3] + nom_x[3];
   out_7324670813288011875[4] = delta_x[4] + nom_x[4];
   out_7324670813288011875[5] = delta_x[5] + nom_x[5];
   out_7324670813288011875[6] = delta_x[6] + nom_x[6];
   out_7324670813288011875[7] = delta_x[7] + nom_x[7];
   out_7324670813288011875[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_6555501220659377814) {
   out_6555501220659377814[0] = -nom_x[0] + true_x[0];
   out_6555501220659377814[1] = -nom_x[1] + true_x[1];
   out_6555501220659377814[2] = -nom_x[2] + true_x[2];
   out_6555501220659377814[3] = -nom_x[3] + true_x[3];
   out_6555501220659377814[4] = -nom_x[4] + true_x[4];
   out_6555501220659377814[5] = -nom_x[5] + true_x[5];
   out_6555501220659377814[6] = -nom_x[6] + true_x[6];
   out_6555501220659377814[7] = -nom_x[7] + true_x[7];
   out_6555501220659377814[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_4787226408315652397) {
   out_4787226408315652397[0] = 1.0;
   out_4787226408315652397[1] = 0.0;
   out_4787226408315652397[2] = 0.0;
   out_4787226408315652397[3] = 0.0;
   out_4787226408315652397[4] = 0.0;
   out_4787226408315652397[5] = 0.0;
   out_4787226408315652397[6] = 0.0;
   out_4787226408315652397[7] = 0.0;
   out_4787226408315652397[8] = 0.0;
   out_4787226408315652397[9] = 0.0;
   out_4787226408315652397[10] = 1.0;
   out_4787226408315652397[11] = 0.0;
   out_4787226408315652397[12] = 0.0;
   out_4787226408315652397[13] = 0.0;
   out_4787226408315652397[14] = 0.0;
   out_4787226408315652397[15] = 0.0;
   out_4787226408315652397[16] = 0.0;
   out_4787226408315652397[17] = 0.0;
   out_4787226408315652397[18] = 0.0;
   out_4787226408315652397[19] = 0.0;
   out_4787226408315652397[20] = 1.0;
   out_4787226408315652397[21] = 0.0;
   out_4787226408315652397[22] = 0.0;
   out_4787226408315652397[23] = 0.0;
   out_4787226408315652397[24] = 0.0;
   out_4787226408315652397[25] = 0.0;
   out_4787226408315652397[26] = 0.0;
   out_4787226408315652397[27] = 0.0;
   out_4787226408315652397[28] = 0.0;
   out_4787226408315652397[29] = 0.0;
   out_4787226408315652397[30] = 1.0;
   out_4787226408315652397[31] = 0.0;
   out_4787226408315652397[32] = 0.0;
   out_4787226408315652397[33] = 0.0;
   out_4787226408315652397[34] = 0.0;
   out_4787226408315652397[35] = 0.0;
   out_4787226408315652397[36] = 0.0;
   out_4787226408315652397[37] = 0.0;
   out_4787226408315652397[38] = 0.0;
   out_4787226408315652397[39] = 0.0;
   out_4787226408315652397[40] = 1.0;
   out_4787226408315652397[41] = 0.0;
   out_4787226408315652397[42] = 0.0;
   out_4787226408315652397[43] = 0.0;
   out_4787226408315652397[44] = 0.0;
   out_4787226408315652397[45] = 0.0;
   out_4787226408315652397[46] = 0.0;
   out_4787226408315652397[47] = 0.0;
   out_4787226408315652397[48] = 0.0;
   out_4787226408315652397[49] = 0.0;
   out_4787226408315652397[50] = 1.0;
   out_4787226408315652397[51] = 0.0;
   out_4787226408315652397[52] = 0.0;
   out_4787226408315652397[53] = 0.0;
   out_4787226408315652397[54] = 0.0;
   out_4787226408315652397[55] = 0.0;
   out_4787226408315652397[56] = 0.0;
   out_4787226408315652397[57] = 0.0;
   out_4787226408315652397[58] = 0.0;
   out_4787226408315652397[59] = 0.0;
   out_4787226408315652397[60] = 1.0;
   out_4787226408315652397[61] = 0.0;
   out_4787226408315652397[62] = 0.0;
   out_4787226408315652397[63] = 0.0;
   out_4787226408315652397[64] = 0.0;
   out_4787226408315652397[65] = 0.0;
   out_4787226408315652397[66] = 0.0;
   out_4787226408315652397[67] = 0.0;
   out_4787226408315652397[68] = 0.0;
   out_4787226408315652397[69] = 0.0;
   out_4787226408315652397[70] = 1.0;
   out_4787226408315652397[71] = 0.0;
   out_4787226408315652397[72] = 0.0;
   out_4787226408315652397[73] = 0.0;
   out_4787226408315652397[74] = 0.0;
   out_4787226408315652397[75] = 0.0;
   out_4787226408315652397[76] = 0.0;
   out_4787226408315652397[77] = 0.0;
   out_4787226408315652397[78] = 0.0;
   out_4787226408315652397[79] = 0.0;
   out_4787226408315652397[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_639066342762013988) {
   out_639066342762013988[0] = state[0];
   out_639066342762013988[1] = state[1];
   out_639066342762013988[2] = state[2];
   out_639066342762013988[3] = state[3];
   out_639066342762013988[4] = state[4];
   out_639066342762013988[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_639066342762013988[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_639066342762013988[7] = state[7];
   out_639066342762013988[8] = state[8];
}
void F_fun(double *state, double dt, double *out_709454741724455842) {
   out_709454741724455842[0] = 1;
   out_709454741724455842[1] = 0;
   out_709454741724455842[2] = 0;
   out_709454741724455842[3] = 0;
   out_709454741724455842[4] = 0;
   out_709454741724455842[5] = 0;
   out_709454741724455842[6] = 0;
   out_709454741724455842[7] = 0;
   out_709454741724455842[8] = 0;
   out_709454741724455842[9] = 0;
   out_709454741724455842[10] = 1;
   out_709454741724455842[11] = 0;
   out_709454741724455842[12] = 0;
   out_709454741724455842[13] = 0;
   out_709454741724455842[14] = 0;
   out_709454741724455842[15] = 0;
   out_709454741724455842[16] = 0;
   out_709454741724455842[17] = 0;
   out_709454741724455842[18] = 0;
   out_709454741724455842[19] = 0;
   out_709454741724455842[20] = 1;
   out_709454741724455842[21] = 0;
   out_709454741724455842[22] = 0;
   out_709454741724455842[23] = 0;
   out_709454741724455842[24] = 0;
   out_709454741724455842[25] = 0;
   out_709454741724455842[26] = 0;
   out_709454741724455842[27] = 0;
   out_709454741724455842[28] = 0;
   out_709454741724455842[29] = 0;
   out_709454741724455842[30] = 1;
   out_709454741724455842[31] = 0;
   out_709454741724455842[32] = 0;
   out_709454741724455842[33] = 0;
   out_709454741724455842[34] = 0;
   out_709454741724455842[35] = 0;
   out_709454741724455842[36] = 0;
   out_709454741724455842[37] = 0;
   out_709454741724455842[38] = 0;
   out_709454741724455842[39] = 0;
   out_709454741724455842[40] = 1;
   out_709454741724455842[41] = 0;
   out_709454741724455842[42] = 0;
   out_709454741724455842[43] = 0;
   out_709454741724455842[44] = 0;
   out_709454741724455842[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_709454741724455842[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_709454741724455842[47] = -dt*stiffness_front*state[0]/state[1];
   out_709454741724455842[48] = -dt*stiffness_front*state[0]/state[1];
   out_709454741724455842[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_709454741724455842[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_709454741724455842[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_709454741724455842[52] = dt*stiffness_front*state[0]/state[1];
   out_709454741724455842[53] = -9.8100000000000005*dt;
   out_709454741724455842[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_709454741724455842[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_709454741724455842[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_709454741724455842[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_709454741724455842[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_709454741724455842[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_709454741724455842[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_709454741724455842[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_709454741724455842[62] = 0;
   out_709454741724455842[63] = 0;
   out_709454741724455842[64] = 0;
   out_709454741724455842[65] = 0;
   out_709454741724455842[66] = 0;
   out_709454741724455842[67] = 0;
   out_709454741724455842[68] = 0;
   out_709454741724455842[69] = 0;
   out_709454741724455842[70] = 1;
   out_709454741724455842[71] = 0;
   out_709454741724455842[72] = 0;
   out_709454741724455842[73] = 0;
   out_709454741724455842[74] = 0;
   out_709454741724455842[75] = 0;
   out_709454741724455842[76] = 0;
   out_709454741724455842[77] = 0;
   out_709454741724455842[78] = 0;
   out_709454741724455842[79] = 0;
   out_709454741724455842[80] = 1;
}
void h_25(double *state, double *unused, double *out_1398764592369849308) {
   out_1398764592369849308[0] = state[6];
}
void H_25(double *state, double *unused, double *out_4405961817596584840) {
   out_4405961817596584840[0] = 0;
   out_4405961817596584840[1] = 0;
   out_4405961817596584840[2] = 0;
   out_4405961817596584840[3] = 0;
   out_4405961817596584840[4] = 0;
   out_4405961817596584840[5] = 0;
   out_4405961817596584840[6] = 1;
   out_4405961817596584840[7] = 0;
   out_4405961817596584840[8] = 0;
}
void h_24(double *state, double *unused, double *out_7131524341927973117) {
   out_7131524341927973117[0] = state[4];
   out_7131524341927973117[1] = state[5];
}
void H_24(double *state, double *unused, double *out_6134824936773898909) {
   out_6134824936773898909[0] = 0;
   out_6134824936773898909[1] = 0;
   out_6134824936773898909[2] = 0;
   out_6134824936773898909[3] = 0;
   out_6134824936773898909[4] = 1;
   out_6134824936773898909[5] = 0;
   out_6134824936773898909[6] = 0;
   out_6134824936773898909[7] = 0;
   out_6134824936773898909[8] = 0;
   out_6134824936773898909[9] = 0;
   out_6134824936773898909[10] = 0;
   out_6134824936773898909[11] = 0;
   out_6134824936773898909[12] = 0;
   out_6134824936773898909[13] = 0;
   out_6134824936773898909[14] = 1;
   out_6134824936773898909[15] = 0;
   out_6134824936773898909[16] = 0;
   out_6134824936773898909[17] = 0;
}
void h_30(double *state, double *unused, double *out_5036214120623871658) {
   out_5036214120623871658[0] = state[4];
}
void H_30(double *state, double *unused, double *out_2510728523895031915) {
   out_2510728523895031915[0] = 0;
   out_2510728523895031915[1] = 0;
   out_2510728523895031915[2] = 0;
   out_2510728523895031915[3] = 0;
   out_2510728523895031915[4] = 1;
   out_2510728523895031915[5] = 0;
   out_2510728523895031915[6] = 0;
   out_2510728523895031915[7] = 0;
   out_2510728523895031915[8] = 0;
}
void h_26(double *state, double *unused, double *out_8073000172068204343) {
   out_8073000172068204343[0] = state[7];
}
void H_26(double *state, double *unused, double *out_1101435847835784239) {
   out_1101435847835784239[0] = 0;
   out_1101435847835784239[1] = 0;
   out_1101435847835784239[2] = 0;
   out_1101435847835784239[3] = 0;
   out_1101435847835784239[4] = 0;
   out_1101435847835784239[5] = 0;
   out_1101435847835784239[6] = 0;
   out_1101435847835784239[7] = 1;
   out_1101435847835784239[8] = 0;
}
void h_27(double *state, double *unused, double *out_291683242365831652) {
   out_291683242365831652[0] = state[3];
}
void H_27(double *state, double *unused, double *out_335965212094607004) {
   out_335965212094607004[0] = 0;
   out_335965212094607004[1] = 0;
   out_335965212094607004[2] = 0;
   out_335965212094607004[3] = 1;
   out_335965212094607004[4] = 0;
   out_335965212094607004[5] = 0;
   out_335965212094607004[6] = 0;
   out_335965212094607004[7] = 0;
   out_335965212094607004[8] = 0;
}
void h_29(double *state, double *unused, double *out_4389986540645203516) {
   out_4389986540645203516[0] = state[1];
}
void H_29(double *state, double *unused, double *out_3020959868209424099) {
   out_3020959868209424099[0] = 0;
   out_3020959868209424099[1] = 1;
   out_3020959868209424099[2] = 0;
   out_3020959868209424099[3] = 0;
   out_3020959868209424099[4] = 0;
   out_3020959868209424099[5] = 0;
   out_3020959868209424099[6] = 0;
   out_3020959868209424099[7] = 0;
   out_3020959868209424099[8] = 0;
}
void h_28(double *state, double *unused, double *out_3328469293810164337) {
   out_3328469293810164337[0] = state[0];
}
void H_28(double *state, double *unused, double *out_6459796531844474603) {
   out_6459796531844474603[0] = 1;
   out_6459796531844474603[1] = 0;
   out_6459796531844474603[2] = 0;
   out_6459796531844474603[3] = 0;
   out_6459796531844474603[4] = 0;
   out_6459796531844474603[5] = 0;
   out_6459796531844474603[6] = 0;
   out_6459796531844474603[7] = 0;
   out_6459796531844474603[8] = 0;
}
void h_31(double *state, double *unused, double *out_6644032181603883970) {
   out_6644032181603883970[0] = state[8];
}
void H_31(double *state, double *unused, double *out_4375315855719624412) {
   out_4375315855719624412[0] = 0;
   out_4375315855719624412[1] = 0;
   out_4375315855719624412[2] = 0;
   out_4375315855719624412[3] = 0;
   out_4375315855719624412[4] = 0;
   out_4375315855719624412[5] = 0;
   out_4375315855719624412[6] = 0;
   out_4375315855719624412[7] = 0;
   out_4375315855719624412[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_7324670813288011875) {
  err_fun(nom_x, delta_x, out_7324670813288011875);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_6555501220659377814) {
  inv_err_fun(nom_x, true_x, out_6555501220659377814);
}
void car_H_mod_fun(double *state, double *out_4787226408315652397) {
  H_mod_fun(state, out_4787226408315652397);
}
void car_f_fun(double *state, double dt, double *out_639066342762013988) {
  f_fun(state,  dt, out_639066342762013988);
}
void car_F_fun(double *state, double dt, double *out_709454741724455842) {
  F_fun(state,  dt, out_709454741724455842);
}
void car_h_25(double *state, double *unused, double *out_1398764592369849308) {
  h_25(state, unused, out_1398764592369849308);
}
void car_H_25(double *state, double *unused, double *out_4405961817596584840) {
  H_25(state, unused, out_4405961817596584840);
}
void car_h_24(double *state, double *unused, double *out_7131524341927973117) {
  h_24(state, unused, out_7131524341927973117);
}
void car_H_24(double *state, double *unused, double *out_6134824936773898909) {
  H_24(state, unused, out_6134824936773898909);
}
void car_h_30(double *state, double *unused, double *out_5036214120623871658) {
  h_30(state, unused, out_5036214120623871658);
}
void car_H_30(double *state, double *unused, double *out_2510728523895031915) {
  H_30(state, unused, out_2510728523895031915);
}
void car_h_26(double *state, double *unused, double *out_8073000172068204343) {
  h_26(state, unused, out_8073000172068204343);
}
void car_H_26(double *state, double *unused, double *out_1101435847835784239) {
  H_26(state, unused, out_1101435847835784239);
}
void car_h_27(double *state, double *unused, double *out_291683242365831652) {
  h_27(state, unused, out_291683242365831652);
}
void car_H_27(double *state, double *unused, double *out_335965212094607004) {
  H_27(state, unused, out_335965212094607004);
}
void car_h_29(double *state, double *unused, double *out_4389986540645203516) {
  h_29(state, unused, out_4389986540645203516);
}
void car_H_29(double *state, double *unused, double *out_3020959868209424099) {
  H_29(state, unused, out_3020959868209424099);
}
void car_h_28(double *state, double *unused, double *out_3328469293810164337) {
  h_28(state, unused, out_3328469293810164337);
}
void car_H_28(double *state, double *unused, double *out_6459796531844474603) {
  H_28(state, unused, out_6459796531844474603);
}
void car_h_31(double *state, double *unused, double *out_6644032181603883970) {
  h_31(state, unused, out_6644032181603883970);
}
void car_H_31(double *state, double *unused, double *out_4375315855719624412) {
  H_31(state, unused, out_4375315855719624412);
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
