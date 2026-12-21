#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_1470813240209633652);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_3155884348138568428);
void pose_H_mod_fun(double *state, double *out_7308488878323456368);
void pose_f_fun(double *state, double dt, double *out_468959595634694726);
void pose_F_fun(double *state, double dt, double *out_6054075049452854985);
void pose_h_4(double *state, double *unused, double *out_6655442631106970131);
void pose_H_4(double *state, double *unused, double *out_8062649880378168975);
void pose_h_10(double *state, double *unused, double *out_3512459092109698476);
void pose_H_10(double *state, double *unused, double *out_905102126078144708);
void pose_h_13(double *state, double *unused, double *out_7431566447311514882);
void pose_H_13(double *state, double *unused, double *out_2773462985014681712);
void pose_h_14(double *state, double *unused, double *out_9222793400682572262);
void pose_H_14(double *state, double *unused, double *out_6420853336991898112);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}