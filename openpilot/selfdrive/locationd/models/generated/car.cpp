#include "car.h"

namespace {
#define DIM 9
#define EDIM 9
#define MEDIM 9
typedef void (*Hfun)(double *, double *, double *);

double mass;

void set_mass(double x){ mass = x;}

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
void err_fun(double *nom_x, double *delta_x, double *out_152904537200918765) {
   out_152904537200918765[0] = delta_x[0] + nom_x[0];
   out_152904537200918765[1] = delta_x[1] + nom_x[1];
   out_152904537200918765[2] = delta_x[2] + nom_x[2];
   out_152904537200918765[3] = delta_x[3] + nom_x[3];
   out_152904537200918765[4] = delta_x[4] + nom_x[4];
   out_152904537200918765[5] = delta_x[5] + nom_x[5];
   out_152904537200918765[6] = delta_x[6] + nom_x[6];
   out_152904537200918765[7] = delta_x[7] + nom_x[7];
   out_152904537200918765[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_2725482774740667515) {
   out_2725482774740667515[0] = -nom_x[0] + true_x[0];
   out_2725482774740667515[1] = -nom_x[1] + true_x[1];
   out_2725482774740667515[2] = -nom_x[2] + true_x[2];
   out_2725482774740667515[3] = -nom_x[3] + true_x[3];
   out_2725482774740667515[4] = -nom_x[4] + true_x[4];
   out_2725482774740667515[5] = -nom_x[5] + true_x[5];
   out_2725482774740667515[6] = -nom_x[6] + true_x[6];
   out_2725482774740667515[7] = -nom_x[7] + true_x[7];
   out_2725482774740667515[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_8347174619824779116) {
   out_8347174619824779116[0] = 1.0;
   out_8347174619824779116[1] = 0.0;
   out_8347174619824779116[2] = 0.0;
   out_8347174619824779116[3] = 0.0;
   out_8347174619824779116[4] = 0.0;
   out_8347174619824779116[5] = 0.0;
   out_8347174619824779116[6] = 0.0;
   out_8347174619824779116[7] = 0.0;
   out_8347174619824779116[8] = 0.0;
   out_8347174619824779116[9] = 0.0;
   out_8347174619824779116[10] = 1.0;
   out_8347174619824779116[11] = 0.0;
   out_8347174619824779116[12] = 0.0;
   out_8347174619824779116[13] = 0.0;
   out_8347174619824779116[14] = 0.0;
   out_8347174619824779116[15] = 0.0;
   out_8347174619824779116[16] = 0.0;
   out_8347174619824779116[17] = 0.0;
   out_8347174619824779116[18] = 0.0;
   out_8347174619824779116[19] = 0.0;
   out_8347174619824779116[20] = 1.0;
   out_8347174619824779116[21] = 0.0;
   out_8347174619824779116[22] = 0.0;
   out_8347174619824779116[23] = 0.0;
   out_8347174619824779116[24] = 0.0;
   out_8347174619824779116[25] = 0.0;
   out_8347174619824779116[26] = 0.0;
   out_8347174619824779116[27] = 0.0;
   out_8347174619824779116[28] = 0.0;
   out_8347174619824779116[29] = 0.0;
   out_8347174619824779116[30] = 1.0;
   out_8347174619824779116[31] = 0.0;
   out_8347174619824779116[32] = 0.0;
   out_8347174619824779116[33] = 0.0;
   out_8347174619824779116[34] = 0.0;
   out_8347174619824779116[35] = 0.0;
   out_8347174619824779116[36] = 0.0;
   out_8347174619824779116[37] = 0.0;
   out_8347174619824779116[38] = 0.0;
   out_8347174619824779116[39] = 0.0;
   out_8347174619824779116[40] = 1.0;
   out_8347174619824779116[41] = 0.0;
   out_8347174619824779116[42] = 0.0;
   out_8347174619824779116[43] = 0.0;
   out_8347174619824779116[44] = 0.0;
   out_8347174619824779116[45] = 0.0;
   out_8347174619824779116[46] = 0.0;
   out_8347174619824779116[47] = 0.0;
   out_8347174619824779116[48] = 0.0;
   out_8347174619824779116[49] = 0.0;
   out_8347174619824779116[50] = 1.0;
   out_8347174619824779116[51] = 0.0;
   out_8347174619824779116[52] = 0.0;
   out_8347174619824779116[53] = 0.0;
   out_8347174619824779116[54] = 0.0;
   out_8347174619824779116[55] = 0.0;
   out_8347174619824779116[56] = 0.0;
   out_8347174619824779116[57] = 0.0;
   out_8347174619824779116[58] = 0.0;
   out_8347174619824779116[59] = 0.0;
   out_8347174619824779116[60] = 1.0;
   out_8347174619824779116[61] = 0.0;
   out_8347174619824779116[62] = 0.0;
   out_8347174619824779116[63] = 0.0;
   out_8347174619824779116[64] = 0.0;
   out_8347174619824779116[65] = 0.0;
   out_8347174619824779116[66] = 0.0;
   out_8347174619824779116[67] = 0.0;
   out_8347174619824779116[68] = 0.0;
   out_8347174619824779116[69] = 0.0;
   out_8347174619824779116[70] = 1.0;
   out_8347174619824779116[71] = 0.0;
   out_8347174619824779116[72] = 0.0;
   out_8347174619824779116[73] = 0.0;
   out_8347174619824779116[74] = 0.0;
   out_8347174619824779116[75] = 0.0;
   out_8347174619824779116[76] = 0.0;
   out_8347174619824779116[77] = 0.0;
   out_8347174619824779116[78] = 0.0;
   out_8347174619824779116[79] = 0.0;
   out_8347174619824779116[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_223067699637337782) {
   out_223067699637337782[0] = state[0];
   out_223067699637337782[1] = state[1];
   out_223067699637337782[2] = state[2];
   out_223067699637337782[3] = state[3];
   out_223067699637337782[4] = state[4];
   out_223067699637337782[5] = dt*((-state[4] + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(mass*state[4]))*state[6] - 9.8100000000000005*state[8] + stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(mass*state[1]) + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/(mass*state[4])) + state[5];
   out_223067699637337782[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_223067699637337782[7] = state[7];
   out_223067699637337782[8] = state[8];
}
void F_fun(double *state, double dt, double *out_2123362109300206400) {
   out_2123362109300206400[0] = 1;
   out_2123362109300206400[1] = 0;
   out_2123362109300206400[2] = 0;
   out_2123362109300206400[3] = 0;
   out_2123362109300206400[4] = 0;
   out_2123362109300206400[5] = 0;
   out_2123362109300206400[6] = 0;
   out_2123362109300206400[7] = 0;
   out_2123362109300206400[8] = 0;
   out_2123362109300206400[9] = 0;
   out_2123362109300206400[10] = 1;
   out_2123362109300206400[11] = 0;
   out_2123362109300206400[12] = 0;
   out_2123362109300206400[13] = 0;
   out_2123362109300206400[14] = 0;
   out_2123362109300206400[15] = 0;
   out_2123362109300206400[16] = 0;
   out_2123362109300206400[17] = 0;
   out_2123362109300206400[18] = 0;
   out_2123362109300206400[19] = 0;
   out_2123362109300206400[20] = 1;
   out_2123362109300206400[21] = 0;
   out_2123362109300206400[22] = 0;
   out_2123362109300206400[23] = 0;
   out_2123362109300206400[24] = 0;
   out_2123362109300206400[25] = 0;
   out_2123362109300206400[26] = 0;
   out_2123362109300206400[27] = 0;
   out_2123362109300206400[28] = 0;
   out_2123362109300206400[29] = 0;
   out_2123362109300206400[30] = 1;
   out_2123362109300206400[31] = 0;
   out_2123362109300206400[32] = 0;
   out_2123362109300206400[33] = 0;
   out_2123362109300206400[34] = 0;
   out_2123362109300206400[35] = 0;
   out_2123362109300206400[36] = 0;
   out_2123362109300206400[37] = 0;
   out_2123362109300206400[38] = 0;
   out_2123362109300206400[39] = 0;
   out_2123362109300206400[40] = 1;
   out_2123362109300206400[41] = 0;
   out_2123362109300206400[42] = 0;
   out_2123362109300206400[43] = 0;
   out_2123362109300206400[44] = 0;
   out_2123362109300206400[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/(mass*state[1]) + (-stiffness_front - stiffness_rear)*state[5]/(mass*state[4]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/(mass*state[4]));
   out_2123362109300206400[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(mass*pow(state[1], 2));
   out_2123362109300206400[47] = -dt*stiffness_front*state[0]/(mass*state[1]);
   out_2123362109300206400[48] = -dt*stiffness_front*state[0]/(mass*state[1]);
   out_2123362109300206400[49] = dt*((-1 - (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(mass*pow(state[4], 2)))*state[6] - (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/(mass*pow(state[4], 2)));
   out_2123362109300206400[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/(mass*state[4]) + 1;
   out_2123362109300206400[51] = dt*(-state[4] + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(mass*state[4]));
   out_2123362109300206400[52] = dt*stiffness_front*state[0]/(mass*state[1]);
   out_2123362109300206400[53] = -9.8100000000000005*dt;
   out_2123362109300206400[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_2123362109300206400[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_2123362109300206400[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_2123362109300206400[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_2123362109300206400[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_2123362109300206400[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_2123362109300206400[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_2123362109300206400[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_2123362109300206400[62] = 0;
   out_2123362109300206400[63] = 0;
   out_2123362109300206400[64] = 0;
   out_2123362109300206400[65] = 0;
   out_2123362109300206400[66] = 0;
   out_2123362109300206400[67] = 0;
   out_2123362109300206400[68] = 0;
   out_2123362109300206400[69] = 0;
   out_2123362109300206400[70] = 1;
   out_2123362109300206400[71] = 0;
   out_2123362109300206400[72] = 0;
   out_2123362109300206400[73] = 0;
   out_2123362109300206400[74] = 0;
   out_2123362109300206400[75] = 0;
   out_2123362109300206400[76] = 0;
   out_2123362109300206400[77] = 0;
   out_2123362109300206400[78] = 0;
   out_2123362109300206400[79] = 0;
   out_2123362109300206400[80] = 1;
}
void h_25(double *state, double *unused, double *out_8759108223697582016) {
   out_8759108223697582016[0] = state[6];
}
void H_25(double *state, double *unused, double *out_3552343776896910007) {
   out_3552343776896910007[0] = 0;
   out_3552343776896910007[1] = 0;
   out_3552343776896910007[2] = 0;
   out_3552343776896910007[3] = 0;
   out_3552343776896910007[4] = 0;
   out_3552343776896910007[5] = 0;
   out_3552343776896910007[6] = 1;
   out_3552343776896910007[7] = 0;
   out_3552343776896910007[8] = 0;
}
void h_24(double *state, double *unused, double *out_3590874033898409103) {
   out_3590874033898409103[0] = state[4];
   out_3590874033898409103[1] = state[5];
}
void H_24(double *state, double *unused, double *out_1379694177891410441) {
   out_1379694177891410441[0] = 0;
   out_1379694177891410441[1] = 0;
   out_1379694177891410441[2] = 0;
   out_1379694177891410441[3] = 0;
   out_1379694177891410441[4] = 1;
   out_1379694177891410441[5] = 0;
   out_1379694177891410441[6] = 0;
   out_1379694177891410441[7] = 0;
   out_1379694177891410441[8] = 0;
   out_1379694177891410441[9] = 0;
   out_1379694177891410441[10] = 0;
   out_1379694177891410441[11] = 0;
   out_1379694177891410441[12] = 0;
   out_1379694177891410441[13] = 0;
   out_1379694177891410441[14] = 1;
   out_1379694177891410441[15] = 0;
   out_1379694177891410441[16] = 0;
   out_1379694177891410441[17] = 0;
}
void h_30(double *state, double *unused, double *out_8926727995281623822) {
   out_8926727995281623822[0] = state[4];
}
void H_30(double *state, double *unused, double *out_975352553230698191) {
   out_975352553230698191[0] = 0;
   out_975352553230698191[1] = 0;
   out_975352553230698191[2] = 0;
   out_975352553230698191[3] = 0;
   out_975352553230698191[4] = 1;
   out_975352553230698191[5] = 0;
   out_975352553230698191[6] = 0;
   out_975352553230698191[7] = 0;
   out_975352553230698191[8] = 0;
}
void h_26(double *state, double *unused, double *out_8323412110605146305) {
   out_8323412110605146305[0] = state[7];
}
void H_26(double *state, double *unused, double *out_189159541977146217) {
   out_189159541977146217[0] = 0;
   out_189159541977146217[1] = 0;
   out_189159541977146217[2] = 0;
   out_189159541977146217[3] = 0;
   out_189159541977146217[4] = 0;
   out_189159541977146217[5] = 0;
   out_189159541977146217[6] = 0;
   out_189159541977146217[7] = 1;
   out_189159541977146217[8] = 0;
}
void h_27(double *state, double *unused, double *out_3692690704979239293) {
   out_3692690704979239293[0] = state[3];
}
void H_27(double *state, double *unused, double *out_3150115865031123102) {
   out_3150115865031123102[0] = 0;
   out_3150115865031123102[1] = 0;
   out_3150115865031123102[2] = 0;
   out_3150115865031123102[3] = 1;
   out_3150115865031123102[4] = 0;
   out_3150115865031123102[5] = 0;
   out_3150115865031123102[6] = 0;
   out_3150115865031123102[7] = 0;
   out_3150115865031123102[8] = 0;
}
void h_29(double *state, double *unused, double *out_7983218142379961387) {
   out_7983218142379961387[0] = state[1];
}
void H_29(double *state, double *unused, double *out_465121208916306007) {
   out_465121208916306007[0] = 0;
   out_465121208916306007[1] = 1;
   out_465121208916306007[2] = 0;
   out_465121208916306007[3] = 0;
   out_465121208916306007[4] = 0;
   out_465121208916306007[5] = 0;
   out_465121208916306007[6] = 0;
   out_465121208916306007[7] = 0;
   out_465121208916306007[8] = 0;
}
void h_28(double *state, double *unused, double *out_1308982562681606352) {
   out_1308982562681606352[0] = state[0];
}
void H_28(double *state, double *unused, double *out_1498509062649020244) {
   out_1498509062649020244[0] = 1;
   out_1498509062649020244[1] = 0;
   out_1498509062649020244[2] = 0;
   out_1498509062649020244[3] = 0;
   out_1498509062649020244[4] = 0;
   out_1498509062649020244[5] = 0;
   out_1498509062649020244[6] = 0;
   out_1498509062649020244[7] = 0;
   out_1498509062649020244[8] = 0;
}
void h_31(double *state, double *unused, double *out_3243024718990476329) {
   out_3243024718990476329[0] = state[8];
}
void H_31(double *state, double *unused, double *out_815367644210497693) {
   out_815367644210497693[0] = 0;
   out_815367644210497693[1] = 0;
   out_815367644210497693[2] = 0;
   out_815367644210497693[3] = 0;
   out_815367644210497693[4] = 0;
   out_815367644210497693[5] = 0;
   out_815367644210497693[6] = 0;
   out_815367644210497693[7] = 0;
   out_815367644210497693[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_152904537200918765) {
  err_fun(nom_x, delta_x, out_152904537200918765);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_2725482774740667515) {
  inv_err_fun(nom_x, true_x, out_2725482774740667515);
}
void car_H_mod_fun(double *state, double *out_8347174619824779116) {
  H_mod_fun(state, out_8347174619824779116);
}
void car_f_fun(double *state, double dt, double *out_223067699637337782) {
  f_fun(state,  dt, out_223067699637337782);
}
void car_F_fun(double *state, double dt, double *out_2123362109300206400) {
  F_fun(state,  dt, out_2123362109300206400);
}
void car_h_25(double *state, double *unused, double *out_8759108223697582016) {
  h_25(state, unused, out_8759108223697582016);
}
void car_H_25(double *state, double *unused, double *out_3552343776896910007) {
  H_25(state, unused, out_3552343776896910007);
}
void car_h_24(double *state, double *unused, double *out_3590874033898409103) {
  h_24(state, unused, out_3590874033898409103);
}
void car_H_24(double *state, double *unused, double *out_1379694177891410441) {
  H_24(state, unused, out_1379694177891410441);
}
void car_h_30(double *state, double *unused, double *out_8926727995281623822) {
  h_30(state, unused, out_8926727995281623822);
}
void car_H_30(double *state, double *unused, double *out_975352553230698191) {
  H_30(state, unused, out_975352553230698191);
}
void car_h_26(double *state, double *unused, double *out_8323412110605146305) {
  h_26(state, unused, out_8323412110605146305);
}
void car_H_26(double *state, double *unused, double *out_189159541977146217) {
  H_26(state, unused, out_189159541977146217);
}
void car_h_27(double *state, double *unused, double *out_3692690704979239293) {
  h_27(state, unused, out_3692690704979239293);
}
void car_H_27(double *state, double *unused, double *out_3150115865031123102) {
  H_27(state, unused, out_3150115865031123102);
}
void car_h_29(double *state, double *unused, double *out_7983218142379961387) {
  h_29(state, unused, out_7983218142379961387);
}
void car_H_29(double *state, double *unused, double *out_465121208916306007) {
  H_29(state, unused, out_465121208916306007);
}
void car_h_28(double *state, double *unused, double *out_1308982562681606352) {
  h_28(state, unused, out_1308982562681606352);
}
void car_H_28(double *state, double *unused, double *out_1498509062649020244) {
  H_28(state, unused, out_1498509062649020244);
}
void car_h_31(double *state, double *unused, double *out_3243024718990476329) {
  h_31(state, unused, out_3243024718990476329);
}
void car_H_31(double *state, double *unused, double *out_815367644210497693) {
  H_31(state, unused, out_815367644210497693);
}
void car_predict(double *in_x, double *in_P, double *in_Q, double dt) {
  predict(in_x, in_P, in_Q, dt);
}
void car_set_mass(double x) {
  set_mass(x);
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
    { "mass", car_set_mass },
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
