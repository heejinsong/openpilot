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
void car_err_fun(double *nom_x, double *delta_x, double *out_152904537200918765);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_2725482774740667515);
void car_H_mod_fun(double *state, double *out_8347174619824779116);
void car_f_fun(double *state, double dt, double *out_223067699637337782);
void car_F_fun(double *state, double dt, double *out_2123362109300206400);
void car_h_25(double *state, double *unused, double *out_8759108223697582016);
void car_H_25(double *state, double *unused, double *out_3552343776896910007);
void car_h_24(double *state, double *unused, double *out_3590874033898409103);
void car_H_24(double *state, double *unused, double *out_1379694177891410441);
void car_h_30(double *state, double *unused, double *out_8926727995281623822);
void car_H_30(double *state, double *unused, double *out_975352553230698191);
void car_h_26(double *state, double *unused, double *out_8323412110605146305);
void car_H_26(double *state, double *unused, double *out_189159541977146217);
void car_h_27(double *state, double *unused, double *out_3692690704979239293);
void car_H_27(double *state, double *unused, double *out_3150115865031123102);
void car_h_29(double *state, double *unused, double *out_7983218142379961387);
void car_H_29(double *state, double *unused, double *out_465121208916306007);
void car_h_28(double *state, double *unused, double *out_1308982562681606352);
void car_H_28(double *state, double *unused, double *out_1498509062649020244);
void car_h_31(double *state, double *unused, double *out_3243024718990476329);
void car_H_31(double *state, double *unused, double *out_815367644210497693);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_mass(double x);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}