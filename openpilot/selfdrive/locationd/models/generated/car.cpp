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
void err_fun(double *nom_x, double *delta_x, double *out_7266420784197152941) {
   out_7266420784197152941[0] = delta_x[0] + nom_x[0];
   out_7266420784197152941[1] = delta_x[1] + nom_x[1];
   out_7266420784197152941[2] = delta_x[2] + nom_x[2];
   out_7266420784197152941[3] = delta_x[3] + nom_x[3];
   out_7266420784197152941[4] = delta_x[4] + nom_x[4];
   out_7266420784197152941[5] = delta_x[5] + nom_x[5];
   out_7266420784197152941[6] = delta_x[6] + nom_x[6];
   out_7266420784197152941[7] = delta_x[7] + nom_x[7];
   out_7266420784197152941[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_5136974044776597142) {
   out_5136974044776597142[0] = -nom_x[0] + true_x[0];
   out_5136974044776597142[1] = -nom_x[1] + true_x[1];
   out_5136974044776597142[2] = -nom_x[2] + true_x[2];
   out_5136974044776597142[3] = -nom_x[3] + true_x[3];
   out_5136974044776597142[4] = -nom_x[4] + true_x[4];
   out_5136974044776597142[5] = -nom_x[5] + true_x[5];
   out_5136974044776597142[6] = -nom_x[6] + true_x[6];
   out_5136974044776597142[7] = -nom_x[7] + true_x[7];
   out_5136974044776597142[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_2834924867196360260) {
   out_2834924867196360260[0] = 1.0;
   out_2834924867196360260[1] = 0.0;
   out_2834924867196360260[2] = 0.0;
   out_2834924867196360260[3] = 0.0;
   out_2834924867196360260[4] = 0.0;
   out_2834924867196360260[5] = 0.0;
   out_2834924867196360260[6] = 0.0;
   out_2834924867196360260[7] = 0.0;
   out_2834924867196360260[8] = 0.0;
   out_2834924867196360260[9] = 0.0;
   out_2834924867196360260[10] = 1.0;
   out_2834924867196360260[11] = 0.0;
   out_2834924867196360260[12] = 0.0;
   out_2834924867196360260[13] = 0.0;
   out_2834924867196360260[14] = 0.0;
   out_2834924867196360260[15] = 0.0;
   out_2834924867196360260[16] = 0.0;
   out_2834924867196360260[17] = 0.0;
   out_2834924867196360260[18] = 0.0;
   out_2834924867196360260[19] = 0.0;
   out_2834924867196360260[20] = 1.0;
   out_2834924867196360260[21] = 0.0;
   out_2834924867196360260[22] = 0.0;
   out_2834924867196360260[23] = 0.0;
   out_2834924867196360260[24] = 0.0;
   out_2834924867196360260[25] = 0.0;
   out_2834924867196360260[26] = 0.0;
   out_2834924867196360260[27] = 0.0;
   out_2834924867196360260[28] = 0.0;
   out_2834924867196360260[29] = 0.0;
   out_2834924867196360260[30] = 1.0;
   out_2834924867196360260[31] = 0.0;
   out_2834924867196360260[32] = 0.0;
   out_2834924867196360260[33] = 0.0;
   out_2834924867196360260[34] = 0.0;
   out_2834924867196360260[35] = 0.0;
   out_2834924867196360260[36] = 0.0;
   out_2834924867196360260[37] = 0.0;
   out_2834924867196360260[38] = 0.0;
   out_2834924867196360260[39] = 0.0;
   out_2834924867196360260[40] = 1.0;
   out_2834924867196360260[41] = 0.0;
   out_2834924867196360260[42] = 0.0;
   out_2834924867196360260[43] = 0.0;
   out_2834924867196360260[44] = 0.0;
   out_2834924867196360260[45] = 0.0;
   out_2834924867196360260[46] = 0.0;
   out_2834924867196360260[47] = 0.0;
   out_2834924867196360260[48] = 0.0;
   out_2834924867196360260[49] = 0.0;
   out_2834924867196360260[50] = 1.0;
   out_2834924867196360260[51] = 0.0;
   out_2834924867196360260[52] = 0.0;
   out_2834924867196360260[53] = 0.0;
   out_2834924867196360260[54] = 0.0;
   out_2834924867196360260[55] = 0.0;
   out_2834924867196360260[56] = 0.0;
   out_2834924867196360260[57] = 0.0;
   out_2834924867196360260[58] = 0.0;
   out_2834924867196360260[59] = 0.0;
   out_2834924867196360260[60] = 1.0;
   out_2834924867196360260[61] = 0.0;
   out_2834924867196360260[62] = 0.0;
   out_2834924867196360260[63] = 0.0;
   out_2834924867196360260[64] = 0.0;
   out_2834924867196360260[65] = 0.0;
   out_2834924867196360260[66] = 0.0;
   out_2834924867196360260[67] = 0.0;
   out_2834924867196360260[68] = 0.0;
   out_2834924867196360260[69] = 0.0;
   out_2834924867196360260[70] = 1.0;
   out_2834924867196360260[71] = 0.0;
   out_2834924867196360260[72] = 0.0;
   out_2834924867196360260[73] = 0.0;
   out_2834924867196360260[74] = 0.0;
   out_2834924867196360260[75] = 0.0;
   out_2834924867196360260[76] = 0.0;
   out_2834924867196360260[77] = 0.0;
   out_2834924867196360260[78] = 0.0;
   out_2834924867196360260[79] = 0.0;
   out_2834924867196360260[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_8838791935937068346) {
   out_8838791935937068346[0] = state[0];
   out_8838791935937068346[1] = state[1];
   out_8838791935937068346[2] = state[2];
   out_8838791935937068346[3] = state[3];
   out_8838791935937068346[4] = state[4];
   out_8838791935937068346[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_8838791935937068346[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_8838791935937068346[7] = state[7];
   out_8838791935937068346[8] = state[8];
}
void F_fun(double *state, double dt, double *out_2823205363225030958) {
   out_2823205363225030958[0] = 1;
   out_2823205363225030958[1] = 0;
   out_2823205363225030958[2] = 0;
   out_2823205363225030958[3] = 0;
   out_2823205363225030958[4] = 0;
   out_2823205363225030958[5] = 0;
   out_2823205363225030958[6] = 0;
   out_2823205363225030958[7] = 0;
   out_2823205363225030958[8] = 0;
   out_2823205363225030958[9] = 0;
   out_2823205363225030958[10] = 1;
   out_2823205363225030958[11] = 0;
   out_2823205363225030958[12] = 0;
   out_2823205363225030958[13] = 0;
   out_2823205363225030958[14] = 0;
   out_2823205363225030958[15] = 0;
   out_2823205363225030958[16] = 0;
   out_2823205363225030958[17] = 0;
   out_2823205363225030958[18] = 0;
   out_2823205363225030958[19] = 0;
   out_2823205363225030958[20] = 1;
   out_2823205363225030958[21] = 0;
   out_2823205363225030958[22] = 0;
   out_2823205363225030958[23] = 0;
   out_2823205363225030958[24] = 0;
   out_2823205363225030958[25] = 0;
   out_2823205363225030958[26] = 0;
   out_2823205363225030958[27] = 0;
   out_2823205363225030958[28] = 0;
   out_2823205363225030958[29] = 0;
   out_2823205363225030958[30] = 1;
   out_2823205363225030958[31] = 0;
   out_2823205363225030958[32] = 0;
   out_2823205363225030958[33] = 0;
   out_2823205363225030958[34] = 0;
   out_2823205363225030958[35] = 0;
   out_2823205363225030958[36] = 0;
   out_2823205363225030958[37] = 0;
   out_2823205363225030958[38] = 0;
   out_2823205363225030958[39] = 0;
   out_2823205363225030958[40] = 1;
   out_2823205363225030958[41] = 0;
   out_2823205363225030958[42] = 0;
   out_2823205363225030958[43] = 0;
   out_2823205363225030958[44] = 0;
   out_2823205363225030958[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_2823205363225030958[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_2823205363225030958[47] = -dt*stiffness_front*state[0]/state[1];
   out_2823205363225030958[48] = -dt*stiffness_front*state[0]/state[1];
   out_2823205363225030958[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_2823205363225030958[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_2823205363225030958[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_2823205363225030958[52] = dt*stiffness_front*state[0]/state[1];
   out_2823205363225030958[53] = -9.8100000000000005*dt;
   out_2823205363225030958[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_2823205363225030958[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_2823205363225030958[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_2823205363225030958[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_2823205363225030958[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_2823205363225030958[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_2823205363225030958[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_2823205363225030958[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_2823205363225030958[62] = 0;
   out_2823205363225030958[63] = 0;
   out_2823205363225030958[64] = 0;
   out_2823205363225030958[65] = 0;
   out_2823205363225030958[66] = 0;
   out_2823205363225030958[67] = 0;
   out_2823205363225030958[68] = 0;
   out_2823205363225030958[69] = 0;
   out_2823205363225030958[70] = 1;
   out_2823205363225030958[71] = 0;
   out_2823205363225030958[72] = 0;
   out_2823205363225030958[73] = 0;
   out_2823205363225030958[74] = 0;
   out_2823205363225030958[75] = 0;
   out_2823205363225030958[76] = 0;
   out_2823205363225030958[77] = 0;
   out_2823205363225030958[78] = 0;
   out_2823205363225030958[79] = 0;
   out_2823205363225030958[80] = 1;
}
void h_25(double *state, double *unused, double *out_1947510049409058301) {
   out_1947510049409058301[0] = state[6];
}
void H_25(double *state, double *unused, double *out_1885803945167878051) {
   out_1885803945167878051[0] = 0;
   out_1885803945167878051[1] = 0;
   out_1885803945167878051[2] = 0;
   out_1885803945167878051[3] = 0;
   out_1885803945167878051[4] = 0;
   out_1885803945167878051[5] = 0;
   out_1885803945167878051[6] = 1;
   out_1885803945167878051[7] = 0;
   out_1885803945167878051[8] = 0;
}
void h_24(double *state, double *unused, double *out_4972036228530879913) {
   out_4972036228530879913[0] = state[4];
   out_4972036228530879913[1] = state[5];
}
void H_24(double *state, double *unused, double *out_1672121653634445085) {
   out_1672121653634445085[0] = 0;
   out_1672121653634445085[1] = 0;
   out_1672121653634445085[2] = 0;
   out_1672121653634445085[3] = 0;
   out_1672121653634445085[4] = 1;
   out_1672121653634445085[5] = 0;
   out_1672121653634445085[6] = 0;
   out_1672121653634445085[7] = 0;
   out_1672121653634445085[8] = 0;
   out_1672121653634445085[9] = 0;
   out_1672121653634445085[10] = 0;
   out_1672121653634445085[11] = 0;
   out_1672121653634445085[12] = 0;
   out_1672121653634445085[13] = 0;
   out_1672121653634445085[14] = 1;
   out_1672121653634445085[15] = 0;
   out_1672121653634445085[16] = 0;
   out_1672121653634445085[17] = 0;
}
void h_30(double *state, double *unused, double *out_8735968767479820874) {
   out_8735968767479820874[0] = state[4];
}
void H_30(double *state, double *unused, double *out_2015142892311118121) {
   out_2015142892311118121[0] = 0;
   out_2015142892311118121[1] = 0;
   out_2015142892311118121[2] = 0;
   out_2015142892311118121[3] = 0;
   out_2015142892311118121[4] = 1;
   out_2015142892311118121[5] = 0;
   out_2015142892311118121[6] = 0;
   out_2015142892311118121[7] = 0;
   out_2015142892311118121[8] = 0;
}
void h_26(double *state, double *unused, double *out_8132652882803343357) {
   out_8132652882803343357[0] = state[7];
}
void H_26(double *state, double *unused, double *out_5627307264041934275) {
   out_5627307264041934275[0] = 0;
   out_5627307264041934275[1] = 0;
   out_5627307264041934275[2] = 0;
   out_5627307264041934275[3] = 0;
   out_5627307264041934275[4] = 0;
   out_5627307264041934275[5] = 0;
   out_5627307264041934275[6] = 0;
   out_5627307264041934275[7] = 1;
   out_5627307264041934275[8] = 0;
}
void h_27(double *state, double *unused, double *out_4984296100853390986) {
   out_4984296100853390986[0] = state[3];
}
void H_27(double *state, double *unused, double *out_4189906204111543032) {
   out_4189906204111543032[0] = 0;
   out_4189906204111543032[1] = 0;
   out_4189906204111543032[2] = 0;
   out_4189906204111543032[3] = 1;
   out_4189906204111543032[4] = 0;
   out_4189906204111543032[5] = 0;
   out_4189906204111543032[6] = 0;
   out_4189906204111543032[7] = 0;
   out_4189906204111543032[8] = 0;
}
void h_29(double *state, double *unused, double *out_4709102038568885097) {
   out_4709102038568885097[0] = state[1];
}
void H_29(double *state, double *unused, double *out_1504911547996725937) {
   out_1504911547996725937[0] = 0;
   out_1504911547996725937[1] = 1;
   out_1504911547996725937[2] = 0;
   out_1504911547996725937[3] = 0;
   out_1504911547996725937[4] = 0;
   out_1504911547996725937[5] = 0;
   out_1504911547996725937[6] = 0;
   out_1504911547996725937[7] = 0;
   out_1504911547996725937[8] = 0;
}
void h_28(double *state, double *unused, double *out_5927805953755053421) {
   out_5927805953755053421[0] = state[0];
}
void H_28(double *state, double *unused, double *out_3939638659415767814) {
   out_3939638659415767814[0] = 1;
   out_3939638659415767814[1] = 0;
   out_3939638659415767814[2] = 0;
   out_3939638659415767814[3] = 0;
   out_3939638659415767814[4] = 0;
   out_3939638659415767814[5] = 0;
   out_3939638659415767814[6] = 0;
   out_3939638659415767814[7] = 0;
   out_3939638659415767814[8] = 0;
}
void h_31(double *state, double *unused, double *out_2305327509354654856) {
   out_2305327509354654856[0] = state[8];
}
void H_31(double *state, double *unused, double *out_1855157983290917623) {
   out_1855157983290917623[0] = 0;
   out_1855157983290917623[1] = 0;
   out_1855157983290917623[2] = 0;
   out_1855157983290917623[3] = 0;
   out_1855157983290917623[4] = 0;
   out_1855157983290917623[5] = 0;
   out_1855157983290917623[6] = 0;
   out_1855157983290917623[7] = 0;
   out_1855157983290917623[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_7266420784197152941) {
  err_fun(nom_x, delta_x, out_7266420784197152941);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_5136974044776597142) {
  inv_err_fun(nom_x, true_x, out_5136974044776597142);
}
void car_H_mod_fun(double *state, double *out_2834924867196360260) {
  H_mod_fun(state, out_2834924867196360260);
}
void car_f_fun(double *state, double dt, double *out_8838791935937068346) {
  f_fun(state,  dt, out_8838791935937068346);
}
void car_F_fun(double *state, double dt, double *out_2823205363225030958) {
  F_fun(state,  dt, out_2823205363225030958);
}
void car_h_25(double *state, double *unused, double *out_1947510049409058301) {
  h_25(state, unused, out_1947510049409058301);
}
void car_H_25(double *state, double *unused, double *out_1885803945167878051) {
  H_25(state, unused, out_1885803945167878051);
}
void car_h_24(double *state, double *unused, double *out_4972036228530879913) {
  h_24(state, unused, out_4972036228530879913);
}
void car_H_24(double *state, double *unused, double *out_1672121653634445085) {
  H_24(state, unused, out_1672121653634445085);
}
void car_h_30(double *state, double *unused, double *out_8735968767479820874) {
  h_30(state, unused, out_8735968767479820874);
}
void car_H_30(double *state, double *unused, double *out_2015142892311118121) {
  H_30(state, unused, out_2015142892311118121);
}
void car_h_26(double *state, double *unused, double *out_8132652882803343357) {
  h_26(state, unused, out_8132652882803343357);
}
void car_H_26(double *state, double *unused, double *out_5627307264041934275) {
  H_26(state, unused, out_5627307264041934275);
}
void car_h_27(double *state, double *unused, double *out_4984296100853390986) {
  h_27(state, unused, out_4984296100853390986);
}
void car_H_27(double *state, double *unused, double *out_4189906204111543032) {
  H_27(state, unused, out_4189906204111543032);
}
void car_h_29(double *state, double *unused, double *out_4709102038568885097) {
  h_29(state, unused, out_4709102038568885097);
}
void car_H_29(double *state, double *unused, double *out_1504911547996725937) {
  H_29(state, unused, out_1504911547996725937);
}
void car_h_28(double *state, double *unused, double *out_5927805953755053421) {
  h_28(state, unused, out_5927805953755053421);
}
void car_H_28(double *state, double *unused, double *out_3939638659415767814) {
  H_28(state, unused, out_3939638659415767814);
}
void car_h_31(double *state, double *unused, double *out_2305327509354654856) {
  h_31(state, unused, out_2305327509354654856);
}
void car_H_31(double *state, double *unused, double *out_1855157983290917623) {
  H_31(state, unused, out_1855157983290917623);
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
