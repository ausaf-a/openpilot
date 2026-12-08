#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void car_update_25(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_24(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_30(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_26(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_27(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_29(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_28(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_31(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_err_fun(double *nom_x, double *delta_x, double *out_515713983410882075);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_514524316459574664);
void car_H_mod_fun(double *state, double *out_8054722577791386366);
void car_f_fun(double *state, double dt, double *out_8049336364209708315);
void car_F_fun(double *state, double dt, double *out_7784359046982626194);
void car_h_25(double *state, double *unused, double *out_9092601426308160073);
void car_H_25(double *state, double *unused, double *out_3894998536028135299);
void car_h_24(double *state, double *unused, double *out_6450030191495423940);
void car_H_24(double *state, double *unused, double *out_3424541053984796575);
void car_h_30(double *state, double *unused, double *out_7000913430259165716);
void car_H_30(double *state, double *unused, double *out_632697794099472899);
void car_h_26(double *state, double *unused, double *out_1999240162598320071);
void car_H_26(double *state, double *unused, double *out_153495217154079075);
void car_h_27(double *state, double *unused, double *out_5035271533238978867);
void car_H_27(double *state, double *unused, double *out_1590896277084470318);
void car_h_29(double *state, double *unused, double *out_6555243385322812579);
void car_H_29(double *state, double *unused, double *out_122466449785080715);
void car_h_28(double *state, double *unused, double *out_72891535557685635);
void car_H_28(double *state, double *unused, double *out_5204865466854611289);
void car_h_31(double *state, double *unused, double *out_3603851262675889128);
void car_H_31(double *state, double *unused, double *out_3925644497905095727);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}