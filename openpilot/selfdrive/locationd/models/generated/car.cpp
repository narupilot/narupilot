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
void err_fun(double *nom_x, double *delta_x, double *out_8716857260326638235) {
   out_8716857260326638235[0] = delta_x[0] + nom_x[0];
   out_8716857260326638235[1] = delta_x[1] + nom_x[1];
   out_8716857260326638235[2] = delta_x[2] + nom_x[2];
   out_8716857260326638235[3] = delta_x[3] + nom_x[3];
   out_8716857260326638235[4] = delta_x[4] + nom_x[4];
   out_8716857260326638235[5] = delta_x[5] + nom_x[5];
   out_8716857260326638235[6] = delta_x[6] + nom_x[6];
   out_8716857260326638235[7] = delta_x[7] + nom_x[7];
   out_8716857260326638235[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_5081240063605188863) {
   out_5081240063605188863[0] = -nom_x[0] + true_x[0];
   out_5081240063605188863[1] = -nom_x[1] + true_x[1];
   out_5081240063605188863[2] = -nom_x[2] + true_x[2];
   out_5081240063605188863[3] = -nom_x[3] + true_x[3];
   out_5081240063605188863[4] = -nom_x[4] + true_x[4];
   out_5081240063605188863[5] = -nom_x[5] + true_x[5];
   out_5081240063605188863[6] = -nom_x[6] + true_x[6];
   out_5081240063605188863[7] = -nom_x[7] + true_x[7];
   out_5081240063605188863[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_7908704883844487747) {
   out_7908704883844487747[0] = 1.0;
   out_7908704883844487747[1] = 0.0;
   out_7908704883844487747[2] = 0.0;
   out_7908704883844487747[3] = 0.0;
   out_7908704883844487747[4] = 0.0;
   out_7908704883844487747[5] = 0.0;
   out_7908704883844487747[6] = 0.0;
   out_7908704883844487747[7] = 0.0;
   out_7908704883844487747[8] = 0.0;
   out_7908704883844487747[9] = 0.0;
   out_7908704883844487747[10] = 1.0;
   out_7908704883844487747[11] = 0.0;
   out_7908704883844487747[12] = 0.0;
   out_7908704883844487747[13] = 0.0;
   out_7908704883844487747[14] = 0.0;
   out_7908704883844487747[15] = 0.0;
   out_7908704883844487747[16] = 0.0;
   out_7908704883844487747[17] = 0.0;
   out_7908704883844487747[18] = 0.0;
   out_7908704883844487747[19] = 0.0;
   out_7908704883844487747[20] = 1.0;
   out_7908704883844487747[21] = 0.0;
   out_7908704883844487747[22] = 0.0;
   out_7908704883844487747[23] = 0.0;
   out_7908704883844487747[24] = 0.0;
   out_7908704883844487747[25] = 0.0;
   out_7908704883844487747[26] = 0.0;
   out_7908704883844487747[27] = 0.0;
   out_7908704883844487747[28] = 0.0;
   out_7908704883844487747[29] = 0.0;
   out_7908704883844487747[30] = 1.0;
   out_7908704883844487747[31] = 0.0;
   out_7908704883844487747[32] = 0.0;
   out_7908704883844487747[33] = 0.0;
   out_7908704883844487747[34] = 0.0;
   out_7908704883844487747[35] = 0.0;
   out_7908704883844487747[36] = 0.0;
   out_7908704883844487747[37] = 0.0;
   out_7908704883844487747[38] = 0.0;
   out_7908704883844487747[39] = 0.0;
   out_7908704883844487747[40] = 1.0;
   out_7908704883844487747[41] = 0.0;
   out_7908704883844487747[42] = 0.0;
   out_7908704883844487747[43] = 0.0;
   out_7908704883844487747[44] = 0.0;
   out_7908704883844487747[45] = 0.0;
   out_7908704883844487747[46] = 0.0;
   out_7908704883844487747[47] = 0.0;
   out_7908704883844487747[48] = 0.0;
   out_7908704883844487747[49] = 0.0;
   out_7908704883844487747[50] = 1.0;
   out_7908704883844487747[51] = 0.0;
   out_7908704883844487747[52] = 0.0;
   out_7908704883844487747[53] = 0.0;
   out_7908704883844487747[54] = 0.0;
   out_7908704883844487747[55] = 0.0;
   out_7908704883844487747[56] = 0.0;
   out_7908704883844487747[57] = 0.0;
   out_7908704883844487747[58] = 0.0;
   out_7908704883844487747[59] = 0.0;
   out_7908704883844487747[60] = 1.0;
   out_7908704883844487747[61] = 0.0;
   out_7908704883844487747[62] = 0.0;
   out_7908704883844487747[63] = 0.0;
   out_7908704883844487747[64] = 0.0;
   out_7908704883844487747[65] = 0.0;
   out_7908704883844487747[66] = 0.0;
   out_7908704883844487747[67] = 0.0;
   out_7908704883844487747[68] = 0.0;
   out_7908704883844487747[69] = 0.0;
   out_7908704883844487747[70] = 1.0;
   out_7908704883844487747[71] = 0.0;
   out_7908704883844487747[72] = 0.0;
   out_7908704883844487747[73] = 0.0;
   out_7908704883844487747[74] = 0.0;
   out_7908704883844487747[75] = 0.0;
   out_7908704883844487747[76] = 0.0;
   out_7908704883844487747[77] = 0.0;
   out_7908704883844487747[78] = 0.0;
   out_7908704883844487747[79] = 0.0;
   out_7908704883844487747[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_6264596459606371295) {
   out_6264596459606371295[0] = state[0];
   out_6264596459606371295[1] = state[1];
   out_6264596459606371295[2] = state[2];
   out_6264596459606371295[3] = state[3];
   out_6264596459606371295[4] = state[4];
   out_6264596459606371295[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_6264596459606371295[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_6264596459606371295[7] = state[7];
   out_6264596459606371295[8] = state[8];
}
void F_fun(double *state, double dt, double *out_471744364345137371) {
   out_471744364345137371[0] = 1;
   out_471744364345137371[1] = 0;
   out_471744364345137371[2] = 0;
   out_471744364345137371[3] = 0;
   out_471744364345137371[4] = 0;
   out_471744364345137371[5] = 0;
   out_471744364345137371[6] = 0;
   out_471744364345137371[7] = 0;
   out_471744364345137371[8] = 0;
   out_471744364345137371[9] = 0;
   out_471744364345137371[10] = 1;
   out_471744364345137371[11] = 0;
   out_471744364345137371[12] = 0;
   out_471744364345137371[13] = 0;
   out_471744364345137371[14] = 0;
   out_471744364345137371[15] = 0;
   out_471744364345137371[16] = 0;
   out_471744364345137371[17] = 0;
   out_471744364345137371[18] = 0;
   out_471744364345137371[19] = 0;
   out_471744364345137371[20] = 1;
   out_471744364345137371[21] = 0;
   out_471744364345137371[22] = 0;
   out_471744364345137371[23] = 0;
   out_471744364345137371[24] = 0;
   out_471744364345137371[25] = 0;
   out_471744364345137371[26] = 0;
   out_471744364345137371[27] = 0;
   out_471744364345137371[28] = 0;
   out_471744364345137371[29] = 0;
   out_471744364345137371[30] = 1;
   out_471744364345137371[31] = 0;
   out_471744364345137371[32] = 0;
   out_471744364345137371[33] = 0;
   out_471744364345137371[34] = 0;
   out_471744364345137371[35] = 0;
   out_471744364345137371[36] = 0;
   out_471744364345137371[37] = 0;
   out_471744364345137371[38] = 0;
   out_471744364345137371[39] = 0;
   out_471744364345137371[40] = 1;
   out_471744364345137371[41] = 0;
   out_471744364345137371[42] = 0;
   out_471744364345137371[43] = 0;
   out_471744364345137371[44] = 0;
   out_471744364345137371[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_471744364345137371[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_471744364345137371[47] = -dt*stiffness_front*state[0]/state[1];
   out_471744364345137371[48] = -dt*stiffness_front*state[0]/state[1];
   out_471744364345137371[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_471744364345137371[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_471744364345137371[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_471744364345137371[52] = dt*stiffness_front*state[0]/state[1];
   out_471744364345137371[53] = -9.8100000000000005*dt;
   out_471744364345137371[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_471744364345137371[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_471744364345137371[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_471744364345137371[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_471744364345137371[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_471744364345137371[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_471744364345137371[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_471744364345137371[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_471744364345137371[62] = 0;
   out_471744364345137371[63] = 0;
   out_471744364345137371[64] = 0;
   out_471744364345137371[65] = 0;
   out_471744364345137371[66] = 0;
   out_471744364345137371[67] = 0;
   out_471744364345137371[68] = 0;
   out_471744364345137371[69] = 0;
   out_471744364345137371[70] = 1;
   out_471744364345137371[71] = 0;
   out_471744364345137371[72] = 0;
   out_471744364345137371[73] = 0;
   out_471744364345137371[74] = 0;
   out_471744364345137371[75] = 0;
   out_471744364345137371[76] = 0;
   out_471744364345137371[77] = 0;
   out_471744364345137371[78] = 0;
   out_471744364345137371[79] = 0;
   out_471744364345137371[80] = 1;
}
void h_25(double *state, double *unused, double *out_8422225537255327243) {
   out_8422225537255327243[0] = state[6];
}
void H_25(double *state, double *unused, double *out_7142257121762280498) {
   out_7142257121762280498[0] = 0;
   out_7142257121762280498[1] = 0;
   out_7142257121762280498[2] = 0;
   out_7142257121762280498[3] = 0;
   out_7142257121762280498[4] = 0;
   out_7142257121762280498[5] = 0;
   out_7142257121762280498[6] = 1;
   out_7142257121762280498[7] = 0;
   out_7142257121762280498[8] = 0;
}
void h_24(double *state, double *unused, double *out_3277909998713694964) {
   out_3277909998713694964[0] = state[4];
   out_3277909998713694964[1] = state[5];
}
void H_24(double *state, double *unused, double *out_941224441911119072) {
   out_941224441911119072[0] = 0;
   out_941224441911119072[1] = 0;
   out_941224441911119072[2] = 0;
   out_941224441911119072[3] = 0;
   out_941224441911119072[4] = 1;
   out_941224441911119072[5] = 0;
   out_941224441911119072[6] = 0;
   out_941224441911119072[7] = 0;
   out_941224441911119072[8] = 0;
   out_941224441911119072[9] = 0;
   out_941224441911119072[10] = 0;
   out_941224441911119072[11] = 0;
   out_941224441911119072[12] = 0;
   out_941224441911119072[13] = 0;
   out_941224441911119072[14] = 1;
   out_941224441911119072[15] = 0;
   out_941224441911119072[16] = 0;
   out_941224441911119072[17] = 0;
}
void h_30(double *state, double *unused, double *out_8573887143825341206) {
   out_8573887143825341206[0] = state[4];
}
void H_30(double *state, double *unused, double *out_2614560791634672300) {
   out_2614560791634672300[0] = 0;
   out_2614560791634672300[1] = 0;
   out_2614560791634672300[2] = 0;
   out_2614560791634672300[3] = 0;
   out_2614560791634672300[4] = 1;
   out_2614560791634672300[5] = 0;
   out_2614560791634672300[6] = 0;
   out_2614560791634672300[7] = 0;
   out_2614560791634672300[8] = 0;
}
void h_26(double *state, double *unused, double *out_7060304826614357027) {
   out_7060304826614357027[0] = state[7];
}
void H_26(double *state, double *unused, double *out_3400753802888224274) {
   out_3400753802888224274[0] = 0;
   out_3400753802888224274[1] = 0;
   out_3400753802888224274[2] = 0;
   out_3400753802888224274[3] = 0;
   out_3400753802888224274[4] = 0;
   out_3400753802888224274[5] = 0;
   out_3400753802888224274[6] = 0;
   out_3400753802888224274[7] = 1;
   out_3400753802888224274[8] = 0;
}
void h_27(double *state, double *unused, double *out_3768693814495177119) {
   out_3768693814495177119[0] = state[3];
}
void H_27(double *state, double *unused, double *out_4838154862818615517) {
   out_4838154862818615517[0] = 0;
   out_4838154862818615517[1] = 0;
   out_4838154862818615517[2] = 0;
   out_4838154862818615517[3] = 1;
   out_4838154862818615517[4] = 0;
   out_4838154862818615517[5] = 0;
   out_4838154862818615517[6] = 0;
   out_4838154862818615517[7] = 0;
   out_4838154862818615517[8] = 0;
}
void h_29(double *state, double *unused, double *out_4871183662223364765) {
   out_4871183662223364765[0] = state[1];
}
void H_29(double *state, double *unused, double *out_3124792135949064484) {
   out_3124792135949064484[0] = 0;
   out_3124792135949064484[1] = 1;
   out_3124792135949064484[2] = 0;
   out_3124792135949064484[3] = 0;
   out_3124792135949064484[4] = 0;
   out_3124792135949064484[5] = 0;
   out_3124792135949064484[6] = 0;
   out_3124792135949064484[7] = 0;
   out_3124792135949064484[8] = 0;
}
void h_28(double *state, double *unused, double *out_1645865249123861125) {
   out_1645865249123861125[0] = state[0];
}
void H_28(double *state, double *unused, double *out_1957606881120466090) {
   out_1957606881120466090[0] = 1;
   out_1957606881120466090[1] = 0;
   out_1957606881120466090[2] = 0;
   out_1957606881120466090[3] = 0;
   out_1957606881120466090[4] = 0;
   out_1957606881120466090[5] = 0;
   out_1957606881120466090[6] = 0;
   out_1957606881120466090[7] = 0;
   out_1957606881120466090[8] = 0;
}
void h_31(double *state, double *unused, double *out_2143245885700175188) {
   out_2143245885700175188[0] = state[8];
}
void H_31(double *state, double *unused, double *out_7172903083639240926) {
   out_7172903083639240926[0] = 0;
   out_7172903083639240926[1] = 0;
   out_7172903083639240926[2] = 0;
   out_7172903083639240926[3] = 0;
   out_7172903083639240926[4] = 0;
   out_7172903083639240926[5] = 0;
   out_7172903083639240926[6] = 0;
   out_7172903083639240926[7] = 0;
   out_7172903083639240926[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_8716857260326638235) {
  err_fun(nom_x, delta_x, out_8716857260326638235);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_5081240063605188863) {
  inv_err_fun(nom_x, true_x, out_5081240063605188863);
}
void car_H_mod_fun(double *state, double *out_7908704883844487747) {
  H_mod_fun(state, out_7908704883844487747);
}
void car_f_fun(double *state, double dt, double *out_6264596459606371295) {
  f_fun(state,  dt, out_6264596459606371295);
}
void car_F_fun(double *state, double dt, double *out_471744364345137371) {
  F_fun(state,  dt, out_471744364345137371);
}
void car_h_25(double *state, double *unused, double *out_8422225537255327243) {
  h_25(state, unused, out_8422225537255327243);
}
void car_H_25(double *state, double *unused, double *out_7142257121762280498) {
  H_25(state, unused, out_7142257121762280498);
}
void car_h_24(double *state, double *unused, double *out_3277909998713694964) {
  h_24(state, unused, out_3277909998713694964);
}
void car_H_24(double *state, double *unused, double *out_941224441911119072) {
  H_24(state, unused, out_941224441911119072);
}
void car_h_30(double *state, double *unused, double *out_8573887143825341206) {
  h_30(state, unused, out_8573887143825341206);
}
void car_H_30(double *state, double *unused, double *out_2614560791634672300) {
  H_30(state, unused, out_2614560791634672300);
}
void car_h_26(double *state, double *unused, double *out_7060304826614357027) {
  h_26(state, unused, out_7060304826614357027);
}
void car_H_26(double *state, double *unused, double *out_3400753802888224274) {
  H_26(state, unused, out_3400753802888224274);
}
void car_h_27(double *state, double *unused, double *out_3768693814495177119) {
  h_27(state, unused, out_3768693814495177119);
}
void car_H_27(double *state, double *unused, double *out_4838154862818615517) {
  H_27(state, unused, out_4838154862818615517);
}
void car_h_29(double *state, double *unused, double *out_4871183662223364765) {
  h_29(state, unused, out_4871183662223364765);
}
void car_H_29(double *state, double *unused, double *out_3124792135949064484) {
  H_29(state, unused, out_3124792135949064484);
}
void car_h_28(double *state, double *unused, double *out_1645865249123861125) {
  h_28(state, unused, out_1645865249123861125);
}
void car_H_28(double *state, double *unused, double *out_1957606881120466090) {
  H_28(state, unused, out_1957606881120466090);
}
void car_h_31(double *state, double *unused, double *out_2143245885700175188) {
  h_31(state, unused, out_2143245885700175188);
}
void car_H_31(double *state, double *unused, double *out_7172903083639240926) {
  H_31(state, unused, out_7172903083639240926);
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
