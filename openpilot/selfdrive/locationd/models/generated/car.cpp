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
void err_fun(double *nom_x, double *delta_x, double *out_2967480805352123401) {
   out_2967480805352123401[0] = delta_x[0] + nom_x[0];
   out_2967480805352123401[1] = delta_x[1] + nom_x[1];
   out_2967480805352123401[2] = delta_x[2] + nom_x[2];
   out_2967480805352123401[3] = delta_x[3] + nom_x[3];
   out_2967480805352123401[4] = delta_x[4] + nom_x[4];
   out_2967480805352123401[5] = delta_x[5] + nom_x[5];
   out_2967480805352123401[6] = delta_x[6] + nom_x[6];
   out_2967480805352123401[7] = delta_x[7] + nom_x[7];
   out_2967480805352123401[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_8799378767627234249) {
   out_8799378767627234249[0] = -nom_x[0] + true_x[0];
   out_8799378767627234249[1] = -nom_x[1] + true_x[1];
   out_8799378767627234249[2] = -nom_x[2] + true_x[2];
   out_8799378767627234249[3] = -nom_x[3] + true_x[3];
   out_8799378767627234249[4] = -nom_x[4] + true_x[4];
   out_8799378767627234249[5] = -nom_x[5] + true_x[5];
   out_8799378767627234249[6] = -nom_x[6] + true_x[6];
   out_8799378767627234249[7] = -nom_x[7] + true_x[7];
   out_8799378767627234249[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_4616216842486704388) {
   out_4616216842486704388[0] = 1.0;
   out_4616216842486704388[1] = 0.0;
   out_4616216842486704388[2] = 0.0;
   out_4616216842486704388[3] = 0.0;
   out_4616216842486704388[4] = 0.0;
   out_4616216842486704388[5] = 0.0;
   out_4616216842486704388[6] = 0.0;
   out_4616216842486704388[7] = 0.0;
   out_4616216842486704388[8] = 0.0;
   out_4616216842486704388[9] = 0.0;
   out_4616216842486704388[10] = 1.0;
   out_4616216842486704388[11] = 0.0;
   out_4616216842486704388[12] = 0.0;
   out_4616216842486704388[13] = 0.0;
   out_4616216842486704388[14] = 0.0;
   out_4616216842486704388[15] = 0.0;
   out_4616216842486704388[16] = 0.0;
   out_4616216842486704388[17] = 0.0;
   out_4616216842486704388[18] = 0.0;
   out_4616216842486704388[19] = 0.0;
   out_4616216842486704388[20] = 1.0;
   out_4616216842486704388[21] = 0.0;
   out_4616216842486704388[22] = 0.0;
   out_4616216842486704388[23] = 0.0;
   out_4616216842486704388[24] = 0.0;
   out_4616216842486704388[25] = 0.0;
   out_4616216842486704388[26] = 0.0;
   out_4616216842486704388[27] = 0.0;
   out_4616216842486704388[28] = 0.0;
   out_4616216842486704388[29] = 0.0;
   out_4616216842486704388[30] = 1.0;
   out_4616216842486704388[31] = 0.0;
   out_4616216842486704388[32] = 0.0;
   out_4616216842486704388[33] = 0.0;
   out_4616216842486704388[34] = 0.0;
   out_4616216842486704388[35] = 0.0;
   out_4616216842486704388[36] = 0.0;
   out_4616216842486704388[37] = 0.0;
   out_4616216842486704388[38] = 0.0;
   out_4616216842486704388[39] = 0.0;
   out_4616216842486704388[40] = 1.0;
   out_4616216842486704388[41] = 0.0;
   out_4616216842486704388[42] = 0.0;
   out_4616216842486704388[43] = 0.0;
   out_4616216842486704388[44] = 0.0;
   out_4616216842486704388[45] = 0.0;
   out_4616216842486704388[46] = 0.0;
   out_4616216842486704388[47] = 0.0;
   out_4616216842486704388[48] = 0.0;
   out_4616216842486704388[49] = 0.0;
   out_4616216842486704388[50] = 1.0;
   out_4616216842486704388[51] = 0.0;
   out_4616216842486704388[52] = 0.0;
   out_4616216842486704388[53] = 0.0;
   out_4616216842486704388[54] = 0.0;
   out_4616216842486704388[55] = 0.0;
   out_4616216842486704388[56] = 0.0;
   out_4616216842486704388[57] = 0.0;
   out_4616216842486704388[58] = 0.0;
   out_4616216842486704388[59] = 0.0;
   out_4616216842486704388[60] = 1.0;
   out_4616216842486704388[61] = 0.0;
   out_4616216842486704388[62] = 0.0;
   out_4616216842486704388[63] = 0.0;
   out_4616216842486704388[64] = 0.0;
   out_4616216842486704388[65] = 0.0;
   out_4616216842486704388[66] = 0.0;
   out_4616216842486704388[67] = 0.0;
   out_4616216842486704388[68] = 0.0;
   out_4616216842486704388[69] = 0.0;
   out_4616216842486704388[70] = 1.0;
   out_4616216842486704388[71] = 0.0;
   out_4616216842486704388[72] = 0.0;
   out_4616216842486704388[73] = 0.0;
   out_4616216842486704388[74] = 0.0;
   out_4616216842486704388[75] = 0.0;
   out_4616216842486704388[76] = 0.0;
   out_4616216842486704388[77] = 0.0;
   out_4616216842486704388[78] = 0.0;
   out_4616216842486704388[79] = 0.0;
   out_4616216842486704388[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_6621064343419494053) {
   out_6621064343419494053[0] = state[0];
   out_6621064343419494053[1] = state[1];
   out_6621064343419494053[2] = state[2];
   out_6621064343419494053[3] = state[3];
   out_6621064343419494053[4] = state[4];
   out_6621064343419494053[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_6621064343419494053[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_6621064343419494053[7] = state[7];
   out_6621064343419494053[8] = state[8];
}
void F_fun(double *state, double dt, double *out_6678324851717211807) {
   out_6678324851717211807[0] = 1;
   out_6678324851717211807[1] = 0;
   out_6678324851717211807[2] = 0;
   out_6678324851717211807[3] = 0;
   out_6678324851717211807[4] = 0;
   out_6678324851717211807[5] = 0;
   out_6678324851717211807[6] = 0;
   out_6678324851717211807[7] = 0;
   out_6678324851717211807[8] = 0;
   out_6678324851717211807[9] = 0;
   out_6678324851717211807[10] = 1;
   out_6678324851717211807[11] = 0;
   out_6678324851717211807[12] = 0;
   out_6678324851717211807[13] = 0;
   out_6678324851717211807[14] = 0;
   out_6678324851717211807[15] = 0;
   out_6678324851717211807[16] = 0;
   out_6678324851717211807[17] = 0;
   out_6678324851717211807[18] = 0;
   out_6678324851717211807[19] = 0;
   out_6678324851717211807[20] = 1;
   out_6678324851717211807[21] = 0;
   out_6678324851717211807[22] = 0;
   out_6678324851717211807[23] = 0;
   out_6678324851717211807[24] = 0;
   out_6678324851717211807[25] = 0;
   out_6678324851717211807[26] = 0;
   out_6678324851717211807[27] = 0;
   out_6678324851717211807[28] = 0;
   out_6678324851717211807[29] = 0;
   out_6678324851717211807[30] = 1;
   out_6678324851717211807[31] = 0;
   out_6678324851717211807[32] = 0;
   out_6678324851717211807[33] = 0;
   out_6678324851717211807[34] = 0;
   out_6678324851717211807[35] = 0;
   out_6678324851717211807[36] = 0;
   out_6678324851717211807[37] = 0;
   out_6678324851717211807[38] = 0;
   out_6678324851717211807[39] = 0;
   out_6678324851717211807[40] = 1;
   out_6678324851717211807[41] = 0;
   out_6678324851717211807[42] = 0;
   out_6678324851717211807[43] = 0;
   out_6678324851717211807[44] = 0;
   out_6678324851717211807[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_6678324851717211807[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_6678324851717211807[47] = -dt*stiffness_front*state[0]/state[1];
   out_6678324851717211807[48] = -dt*stiffness_front*state[0]/state[1];
   out_6678324851717211807[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_6678324851717211807[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_6678324851717211807[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_6678324851717211807[52] = dt*stiffness_front*state[0]/state[1];
   out_6678324851717211807[53] = -9.8100000000000005*dt;
   out_6678324851717211807[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_6678324851717211807[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_6678324851717211807[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_6678324851717211807[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_6678324851717211807[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_6678324851717211807[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_6678324851717211807[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_6678324851717211807[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_6678324851717211807[62] = 0;
   out_6678324851717211807[63] = 0;
   out_6678324851717211807[64] = 0;
   out_6678324851717211807[65] = 0;
   out_6678324851717211807[66] = 0;
   out_6678324851717211807[67] = 0;
   out_6678324851717211807[68] = 0;
   out_6678324851717211807[69] = 0;
   out_6678324851717211807[70] = 1;
   out_6678324851717211807[71] = 0;
   out_6678324851717211807[72] = 0;
   out_6678324851717211807[73] = 0;
   out_6678324851717211807[74] = 0;
   out_6678324851717211807[75] = 0;
   out_6678324851717211807[76] = 0;
   out_6678324851717211807[77] = 0;
   out_6678324851717211807[78] = 0;
   out_6678324851717211807[79] = 0;
   out_6678324851717211807[80] = 1;
}
void h_25(double *state, double *unused, double *out_4941034651013243308) {
   out_4941034651013243308[0] = state[6];
}
void H_25(double *state, double *unused, double *out_2767297831033264517) {
   out_2767297831033264517[0] = 0;
   out_2767297831033264517[1] = 0;
   out_2767297831033264517[2] = 0;
   out_2767297831033264517[3] = 0;
   out_2767297831033264517[4] = 0;
   out_2767297831033264517[5] = 0;
   out_2767297831033264517[6] = 1;
   out_2767297831033264517[7] = 0;
   out_2767297831033264517[8] = 0;
}
void h_24(double *state, double *unused, double *out_7691421782389614991) {
   out_7691421782389614991[0] = state[4];
   out_7691421782389614991[1] = state[5];
}
void H_24(double *state, double *unused, double *out_6749620982431032415) {
   out_6749620982431032415[0] = 0;
   out_6749620982431032415[1] = 0;
   out_6749620982431032415[2] = 0;
   out_6749620982431032415[3] = 0;
   out_6749620982431032415[4] = 1;
   out_6749620982431032415[5] = 0;
   out_6749620982431032415[6] = 0;
   out_6749620982431032415[7] = 0;
   out_6749620982431032415[8] = 0;
   out_6749620982431032415[9] = 0;
   out_6749620982431032415[10] = 0;
   out_6749620982431032415[11] = 0;
   out_6749620982431032415[12] = 0;
   out_6749620982431032415[13] = 0;
   out_6749620982431032415[14] = 1;
   out_6749620982431032415[15] = 0;
   out_6749620982431032415[16] = 0;
   out_6749620982431032415[17] = 0;
}
void h_30(double *state, double *unused, double *out_5624436771942259123) {
   out_5624436771942259123[0] = state[4];
}
void H_30(double *state, double *unused, double *out_4149392510458352238) {
   out_4149392510458352238[0] = 0;
   out_4149392510458352238[1] = 0;
   out_4149392510458352238[2] = 0;
   out_4149392510458352238[3] = 0;
   out_4149392510458352238[4] = 1;
   out_4149392510458352238[5] = 0;
   out_4149392510458352238[6] = 0;
   out_4149392510458352238[7] = 0;
   out_4149392510458352238[8] = 0;
}
void h_26(double *state, double *unused, double *out_6227752656618736640) {
   out_6227752656618736640[0] = state[7];
}
void H_26(double *state, double *unused, double *out_6508801149907320741) {
   out_6508801149907320741[0] = 0;
   out_6508801149907320741[1] = 0;
   out_6508801149907320741[2] = 0;
   out_6508801149907320741[3] = 0;
   out_6508801149907320741[4] = 0;
   out_6508801149907320741[5] = 0;
   out_6508801149907320741[6] = 0;
   out_6508801149907320741[7] = 1;
   out_6508801149907320741[8] = 0;
}
void h_27(double *state, double *unused, double *out_8504036155035462663) {
   out_8504036155035462663[0] = state[3];
}
void H_27(double *state, double *unused, double *out_1974629198657927327) {
   out_1974629198657927327[0] = 0;
   out_1974629198657927327[1] = 0;
   out_1974629198657927327[2] = 0;
   out_1974629198657927327[3] = 1;
   out_1974629198657927327[4] = 0;
   out_1974629198657927327[5] = 0;
   out_1974629198657927327[6] = 0;
   out_1974629198657927327[7] = 0;
   out_1974629198657927327[8] = 0;
}
void h_29(double *state, double *unused, double *out_8661222823386591808) {
   out_8661222823386591808[0] = state[1];
}
void H_29(double *state, double *unused, double *out_261266471788376294) {
   out_261266471788376294[0] = 0;
   out_261266471788376294[1] = 1;
   out_261266471788376294[2] = 0;
   out_261266471788376294[3] = 0;
   out_261266471788376294[4] = 0;
   out_261266471788376294[5] = 0;
   out_261266471788376294[6] = 0;
   out_261266471788376294[7] = 0;
   out_261266471788376294[8] = 0;
}
void h_28(double *state, double *unused, double *out_960738746667248188) {
   out_960738746667248188[0] = state[0];
}
void H_28(double *state, double *unused, double *out_4821132545281154280) {
   out_4821132545281154280[0] = 1;
   out_4821132545281154280[1] = 0;
   out_4821132545281154280[2] = 0;
   out_4821132545281154280[3] = 0;
   out_4821132545281154280[4] = 0;
   out_4821132545281154280[5] = 0;
   out_4821132545281154280[6] = 0;
   out_4821132545281154280[7] = 0;
   out_4821132545281154280[8] = 0;
}
void h_31(double *state, double *unused, double *out_5009048741432568316) {
   out_5009048741432568316[0] = state[8];
}
void H_31(double *state, double *unused, double *out_2736651869156304089) {
   out_2736651869156304089[0] = 0;
   out_2736651869156304089[1] = 0;
   out_2736651869156304089[2] = 0;
   out_2736651869156304089[3] = 0;
   out_2736651869156304089[4] = 0;
   out_2736651869156304089[5] = 0;
   out_2736651869156304089[6] = 0;
   out_2736651869156304089[7] = 0;
   out_2736651869156304089[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_2967480805352123401) {
  err_fun(nom_x, delta_x, out_2967480805352123401);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_8799378767627234249) {
  inv_err_fun(nom_x, true_x, out_8799378767627234249);
}
void car_H_mod_fun(double *state, double *out_4616216842486704388) {
  H_mod_fun(state, out_4616216842486704388);
}
void car_f_fun(double *state, double dt, double *out_6621064343419494053) {
  f_fun(state,  dt, out_6621064343419494053);
}
void car_F_fun(double *state, double dt, double *out_6678324851717211807) {
  F_fun(state,  dt, out_6678324851717211807);
}
void car_h_25(double *state, double *unused, double *out_4941034651013243308) {
  h_25(state, unused, out_4941034651013243308);
}
void car_H_25(double *state, double *unused, double *out_2767297831033264517) {
  H_25(state, unused, out_2767297831033264517);
}
void car_h_24(double *state, double *unused, double *out_7691421782389614991) {
  h_24(state, unused, out_7691421782389614991);
}
void car_H_24(double *state, double *unused, double *out_6749620982431032415) {
  H_24(state, unused, out_6749620982431032415);
}
void car_h_30(double *state, double *unused, double *out_5624436771942259123) {
  h_30(state, unused, out_5624436771942259123);
}
void car_H_30(double *state, double *unused, double *out_4149392510458352238) {
  H_30(state, unused, out_4149392510458352238);
}
void car_h_26(double *state, double *unused, double *out_6227752656618736640) {
  h_26(state, unused, out_6227752656618736640);
}
void car_H_26(double *state, double *unused, double *out_6508801149907320741) {
  H_26(state, unused, out_6508801149907320741);
}
void car_h_27(double *state, double *unused, double *out_8504036155035462663) {
  h_27(state, unused, out_8504036155035462663);
}
void car_H_27(double *state, double *unused, double *out_1974629198657927327) {
  H_27(state, unused, out_1974629198657927327);
}
void car_h_29(double *state, double *unused, double *out_8661222823386591808) {
  h_29(state, unused, out_8661222823386591808);
}
void car_H_29(double *state, double *unused, double *out_261266471788376294) {
  H_29(state, unused, out_261266471788376294);
}
void car_h_28(double *state, double *unused, double *out_960738746667248188) {
  h_28(state, unused, out_960738746667248188);
}
void car_H_28(double *state, double *unused, double *out_4821132545281154280) {
  H_28(state, unused, out_4821132545281154280);
}
void car_h_31(double *state, double *unused, double *out_5009048741432568316) {
  h_31(state, unused, out_5009048741432568316);
}
void car_H_31(double *state, double *unused, double *out_2736651869156304089) {
  H_31(state, unused, out_2736651869156304089);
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
