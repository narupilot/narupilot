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
void err_fun(double *nom_x, double *delta_x, double *out_7794589300824606592) {
   out_7794589300824606592[0] = delta_x[0] + nom_x[0];
   out_7794589300824606592[1] = delta_x[1] + nom_x[1];
   out_7794589300824606592[2] = delta_x[2] + nom_x[2];
   out_7794589300824606592[3] = delta_x[3] + nom_x[3];
   out_7794589300824606592[4] = delta_x[4] + nom_x[4];
   out_7794589300824606592[5] = delta_x[5] + nom_x[5];
   out_7794589300824606592[6] = delta_x[6] + nom_x[6];
   out_7794589300824606592[7] = delta_x[7] + nom_x[7];
   out_7794589300824606592[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_6524974622896966785) {
   out_6524974622896966785[0] = -nom_x[0] + true_x[0];
   out_6524974622896966785[1] = -nom_x[1] + true_x[1];
   out_6524974622896966785[2] = -nom_x[2] + true_x[2];
   out_6524974622896966785[3] = -nom_x[3] + true_x[3];
   out_6524974622896966785[4] = -nom_x[4] + true_x[4];
   out_6524974622896966785[5] = -nom_x[5] + true_x[5];
   out_6524974622896966785[6] = -nom_x[6] + true_x[6];
   out_6524974622896966785[7] = -nom_x[7] + true_x[7];
   out_6524974622896966785[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_7241446563071138156) {
   out_7241446563071138156[0] = 1.0;
   out_7241446563071138156[1] = 0.0;
   out_7241446563071138156[2] = 0.0;
   out_7241446563071138156[3] = 0.0;
   out_7241446563071138156[4] = 0.0;
   out_7241446563071138156[5] = 0.0;
   out_7241446563071138156[6] = 0.0;
   out_7241446563071138156[7] = 0.0;
   out_7241446563071138156[8] = 0.0;
   out_7241446563071138156[9] = 0.0;
   out_7241446563071138156[10] = 1.0;
   out_7241446563071138156[11] = 0.0;
   out_7241446563071138156[12] = 0.0;
   out_7241446563071138156[13] = 0.0;
   out_7241446563071138156[14] = 0.0;
   out_7241446563071138156[15] = 0.0;
   out_7241446563071138156[16] = 0.0;
   out_7241446563071138156[17] = 0.0;
   out_7241446563071138156[18] = 0.0;
   out_7241446563071138156[19] = 0.0;
   out_7241446563071138156[20] = 1.0;
   out_7241446563071138156[21] = 0.0;
   out_7241446563071138156[22] = 0.0;
   out_7241446563071138156[23] = 0.0;
   out_7241446563071138156[24] = 0.0;
   out_7241446563071138156[25] = 0.0;
   out_7241446563071138156[26] = 0.0;
   out_7241446563071138156[27] = 0.0;
   out_7241446563071138156[28] = 0.0;
   out_7241446563071138156[29] = 0.0;
   out_7241446563071138156[30] = 1.0;
   out_7241446563071138156[31] = 0.0;
   out_7241446563071138156[32] = 0.0;
   out_7241446563071138156[33] = 0.0;
   out_7241446563071138156[34] = 0.0;
   out_7241446563071138156[35] = 0.0;
   out_7241446563071138156[36] = 0.0;
   out_7241446563071138156[37] = 0.0;
   out_7241446563071138156[38] = 0.0;
   out_7241446563071138156[39] = 0.0;
   out_7241446563071138156[40] = 1.0;
   out_7241446563071138156[41] = 0.0;
   out_7241446563071138156[42] = 0.0;
   out_7241446563071138156[43] = 0.0;
   out_7241446563071138156[44] = 0.0;
   out_7241446563071138156[45] = 0.0;
   out_7241446563071138156[46] = 0.0;
   out_7241446563071138156[47] = 0.0;
   out_7241446563071138156[48] = 0.0;
   out_7241446563071138156[49] = 0.0;
   out_7241446563071138156[50] = 1.0;
   out_7241446563071138156[51] = 0.0;
   out_7241446563071138156[52] = 0.0;
   out_7241446563071138156[53] = 0.0;
   out_7241446563071138156[54] = 0.0;
   out_7241446563071138156[55] = 0.0;
   out_7241446563071138156[56] = 0.0;
   out_7241446563071138156[57] = 0.0;
   out_7241446563071138156[58] = 0.0;
   out_7241446563071138156[59] = 0.0;
   out_7241446563071138156[60] = 1.0;
   out_7241446563071138156[61] = 0.0;
   out_7241446563071138156[62] = 0.0;
   out_7241446563071138156[63] = 0.0;
   out_7241446563071138156[64] = 0.0;
   out_7241446563071138156[65] = 0.0;
   out_7241446563071138156[66] = 0.0;
   out_7241446563071138156[67] = 0.0;
   out_7241446563071138156[68] = 0.0;
   out_7241446563071138156[69] = 0.0;
   out_7241446563071138156[70] = 1.0;
   out_7241446563071138156[71] = 0.0;
   out_7241446563071138156[72] = 0.0;
   out_7241446563071138156[73] = 0.0;
   out_7241446563071138156[74] = 0.0;
   out_7241446563071138156[75] = 0.0;
   out_7241446563071138156[76] = 0.0;
   out_7241446563071138156[77] = 0.0;
   out_7241446563071138156[78] = 0.0;
   out_7241446563071138156[79] = 0.0;
   out_7241446563071138156[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_6655823260699430338) {
   out_6655823260699430338[0] = state[0];
   out_6655823260699430338[1] = state[1];
   out_6655823260699430338[2] = state[2];
   out_6655823260699430338[3] = state[3];
   out_6655823260699430338[4] = state[4];
   out_6655823260699430338[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_6655823260699430338[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_6655823260699430338[7] = state[7];
   out_6655823260699430338[8] = state[8];
}
void F_fun(double *state, double dt, double *out_5824487522042971605) {
   out_5824487522042971605[0] = 1;
   out_5824487522042971605[1] = 0;
   out_5824487522042971605[2] = 0;
   out_5824487522042971605[3] = 0;
   out_5824487522042971605[4] = 0;
   out_5824487522042971605[5] = 0;
   out_5824487522042971605[6] = 0;
   out_5824487522042971605[7] = 0;
   out_5824487522042971605[8] = 0;
   out_5824487522042971605[9] = 0;
   out_5824487522042971605[10] = 1;
   out_5824487522042971605[11] = 0;
   out_5824487522042971605[12] = 0;
   out_5824487522042971605[13] = 0;
   out_5824487522042971605[14] = 0;
   out_5824487522042971605[15] = 0;
   out_5824487522042971605[16] = 0;
   out_5824487522042971605[17] = 0;
   out_5824487522042971605[18] = 0;
   out_5824487522042971605[19] = 0;
   out_5824487522042971605[20] = 1;
   out_5824487522042971605[21] = 0;
   out_5824487522042971605[22] = 0;
   out_5824487522042971605[23] = 0;
   out_5824487522042971605[24] = 0;
   out_5824487522042971605[25] = 0;
   out_5824487522042971605[26] = 0;
   out_5824487522042971605[27] = 0;
   out_5824487522042971605[28] = 0;
   out_5824487522042971605[29] = 0;
   out_5824487522042971605[30] = 1;
   out_5824487522042971605[31] = 0;
   out_5824487522042971605[32] = 0;
   out_5824487522042971605[33] = 0;
   out_5824487522042971605[34] = 0;
   out_5824487522042971605[35] = 0;
   out_5824487522042971605[36] = 0;
   out_5824487522042971605[37] = 0;
   out_5824487522042971605[38] = 0;
   out_5824487522042971605[39] = 0;
   out_5824487522042971605[40] = 1;
   out_5824487522042971605[41] = 0;
   out_5824487522042971605[42] = 0;
   out_5824487522042971605[43] = 0;
   out_5824487522042971605[44] = 0;
   out_5824487522042971605[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_5824487522042971605[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_5824487522042971605[47] = -dt*stiffness_front*state[0]/state[1];
   out_5824487522042971605[48] = -dt*stiffness_front*state[0]/state[1];
   out_5824487522042971605[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_5824487522042971605[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_5824487522042971605[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_5824487522042971605[52] = dt*stiffness_front*state[0]/state[1];
   out_5824487522042971605[53] = -9.8100000000000005*dt;
   out_5824487522042971605[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_5824487522042971605[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_5824487522042971605[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_5824487522042971605[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_5824487522042971605[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_5824487522042971605[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_5824487522042971605[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_5824487522042971605[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_5824487522042971605[62] = 0;
   out_5824487522042971605[63] = 0;
   out_5824487522042971605[64] = 0;
   out_5824487522042971605[65] = 0;
   out_5824487522042971605[66] = 0;
   out_5824487522042971605[67] = 0;
   out_5824487522042971605[68] = 0;
   out_5824487522042971605[69] = 0;
   out_5824487522042971605[70] = 1;
   out_5824487522042971605[71] = 0;
   out_5824487522042971605[72] = 0;
   out_5824487522042971605[73] = 0;
   out_5824487522042971605[74] = 0;
   out_5824487522042971605[75] = 0;
   out_5824487522042971605[76] = 0;
   out_5824487522042971605[77] = 0;
   out_5824487522042971605[78] = 0;
   out_5824487522042971605[79] = 0;
   out_5824487522042971605[80] = 1;
}
void h_25(double *state, double *unused, double *out_7924053897492147072) {
   out_7924053897492147072[0] = state[6];
}
void H_25(double *state, double *unused, double *out_5094287625793757744) {
   out_5094287625793757744[0] = 0;
   out_5094287625793757744[1] = 0;
   out_5094287625793757744[2] = 0;
   out_5094287625793757744[3] = 0;
   out_5094287625793757744[4] = 0;
   out_5094287625793757744[5] = 0;
   out_5094287625793757744[6] = 1;
   out_5094287625793757744[7] = 0;
   out_5094287625793757744[8] = 0;
}
void h_24(double *state, double *unused, double *out_5994745403741343002) {
   out_5994745403741343002[0] = state[4];
   out_5994745403741343002[1] = state[5];
}
void H_24(double *state, double *unused, double *out_4124391261846598647) {
   out_4124391261846598647[0] = 0;
   out_4124391261846598647[1] = 0;
   out_4124391261846598647[2] = 0;
   out_4124391261846598647[3] = 0;
   out_4124391261846598647[4] = 1;
   out_4124391261846598647[5] = 0;
   out_4124391261846598647[6] = 0;
   out_4124391261846598647[7] = 0;
   out_4124391261846598647[8] = 0;
   out_4124391261846598647[9] = 0;
   out_4124391261846598647[10] = 0;
   out_4124391261846598647[11] = 0;
   out_4124391261846598647[12] = 0;
   out_4124391261846598647[13] = 0;
   out_4124391261846598647[14] = 1;
   out_4124391261846598647[15] = 0;
   out_4124391261846598647[16] = 0;
   out_4124391261846598647[17] = 0;
}
void h_30(double *state, double *unused, double *out_2641417525463355359) {
   out_2641417525463355359[0] = state[4];
}
void H_30(double *state, double *unused, double *out_4964948678650517674) {
   out_4964948678650517674[0] = 0;
   out_4964948678650517674[1] = 0;
   out_4964948678650517674[2] = 0;
   out_4964948678650517674[3] = 0;
   out_4964948678650517674[4] = 1;
   out_4964948678650517674[5] = 0;
   out_4964948678650517674[6] = 0;
   out_4964948678650517674[7] = 0;
   out_4964948678650517674[8] = 0;
}
void h_26(double *state, double *unused, double *out_8390028774958219529) {
   out_8390028774958219529[0] = state[7];
}
void H_26(double *state, double *unused, double *out_1352784306919701520) {
   out_1352784306919701520[0] = 0;
   out_1352784306919701520[1] = 0;
   out_1352784306919701520[2] = 0;
   out_1352784306919701520[3] = 0;
   out_1352784306919701520[4] = 0;
   out_1352784306919701520[5] = 0;
   out_1352784306919701520[6] = 0;
   out_1352784306919701520[7] = 1;
   out_1352784306919701520[8] = 0;
}
void h_27(double *state, double *unused, double *out_2438969866151314617) {
   out_2438969866151314617[0] = state[3];
}
void H_27(double *state, double *unused, double *out_2790185366850092763) {
   out_2790185366850092763[0] = 0;
   out_2790185366850092763[1] = 0;
   out_2790185366850092763[2] = 0;
   out_2790185366850092763[3] = 1;
   out_2790185366850092763[4] = 0;
   out_2790185366850092763[5] = 0;
   out_2790185366850092763[6] = 0;
   out_2790185366850092763[7] = 0;
   out_2790185366850092763[8] = 0;
}
void h_29(double *state, double *unused, double *out_6076419394405336967) {
   out_6076419394405336967[0] = state[1];
}
void H_29(double *state, double *unused, double *out_1076822639980541730) {
   out_1076822639980541730[0] = 0;
   out_1076822639980541730[1] = 1;
   out_1076822639980541730[2] = 0;
   out_1076822639980541730[3] = 0;
   out_1076822639980541730[4] = 0;
   out_1076822639980541730[5] = 0;
   out_1076822639980541730[6] = 0;
   out_1076822639980541730[7] = 0;
   out_1076822639980541730[8] = 0;
}
void h_28(double *state, double *unused, double *out_8081699737232271452) {
   out_8081699737232271452[0] = state[0];
}
void H_28(double *state, double *unused, double *out_4005576377088988844) {
   out_4005576377088988844[0] = 1;
   out_4005576377088988844[1] = 0;
   out_4005576377088988844[2] = 0;
   out_4005576377088988844[3] = 0;
   out_4005576377088988844[4] = 0;
   out_4005576377088988844[5] = 0;
   out_4005576377088988844[6] = 0;
   out_4005576377088988844[7] = 0;
   out_4005576377088988844[8] = 0;
}
void h_31(double *state, double *unused, double *out_4976327907136662111) {
   out_4976327907136662111[0] = state[8];
}
void H_31(double *state, double *unused, double *out_5124933587670718172) {
   out_5124933587670718172[0] = 0;
   out_5124933587670718172[1] = 0;
   out_5124933587670718172[2] = 0;
   out_5124933587670718172[3] = 0;
   out_5124933587670718172[4] = 0;
   out_5124933587670718172[5] = 0;
   out_5124933587670718172[6] = 0;
   out_5124933587670718172[7] = 0;
   out_5124933587670718172[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_7794589300824606592) {
  err_fun(nom_x, delta_x, out_7794589300824606592);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_6524974622896966785) {
  inv_err_fun(nom_x, true_x, out_6524974622896966785);
}
void car_H_mod_fun(double *state, double *out_7241446563071138156) {
  H_mod_fun(state, out_7241446563071138156);
}
void car_f_fun(double *state, double dt, double *out_6655823260699430338) {
  f_fun(state,  dt, out_6655823260699430338);
}
void car_F_fun(double *state, double dt, double *out_5824487522042971605) {
  F_fun(state,  dt, out_5824487522042971605);
}
void car_h_25(double *state, double *unused, double *out_7924053897492147072) {
  h_25(state, unused, out_7924053897492147072);
}
void car_H_25(double *state, double *unused, double *out_5094287625793757744) {
  H_25(state, unused, out_5094287625793757744);
}
void car_h_24(double *state, double *unused, double *out_5994745403741343002) {
  h_24(state, unused, out_5994745403741343002);
}
void car_H_24(double *state, double *unused, double *out_4124391261846598647) {
  H_24(state, unused, out_4124391261846598647);
}
void car_h_30(double *state, double *unused, double *out_2641417525463355359) {
  h_30(state, unused, out_2641417525463355359);
}
void car_H_30(double *state, double *unused, double *out_4964948678650517674) {
  H_30(state, unused, out_4964948678650517674);
}
void car_h_26(double *state, double *unused, double *out_8390028774958219529) {
  h_26(state, unused, out_8390028774958219529);
}
void car_H_26(double *state, double *unused, double *out_1352784306919701520) {
  H_26(state, unused, out_1352784306919701520);
}
void car_h_27(double *state, double *unused, double *out_2438969866151314617) {
  h_27(state, unused, out_2438969866151314617);
}
void car_H_27(double *state, double *unused, double *out_2790185366850092763) {
  H_27(state, unused, out_2790185366850092763);
}
void car_h_29(double *state, double *unused, double *out_6076419394405336967) {
  h_29(state, unused, out_6076419394405336967);
}
void car_H_29(double *state, double *unused, double *out_1076822639980541730) {
  H_29(state, unused, out_1076822639980541730);
}
void car_h_28(double *state, double *unused, double *out_8081699737232271452) {
  h_28(state, unused, out_8081699737232271452);
}
void car_H_28(double *state, double *unused, double *out_4005576377088988844) {
  H_28(state, unused, out_4005576377088988844);
}
void car_h_31(double *state, double *unused, double *out_4976327907136662111) {
  h_31(state, unused, out_4976327907136662111);
}
void car_H_31(double *state, double *unused, double *out_5124933587670718172) {
  H_31(state, unused, out_5124933587670718172);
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
