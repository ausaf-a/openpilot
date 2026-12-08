#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_1530194889534217080);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_4355352519586840218);
void pose_H_mod_fun(double *state, double *out_2054470334240449610);
void pose_f_fun(double *state, double dt, double *out_1197553383820488859);
void pose_F_fun(double *state, double dt, double *out_3193557465340184302);
void pose_h_4(double *state, double *unused, double *out_8570198844882031114);
void pose_H_4(double *state, double *unused, double *out_112466070272954931);
void pose_h_10(double *state, double *unused, double *out_1689170587107491589);
void pose_H_10(double *state, double *unused, double *out_6391831454240669838);
void pose_h_13(double *state, double *unused, double *out_2347834408324591967);
void pose_H_13(double *state, double *unused, double *out_7723097278589655860);
void pose_h_14(double *state, double *unused, double *out_4294829790110204734);
void pose_H_14(double *state, double *unused, double *out_4075706926612439460);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}