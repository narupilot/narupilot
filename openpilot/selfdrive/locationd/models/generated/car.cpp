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
void err_fun(double *nom_x, double *delta_x, double *out_8231433882789181109) {
   out_8231433882789181109[0] = delta_x[0] + nom_x[0];
   out_8231433882789181109[1] = delta_x[1] + nom_x[1];
   out_8231433882789181109[2] = delta_x[2] + nom_x[2];
   out_8231433882789181109[3] = delta_x[3] + nom_x[3];
   out_8231433882789181109[4] = delta_x[4] + nom_x[4];
   out_8231433882789181109[5] = delta_x[5] + nom_x[5];
   out_8231433882789181109[6] = delta_x[6] + nom_x[6];
   out_8231433882789181109[7] = delta_x[7] + nom_x[7];
   out_8231433882789181109[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_6808212849895156321) {
   out_6808212849895156321[0] = -nom_x[0] + true_x[0];
   out_6808212849895156321[1] = -nom_x[1] + true_x[1];
   out_6808212849895156321[2] = -nom_x[2] + true_x[2];
   out_6808212849895156321[3] = -nom_x[3] + true_x[3];
   out_6808212849895156321[4] = -nom_x[4] + true_x[4];
   out_6808212849895156321[5] = -nom_x[5] + true_x[5];
   out_6808212849895156321[6] = -nom_x[6] + true_x[6];
   out_6808212849895156321[7] = -nom_x[7] + true_x[7];
   out_6808212849895156321[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_8365345923969050842) {
   out_8365345923969050842[0] = 1.0;
   out_8365345923969050842[1] = 0.0;
   out_8365345923969050842[2] = 0.0;
   out_8365345923969050842[3] = 0.0;
   out_8365345923969050842[4] = 0.0;
   out_8365345923969050842[5] = 0.0;
   out_8365345923969050842[6] = 0.0;
   out_8365345923969050842[7] = 0.0;
   out_8365345923969050842[8] = 0.0;
   out_8365345923969050842[9] = 0.0;
   out_8365345923969050842[10] = 1.0;
   out_8365345923969050842[11] = 0.0;
   out_8365345923969050842[12] = 0.0;
   out_8365345923969050842[13] = 0.0;
   out_8365345923969050842[14] = 0.0;
   out_8365345923969050842[15] = 0.0;
   out_8365345923969050842[16] = 0.0;
   out_8365345923969050842[17] = 0.0;
   out_8365345923969050842[18] = 0.0;
   out_8365345923969050842[19] = 0.0;
   out_8365345923969050842[20] = 1.0;
   out_8365345923969050842[21] = 0.0;
   out_8365345923969050842[22] = 0.0;
   out_8365345923969050842[23] = 0.0;
   out_8365345923969050842[24] = 0.0;
   out_8365345923969050842[25] = 0.0;
   out_8365345923969050842[26] = 0.0;
   out_8365345923969050842[27] = 0.0;
   out_8365345923969050842[28] = 0.0;
   out_8365345923969050842[29] = 0.0;
   out_8365345923969050842[30] = 1.0;
   out_8365345923969050842[31] = 0.0;
   out_8365345923969050842[32] = 0.0;
   out_8365345923969050842[33] = 0.0;
   out_8365345923969050842[34] = 0.0;
   out_8365345923969050842[35] = 0.0;
   out_8365345923969050842[36] = 0.0;
   out_8365345923969050842[37] = 0.0;
   out_8365345923969050842[38] = 0.0;
   out_8365345923969050842[39] = 0.0;
   out_8365345923969050842[40] = 1.0;
   out_8365345923969050842[41] = 0.0;
   out_8365345923969050842[42] = 0.0;
   out_8365345923969050842[43] = 0.0;
   out_8365345923969050842[44] = 0.0;
   out_8365345923969050842[45] = 0.0;
   out_8365345923969050842[46] = 0.0;
   out_8365345923969050842[47] = 0.0;
   out_8365345923969050842[48] = 0.0;
   out_8365345923969050842[49] = 0.0;
   out_8365345923969050842[50] = 1.0;
   out_8365345923969050842[51] = 0.0;
   out_8365345923969050842[52] = 0.0;
   out_8365345923969050842[53] = 0.0;
   out_8365345923969050842[54] = 0.0;
   out_8365345923969050842[55] = 0.0;
   out_8365345923969050842[56] = 0.0;
   out_8365345923969050842[57] = 0.0;
   out_8365345923969050842[58] = 0.0;
   out_8365345923969050842[59] = 0.0;
   out_8365345923969050842[60] = 1.0;
   out_8365345923969050842[61] = 0.0;
   out_8365345923969050842[62] = 0.0;
   out_8365345923969050842[63] = 0.0;
   out_8365345923969050842[64] = 0.0;
   out_8365345923969050842[65] = 0.0;
   out_8365345923969050842[66] = 0.0;
   out_8365345923969050842[67] = 0.0;
   out_8365345923969050842[68] = 0.0;
   out_8365345923969050842[69] = 0.0;
   out_8365345923969050842[70] = 1.0;
   out_8365345923969050842[71] = 0.0;
   out_8365345923969050842[72] = 0.0;
   out_8365345923969050842[73] = 0.0;
   out_8365345923969050842[74] = 0.0;
   out_8365345923969050842[75] = 0.0;
   out_8365345923969050842[76] = 0.0;
   out_8365345923969050842[77] = 0.0;
   out_8365345923969050842[78] = 0.0;
   out_8365345923969050842[79] = 0.0;
   out_8365345923969050842[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_7708077184485017195) {
   out_7708077184485017195[0] = state[0];
   out_7708077184485017195[1] = state[1];
   out_7708077184485017195[2] = state[2];
   out_7708077184485017195[3] = state[3];
   out_7708077184485017195[4] = state[4];
   out_7708077184485017195[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_7708077184485017195[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_7708077184485017195[7] = state[7];
   out_7708077184485017195[8] = state[8];
}
void F_fun(double *state, double dt, double *out_3785768738984757026) {
   out_3785768738984757026[0] = 1;
   out_3785768738984757026[1] = 0;
   out_3785768738984757026[2] = 0;
   out_3785768738984757026[3] = 0;
   out_3785768738984757026[4] = 0;
   out_3785768738984757026[5] = 0;
   out_3785768738984757026[6] = 0;
   out_3785768738984757026[7] = 0;
   out_3785768738984757026[8] = 0;
   out_3785768738984757026[9] = 0;
   out_3785768738984757026[10] = 1;
   out_3785768738984757026[11] = 0;
   out_3785768738984757026[12] = 0;
   out_3785768738984757026[13] = 0;
   out_3785768738984757026[14] = 0;
   out_3785768738984757026[15] = 0;
   out_3785768738984757026[16] = 0;
   out_3785768738984757026[17] = 0;
   out_3785768738984757026[18] = 0;
   out_3785768738984757026[19] = 0;
   out_3785768738984757026[20] = 1;
   out_3785768738984757026[21] = 0;
   out_3785768738984757026[22] = 0;
   out_3785768738984757026[23] = 0;
   out_3785768738984757026[24] = 0;
   out_3785768738984757026[25] = 0;
   out_3785768738984757026[26] = 0;
   out_3785768738984757026[27] = 0;
   out_3785768738984757026[28] = 0;
   out_3785768738984757026[29] = 0;
   out_3785768738984757026[30] = 1;
   out_3785768738984757026[31] = 0;
   out_3785768738984757026[32] = 0;
   out_3785768738984757026[33] = 0;
   out_3785768738984757026[34] = 0;
   out_3785768738984757026[35] = 0;
   out_3785768738984757026[36] = 0;
   out_3785768738984757026[37] = 0;
   out_3785768738984757026[38] = 0;
   out_3785768738984757026[39] = 0;
   out_3785768738984757026[40] = 1;
   out_3785768738984757026[41] = 0;
   out_3785768738984757026[42] = 0;
   out_3785768738984757026[43] = 0;
   out_3785768738984757026[44] = 0;
   out_3785768738984757026[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_3785768738984757026[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_3785768738984757026[47] = -dt*stiffness_front*state[0]/state[1];
   out_3785768738984757026[48] = -dt*stiffness_front*state[0]/state[1];
   out_3785768738984757026[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_3785768738984757026[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_3785768738984757026[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_3785768738984757026[52] = dt*stiffness_front*state[0]/state[1];
   out_3785768738984757026[53] = -9.8100000000000005*dt;
   out_3785768738984757026[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_3785768738984757026[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_3785768738984757026[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_3785768738984757026[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_3785768738984757026[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_3785768738984757026[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_3785768738984757026[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_3785768738984757026[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_3785768738984757026[62] = 0;
   out_3785768738984757026[63] = 0;
   out_3785768738984757026[64] = 0;
   out_3785768738984757026[65] = 0;
   out_3785768738984757026[66] = 0;
   out_3785768738984757026[67] = 0;
   out_3785768738984757026[68] = 0;
   out_3785768738984757026[69] = 0;
   out_3785768738984757026[70] = 1;
   out_3785768738984757026[71] = 0;
   out_3785768738984757026[72] = 0;
   out_3785768738984757026[73] = 0;
   out_3785768738984757026[74] = 0;
   out_3785768738984757026[75] = 0;
   out_3785768738984757026[76] = 0;
   out_3785768738984757026[77] = 0;
   out_3785768738984757026[78] = 0;
   out_3785768738984757026[79] = 0;
   out_3785768738984757026[80] = 1;
}
void h_25(double *state, double *unused, double *out_759741153860531858) {
   out_759741153860531858[0] = state[6];
}
void H_25(double *state, double *unused, double *out_5177706324555835934) {
   out_5177706324555835934[0] = 0;
   out_5177706324555835934[1] = 0;
   out_5177706324555835934[2] = 0;
   out_5177706324555835934[3] = 0;
   out_5177706324555835934[4] = 0;
   out_5177706324555835934[5] = 0;
   out_5177706324555835934[6] = 1;
   out_5177706324555835934[7] = 0;
   out_5177706324555835934[8] = 0;
}
void h_24(double *state, double *unused, double *out_1981434580196928117) {
   out_1981434580196928117[0] = state[4];
   out_1981434580196928117[1] = state[5];
}
void H_24(double *state, double *unused, double *out_3000491900948685961) {
   out_3000491900948685961[0] = 0;
   out_3000491900948685961[1] = 0;
   out_3000491900948685961[2] = 0;
   out_3000491900948685961[3] = 0;
   out_3000491900948685961[4] = 1;
   out_3000491900948685961[5] = 0;
   out_3000491900948685961[6] = 0;
   out_3000491900948685961[7] = 0;
   out_3000491900948685961[8] = 0;
   out_3000491900948685961[9] = 0;
   out_3000491900948685961[10] = 0;
   out_3000491900948685961[11] = 0;
   out_3000491900948685961[12] = 0;
   out_3000491900948685961[13] = 0;
   out_3000491900948685961[14] = 1;
   out_3000491900948685961[15] = 0;
   out_3000491900948685961[16] = 0;
   out_3000491900948685961[17] = 0;
}
void h_30(double *state, double *unused, double *out_4397190682114554208) {
   out_4397190682114554208[0] = state[4];
}
void H_30(double *state, double *unused, double *out_2659373366048587307) {
   out_2659373366048587307[0] = 0;
   out_2659373366048587307[1] = 0;
   out_2659373366048587307[2] = 0;
   out_2659373366048587307[3] = 0;
   out_2659373366048587307[4] = 1;
   out_2659373366048587307[5] = 0;
   out_2659373366048587307[6] = 0;
   out_2659373366048587307[7] = 0;
   out_2659373366048587307[8] = 0;
}
void h_26(double *state, double *unused, double *out_207385383294080928) {
   out_207385383294080928[0] = state[7];
}
void H_26(double *state, double *unused, double *out_8919209643429892158) {
   out_8919209643429892158[0] = 0;
   out_8919209643429892158[1] = 0;
   out_8919209643429892158[2] = 0;
   out_8919209643429892158[3] = 0;
   out_8919209643429892158[4] = 0;
   out_8919209643429892158[5] = 0;
   out_8919209643429892158[6] = 0;
   out_8919209643429892158[7] = 1;
   out_8919209643429892158[8] = 0;
}
void h_27(double *state, double *unused, double *out_408002647215609879) {
   out_408002647215609879[0] = state[3];
}
void H_27(double *state, double *unused, double *out_4834136677849012218) {
   out_4834136677849012218[0] = 0;
   out_4834136677849012218[1] = 0;
   out_4834136677849012218[2] = 0;
   out_4834136677849012218[3] = 1;
   out_4834136677849012218[4] = 0;
   out_4834136677849012218[5] = 0;
   out_4834136677849012218[6] = 0;
   out_4834136677849012218[7] = 0;
   out_4834136677849012218[8] = 0;
}
void h_29(double *state, double *unused, double *out_9047880123934151763) {
   out_9047880123934151763[0] = state[1];
}
void H_29(double *state, double *unused, double *out_2149142021734195123) {
   out_2149142021734195123[0] = 0;
   out_2149142021734195123[1] = 1;
   out_2149142021734195123[2] = 0;
   out_2149142021734195123[3] = 0;
   out_2149142021734195123[4] = 0;
   out_2149142021734195123[5] = 0;
   out_2149142021734195123[6] = 0;
   out_2149142021734195123[7] = 0;
   out_2149142021734195123[8] = 0;
}
void h_28(double *state, double *unused, double *out_3220554750485463262) {
   out_3220554750485463262[0] = state[0];
}
void H_28(double *state, double *unused, double *out_7231541038803725697) {
   out_7231541038803725697[0] = 1;
   out_7231541038803725697[1] = 0;
   out_7231541038803725697[2] = 0;
   out_7231541038803725697[3] = 0;
   out_7231541038803725697[4] = 0;
   out_7231541038803725697[5] = 0;
   out_7231541038803725697[6] = 0;
   out_7231541038803725697[7] = 0;
   out_7231541038803725697[8] = 0;
}
void h_31(double *state, double *unused, double *out_2033450576010611810) {
   out_2033450576010611810[0] = state[8];
}
void H_31(double *state, double *unused, double *out_8901326328046307982) {
   out_8901326328046307982[0] = 0;
   out_8901326328046307982[1] = 0;
   out_8901326328046307982[2] = 0;
   out_8901326328046307982[3] = 0;
   out_8901326328046307982[4] = 0;
   out_8901326328046307982[5] = 0;
   out_8901326328046307982[6] = 0;
   out_8901326328046307982[7] = 0;
   out_8901326328046307982[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_8231433882789181109) {
  err_fun(nom_x, delta_x, out_8231433882789181109);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_6808212849895156321) {
  inv_err_fun(nom_x, true_x, out_6808212849895156321);
}
void car_H_mod_fun(double *state, double *out_8365345923969050842) {
  H_mod_fun(state, out_8365345923969050842);
}
void car_f_fun(double *state, double dt, double *out_7708077184485017195) {
  f_fun(state,  dt, out_7708077184485017195);
}
void car_F_fun(double *state, double dt, double *out_3785768738984757026) {
  F_fun(state,  dt, out_3785768738984757026);
}
void car_h_25(double *state, double *unused, double *out_759741153860531858) {
  h_25(state, unused, out_759741153860531858);
}
void car_H_25(double *state, double *unused, double *out_5177706324555835934) {
  H_25(state, unused, out_5177706324555835934);
}
void car_h_24(double *state, double *unused, double *out_1981434580196928117) {
  h_24(state, unused, out_1981434580196928117);
}
void car_H_24(double *state, double *unused, double *out_3000491900948685961) {
  H_24(state, unused, out_3000491900948685961);
}
void car_h_30(double *state, double *unused, double *out_4397190682114554208) {
  h_30(state, unused, out_4397190682114554208);
}
void car_H_30(double *state, double *unused, double *out_2659373366048587307) {
  H_30(state, unused, out_2659373366048587307);
}
void car_h_26(double *state, double *unused, double *out_207385383294080928) {
  h_26(state, unused, out_207385383294080928);
}
void car_H_26(double *state, double *unused, double *out_8919209643429892158) {
  H_26(state, unused, out_8919209643429892158);
}
void car_h_27(double *state, double *unused, double *out_408002647215609879) {
  h_27(state, unused, out_408002647215609879);
}
void car_H_27(double *state, double *unused, double *out_4834136677849012218) {
  H_27(state, unused, out_4834136677849012218);
}
void car_h_29(double *state, double *unused, double *out_9047880123934151763) {
  h_29(state, unused, out_9047880123934151763);
}
void car_H_29(double *state, double *unused, double *out_2149142021734195123) {
  H_29(state, unused, out_2149142021734195123);
}
void car_h_28(double *state, double *unused, double *out_3220554750485463262) {
  h_28(state, unused, out_3220554750485463262);
}
void car_H_28(double *state, double *unused, double *out_7231541038803725697) {
  H_28(state, unused, out_7231541038803725697);
}
void car_h_31(double *state, double *unused, double *out_2033450576010611810) {
  h_31(state, unused, out_2033450576010611810);
}
void car_H_31(double *state, double *unused, double *out_8901326328046307982) {
  H_31(state, unused, out_8901326328046307982);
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
