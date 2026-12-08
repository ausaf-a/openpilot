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
void car_err_fun(double *nom_x, double *delta_x, double *out_5990325126283696229);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_4840312477134652911);
void car_H_mod_fun(double *state, double *out_7486071668277097381);
void car_f_fun(double *state, double dt, double *out_6239215601091459055);
void car_F_fun(double *state, double dt, double *out_6042794011310802260);
void car_h_25(double *state, double *unused, double *out_4777721312846050994);
void car_H_25(double *state, double *unused, double *out_3963091018287605704);
void car_h_24(double *state, double *unused, double *out_8696823769933218749);
void car_H_24(double *state, double *unused, double *out_1737383234308737142);
void car_h_30(double *state, double *unused, double *out_6898187534513149686);
void car_H_30(double *state, double *unused, double *out_2953599323204011051);
void car_h_26(double *state, double *unused, double *out_1896514266852304041);
void car_H_26(double *state, double *unused, double *out_7704594337161661928);
void car_h_27(double *state, double *unused, double *out_5721231165747713429);
void car_H_27(double *state, double *unused, double *out_778836011403586140);
void car_h_29(double *state, double *unused, double *out_2083781637493691079);
void car_H_29(double *state, double *unused, double *out_3463830667518403235);
void car_h_28(double *state, double *unused, double *out_5117915281071235912);
void car_H_28(double *state, double *unused, double *out_1618568349551127339);
void car_h_31(double *state, double *unused, double *out_3183873124762365935);
void car_H_31(double *state, double *unused, double *out_3932445056410645276);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}