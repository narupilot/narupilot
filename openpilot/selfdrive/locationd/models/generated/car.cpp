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
void err_fun(double *nom_x, double *delta_x, double *out_8474987902139287610) {
   out_8474987902139287610[0] = delta_x[0] + nom_x[0];
   out_8474987902139287610[1] = delta_x[1] + nom_x[1];
   out_8474987902139287610[2] = delta_x[2] + nom_x[2];
   out_8474987902139287610[3] = delta_x[3] + nom_x[3];
   out_8474987902139287610[4] = delta_x[4] + nom_x[4];
   out_8474987902139287610[5] = delta_x[5] + nom_x[5];
   out_8474987902139287610[6] = delta_x[6] + nom_x[6];
   out_8474987902139287610[7] = delta_x[7] + nom_x[7];
   out_8474987902139287610[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_8736364294511265944) {
   out_8736364294511265944[0] = -nom_x[0] + true_x[0];
   out_8736364294511265944[1] = -nom_x[1] + true_x[1];
   out_8736364294511265944[2] = -nom_x[2] + true_x[2];
   out_8736364294511265944[3] = -nom_x[3] + true_x[3];
   out_8736364294511265944[4] = -nom_x[4] + true_x[4];
   out_8736364294511265944[5] = -nom_x[5] + true_x[5];
   out_8736364294511265944[6] = -nom_x[6] + true_x[6];
   out_8736364294511265944[7] = -nom_x[7] + true_x[7];
   out_8736364294511265944[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_6238098275045203291) {
   out_6238098275045203291[0] = 1.0;
   out_6238098275045203291[1] = 0.0;
   out_6238098275045203291[2] = 0.0;
   out_6238098275045203291[3] = 0.0;
   out_6238098275045203291[4] = 0.0;
   out_6238098275045203291[5] = 0.0;
   out_6238098275045203291[6] = 0.0;
   out_6238098275045203291[7] = 0.0;
   out_6238098275045203291[8] = 0.0;
   out_6238098275045203291[9] = 0.0;
   out_6238098275045203291[10] = 1.0;
   out_6238098275045203291[11] = 0.0;
   out_6238098275045203291[12] = 0.0;
   out_6238098275045203291[13] = 0.0;
   out_6238098275045203291[14] = 0.0;
   out_6238098275045203291[15] = 0.0;
   out_6238098275045203291[16] = 0.0;
   out_6238098275045203291[17] = 0.0;
   out_6238098275045203291[18] = 0.0;
   out_6238098275045203291[19] = 0.0;
   out_6238098275045203291[20] = 1.0;
   out_6238098275045203291[21] = 0.0;
   out_6238098275045203291[22] = 0.0;
   out_6238098275045203291[23] = 0.0;
   out_6238098275045203291[24] = 0.0;
   out_6238098275045203291[25] = 0.0;
   out_6238098275045203291[26] = 0.0;
   out_6238098275045203291[27] = 0.0;
   out_6238098275045203291[28] = 0.0;
   out_6238098275045203291[29] = 0.0;
   out_6238098275045203291[30] = 1.0;
   out_6238098275045203291[31] = 0.0;
   out_6238098275045203291[32] = 0.0;
   out_6238098275045203291[33] = 0.0;
   out_6238098275045203291[34] = 0.0;
   out_6238098275045203291[35] = 0.0;
   out_6238098275045203291[36] = 0.0;
   out_6238098275045203291[37] = 0.0;
   out_6238098275045203291[38] = 0.0;
   out_6238098275045203291[39] = 0.0;
   out_6238098275045203291[40] = 1.0;
   out_6238098275045203291[41] = 0.0;
   out_6238098275045203291[42] = 0.0;
   out_6238098275045203291[43] = 0.0;
   out_6238098275045203291[44] = 0.0;
   out_6238098275045203291[45] = 0.0;
   out_6238098275045203291[46] = 0.0;
   out_6238098275045203291[47] = 0.0;
   out_6238098275045203291[48] = 0.0;
   out_6238098275045203291[49] = 0.0;
   out_6238098275045203291[50] = 1.0;
   out_6238098275045203291[51] = 0.0;
   out_6238098275045203291[52] = 0.0;
   out_6238098275045203291[53] = 0.0;
   out_6238098275045203291[54] = 0.0;
   out_6238098275045203291[55] = 0.0;
   out_6238098275045203291[56] = 0.0;
   out_6238098275045203291[57] = 0.0;
   out_6238098275045203291[58] = 0.0;
   out_6238098275045203291[59] = 0.0;
   out_6238098275045203291[60] = 1.0;
   out_6238098275045203291[61] = 0.0;
   out_6238098275045203291[62] = 0.0;
   out_6238098275045203291[63] = 0.0;
   out_6238098275045203291[64] = 0.0;
   out_6238098275045203291[65] = 0.0;
   out_6238098275045203291[66] = 0.0;
   out_6238098275045203291[67] = 0.0;
   out_6238098275045203291[68] = 0.0;
   out_6238098275045203291[69] = 0.0;
   out_6238098275045203291[70] = 1.0;
   out_6238098275045203291[71] = 0.0;
   out_6238098275045203291[72] = 0.0;
   out_6238098275045203291[73] = 0.0;
   out_6238098275045203291[74] = 0.0;
   out_6238098275045203291[75] = 0.0;
   out_6238098275045203291[76] = 0.0;
   out_6238098275045203291[77] = 0.0;
   out_6238098275045203291[78] = 0.0;
   out_6238098275045203291[79] = 0.0;
   out_6238098275045203291[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_8251209874181350247) {
   out_8251209874181350247[0] = state[0];
   out_8251209874181350247[1] = state[1];
   out_8251209874181350247[2] = state[2];
   out_8251209874181350247[3] = state[3];
   out_8251209874181350247[4] = state[4];
   out_8251209874181350247[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_8251209874181350247[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_8251209874181350247[7] = state[7];
   out_8251209874181350247[8] = state[8];
}
void F_fun(double *state, double dt, double *out_2028267375487895450) {
   out_2028267375487895450[0] = 1;
   out_2028267375487895450[1] = 0;
   out_2028267375487895450[2] = 0;
   out_2028267375487895450[3] = 0;
   out_2028267375487895450[4] = 0;
   out_2028267375487895450[5] = 0;
   out_2028267375487895450[6] = 0;
   out_2028267375487895450[7] = 0;
   out_2028267375487895450[8] = 0;
   out_2028267375487895450[9] = 0;
   out_2028267375487895450[10] = 1;
   out_2028267375487895450[11] = 0;
   out_2028267375487895450[12] = 0;
   out_2028267375487895450[13] = 0;
   out_2028267375487895450[14] = 0;
   out_2028267375487895450[15] = 0;
   out_2028267375487895450[16] = 0;
   out_2028267375487895450[17] = 0;
   out_2028267375487895450[18] = 0;
   out_2028267375487895450[19] = 0;
   out_2028267375487895450[20] = 1;
   out_2028267375487895450[21] = 0;
   out_2028267375487895450[22] = 0;
   out_2028267375487895450[23] = 0;
   out_2028267375487895450[24] = 0;
   out_2028267375487895450[25] = 0;
   out_2028267375487895450[26] = 0;
   out_2028267375487895450[27] = 0;
   out_2028267375487895450[28] = 0;
   out_2028267375487895450[29] = 0;
   out_2028267375487895450[30] = 1;
   out_2028267375487895450[31] = 0;
   out_2028267375487895450[32] = 0;
   out_2028267375487895450[33] = 0;
   out_2028267375487895450[34] = 0;
   out_2028267375487895450[35] = 0;
   out_2028267375487895450[36] = 0;
   out_2028267375487895450[37] = 0;
   out_2028267375487895450[38] = 0;
   out_2028267375487895450[39] = 0;
   out_2028267375487895450[40] = 1;
   out_2028267375487895450[41] = 0;
   out_2028267375487895450[42] = 0;
   out_2028267375487895450[43] = 0;
   out_2028267375487895450[44] = 0;
   out_2028267375487895450[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_2028267375487895450[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_2028267375487895450[47] = -dt*stiffness_front*state[0]/state[1];
   out_2028267375487895450[48] = -dt*stiffness_front*state[0]/state[1];
   out_2028267375487895450[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_2028267375487895450[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_2028267375487895450[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_2028267375487895450[52] = dt*stiffness_front*state[0]/state[1];
   out_2028267375487895450[53] = -9.8100000000000005*dt;
   out_2028267375487895450[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_2028267375487895450[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_2028267375487895450[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_2028267375487895450[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_2028267375487895450[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_2028267375487895450[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_2028267375487895450[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_2028267375487895450[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_2028267375487895450[62] = 0;
   out_2028267375487895450[63] = 0;
   out_2028267375487895450[64] = 0;
   out_2028267375487895450[65] = 0;
   out_2028267375487895450[66] = 0;
   out_2028267375487895450[67] = 0;
   out_2028267375487895450[68] = 0;
   out_2028267375487895450[69] = 0;
   out_2028267375487895450[70] = 1;
   out_2028267375487895450[71] = 0;
   out_2028267375487895450[72] = 0;
   out_2028267375487895450[73] = 0;
   out_2028267375487895450[74] = 0;
   out_2028267375487895450[75] = 0;
   out_2028267375487895450[76] = 0;
   out_2028267375487895450[77] = 0;
   out_2028267375487895450[78] = 0;
   out_2028267375487895450[79] = 0;
   out_2028267375487895450[80] = 1;
}
void h_25(double *state, double *unused, double *out_4442844883586242043) {
   out_4442844883586242043[0] = state[6];
}
void H_25(double *state, double *unused, double *out_4287307765690488520) {
   out_4287307765690488520[0] = 0;
   out_4287307765690488520[1] = 0;
   out_4287307765690488520[2] = 0;
   out_4287307765690488520[3] = 0;
   out_4287307765690488520[4] = 0;
   out_4287307765690488520[5] = 0;
   out_4287307765690488520[6] = 1;
   out_4287307765690488520[7] = 0;
   out_4287307765690488520[8] = 0;
}
void h_24(double *state, double *unused, double *out_3276355405391505331) {
   out_3276355405391505331[0] = state[4];
   out_3276355405391505331[1] = state[5];
}
void H_24(double *state, double *unused, double *out_729382166888165384) {
   out_729382166888165384[0] = 0;
   out_729382166888165384[1] = 0;
   out_729382166888165384[2] = 0;
   out_729382166888165384[3] = 0;
   out_729382166888165384[4] = 1;
   out_729382166888165384[5] = 0;
   out_729382166888165384[6] = 0;
   out_729382166888165384[7] = 0;
   out_729382166888165384[8] = 0;
   out_729382166888165384[9] = 0;
   out_729382166888165384[10] = 0;
   out_729382166888165384[11] = 0;
   out_729382166888165384[12] = 0;
   out_729382166888165384[13] = 0;
   out_729382166888165384[14] = 1;
   out_729382166888165384[15] = 0;
   out_729382166888165384[16] = 0;
   out_729382166888165384[17] = 0;
}
void h_30(double *state, double *unused, double *out_8186520966081366951) {
   out_8186520966081366951[0] = state[4];
}
void H_30(double *state, double *unused, double *out_8815004095818096718) {
   out_8815004095818096718[0] = 0;
   out_8815004095818096718[1] = 0;
   out_8815004095818096718[2] = 0;
   out_8815004095818096718[3] = 0;
   out_8815004095818096718[4] = 1;
   out_8815004095818096718[5] = 0;
   out_8815004095818096718[6] = 0;
   out_8815004095818096718[7] = 0;
   out_8815004095818096718[8] = 0;
}
void h_26(double *state, double *unused, double *out_2610877934316850323) {
   out_2610877934316850323[0] = state[7];
}
void H_26(double *state, double *unused, double *out_8028811084564544744) {
   out_8028811084564544744[0] = 0;
   out_8028811084564544744[1] = 0;
   out_8028811084564544744[2] = 0;
   out_8028811084564544744[3] = 0;
   out_8028811084564544744[4] = 0;
   out_8028811084564544744[5] = 0;
   out_8028811084564544744[6] = 0;
   out_8028811084564544744[7] = 1;
   out_8028811084564544744[8] = 0;
}
void h_27(double *state, double *unused, double *out_558828384074603602) {
   out_558828384074603602[0] = state[3];
}
void H_27(double *state, double *unused, double *out_7456976666091029987) {
   out_7456976666091029987[0] = 0;
   out_7456976666091029987[1] = 0;
   out_7456976666091029987[2] = 0;
   out_7456976666091029987[3] = 1;
   out_7456976666091029987[4] = 0;
   out_7456976666091029987[5] = 0;
   out_7456976666091029987[6] = 0;
   out_7456976666091029987[7] = 0;
   out_7456976666091029987[8] = 0;
}
void h_29(double *state, double *unused, double *out_7204436872746068839) {
   out_7204436872746068839[0] = state[1];
}
void H_29(double *state, double *unused, double *out_8304772751503704534) {
   out_8304772751503704534[0] = 0;
   out_8304772751503704534[1] = 1;
   out_8304772751503704534[2] = 0;
   out_8304772751503704534[3] = 0;
   out_8304772751503704534[4] = 0;
   out_8304772751503704534[5] = 0;
   out_8304772751503704534[6] = 0;
   out_8304772751503704534[7] = 0;
   out_8304772751503704534[8] = 0;
}
void h_28(double *state, double *unused, double *out_4984189299372835135) {
   out_4984189299372835135[0] = state[0];
}
void H_28(double *state, double *unused, double *out_6341142479938378283) {
   out_6341142479938378283[0] = 1;
   out_6341142479938378283[1] = 0;
   out_6341142479938378283[2] = 0;
   out_6341142479938378283[3] = 0;
   out_6341142479938378283[4] = 0;
   out_6341142479938378283[5] = 0;
   out_6341142479938378283[6] = 0;
   out_6341142479938378283[7] = 0;
   out_6341142479938378283[8] = 0;
}
void h_31(double *state, double *unused, double *out_2992213490957358876) {
   out_2992213490957358876[0] = state[8];
}
void H_31(double *state, double *unused, double *out_8655019186797896220) {
   out_8655019186797896220[0] = 0;
   out_8655019186797896220[1] = 0;
   out_8655019186797896220[2] = 0;
   out_8655019186797896220[3] = 0;
   out_8655019186797896220[4] = 0;
   out_8655019186797896220[5] = 0;
   out_8655019186797896220[6] = 0;
   out_8655019186797896220[7] = 0;
   out_8655019186797896220[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_8474987902139287610) {
  err_fun(nom_x, delta_x, out_8474987902139287610);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_8736364294511265944) {
  inv_err_fun(nom_x, true_x, out_8736364294511265944);
}
void car_H_mod_fun(double *state, double *out_6238098275045203291) {
  H_mod_fun(state, out_6238098275045203291);
}
void car_f_fun(double *state, double dt, double *out_8251209874181350247) {
  f_fun(state,  dt, out_8251209874181350247);
}
void car_F_fun(double *state, double dt, double *out_2028267375487895450) {
  F_fun(state,  dt, out_2028267375487895450);
}
void car_h_25(double *state, double *unused, double *out_4442844883586242043) {
  h_25(state, unused, out_4442844883586242043);
}
void car_H_25(double *state, double *unused, double *out_4287307765690488520) {
  H_25(state, unused, out_4287307765690488520);
}
void car_h_24(double *state, double *unused, double *out_3276355405391505331) {
  h_24(state, unused, out_3276355405391505331);
}
void car_H_24(double *state, double *unused, double *out_729382166888165384) {
  H_24(state, unused, out_729382166888165384);
}
void car_h_30(double *state, double *unused, double *out_8186520966081366951) {
  h_30(state, unused, out_8186520966081366951);
}
void car_H_30(double *state, double *unused, double *out_8815004095818096718) {
  H_30(state, unused, out_8815004095818096718);
}
void car_h_26(double *state, double *unused, double *out_2610877934316850323) {
  h_26(state, unused, out_2610877934316850323);
}
void car_H_26(double *state, double *unused, double *out_8028811084564544744) {
  H_26(state, unused, out_8028811084564544744);
}
void car_h_27(double *state, double *unused, double *out_558828384074603602) {
  h_27(state, unused, out_558828384074603602);
}
void car_H_27(double *state, double *unused, double *out_7456976666091029987) {
  H_27(state, unused, out_7456976666091029987);
}
void car_h_29(double *state, double *unused, double *out_7204436872746068839) {
  h_29(state, unused, out_7204436872746068839);
}
void car_H_29(double *state, double *unused, double *out_8304772751503704534) {
  H_29(state, unused, out_8304772751503704534);
}
void car_h_28(double *state, double *unused, double *out_4984189299372835135) {
  h_28(state, unused, out_4984189299372835135);
}
void car_H_28(double *state, double *unused, double *out_6341142479938378283) {
  H_28(state, unused, out_6341142479938378283);
}
void car_h_31(double *state, double *unused, double *out_2992213490957358876) {
  h_31(state, unused, out_2992213490957358876);
}
void car_H_31(double *state, double *unused, double *out_8655019186797896220) {
  H_31(state, unused, out_8655019186797896220);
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
