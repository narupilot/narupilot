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
void err_fun(double *nom_x, double *delta_x, double *out_3135776570064121239) {
   out_3135776570064121239[0] = delta_x[0] + nom_x[0];
   out_3135776570064121239[1] = delta_x[1] + nom_x[1];
   out_3135776570064121239[2] = delta_x[2] + nom_x[2];
   out_3135776570064121239[3] = delta_x[3] + nom_x[3];
   out_3135776570064121239[4] = delta_x[4] + nom_x[4];
   out_3135776570064121239[5] = delta_x[5] + nom_x[5];
   out_3135776570064121239[6] = delta_x[6] + nom_x[6];
   out_3135776570064121239[7] = delta_x[7] + nom_x[7];
   out_3135776570064121239[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_3690625294317265753) {
   out_3690625294317265753[0] = -nom_x[0] + true_x[0];
   out_3690625294317265753[1] = -nom_x[1] + true_x[1];
   out_3690625294317265753[2] = -nom_x[2] + true_x[2];
   out_3690625294317265753[3] = -nom_x[3] + true_x[3];
   out_3690625294317265753[4] = -nom_x[4] + true_x[4];
   out_3690625294317265753[5] = -nom_x[5] + true_x[5];
   out_3690625294317265753[6] = -nom_x[6] + true_x[6];
   out_3690625294317265753[7] = -nom_x[7] + true_x[7];
   out_3690625294317265753[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_7014925284732311275) {
   out_7014925284732311275[0] = 1.0;
   out_7014925284732311275[1] = 0.0;
   out_7014925284732311275[2] = 0.0;
   out_7014925284732311275[3] = 0.0;
   out_7014925284732311275[4] = 0.0;
   out_7014925284732311275[5] = 0.0;
   out_7014925284732311275[6] = 0.0;
   out_7014925284732311275[7] = 0.0;
   out_7014925284732311275[8] = 0.0;
   out_7014925284732311275[9] = 0.0;
   out_7014925284732311275[10] = 1.0;
   out_7014925284732311275[11] = 0.0;
   out_7014925284732311275[12] = 0.0;
   out_7014925284732311275[13] = 0.0;
   out_7014925284732311275[14] = 0.0;
   out_7014925284732311275[15] = 0.0;
   out_7014925284732311275[16] = 0.0;
   out_7014925284732311275[17] = 0.0;
   out_7014925284732311275[18] = 0.0;
   out_7014925284732311275[19] = 0.0;
   out_7014925284732311275[20] = 1.0;
   out_7014925284732311275[21] = 0.0;
   out_7014925284732311275[22] = 0.0;
   out_7014925284732311275[23] = 0.0;
   out_7014925284732311275[24] = 0.0;
   out_7014925284732311275[25] = 0.0;
   out_7014925284732311275[26] = 0.0;
   out_7014925284732311275[27] = 0.0;
   out_7014925284732311275[28] = 0.0;
   out_7014925284732311275[29] = 0.0;
   out_7014925284732311275[30] = 1.0;
   out_7014925284732311275[31] = 0.0;
   out_7014925284732311275[32] = 0.0;
   out_7014925284732311275[33] = 0.0;
   out_7014925284732311275[34] = 0.0;
   out_7014925284732311275[35] = 0.0;
   out_7014925284732311275[36] = 0.0;
   out_7014925284732311275[37] = 0.0;
   out_7014925284732311275[38] = 0.0;
   out_7014925284732311275[39] = 0.0;
   out_7014925284732311275[40] = 1.0;
   out_7014925284732311275[41] = 0.0;
   out_7014925284732311275[42] = 0.0;
   out_7014925284732311275[43] = 0.0;
   out_7014925284732311275[44] = 0.0;
   out_7014925284732311275[45] = 0.0;
   out_7014925284732311275[46] = 0.0;
   out_7014925284732311275[47] = 0.0;
   out_7014925284732311275[48] = 0.0;
   out_7014925284732311275[49] = 0.0;
   out_7014925284732311275[50] = 1.0;
   out_7014925284732311275[51] = 0.0;
   out_7014925284732311275[52] = 0.0;
   out_7014925284732311275[53] = 0.0;
   out_7014925284732311275[54] = 0.0;
   out_7014925284732311275[55] = 0.0;
   out_7014925284732311275[56] = 0.0;
   out_7014925284732311275[57] = 0.0;
   out_7014925284732311275[58] = 0.0;
   out_7014925284732311275[59] = 0.0;
   out_7014925284732311275[60] = 1.0;
   out_7014925284732311275[61] = 0.0;
   out_7014925284732311275[62] = 0.0;
   out_7014925284732311275[63] = 0.0;
   out_7014925284732311275[64] = 0.0;
   out_7014925284732311275[65] = 0.0;
   out_7014925284732311275[66] = 0.0;
   out_7014925284732311275[67] = 0.0;
   out_7014925284732311275[68] = 0.0;
   out_7014925284732311275[69] = 0.0;
   out_7014925284732311275[70] = 1.0;
   out_7014925284732311275[71] = 0.0;
   out_7014925284732311275[72] = 0.0;
   out_7014925284732311275[73] = 0.0;
   out_7014925284732311275[74] = 0.0;
   out_7014925284732311275[75] = 0.0;
   out_7014925284732311275[76] = 0.0;
   out_7014925284732311275[77] = 0.0;
   out_7014925284732311275[78] = 0.0;
   out_7014925284732311275[79] = 0.0;
   out_7014925284732311275[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_1699048819769621190) {
   out_1699048819769621190[0] = state[0];
   out_1699048819769621190[1] = state[1];
   out_1699048819769621190[2] = state[2];
   out_1699048819769621190[3] = state[3];
   out_1699048819769621190[4] = state[4];
   out_1699048819769621190[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_1699048819769621190[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_1699048819769621190[7] = state[7];
   out_1699048819769621190[8] = state[8];
}
void F_fun(double *state, double dt, double *out_186503174711750544) {
   out_186503174711750544[0] = 1;
   out_186503174711750544[1] = 0;
   out_186503174711750544[2] = 0;
   out_186503174711750544[3] = 0;
   out_186503174711750544[4] = 0;
   out_186503174711750544[5] = 0;
   out_186503174711750544[6] = 0;
   out_186503174711750544[7] = 0;
   out_186503174711750544[8] = 0;
   out_186503174711750544[9] = 0;
   out_186503174711750544[10] = 1;
   out_186503174711750544[11] = 0;
   out_186503174711750544[12] = 0;
   out_186503174711750544[13] = 0;
   out_186503174711750544[14] = 0;
   out_186503174711750544[15] = 0;
   out_186503174711750544[16] = 0;
   out_186503174711750544[17] = 0;
   out_186503174711750544[18] = 0;
   out_186503174711750544[19] = 0;
   out_186503174711750544[20] = 1;
   out_186503174711750544[21] = 0;
   out_186503174711750544[22] = 0;
   out_186503174711750544[23] = 0;
   out_186503174711750544[24] = 0;
   out_186503174711750544[25] = 0;
   out_186503174711750544[26] = 0;
   out_186503174711750544[27] = 0;
   out_186503174711750544[28] = 0;
   out_186503174711750544[29] = 0;
   out_186503174711750544[30] = 1;
   out_186503174711750544[31] = 0;
   out_186503174711750544[32] = 0;
   out_186503174711750544[33] = 0;
   out_186503174711750544[34] = 0;
   out_186503174711750544[35] = 0;
   out_186503174711750544[36] = 0;
   out_186503174711750544[37] = 0;
   out_186503174711750544[38] = 0;
   out_186503174711750544[39] = 0;
   out_186503174711750544[40] = 1;
   out_186503174711750544[41] = 0;
   out_186503174711750544[42] = 0;
   out_186503174711750544[43] = 0;
   out_186503174711750544[44] = 0;
   out_186503174711750544[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_186503174711750544[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_186503174711750544[47] = -dt*stiffness_front*state[0]/state[1];
   out_186503174711750544[48] = -dt*stiffness_front*state[0]/state[1];
   out_186503174711750544[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_186503174711750544[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_186503174711750544[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_186503174711750544[52] = dt*stiffness_front*state[0]/state[1];
   out_186503174711750544[53] = -9.8100000000000005*dt;
   out_186503174711750544[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_186503174711750544[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_186503174711750544[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_186503174711750544[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_186503174711750544[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_186503174711750544[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_186503174711750544[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_186503174711750544[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_186503174711750544[62] = 0;
   out_186503174711750544[63] = 0;
   out_186503174711750544[64] = 0;
   out_186503174711750544[65] = 0;
   out_186503174711750544[66] = 0;
   out_186503174711750544[67] = 0;
   out_186503174711750544[68] = 0;
   out_186503174711750544[69] = 0;
   out_186503174711750544[70] = 1;
   out_186503174711750544[71] = 0;
   out_186503174711750544[72] = 0;
   out_186503174711750544[73] = 0;
   out_186503174711750544[74] = 0;
   out_186503174711750544[75] = 0;
   out_186503174711750544[76] = 0;
   out_186503174711750544[77] = 0;
   out_186503174711750544[78] = 0;
   out_186503174711750544[79] = 0;
   out_186503174711750544[80] = 1;
}
void h_25(double *state, double *unused, double *out_7074446802812447529) {
   out_7074446802812447529[0] = state[6];
}
void H_25(double *state, double *unused, double *out_7964046206760793484) {
   out_7964046206760793484[0] = 0;
   out_7964046206760793484[1] = 0;
   out_7964046206760793484[2] = 0;
   out_7964046206760793484[3] = 0;
   out_7964046206760793484[4] = 0;
   out_7964046206760793484[5] = 0;
   out_7964046206760793484[6] = 1;
   out_7964046206760793484[7] = 0;
   out_7964046206760793484[8] = 0;
}
void h_24(double *state, double *unused, double *out_258351115541958389) {
   out_258351115541958389[0] = state[4];
   out_258351115541958389[1] = state[5];
}
void H_24(double *state, double *unused, double *out_8256990082969889570) {
   out_8256990082969889570[0] = 0;
   out_8256990082969889570[1] = 0;
   out_8256990082969889570[2] = 0;
   out_8256990082969889570[3] = 0;
   out_8256990082969889570[4] = 1;
   out_8256990082969889570[5] = 0;
   out_8256990082969889570[6] = 0;
   out_8256990082969889570[7] = 0;
   out_8256990082969889570[8] = 0;
   out_8256990082969889570[9] = 0;
   out_8256990082969889570[10] = 0;
   out_8256990082969889570[11] = 0;
   out_8256990082969889570[12] = 0;
   out_8256990082969889570[13] = 0;
   out_8256990082969889570[14] = 1;
   out_8256990082969889570[15] = 0;
   out_8256990082969889570[16] = 0;
   out_8256990082969889570[17] = 0;
}
void h_30(double *state, double *unused, double *out_6799252740527941640) {
   out_6799252740527941640[0] = state[4];
}
void H_30(double *state, double *unused, double *out_3566007525457141377) {
   out_3566007525457141377[0] = 0;
   out_3566007525457141377[1] = 0;
   out_3566007525457141377[2] = 0;
   out_3566007525457141377[3] = 0;
   out_3566007525457141377[4] = 1;
   out_3566007525457141377[5] = 0;
   out_3566007525457141377[6] = 0;
   out_3566007525457141377[7] = 0;
   out_3566007525457141377[8] = 0;
}
void h_26(double *state, double *unused, double *out_7402568625204419157) {
   out_7402568625204419157[0] = state[7];
}
void H_26(double *state, double *unused, double *out_4222542887886737260) {
   out_4222542887886737260[0] = 0;
   out_4222542887886737260[1] = 0;
   out_4222542887886737260[2] = 0;
   out_4222542887886737260[3] = 0;
   out_4222542887886737260[4] = 0;
   out_4222542887886737260[5] = 0;
   out_4222542887886737260[6] = 0;
   out_4222542887886737260[7] = 1;
   out_4222542887886737260[8] = 0;
}
void h_27(double *state, double *unused, double *out_8764894637548128489) {
   out_8764894637548128489[0] = state[3];
}
void H_27(double *state, double *unused, double *out_5740770837257566288) {
   out_5740770837257566288[0] = 0;
   out_5740770837257566288[1] = 0;
   out_5740770837257566288[2] = 0;
   out_5740770837257566288[3] = 1;
   out_5740770837257566288[4] = 0;
   out_5740770837257566288[5] = 0;
   out_5740770837257566288[6] = 0;
   out_5740770837257566288[7] = 0;
   out_5740770837257566288[8] = 0;
}
void h_29(double *state, double *unused, double *out_1788909941276899768) {
   out_1788909941276899768[0] = state[1];
}
void H_29(double *state, double *unused, double *out_3055776181142749193) {
   out_3055776181142749193[0] = 0;
   out_3055776181142749193[1] = 1;
   out_3055776181142749193[2] = 0;
   out_3055776181142749193[3] = 0;
   out_3055776181142749193[4] = 0;
   out_3055776181142749193[5] = 0;
   out_3055776181142749193[6] = 0;
   out_3055776181142749193[7] = 0;
   out_3055776181142749193[8] = 0;
}
void h_28(double *state, double *unused, double *out_4029745900581592506) {
   out_4029745900581592506[0] = state[0];
}
void H_28(double *state, double *unused, double *out_8138175198212279767) {
   out_8138175198212279767[0] = 1;
   out_8138175198212279767[1] = 0;
   out_8138175198212279767[2] = 0;
   out_8138175198212279767[3] = 0;
   out_8138175198212279767[4] = 0;
   out_8138175198212279767[5] = 0;
   out_8138175198212279767[6] = 0;
   out_8138175198212279767[7] = 0;
   out_8138175198212279767[8] = 0;
}
void h_31(double *state, double *unused, double *out_6917260134461318384) {
   out_6917260134461318384[0] = state[8];
}
void H_31(double *state, double *unused, double *out_7994692168637753912) {
   out_7994692168637753912[0] = 0;
   out_7994692168637753912[1] = 0;
   out_7994692168637753912[2] = 0;
   out_7994692168637753912[3] = 0;
   out_7994692168637753912[4] = 0;
   out_7994692168637753912[5] = 0;
   out_7994692168637753912[6] = 0;
   out_7994692168637753912[7] = 0;
   out_7994692168637753912[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_3135776570064121239) {
  err_fun(nom_x, delta_x, out_3135776570064121239);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_3690625294317265753) {
  inv_err_fun(nom_x, true_x, out_3690625294317265753);
}
void car_H_mod_fun(double *state, double *out_7014925284732311275) {
  H_mod_fun(state, out_7014925284732311275);
}
void car_f_fun(double *state, double dt, double *out_1699048819769621190) {
  f_fun(state,  dt, out_1699048819769621190);
}
void car_F_fun(double *state, double dt, double *out_186503174711750544) {
  F_fun(state,  dt, out_186503174711750544);
}
void car_h_25(double *state, double *unused, double *out_7074446802812447529) {
  h_25(state, unused, out_7074446802812447529);
}
void car_H_25(double *state, double *unused, double *out_7964046206760793484) {
  H_25(state, unused, out_7964046206760793484);
}
void car_h_24(double *state, double *unused, double *out_258351115541958389) {
  h_24(state, unused, out_258351115541958389);
}
void car_H_24(double *state, double *unused, double *out_8256990082969889570) {
  H_24(state, unused, out_8256990082969889570);
}
void car_h_30(double *state, double *unused, double *out_6799252740527941640) {
  h_30(state, unused, out_6799252740527941640);
}
void car_H_30(double *state, double *unused, double *out_3566007525457141377) {
  H_30(state, unused, out_3566007525457141377);
}
void car_h_26(double *state, double *unused, double *out_7402568625204419157) {
  h_26(state, unused, out_7402568625204419157);
}
void car_H_26(double *state, double *unused, double *out_4222542887886737260) {
  H_26(state, unused, out_4222542887886737260);
}
void car_h_27(double *state, double *unused, double *out_8764894637548128489) {
  h_27(state, unused, out_8764894637548128489);
}
void car_H_27(double *state, double *unused, double *out_5740770837257566288) {
  H_27(state, unused, out_5740770837257566288);
}
void car_h_29(double *state, double *unused, double *out_1788909941276899768) {
  h_29(state, unused, out_1788909941276899768);
}
void car_H_29(double *state, double *unused, double *out_3055776181142749193) {
  H_29(state, unused, out_3055776181142749193);
}
void car_h_28(double *state, double *unused, double *out_4029745900581592506) {
  h_28(state, unused, out_4029745900581592506);
}
void car_H_28(double *state, double *unused, double *out_8138175198212279767) {
  H_28(state, unused, out_8138175198212279767);
}
void car_h_31(double *state, double *unused, double *out_6917260134461318384) {
  h_31(state, unused, out_6917260134461318384);
}
void car_H_31(double *state, double *unused, double *out_7994692168637753912) {
  H_31(state, unused, out_7994692168637753912);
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
