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
void err_fun(double *nom_x, double *delta_x, double *out_6903869213992382516) {
   out_6903869213992382516[0] = delta_x[0] + nom_x[0];
   out_6903869213992382516[1] = delta_x[1] + nom_x[1];
   out_6903869213992382516[2] = delta_x[2] + nom_x[2];
   out_6903869213992382516[3] = delta_x[3] + nom_x[3];
   out_6903869213992382516[4] = delta_x[4] + nom_x[4];
   out_6903869213992382516[5] = delta_x[5] + nom_x[5];
   out_6903869213992382516[6] = delta_x[6] + nom_x[6];
   out_6903869213992382516[7] = delta_x[7] + nom_x[7];
   out_6903869213992382516[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_1205518368799759587) {
   out_1205518368799759587[0] = -nom_x[0] + true_x[0];
   out_1205518368799759587[1] = -nom_x[1] + true_x[1];
   out_1205518368799759587[2] = -nom_x[2] + true_x[2];
   out_1205518368799759587[3] = -nom_x[3] + true_x[3];
   out_1205518368799759587[4] = -nom_x[4] + true_x[4];
   out_1205518368799759587[5] = -nom_x[5] + true_x[5];
   out_1205518368799759587[6] = -nom_x[6] + true_x[6];
   out_1205518368799759587[7] = -nom_x[7] + true_x[7];
   out_1205518368799759587[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_310920592985976419) {
   out_310920592985976419[0] = 1.0;
   out_310920592985976419[1] = 0.0;
   out_310920592985976419[2] = 0.0;
   out_310920592985976419[3] = 0.0;
   out_310920592985976419[4] = 0.0;
   out_310920592985976419[5] = 0.0;
   out_310920592985976419[6] = 0.0;
   out_310920592985976419[7] = 0.0;
   out_310920592985976419[8] = 0.0;
   out_310920592985976419[9] = 0.0;
   out_310920592985976419[10] = 1.0;
   out_310920592985976419[11] = 0.0;
   out_310920592985976419[12] = 0.0;
   out_310920592985976419[13] = 0.0;
   out_310920592985976419[14] = 0.0;
   out_310920592985976419[15] = 0.0;
   out_310920592985976419[16] = 0.0;
   out_310920592985976419[17] = 0.0;
   out_310920592985976419[18] = 0.0;
   out_310920592985976419[19] = 0.0;
   out_310920592985976419[20] = 1.0;
   out_310920592985976419[21] = 0.0;
   out_310920592985976419[22] = 0.0;
   out_310920592985976419[23] = 0.0;
   out_310920592985976419[24] = 0.0;
   out_310920592985976419[25] = 0.0;
   out_310920592985976419[26] = 0.0;
   out_310920592985976419[27] = 0.0;
   out_310920592985976419[28] = 0.0;
   out_310920592985976419[29] = 0.0;
   out_310920592985976419[30] = 1.0;
   out_310920592985976419[31] = 0.0;
   out_310920592985976419[32] = 0.0;
   out_310920592985976419[33] = 0.0;
   out_310920592985976419[34] = 0.0;
   out_310920592985976419[35] = 0.0;
   out_310920592985976419[36] = 0.0;
   out_310920592985976419[37] = 0.0;
   out_310920592985976419[38] = 0.0;
   out_310920592985976419[39] = 0.0;
   out_310920592985976419[40] = 1.0;
   out_310920592985976419[41] = 0.0;
   out_310920592985976419[42] = 0.0;
   out_310920592985976419[43] = 0.0;
   out_310920592985976419[44] = 0.0;
   out_310920592985976419[45] = 0.0;
   out_310920592985976419[46] = 0.0;
   out_310920592985976419[47] = 0.0;
   out_310920592985976419[48] = 0.0;
   out_310920592985976419[49] = 0.0;
   out_310920592985976419[50] = 1.0;
   out_310920592985976419[51] = 0.0;
   out_310920592985976419[52] = 0.0;
   out_310920592985976419[53] = 0.0;
   out_310920592985976419[54] = 0.0;
   out_310920592985976419[55] = 0.0;
   out_310920592985976419[56] = 0.0;
   out_310920592985976419[57] = 0.0;
   out_310920592985976419[58] = 0.0;
   out_310920592985976419[59] = 0.0;
   out_310920592985976419[60] = 1.0;
   out_310920592985976419[61] = 0.0;
   out_310920592985976419[62] = 0.0;
   out_310920592985976419[63] = 0.0;
   out_310920592985976419[64] = 0.0;
   out_310920592985976419[65] = 0.0;
   out_310920592985976419[66] = 0.0;
   out_310920592985976419[67] = 0.0;
   out_310920592985976419[68] = 0.0;
   out_310920592985976419[69] = 0.0;
   out_310920592985976419[70] = 1.0;
   out_310920592985976419[71] = 0.0;
   out_310920592985976419[72] = 0.0;
   out_310920592985976419[73] = 0.0;
   out_310920592985976419[74] = 0.0;
   out_310920592985976419[75] = 0.0;
   out_310920592985976419[76] = 0.0;
   out_310920592985976419[77] = 0.0;
   out_310920592985976419[78] = 0.0;
   out_310920592985976419[79] = 0.0;
   out_310920592985976419[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_2910890062515795914) {
   out_2910890062515795914[0] = state[0];
   out_2910890062515795914[1] = state[1];
   out_2910890062515795914[2] = state[2];
   out_2910890062515795914[3] = state[3];
   out_2910890062515795914[4] = state[4];
   out_2910890062515795914[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_2910890062515795914[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_2910890062515795914[7] = state[7];
   out_2910890062515795914[8] = state[8];
}
void F_fun(double *state, double dt, double *out_677691211630031018) {
   out_677691211630031018[0] = 1;
   out_677691211630031018[1] = 0;
   out_677691211630031018[2] = 0;
   out_677691211630031018[3] = 0;
   out_677691211630031018[4] = 0;
   out_677691211630031018[5] = 0;
   out_677691211630031018[6] = 0;
   out_677691211630031018[7] = 0;
   out_677691211630031018[8] = 0;
   out_677691211630031018[9] = 0;
   out_677691211630031018[10] = 1;
   out_677691211630031018[11] = 0;
   out_677691211630031018[12] = 0;
   out_677691211630031018[13] = 0;
   out_677691211630031018[14] = 0;
   out_677691211630031018[15] = 0;
   out_677691211630031018[16] = 0;
   out_677691211630031018[17] = 0;
   out_677691211630031018[18] = 0;
   out_677691211630031018[19] = 0;
   out_677691211630031018[20] = 1;
   out_677691211630031018[21] = 0;
   out_677691211630031018[22] = 0;
   out_677691211630031018[23] = 0;
   out_677691211630031018[24] = 0;
   out_677691211630031018[25] = 0;
   out_677691211630031018[26] = 0;
   out_677691211630031018[27] = 0;
   out_677691211630031018[28] = 0;
   out_677691211630031018[29] = 0;
   out_677691211630031018[30] = 1;
   out_677691211630031018[31] = 0;
   out_677691211630031018[32] = 0;
   out_677691211630031018[33] = 0;
   out_677691211630031018[34] = 0;
   out_677691211630031018[35] = 0;
   out_677691211630031018[36] = 0;
   out_677691211630031018[37] = 0;
   out_677691211630031018[38] = 0;
   out_677691211630031018[39] = 0;
   out_677691211630031018[40] = 1;
   out_677691211630031018[41] = 0;
   out_677691211630031018[42] = 0;
   out_677691211630031018[43] = 0;
   out_677691211630031018[44] = 0;
   out_677691211630031018[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_677691211630031018[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_677691211630031018[47] = -dt*stiffness_front*state[0]/state[1];
   out_677691211630031018[48] = -dt*stiffness_front*state[0]/state[1];
   out_677691211630031018[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_677691211630031018[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_677691211630031018[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_677691211630031018[52] = dt*stiffness_front*state[0]/state[1];
   out_677691211630031018[53] = -9.8100000000000005*dt;
   out_677691211630031018[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_677691211630031018[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_677691211630031018[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_677691211630031018[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_677691211630031018[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_677691211630031018[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_677691211630031018[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_677691211630031018[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_677691211630031018[62] = 0;
   out_677691211630031018[63] = 0;
   out_677691211630031018[64] = 0;
   out_677691211630031018[65] = 0;
   out_677691211630031018[66] = 0;
   out_677691211630031018[67] = 0;
   out_677691211630031018[68] = 0;
   out_677691211630031018[69] = 0;
   out_677691211630031018[70] = 1;
   out_677691211630031018[71] = 0;
   out_677691211630031018[72] = 0;
   out_677691211630031018[73] = 0;
   out_677691211630031018[74] = 0;
   out_677691211630031018[75] = 0;
   out_677691211630031018[76] = 0;
   out_677691211630031018[77] = 0;
   out_677691211630031018[78] = 0;
   out_677691211630031018[79] = 0;
   out_677691211630031018[80] = 1;
}
void h_25(double *state, double *unused, double *out_1989847233532852723) {
   out_1989847233532852723[0] = state[6];
}
void H_25(double *state, double *unused, double *out_3212128045659388729) {
   out_3212128045659388729[0] = 0;
   out_3212128045659388729[1] = 0;
   out_3212128045659388729[2] = 0;
   out_3212128045659388729[3] = 0;
   out_3212128045659388729[4] = 0;
   out_3212128045659388729[5] = 0;
   out_3212128045659388729[6] = 1;
   out_3212128045659388729[7] = 0;
   out_3212128045659388729[8] = 0;
}
void h_24(double *state, double *unused, double *out_5591373134013151191) {
   out_5591373134013151191[0] = state[4];
   out_5591373134013151191[1] = state[5];
}
void H_24(double *state, double *unused, double *out_345797553142934407) {
   out_345797553142934407[0] = 0;
   out_345797553142934407[1] = 0;
   out_345797553142934407[2] = 0;
   out_345797553142934407[3] = 0;
   out_345797553142934407[4] = 1;
   out_345797553142934407[5] = 0;
   out_345797553142934407[6] = 0;
   out_345797553142934407[7] = 0;
   out_345797553142934407[8] = 0;
   out_345797553142934407[9] = 0;
   out_345797553142934407[10] = 0;
   out_345797553142934407[11] = 0;
   out_345797553142934407[12] = 0;
   out_345797553142934407[13] = 0;
   out_345797553142934407[14] = 1;
   out_345797553142934407[15] = 0;
   out_345797553142934407[16] = 0;
   out_345797553142934407[17] = 0;
}
void h_30(double *state, double *unused, double *out_8249400094093792043) {
   out_8249400094093792043[0] = state[4];
}
void H_30(double *state, double *unused, double *out_3704562295832228026) {
   out_3704562295832228026[0] = 0;
   out_3704562295832228026[1] = 0;
   out_3704562295832228026[2] = 0;
   out_3704562295832228026[3] = 0;
   out_3704562295832228026[4] = 1;
   out_3704562295832228026[5] = 0;
   out_3704562295832228026[6] = 0;
   out_3704562295832228026[7] = 0;
   out_3704562295832228026[8] = 0;
}
void h_26(double *state, double *unused, double *out_3194581275822693794) {
   out_3194581275822693794[0] = state[7];
}
void H_26(double *state, double *unused, double *out_6953631364533444953) {
   out_6953631364533444953[0] = 0;
   out_6953631364533444953[1] = 0;
   out_6953631364533444953[2] = 0;
   out_6953631364533444953[3] = 0;
   out_6953631364533444953[4] = 0;
   out_6953631364533444953[5] = 0;
   out_6953631364533444953[6] = 0;
   out_6953631364533444953[7] = 1;
   out_6953631364533444953[8] = 0;
}
void h_27(double *state, double *unused, double *out_7030696178907623719) {
   out_7030696178907623719[0] = state[3];
}
void H_27(double *state, double *unused, double *out_1529798984031803115) {
   out_1529798984031803115[0] = 0;
   out_1529798984031803115[1] = 0;
   out_1529798984031803115[2] = 0;
   out_1529798984031803115[3] = 1;
   out_1529798984031803115[4] = 0;
   out_1529798984031803115[5] = 0;
   out_1529798984031803115[6] = 0;
   out_1529798984031803115[7] = 0;
   out_1529798984031803115[8] = 0;
}
void h_29(double *state, double *unused, double *out_6873509510556494574) {
   out_6873509510556494574[0] = state[1];
}
void H_29(double *state, double *unused, double *out_183563742837747918) {
   out_183563742837747918[0] = 0;
   out_183563742837747918[1] = 1;
   out_183563742837747918[2] = 0;
   out_183563742837747918[3] = 0;
   out_183563742837747918[4] = 0;
   out_183563742837747918[5] = 0;
   out_183563742837747918[6] = 0;
   out_183563742837747918[7] = 0;
   out_183563742837747918[8] = 0;
}
void h_28(double *state, double *unused, double *out_6414374627141082252) {
   out_6414374627141082252[0] = state[0];
}
void H_28(double *state, double *unused, double *out_5265962759907278492) {
   out_5265962759907278492[0] = 1;
   out_5265962759907278492[1] = 0;
   out_5265962759907278492[2] = 0;
   out_5265962759907278492[3] = 0;
   out_5265962759907278492[4] = 0;
   out_5265962759907278492[5] = 0;
   out_5265962759907278492[6] = 0;
   out_5265962759907278492[7] = 0;
   out_5265962759907278492[8] = 0;
}
void h_31(double *state, double *unused, double *out_1832660565181723578) {
   out_1832660565181723578[0] = state[8];
}
void H_31(double *state, double *unused, double *out_3181482083782428301) {
   out_3181482083782428301[0] = 0;
   out_3181482083782428301[1] = 0;
   out_3181482083782428301[2] = 0;
   out_3181482083782428301[3] = 0;
   out_3181482083782428301[4] = 0;
   out_3181482083782428301[5] = 0;
   out_3181482083782428301[6] = 0;
   out_3181482083782428301[7] = 0;
   out_3181482083782428301[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_6903869213992382516) {
  err_fun(nom_x, delta_x, out_6903869213992382516);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_1205518368799759587) {
  inv_err_fun(nom_x, true_x, out_1205518368799759587);
}
void car_H_mod_fun(double *state, double *out_310920592985976419) {
  H_mod_fun(state, out_310920592985976419);
}
void car_f_fun(double *state, double dt, double *out_2910890062515795914) {
  f_fun(state,  dt, out_2910890062515795914);
}
void car_F_fun(double *state, double dt, double *out_677691211630031018) {
  F_fun(state,  dt, out_677691211630031018);
}
void car_h_25(double *state, double *unused, double *out_1989847233532852723) {
  h_25(state, unused, out_1989847233532852723);
}
void car_H_25(double *state, double *unused, double *out_3212128045659388729) {
  H_25(state, unused, out_3212128045659388729);
}
void car_h_24(double *state, double *unused, double *out_5591373134013151191) {
  h_24(state, unused, out_5591373134013151191);
}
void car_H_24(double *state, double *unused, double *out_345797553142934407) {
  H_24(state, unused, out_345797553142934407);
}
void car_h_30(double *state, double *unused, double *out_8249400094093792043) {
  h_30(state, unused, out_8249400094093792043);
}
void car_H_30(double *state, double *unused, double *out_3704562295832228026) {
  H_30(state, unused, out_3704562295832228026);
}
void car_h_26(double *state, double *unused, double *out_3194581275822693794) {
  h_26(state, unused, out_3194581275822693794);
}
void car_H_26(double *state, double *unused, double *out_6953631364533444953) {
  H_26(state, unused, out_6953631364533444953);
}
void car_h_27(double *state, double *unused, double *out_7030696178907623719) {
  h_27(state, unused, out_7030696178907623719);
}
void car_H_27(double *state, double *unused, double *out_1529798984031803115) {
  H_27(state, unused, out_1529798984031803115);
}
void car_h_29(double *state, double *unused, double *out_6873509510556494574) {
  h_29(state, unused, out_6873509510556494574);
}
void car_H_29(double *state, double *unused, double *out_183563742837747918) {
  H_29(state, unused, out_183563742837747918);
}
void car_h_28(double *state, double *unused, double *out_6414374627141082252) {
  h_28(state, unused, out_6414374627141082252);
}
void car_H_28(double *state, double *unused, double *out_5265962759907278492) {
  H_28(state, unused, out_5265962759907278492);
}
void car_h_31(double *state, double *unused, double *out_1832660565181723578) {
  h_31(state, unused, out_1832660565181723578);
}
void car_H_31(double *state, double *unused, double *out_3181482083782428301) {
  H_31(state, unused, out_3181482083782428301);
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
