#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_8086846970718508240);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_1832655502744749984);
void pose_H_mod_fun(double *state, double *out_1411228292023966277);
void pose_f_fun(double *state, double dt, double *out_6842285793791481627);
void pose_F_fun(double *state, double dt, double *out_8315803097925666579);
void pose_h_4(double *state, double *unused, double *out_8662315820550819928);
void pose_H_4(double *state, double *unused, double *out_213280810141068173);
void pose_h_10(double *state, double *unused, double *out_6619901673616343321);
void pose_H_10(double *state, double *unused, double *out_8974468264798008424);
void pose_h_13(double *state, double *unused, double *out_6733221293471296944);
void pose_H_13(double *state, double *unused, double *out_2998993015191264628);
void pose_h_14(double *state, double *unused, double *out_5104146620306377122);
void pose_H_14(double *state, double *unused, double *out_3749960046198416356);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}