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
void err_fun(double *nom_x, double *delta_x, double *out_5990325126283696229) {
   out_5990325126283696229[0] = delta_x[0] + nom_x[0];
   out_5990325126283696229[1] = delta_x[1] + nom_x[1];
   out_5990325126283696229[2] = delta_x[2] + nom_x[2];
   out_5990325126283696229[3] = delta_x[3] + nom_x[3];
   out_5990325126283696229[4] = delta_x[4] + nom_x[4];
   out_5990325126283696229[5] = delta_x[5] + nom_x[5];
   out_5990325126283696229[6] = delta_x[6] + nom_x[6];
   out_5990325126283696229[7] = delta_x[7] + nom_x[7];
   out_5990325126283696229[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_4840312477134652911) {
   out_4840312477134652911[0] = -nom_x[0] + true_x[0];
   out_4840312477134652911[1] = -nom_x[1] + true_x[1];
   out_4840312477134652911[2] = -nom_x[2] + true_x[2];
   out_4840312477134652911[3] = -nom_x[3] + true_x[3];
   out_4840312477134652911[4] = -nom_x[4] + true_x[4];
   out_4840312477134652911[5] = -nom_x[5] + true_x[5];
   out_4840312477134652911[6] = -nom_x[6] + true_x[6];
   out_4840312477134652911[7] = -nom_x[7] + true_x[7];
   out_4840312477134652911[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_7486071668277097381) {
   out_7486071668277097381[0] = 1.0;
   out_7486071668277097381[1] = 0.0;
   out_7486071668277097381[2] = 0.0;
   out_7486071668277097381[3] = 0.0;
   out_7486071668277097381[4] = 0.0;
   out_7486071668277097381[5] = 0.0;
   out_7486071668277097381[6] = 0.0;
   out_7486071668277097381[7] = 0.0;
   out_7486071668277097381[8] = 0.0;
   out_7486071668277097381[9] = 0.0;
   out_7486071668277097381[10] = 1.0;
   out_7486071668277097381[11] = 0.0;
   out_7486071668277097381[12] = 0.0;
   out_7486071668277097381[13] = 0.0;
   out_7486071668277097381[14] = 0.0;
   out_7486071668277097381[15] = 0.0;
   out_7486071668277097381[16] = 0.0;
   out_7486071668277097381[17] = 0.0;
   out_7486071668277097381[18] = 0.0;
   out_7486071668277097381[19] = 0.0;
   out_7486071668277097381[20] = 1.0;
   out_7486071668277097381[21] = 0.0;
   out_7486071668277097381[22] = 0.0;
   out_7486071668277097381[23] = 0.0;
   out_7486071668277097381[24] = 0.0;
   out_7486071668277097381[25] = 0.0;
   out_7486071668277097381[26] = 0.0;
   out_7486071668277097381[27] = 0.0;
   out_7486071668277097381[28] = 0.0;
   out_7486071668277097381[29] = 0.0;
   out_7486071668277097381[30] = 1.0;
   out_7486071668277097381[31] = 0.0;
   out_7486071668277097381[32] = 0.0;
   out_7486071668277097381[33] = 0.0;
   out_7486071668277097381[34] = 0.0;
   out_7486071668277097381[35] = 0.0;
   out_7486071668277097381[36] = 0.0;
   out_7486071668277097381[37] = 0.0;
   out_7486071668277097381[38] = 0.0;
   out_7486071668277097381[39] = 0.0;
   out_7486071668277097381[40] = 1.0;
   out_7486071668277097381[41] = 0.0;
   out_7486071668277097381[42] = 0.0;
   out_7486071668277097381[43] = 0.0;
   out_7486071668277097381[44] = 0.0;
   out_7486071668277097381[45] = 0.0;
   out_7486071668277097381[46] = 0.0;
   out_7486071668277097381[47] = 0.0;
   out_7486071668277097381[48] = 0.0;
   out_7486071668277097381[49] = 0.0;
   out_7486071668277097381[50] = 1.0;
   out_7486071668277097381[51] = 0.0;
   out_7486071668277097381[52] = 0.0;
   out_7486071668277097381[53] = 0.0;
   out_7486071668277097381[54] = 0.0;
   out_7486071668277097381[55] = 0.0;
   out_7486071668277097381[56] = 0.0;
   out_7486071668277097381[57] = 0.0;
   out_7486071668277097381[58] = 0.0;
   out_7486071668277097381[59] = 0.0;
   out_7486071668277097381[60] = 1.0;
   out_7486071668277097381[61] = 0.0;
   out_7486071668277097381[62] = 0.0;
   out_7486071668277097381[63] = 0.0;
   out_7486071668277097381[64] = 0.0;
   out_7486071668277097381[65] = 0.0;
   out_7486071668277097381[66] = 0.0;
   out_7486071668277097381[67] = 0.0;
   out_7486071668277097381[68] = 0.0;
   out_7486071668277097381[69] = 0.0;
   out_7486071668277097381[70] = 1.0;
   out_7486071668277097381[71] = 0.0;
   out_7486071668277097381[72] = 0.0;
   out_7486071668277097381[73] = 0.0;
   out_7486071668277097381[74] = 0.0;
   out_7486071668277097381[75] = 0.0;
   out_7486071668277097381[76] = 0.0;
   out_7486071668277097381[77] = 0.0;
   out_7486071668277097381[78] = 0.0;
   out_7486071668277097381[79] = 0.0;
   out_7486071668277097381[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_6239215601091459055) {
   out_6239215601091459055[0] = state[0];
   out_6239215601091459055[1] = state[1];
   out_6239215601091459055[2] = state[2];
   out_6239215601091459055[3] = state[3];
   out_6239215601091459055[4] = state[4];
   out_6239215601091459055[5] = dt*(stiffness_front*(-state[2] - state[3] + state[7])*state[0]/state[1] + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/state[4] + ((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4])*state[6] - 9.8100000000000005*state[8]) + state[5];
   out_6239215601091459055[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_6239215601091459055[7] = state[7];
   out_6239215601091459055[8] = state[8];
}
void F_fun(double *state, double dt, double *out_6042794011310802260) {
   out_6042794011310802260[0] = 1;
   out_6042794011310802260[1] = 0;
   out_6042794011310802260[2] = 0;
   out_6042794011310802260[3] = 0;
   out_6042794011310802260[4] = 0;
   out_6042794011310802260[5] = 0;
   out_6042794011310802260[6] = 0;
   out_6042794011310802260[7] = 0;
   out_6042794011310802260[8] = 0;
   out_6042794011310802260[9] = 0;
   out_6042794011310802260[10] = 1;
   out_6042794011310802260[11] = 0;
   out_6042794011310802260[12] = 0;
   out_6042794011310802260[13] = 0;
   out_6042794011310802260[14] = 0;
   out_6042794011310802260[15] = 0;
   out_6042794011310802260[16] = 0;
   out_6042794011310802260[17] = 0;
   out_6042794011310802260[18] = 0;
   out_6042794011310802260[19] = 0;
   out_6042794011310802260[20] = 1;
   out_6042794011310802260[21] = 0;
   out_6042794011310802260[22] = 0;
   out_6042794011310802260[23] = 0;
   out_6042794011310802260[24] = 0;
   out_6042794011310802260[25] = 0;
   out_6042794011310802260[26] = 0;
   out_6042794011310802260[27] = 0;
   out_6042794011310802260[28] = 0;
   out_6042794011310802260[29] = 0;
   out_6042794011310802260[30] = 1;
   out_6042794011310802260[31] = 0;
   out_6042794011310802260[32] = 0;
   out_6042794011310802260[33] = 0;
   out_6042794011310802260[34] = 0;
   out_6042794011310802260[35] = 0;
   out_6042794011310802260[36] = 0;
   out_6042794011310802260[37] = 0;
   out_6042794011310802260[38] = 0;
   out_6042794011310802260[39] = 0;
   out_6042794011310802260[40] = 1;
   out_6042794011310802260[41] = 0;
   out_6042794011310802260[42] = 0;
   out_6042794011310802260[43] = 0;
   out_6042794011310802260[44] = 0;
   out_6042794011310802260[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/state[1] + (-stiffness_front - stiffness_rear)*state[5]/state[4] + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/state[4]);
   out_6042794011310802260[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/pow(state[1], 2);
   out_6042794011310802260[47] = -dt*stiffness_front*state[0]/state[1];
   out_6042794011310802260[48] = -dt*stiffness_front*state[0]/state[1];
   out_6042794011310802260[49] = dt*(-(-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/pow(state[4], 2) + (-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/pow(state[4], 2) - 1)*state[6]);
   out_6042794011310802260[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/state[4] + 1;
   out_6042794011310802260[51] = dt*((-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/state[4] - state[4]);
   out_6042794011310802260[52] = dt*stiffness_front*state[0]/state[1];
   out_6042794011310802260[53] = -9.8100000000000005*dt;
   out_6042794011310802260[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_6042794011310802260[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_6042794011310802260[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_6042794011310802260[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_6042794011310802260[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_6042794011310802260[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_6042794011310802260[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_6042794011310802260[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_6042794011310802260[62] = 0;
   out_6042794011310802260[63] = 0;
   out_6042794011310802260[64] = 0;
   out_6042794011310802260[65] = 0;
   out_6042794011310802260[66] = 0;
   out_6042794011310802260[67] = 0;
   out_6042794011310802260[68] = 0;
   out_6042794011310802260[69] = 0;
   out_6042794011310802260[70] = 1;
   out_6042794011310802260[71] = 0;
   out_6042794011310802260[72] = 0;
   out_6042794011310802260[73] = 0;
   out_6042794011310802260[74] = 0;
   out_6042794011310802260[75] = 0;
   out_6042794011310802260[76] = 0;
   out_6042794011310802260[77] = 0;
   out_6042794011310802260[78] = 0;
   out_6042794011310802260[79] = 0;
   out_6042794011310802260[80] = 1;
}
void h_25(double *state, double *unused, double *out_4777721312846050994) {
   out_4777721312846050994[0] = state[6];
}
void H_25(double *state, double *unused, double *out_3963091018287605704) {
   out_3963091018287605704[0] = 0;
   out_3963091018287605704[1] = 0;
   out_3963091018287605704[2] = 0;
   out_3963091018287605704[3] = 0;
   out_3963091018287605704[4] = 0;
   out_3963091018287605704[5] = 0;
   out_3963091018287605704[6] = 1;
   out_3963091018287605704[7] = 0;
   out_3963091018287605704[8] = 0;
}
void h_24(double *state, double *unused, double *out_8696823769933218749) {
   out_8696823769933218749[0] = state[4];
   out_8696823769933218749[1] = state[5];
}
void H_24(double *state, double *unused, double *out_1737383234308737142) {
   out_1737383234308737142[0] = 0;
   out_1737383234308737142[1] = 0;
   out_1737383234308737142[2] = 0;
   out_1737383234308737142[3] = 0;
   out_1737383234308737142[4] = 1;
   out_1737383234308737142[5] = 0;
   out_1737383234308737142[6] = 0;
   out_1737383234308737142[7] = 0;
   out_1737383234308737142[8] = 0;
   out_1737383234308737142[9] = 0;
   out_1737383234308737142[10] = 0;
   out_1737383234308737142[11] = 0;
   out_1737383234308737142[12] = 0;
   out_1737383234308737142[13] = 0;
   out_1737383234308737142[14] = 1;
   out_1737383234308737142[15] = 0;
   out_1737383234308737142[16] = 0;
   out_1737383234308737142[17] = 0;
}
void h_30(double *state, double *unused, double *out_6898187534513149686) {
   out_6898187534513149686[0] = state[4];
}
void H_30(double *state, double *unused, double *out_2953599323204011051) {
   out_2953599323204011051[0] = 0;
   out_2953599323204011051[1] = 0;
   out_2953599323204011051[2] = 0;
   out_2953599323204011051[3] = 0;
   out_2953599323204011051[4] = 1;
   out_2953599323204011051[5] = 0;
   out_2953599323204011051[6] = 0;
   out_2953599323204011051[7] = 0;
   out_2953599323204011051[8] = 0;
}
void h_26(double *state, double *unused, double *out_1896514266852304041) {
   out_1896514266852304041[0] = state[7];
}
void H_26(double *state, double *unused, double *out_7704594337161661928) {
   out_7704594337161661928[0] = 0;
   out_7704594337161661928[1] = 0;
   out_7704594337161661928[2] = 0;
   out_7704594337161661928[3] = 0;
   out_7704594337161661928[4] = 0;
   out_7704594337161661928[5] = 0;
   out_7704594337161661928[6] = 0;
   out_7704594337161661928[7] = 1;
   out_7704594337161661928[8] = 0;
}
void h_27(double *state, double *unused, double *out_5721231165747713429) {
   out_5721231165747713429[0] = state[3];
}
void H_27(double *state, double *unused, double *out_778836011403586140) {
   out_778836011403586140[0] = 0;
   out_778836011403586140[1] = 0;
   out_778836011403586140[2] = 0;
   out_778836011403586140[3] = 1;
   out_778836011403586140[4] = 0;
   out_778836011403586140[5] = 0;
   out_778836011403586140[6] = 0;
   out_778836011403586140[7] = 0;
   out_778836011403586140[8] = 0;
}
void h_29(double *state, double *unused, double *out_2083781637493691079) {
   out_2083781637493691079[0] = state[1];
}
void H_29(double *state, double *unused, double *out_3463830667518403235) {
   out_3463830667518403235[0] = 0;
   out_3463830667518403235[1] = 1;
   out_3463830667518403235[2] = 0;
   out_3463830667518403235[3] = 0;
   out_3463830667518403235[4] = 0;
   out_3463830667518403235[5] = 0;
   out_3463830667518403235[6] = 0;
   out_3463830667518403235[7] = 0;
   out_3463830667518403235[8] = 0;
}
void h_28(double *state, double *unused, double *out_5117915281071235912) {
   out_5117915281071235912[0] = state[0];
}
void H_28(double *state, double *unused, double *out_1618568349551127339) {
   out_1618568349551127339[0] = 1;
   out_1618568349551127339[1] = 0;
   out_1618568349551127339[2] = 0;
   out_1618568349551127339[3] = 0;
   out_1618568349551127339[4] = 0;
   out_1618568349551127339[5] = 0;
   out_1618568349551127339[6] = 0;
   out_1618568349551127339[7] = 0;
   out_1618568349551127339[8] = 0;
}
void h_31(double *state, double *unused, double *out_3183873124762365935) {
   out_3183873124762365935[0] = state[8];
}
void H_31(double *state, double *unused, double *out_3932445056410645276) {
   out_3932445056410645276[0] = 0;
   out_3932445056410645276[1] = 0;
   out_3932445056410645276[2] = 0;
   out_3932445056410645276[3] = 0;
   out_3932445056410645276[4] = 0;
   out_3932445056410645276[5] = 0;
   out_3932445056410645276[6] = 0;
   out_3932445056410645276[7] = 0;
   out_3932445056410645276[8] = 1;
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
void car_err_fun(double *nom_x, double *delta_x, double *out_5990325126283696229) {
  err_fun(nom_x, delta_x, out_5990325126283696229);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_4840312477134652911) {
  inv_err_fun(nom_x, true_x, out_4840312477134652911);
}
void car_H_mod_fun(double *state, double *out_7486071668277097381) {
  H_mod_fun(state, out_7486071668277097381);
}
void car_f_fun(double *state, double dt, double *out_6239215601091459055) {
  f_fun(state,  dt, out_6239215601091459055);
}
void car_F_fun(double *state, double dt, double *out_6042794011310802260) {
  F_fun(state,  dt, out_6042794011310802260);
}
void car_h_25(double *state, double *unused, double *out_4777721312846050994) {
  h_25(state, unused, out_4777721312846050994);
}
void car_H_25(double *state, double *unused, double *out_3963091018287605704) {
  H_25(state, unused, out_3963091018287605704);
}
void car_h_24(double *state, double *unused, double *out_8696823769933218749) {
  h_24(state, unused, out_8696823769933218749);
}
void car_H_24(double *state, double *unused, double *out_1737383234308737142) {
  H_24(state, unused, out_1737383234308737142);
}
void car_h_30(double *state, double *unused, double *out_6898187534513149686) {
  h_30(state, unused, out_6898187534513149686);
}
void car_H_30(double *state, double *unused, double *out_2953599323204011051) {
  H_30(state, unused, out_2953599323204011051);
}
void car_h_26(double *state, double *unused, double *out_1896514266852304041) {
  h_26(state, unused, out_1896514266852304041);
}
void car_H_26(double *state, double *unused, double *out_7704594337161661928) {
  H_26(state, unused, out_7704594337161661928);
}
void car_h_27(double *state, double *unused, double *out_5721231165747713429) {
  h_27(state, unused, out_5721231165747713429);
}
void car_H_27(double *state, double *unused, double *out_778836011403586140) {
  H_27(state, unused, out_778836011403586140);
}
void car_h_29(double *state, double *unused, double *out_2083781637493691079) {
  h_29(state, unused, out_2083781637493691079);
}
void car_H_29(double *state, double *unused, double *out_3463830667518403235) {
  H_29(state, unused, out_3463830667518403235);
}
void car_h_28(double *state, double *unused, double *out_5117915281071235912) {
  h_28(state, unused, out_5117915281071235912);
}
void car_H_28(double *state, double *unused, double *out_1618568349551127339) {
  H_28(state, unused, out_1618568349551127339);
}
void car_h_31(double *state, double *unused, double *out_3183873124762365935) {
  h_31(state, unused, out_3183873124762365935);
}
void car_H_31(double *state, double *unused, double *out_3932445056410645276) {
  H_31(state, unused, out_3932445056410645276);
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
