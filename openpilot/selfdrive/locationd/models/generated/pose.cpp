#include "pose.h"

namespace {
#define DIM 18
#define EDIM 18
#define MEDIM 18
typedef void (*Hfun)(double *, double *, double *);
const static double MAHA_THRESH_4 = 7.814727903251177;
const static double MAHA_THRESH_10 = 7.814727903251177;
const static double MAHA_THRESH_13 = 7.814727903251177;
const static double MAHA_THRESH_14 = 7.814727903251177;

/******************************************************************************
 *                      Code generated with SymPy 1.14.0                      *
 *                                                                            *
 *              See http://www.sympy.org/ for more information.               *
 *                                                                            *
 *                         This file is part of 'ekf'                         *
 ******************************************************************************/
void err_fun(double *nom_x, double *delta_x, double *out_1470813240209633652) {
   out_1470813240209633652[0] = delta_x[0] + nom_x[0];
   out_1470813240209633652[1] = delta_x[1] + nom_x[1];
   out_1470813240209633652[2] = delta_x[2] + nom_x[2];
   out_1470813240209633652[3] = delta_x[3] + nom_x[3];
   out_1470813240209633652[4] = delta_x[4] + nom_x[4];
   out_1470813240209633652[5] = delta_x[5] + nom_x[5];
   out_1470813240209633652[6] = delta_x[6] + nom_x[6];
   out_1470813240209633652[7] = delta_x[7] + nom_x[7];
   out_1470813240209633652[8] = delta_x[8] + nom_x[8];
   out_1470813240209633652[9] = delta_x[9] + nom_x[9];
   out_1470813240209633652[10] = delta_x[10] + nom_x[10];
   out_1470813240209633652[11] = delta_x[11] + nom_x[11];
   out_1470813240209633652[12] = delta_x[12] + nom_x[12];
   out_1470813240209633652[13] = delta_x[13] + nom_x[13];
   out_1470813240209633652[14] = delta_x[14] + nom_x[14];
   out_1470813240209633652[15] = delta_x[15] + nom_x[15];
   out_1470813240209633652[16] = delta_x[16] + nom_x[16];
   out_1470813240209633652[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_3155884348138568428) {
   out_3155884348138568428[0] = -nom_x[0] + true_x[0];
   out_3155884348138568428[1] = -nom_x[1] + true_x[1];
   out_3155884348138568428[2] = -nom_x[2] + true_x[2];
   out_3155884348138568428[3] = -nom_x[3] + true_x[3];
   out_3155884348138568428[4] = -nom_x[4] + true_x[4];
   out_3155884348138568428[5] = -nom_x[5] + true_x[5];
   out_3155884348138568428[6] = -nom_x[6] + true_x[6];
   out_3155884348138568428[7] = -nom_x[7] + true_x[7];
   out_3155884348138568428[8] = -nom_x[8] + true_x[8];
   out_3155884348138568428[9] = -nom_x[9] + true_x[9];
   out_3155884348138568428[10] = -nom_x[10] + true_x[10];
   out_3155884348138568428[11] = -nom_x[11] + true_x[11];
   out_3155884348138568428[12] = -nom_x[12] + true_x[12];
   out_3155884348138568428[13] = -nom_x[13] + true_x[13];
   out_3155884348138568428[14] = -nom_x[14] + true_x[14];
   out_3155884348138568428[15] = -nom_x[15] + true_x[15];
   out_3155884348138568428[16] = -nom_x[16] + true_x[16];
   out_3155884348138568428[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_7308488878323456368) {
   out_7308488878323456368[0] = 1.0;
   out_7308488878323456368[1] = 0.0;
   out_7308488878323456368[2] = 0.0;
   out_7308488878323456368[3] = 0.0;
   out_7308488878323456368[4] = 0.0;
   out_7308488878323456368[5] = 0.0;
   out_7308488878323456368[6] = 0.0;
   out_7308488878323456368[7] = 0.0;
   out_7308488878323456368[8] = 0.0;
   out_7308488878323456368[9] = 0.0;
   out_7308488878323456368[10] = 0.0;
   out_7308488878323456368[11] = 0.0;
   out_7308488878323456368[12] = 0.0;
   out_7308488878323456368[13] = 0.0;
   out_7308488878323456368[14] = 0.0;
   out_7308488878323456368[15] = 0.0;
   out_7308488878323456368[16] = 0.0;
   out_7308488878323456368[17] = 0.0;
   out_7308488878323456368[18] = 0.0;
   out_7308488878323456368[19] = 1.0;
   out_7308488878323456368[20] = 0.0;
   out_7308488878323456368[21] = 0.0;
   out_7308488878323456368[22] = 0.0;
   out_7308488878323456368[23] = 0.0;
   out_7308488878323456368[24] = 0.0;
   out_7308488878323456368[25] = 0.0;
   out_7308488878323456368[26] = 0.0;
   out_7308488878323456368[27] = 0.0;
   out_7308488878323456368[28] = 0.0;
   out_7308488878323456368[29] = 0.0;
   out_7308488878323456368[30] = 0.0;
   out_7308488878323456368[31] = 0.0;
   out_7308488878323456368[32] = 0.0;
   out_7308488878323456368[33] = 0.0;
   out_7308488878323456368[34] = 0.0;
   out_7308488878323456368[35] = 0.0;
   out_7308488878323456368[36] = 0.0;
   out_7308488878323456368[37] = 0.0;
   out_7308488878323456368[38] = 1.0;
   out_7308488878323456368[39] = 0.0;
   out_7308488878323456368[40] = 0.0;
   out_7308488878323456368[41] = 0.0;
   out_7308488878323456368[42] = 0.0;
   out_7308488878323456368[43] = 0.0;
   out_7308488878323456368[44] = 0.0;
   out_7308488878323456368[45] = 0.0;
   out_7308488878323456368[46] = 0.0;
   out_7308488878323456368[47] = 0.0;
   out_7308488878323456368[48] = 0.0;
   out_7308488878323456368[49] = 0.0;
   out_7308488878323456368[50] = 0.0;
   out_7308488878323456368[51] = 0.0;
   out_7308488878323456368[52] = 0.0;
   out_7308488878323456368[53] = 0.0;
   out_7308488878323456368[54] = 0.0;
   out_7308488878323456368[55] = 0.0;
   out_7308488878323456368[56] = 0.0;
   out_7308488878323456368[57] = 1.0;
   out_7308488878323456368[58] = 0.0;
   out_7308488878323456368[59] = 0.0;
   out_7308488878323456368[60] = 0.0;
   out_7308488878323456368[61] = 0.0;
   out_7308488878323456368[62] = 0.0;
   out_7308488878323456368[63] = 0.0;
   out_7308488878323456368[64] = 0.0;
   out_7308488878323456368[65] = 0.0;
   out_7308488878323456368[66] = 0.0;
   out_7308488878323456368[67] = 0.0;
   out_7308488878323456368[68] = 0.0;
   out_7308488878323456368[69] = 0.0;
   out_7308488878323456368[70] = 0.0;
   out_7308488878323456368[71] = 0.0;
   out_7308488878323456368[72] = 0.0;
   out_7308488878323456368[73] = 0.0;
   out_7308488878323456368[74] = 0.0;
   out_7308488878323456368[75] = 0.0;
   out_7308488878323456368[76] = 1.0;
   out_7308488878323456368[77] = 0.0;
   out_7308488878323456368[78] = 0.0;
   out_7308488878323456368[79] = 0.0;
   out_7308488878323456368[80] = 0.0;
   out_7308488878323456368[81] = 0.0;
   out_7308488878323456368[82] = 0.0;
   out_7308488878323456368[83] = 0.0;
   out_7308488878323456368[84] = 0.0;
   out_7308488878323456368[85] = 0.0;
   out_7308488878323456368[86] = 0.0;
   out_7308488878323456368[87] = 0.0;
   out_7308488878323456368[88] = 0.0;
   out_7308488878323456368[89] = 0.0;
   out_7308488878323456368[90] = 0.0;
   out_7308488878323456368[91] = 0.0;
   out_7308488878323456368[92] = 0.0;
   out_7308488878323456368[93] = 0.0;
   out_7308488878323456368[94] = 0.0;
   out_7308488878323456368[95] = 1.0;
   out_7308488878323456368[96] = 0.0;
   out_7308488878323456368[97] = 0.0;
   out_7308488878323456368[98] = 0.0;
   out_7308488878323456368[99] = 0.0;
   out_7308488878323456368[100] = 0.0;
   out_7308488878323456368[101] = 0.0;
   out_7308488878323456368[102] = 0.0;
   out_7308488878323456368[103] = 0.0;
   out_7308488878323456368[104] = 0.0;
   out_7308488878323456368[105] = 0.0;
   out_7308488878323456368[106] = 0.0;
   out_7308488878323456368[107] = 0.0;
   out_7308488878323456368[108] = 0.0;
   out_7308488878323456368[109] = 0.0;
   out_7308488878323456368[110] = 0.0;
   out_7308488878323456368[111] = 0.0;
   out_7308488878323456368[112] = 0.0;
   out_7308488878323456368[113] = 0.0;
   out_7308488878323456368[114] = 1.0;
   out_7308488878323456368[115] = 0.0;
   out_7308488878323456368[116] = 0.0;
   out_7308488878323456368[117] = 0.0;
   out_7308488878323456368[118] = 0.0;
   out_7308488878323456368[119] = 0.0;
   out_7308488878323456368[120] = 0.0;
   out_7308488878323456368[121] = 0.0;
   out_7308488878323456368[122] = 0.0;
   out_7308488878323456368[123] = 0.0;
   out_7308488878323456368[124] = 0.0;
   out_7308488878323456368[125] = 0.0;
   out_7308488878323456368[126] = 0.0;
   out_7308488878323456368[127] = 0.0;
   out_7308488878323456368[128] = 0.0;
   out_7308488878323456368[129] = 0.0;
   out_7308488878323456368[130] = 0.0;
   out_7308488878323456368[131] = 0.0;
   out_7308488878323456368[132] = 0.0;
   out_7308488878323456368[133] = 1.0;
   out_7308488878323456368[134] = 0.0;
   out_7308488878323456368[135] = 0.0;
   out_7308488878323456368[136] = 0.0;
   out_7308488878323456368[137] = 0.0;
   out_7308488878323456368[138] = 0.0;
   out_7308488878323456368[139] = 0.0;
   out_7308488878323456368[140] = 0.0;
   out_7308488878323456368[141] = 0.0;
   out_7308488878323456368[142] = 0.0;
   out_7308488878323456368[143] = 0.0;
   out_7308488878323456368[144] = 0.0;
   out_7308488878323456368[145] = 0.0;
   out_7308488878323456368[146] = 0.0;
   out_7308488878323456368[147] = 0.0;
   out_7308488878323456368[148] = 0.0;
   out_7308488878323456368[149] = 0.0;
   out_7308488878323456368[150] = 0.0;
   out_7308488878323456368[151] = 0.0;
   out_7308488878323456368[152] = 1.0;
   out_7308488878323456368[153] = 0.0;
   out_7308488878323456368[154] = 0.0;
   out_7308488878323456368[155] = 0.0;
   out_7308488878323456368[156] = 0.0;
   out_7308488878323456368[157] = 0.0;
   out_7308488878323456368[158] = 0.0;
   out_7308488878323456368[159] = 0.0;
   out_7308488878323456368[160] = 0.0;
   out_7308488878323456368[161] = 0.0;
   out_7308488878323456368[162] = 0.0;
   out_7308488878323456368[163] = 0.0;
   out_7308488878323456368[164] = 0.0;
   out_7308488878323456368[165] = 0.0;
   out_7308488878323456368[166] = 0.0;
   out_7308488878323456368[167] = 0.0;
   out_7308488878323456368[168] = 0.0;
   out_7308488878323456368[169] = 0.0;
   out_7308488878323456368[170] = 0.0;
   out_7308488878323456368[171] = 1.0;
   out_7308488878323456368[172] = 0.0;
   out_7308488878323456368[173] = 0.0;
   out_7308488878323456368[174] = 0.0;
   out_7308488878323456368[175] = 0.0;
   out_7308488878323456368[176] = 0.0;
   out_7308488878323456368[177] = 0.0;
   out_7308488878323456368[178] = 0.0;
   out_7308488878323456368[179] = 0.0;
   out_7308488878323456368[180] = 0.0;
   out_7308488878323456368[181] = 0.0;
   out_7308488878323456368[182] = 0.0;
   out_7308488878323456368[183] = 0.0;
   out_7308488878323456368[184] = 0.0;
   out_7308488878323456368[185] = 0.0;
   out_7308488878323456368[186] = 0.0;
   out_7308488878323456368[187] = 0.0;
   out_7308488878323456368[188] = 0.0;
   out_7308488878323456368[189] = 0.0;
   out_7308488878323456368[190] = 1.0;
   out_7308488878323456368[191] = 0.0;
   out_7308488878323456368[192] = 0.0;
   out_7308488878323456368[193] = 0.0;
   out_7308488878323456368[194] = 0.0;
   out_7308488878323456368[195] = 0.0;
   out_7308488878323456368[196] = 0.0;
   out_7308488878323456368[197] = 0.0;
   out_7308488878323456368[198] = 0.0;
   out_7308488878323456368[199] = 0.0;
   out_7308488878323456368[200] = 0.0;
   out_7308488878323456368[201] = 0.0;
   out_7308488878323456368[202] = 0.0;
   out_7308488878323456368[203] = 0.0;
   out_7308488878323456368[204] = 0.0;
   out_7308488878323456368[205] = 0.0;
   out_7308488878323456368[206] = 0.0;
   out_7308488878323456368[207] = 0.0;
   out_7308488878323456368[208] = 0.0;
   out_7308488878323456368[209] = 1.0;
   out_7308488878323456368[210] = 0.0;
   out_7308488878323456368[211] = 0.0;
   out_7308488878323456368[212] = 0.0;
   out_7308488878323456368[213] = 0.0;
   out_7308488878323456368[214] = 0.0;
   out_7308488878323456368[215] = 0.0;
   out_7308488878323456368[216] = 0.0;
   out_7308488878323456368[217] = 0.0;
   out_7308488878323456368[218] = 0.0;
   out_7308488878323456368[219] = 0.0;
   out_7308488878323456368[220] = 0.0;
   out_7308488878323456368[221] = 0.0;
   out_7308488878323456368[222] = 0.0;
   out_7308488878323456368[223] = 0.0;
   out_7308488878323456368[224] = 0.0;
   out_7308488878323456368[225] = 0.0;
   out_7308488878323456368[226] = 0.0;
   out_7308488878323456368[227] = 0.0;
   out_7308488878323456368[228] = 1.0;
   out_7308488878323456368[229] = 0.0;
   out_7308488878323456368[230] = 0.0;
   out_7308488878323456368[231] = 0.0;
   out_7308488878323456368[232] = 0.0;
   out_7308488878323456368[233] = 0.0;
   out_7308488878323456368[234] = 0.0;
   out_7308488878323456368[235] = 0.0;
   out_7308488878323456368[236] = 0.0;
   out_7308488878323456368[237] = 0.0;
   out_7308488878323456368[238] = 0.0;
   out_7308488878323456368[239] = 0.0;
   out_7308488878323456368[240] = 0.0;
   out_7308488878323456368[241] = 0.0;
   out_7308488878323456368[242] = 0.0;
   out_7308488878323456368[243] = 0.0;
   out_7308488878323456368[244] = 0.0;
   out_7308488878323456368[245] = 0.0;
   out_7308488878323456368[246] = 0.0;
   out_7308488878323456368[247] = 1.0;
   out_7308488878323456368[248] = 0.0;
   out_7308488878323456368[249] = 0.0;
   out_7308488878323456368[250] = 0.0;
   out_7308488878323456368[251] = 0.0;
   out_7308488878323456368[252] = 0.0;
   out_7308488878323456368[253] = 0.0;
   out_7308488878323456368[254] = 0.0;
   out_7308488878323456368[255] = 0.0;
   out_7308488878323456368[256] = 0.0;
   out_7308488878323456368[257] = 0.0;
   out_7308488878323456368[258] = 0.0;
   out_7308488878323456368[259] = 0.0;
   out_7308488878323456368[260] = 0.0;
   out_7308488878323456368[261] = 0.0;
   out_7308488878323456368[262] = 0.0;
   out_7308488878323456368[263] = 0.0;
   out_7308488878323456368[264] = 0.0;
   out_7308488878323456368[265] = 0.0;
   out_7308488878323456368[266] = 1.0;
   out_7308488878323456368[267] = 0.0;
   out_7308488878323456368[268] = 0.0;
   out_7308488878323456368[269] = 0.0;
   out_7308488878323456368[270] = 0.0;
   out_7308488878323456368[271] = 0.0;
   out_7308488878323456368[272] = 0.0;
   out_7308488878323456368[273] = 0.0;
   out_7308488878323456368[274] = 0.0;
   out_7308488878323456368[275] = 0.0;
   out_7308488878323456368[276] = 0.0;
   out_7308488878323456368[277] = 0.0;
   out_7308488878323456368[278] = 0.0;
   out_7308488878323456368[279] = 0.0;
   out_7308488878323456368[280] = 0.0;
   out_7308488878323456368[281] = 0.0;
   out_7308488878323456368[282] = 0.0;
   out_7308488878323456368[283] = 0.0;
   out_7308488878323456368[284] = 0.0;
   out_7308488878323456368[285] = 1.0;
   out_7308488878323456368[286] = 0.0;
   out_7308488878323456368[287] = 0.0;
   out_7308488878323456368[288] = 0.0;
   out_7308488878323456368[289] = 0.0;
   out_7308488878323456368[290] = 0.0;
   out_7308488878323456368[291] = 0.0;
   out_7308488878323456368[292] = 0.0;
   out_7308488878323456368[293] = 0.0;
   out_7308488878323456368[294] = 0.0;
   out_7308488878323456368[295] = 0.0;
   out_7308488878323456368[296] = 0.0;
   out_7308488878323456368[297] = 0.0;
   out_7308488878323456368[298] = 0.0;
   out_7308488878323456368[299] = 0.0;
   out_7308488878323456368[300] = 0.0;
   out_7308488878323456368[301] = 0.0;
   out_7308488878323456368[302] = 0.0;
   out_7308488878323456368[303] = 0.0;
   out_7308488878323456368[304] = 1.0;
   out_7308488878323456368[305] = 0.0;
   out_7308488878323456368[306] = 0.0;
   out_7308488878323456368[307] = 0.0;
   out_7308488878323456368[308] = 0.0;
   out_7308488878323456368[309] = 0.0;
   out_7308488878323456368[310] = 0.0;
   out_7308488878323456368[311] = 0.0;
   out_7308488878323456368[312] = 0.0;
   out_7308488878323456368[313] = 0.0;
   out_7308488878323456368[314] = 0.0;
   out_7308488878323456368[315] = 0.0;
   out_7308488878323456368[316] = 0.0;
   out_7308488878323456368[317] = 0.0;
   out_7308488878323456368[318] = 0.0;
   out_7308488878323456368[319] = 0.0;
   out_7308488878323456368[320] = 0.0;
   out_7308488878323456368[321] = 0.0;
   out_7308488878323456368[322] = 0.0;
   out_7308488878323456368[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_468959595634694726) {
   out_468959595634694726[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_468959595634694726[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_468959595634694726[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_468959595634694726[3] = dt*state[12] + state[3];
   out_468959595634694726[4] = dt*state[13] + state[4];
   out_468959595634694726[5] = dt*state[14] + state[5];
   out_468959595634694726[6] = state[6];
   out_468959595634694726[7] = state[7];
   out_468959595634694726[8] = state[8];
   out_468959595634694726[9] = state[9];
   out_468959595634694726[10] = state[10];
   out_468959595634694726[11] = state[11];
   out_468959595634694726[12] = state[12];
   out_468959595634694726[13] = state[13];
   out_468959595634694726[14] = state[14];
   out_468959595634694726[15] = state[15];
   out_468959595634694726[16] = state[16];
   out_468959595634694726[17] = state[17];
}
void F_fun(double *state, double dt, double *out_6054075049452854985) {
   out_6054075049452854985[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6054075049452854985[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6054075049452854985[2] = 0;
   out_6054075049452854985[3] = 0;
   out_6054075049452854985[4] = 0;
   out_6054075049452854985[5] = 0;
   out_6054075049452854985[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6054075049452854985[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6054075049452854985[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6054075049452854985[9] = 0;
   out_6054075049452854985[10] = 0;
   out_6054075049452854985[11] = 0;
   out_6054075049452854985[12] = 0;
   out_6054075049452854985[13] = 0;
   out_6054075049452854985[14] = 0;
   out_6054075049452854985[15] = 0;
   out_6054075049452854985[16] = 0;
   out_6054075049452854985[17] = 0;
   out_6054075049452854985[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_6054075049452854985[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_6054075049452854985[20] = 0;
   out_6054075049452854985[21] = 0;
   out_6054075049452854985[22] = 0;
   out_6054075049452854985[23] = 0;
   out_6054075049452854985[24] = 0;
   out_6054075049452854985[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_6054075049452854985[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_6054075049452854985[27] = 0;
   out_6054075049452854985[28] = 0;
   out_6054075049452854985[29] = 0;
   out_6054075049452854985[30] = 0;
   out_6054075049452854985[31] = 0;
   out_6054075049452854985[32] = 0;
   out_6054075049452854985[33] = 0;
   out_6054075049452854985[34] = 0;
   out_6054075049452854985[35] = 0;
   out_6054075049452854985[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6054075049452854985[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6054075049452854985[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6054075049452854985[39] = 0;
   out_6054075049452854985[40] = 0;
   out_6054075049452854985[41] = 0;
   out_6054075049452854985[42] = 0;
   out_6054075049452854985[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6054075049452854985[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6054075049452854985[45] = 0;
   out_6054075049452854985[46] = 0;
   out_6054075049452854985[47] = 0;
   out_6054075049452854985[48] = 0;
   out_6054075049452854985[49] = 0;
   out_6054075049452854985[50] = 0;
   out_6054075049452854985[51] = 0;
   out_6054075049452854985[52] = 0;
   out_6054075049452854985[53] = 0;
   out_6054075049452854985[54] = 0;
   out_6054075049452854985[55] = 0;
   out_6054075049452854985[56] = 0;
   out_6054075049452854985[57] = 1;
   out_6054075049452854985[58] = 0;
   out_6054075049452854985[59] = 0;
   out_6054075049452854985[60] = 0;
   out_6054075049452854985[61] = 0;
   out_6054075049452854985[62] = 0;
   out_6054075049452854985[63] = 0;
   out_6054075049452854985[64] = 0;
   out_6054075049452854985[65] = 0;
   out_6054075049452854985[66] = dt;
   out_6054075049452854985[67] = 0;
   out_6054075049452854985[68] = 0;
   out_6054075049452854985[69] = 0;
   out_6054075049452854985[70] = 0;
   out_6054075049452854985[71] = 0;
   out_6054075049452854985[72] = 0;
   out_6054075049452854985[73] = 0;
   out_6054075049452854985[74] = 0;
   out_6054075049452854985[75] = 0;
   out_6054075049452854985[76] = 1;
   out_6054075049452854985[77] = 0;
   out_6054075049452854985[78] = 0;
   out_6054075049452854985[79] = 0;
   out_6054075049452854985[80] = 0;
   out_6054075049452854985[81] = 0;
   out_6054075049452854985[82] = 0;
   out_6054075049452854985[83] = 0;
   out_6054075049452854985[84] = 0;
   out_6054075049452854985[85] = dt;
   out_6054075049452854985[86] = 0;
   out_6054075049452854985[87] = 0;
   out_6054075049452854985[88] = 0;
   out_6054075049452854985[89] = 0;
   out_6054075049452854985[90] = 0;
   out_6054075049452854985[91] = 0;
   out_6054075049452854985[92] = 0;
   out_6054075049452854985[93] = 0;
   out_6054075049452854985[94] = 0;
   out_6054075049452854985[95] = 1;
   out_6054075049452854985[96] = 0;
   out_6054075049452854985[97] = 0;
   out_6054075049452854985[98] = 0;
   out_6054075049452854985[99] = 0;
   out_6054075049452854985[100] = 0;
   out_6054075049452854985[101] = 0;
   out_6054075049452854985[102] = 0;
   out_6054075049452854985[103] = 0;
   out_6054075049452854985[104] = dt;
   out_6054075049452854985[105] = 0;
   out_6054075049452854985[106] = 0;
   out_6054075049452854985[107] = 0;
   out_6054075049452854985[108] = 0;
   out_6054075049452854985[109] = 0;
   out_6054075049452854985[110] = 0;
   out_6054075049452854985[111] = 0;
   out_6054075049452854985[112] = 0;
   out_6054075049452854985[113] = 0;
   out_6054075049452854985[114] = 1;
   out_6054075049452854985[115] = 0;
   out_6054075049452854985[116] = 0;
   out_6054075049452854985[117] = 0;
   out_6054075049452854985[118] = 0;
   out_6054075049452854985[119] = 0;
   out_6054075049452854985[120] = 0;
   out_6054075049452854985[121] = 0;
   out_6054075049452854985[122] = 0;
   out_6054075049452854985[123] = 0;
   out_6054075049452854985[124] = 0;
   out_6054075049452854985[125] = 0;
   out_6054075049452854985[126] = 0;
   out_6054075049452854985[127] = 0;
   out_6054075049452854985[128] = 0;
   out_6054075049452854985[129] = 0;
   out_6054075049452854985[130] = 0;
   out_6054075049452854985[131] = 0;
   out_6054075049452854985[132] = 0;
   out_6054075049452854985[133] = 1;
   out_6054075049452854985[134] = 0;
   out_6054075049452854985[135] = 0;
   out_6054075049452854985[136] = 0;
   out_6054075049452854985[137] = 0;
   out_6054075049452854985[138] = 0;
   out_6054075049452854985[139] = 0;
   out_6054075049452854985[140] = 0;
   out_6054075049452854985[141] = 0;
   out_6054075049452854985[142] = 0;
   out_6054075049452854985[143] = 0;
   out_6054075049452854985[144] = 0;
   out_6054075049452854985[145] = 0;
   out_6054075049452854985[146] = 0;
   out_6054075049452854985[147] = 0;
   out_6054075049452854985[148] = 0;
   out_6054075049452854985[149] = 0;
   out_6054075049452854985[150] = 0;
   out_6054075049452854985[151] = 0;
   out_6054075049452854985[152] = 1;
   out_6054075049452854985[153] = 0;
   out_6054075049452854985[154] = 0;
   out_6054075049452854985[155] = 0;
   out_6054075049452854985[156] = 0;
   out_6054075049452854985[157] = 0;
   out_6054075049452854985[158] = 0;
   out_6054075049452854985[159] = 0;
   out_6054075049452854985[160] = 0;
   out_6054075049452854985[161] = 0;
   out_6054075049452854985[162] = 0;
   out_6054075049452854985[163] = 0;
   out_6054075049452854985[164] = 0;
   out_6054075049452854985[165] = 0;
   out_6054075049452854985[166] = 0;
   out_6054075049452854985[167] = 0;
   out_6054075049452854985[168] = 0;
   out_6054075049452854985[169] = 0;
   out_6054075049452854985[170] = 0;
   out_6054075049452854985[171] = 1;
   out_6054075049452854985[172] = 0;
   out_6054075049452854985[173] = 0;
   out_6054075049452854985[174] = 0;
   out_6054075049452854985[175] = 0;
   out_6054075049452854985[176] = 0;
   out_6054075049452854985[177] = 0;
   out_6054075049452854985[178] = 0;
   out_6054075049452854985[179] = 0;
   out_6054075049452854985[180] = 0;
   out_6054075049452854985[181] = 0;
   out_6054075049452854985[182] = 0;
   out_6054075049452854985[183] = 0;
   out_6054075049452854985[184] = 0;
   out_6054075049452854985[185] = 0;
   out_6054075049452854985[186] = 0;
   out_6054075049452854985[187] = 0;
   out_6054075049452854985[188] = 0;
   out_6054075049452854985[189] = 0;
   out_6054075049452854985[190] = 1;
   out_6054075049452854985[191] = 0;
   out_6054075049452854985[192] = 0;
   out_6054075049452854985[193] = 0;
   out_6054075049452854985[194] = 0;
   out_6054075049452854985[195] = 0;
   out_6054075049452854985[196] = 0;
   out_6054075049452854985[197] = 0;
   out_6054075049452854985[198] = 0;
   out_6054075049452854985[199] = 0;
   out_6054075049452854985[200] = 0;
   out_6054075049452854985[201] = 0;
   out_6054075049452854985[202] = 0;
   out_6054075049452854985[203] = 0;
   out_6054075049452854985[204] = 0;
   out_6054075049452854985[205] = 0;
   out_6054075049452854985[206] = 0;
   out_6054075049452854985[207] = 0;
   out_6054075049452854985[208] = 0;
   out_6054075049452854985[209] = 1;
   out_6054075049452854985[210] = 0;
   out_6054075049452854985[211] = 0;
   out_6054075049452854985[212] = 0;
   out_6054075049452854985[213] = 0;
   out_6054075049452854985[214] = 0;
   out_6054075049452854985[215] = 0;
   out_6054075049452854985[216] = 0;
   out_6054075049452854985[217] = 0;
   out_6054075049452854985[218] = 0;
   out_6054075049452854985[219] = 0;
   out_6054075049452854985[220] = 0;
   out_6054075049452854985[221] = 0;
   out_6054075049452854985[222] = 0;
   out_6054075049452854985[223] = 0;
   out_6054075049452854985[224] = 0;
   out_6054075049452854985[225] = 0;
   out_6054075049452854985[226] = 0;
   out_6054075049452854985[227] = 0;
   out_6054075049452854985[228] = 1;
   out_6054075049452854985[229] = 0;
   out_6054075049452854985[230] = 0;
   out_6054075049452854985[231] = 0;
   out_6054075049452854985[232] = 0;
   out_6054075049452854985[233] = 0;
   out_6054075049452854985[234] = 0;
   out_6054075049452854985[235] = 0;
   out_6054075049452854985[236] = 0;
   out_6054075049452854985[237] = 0;
   out_6054075049452854985[238] = 0;
   out_6054075049452854985[239] = 0;
   out_6054075049452854985[240] = 0;
   out_6054075049452854985[241] = 0;
   out_6054075049452854985[242] = 0;
   out_6054075049452854985[243] = 0;
   out_6054075049452854985[244] = 0;
   out_6054075049452854985[245] = 0;
   out_6054075049452854985[246] = 0;
   out_6054075049452854985[247] = 1;
   out_6054075049452854985[248] = 0;
   out_6054075049452854985[249] = 0;
   out_6054075049452854985[250] = 0;
   out_6054075049452854985[251] = 0;
   out_6054075049452854985[252] = 0;
   out_6054075049452854985[253] = 0;
   out_6054075049452854985[254] = 0;
   out_6054075049452854985[255] = 0;
   out_6054075049452854985[256] = 0;
   out_6054075049452854985[257] = 0;
   out_6054075049452854985[258] = 0;
   out_6054075049452854985[259] = 0;
   out_6054075049452854985[260] = 0;
   out_6054075049452854985[261] = 0;
   out_6054075049452854985[262] = 0;
   out_6054075049452854985[263] = 0;
   out_6054075049452854985[264] = 0;
   out_6054075049452854985[265] = 0;
   out_6054075049452854985[266] = 1;
   out_6054075049452854985[267] = 0;
   out_6054075049452854985[268] = 0;
   out_6054075049452854985[269] = 0;
   out_6054075049452854985[270] = 0;
   out_6054075049452854985[271] = 0;
   out_6054075049452854985[272] = 0;
   out_6054075049452854985[273] = 0;
   out_6054075049452854985[274] = 0;
   out_6054075049452854985[275] = 0;
   out_6054075049452854985[276] = 0;
   out_6054075049452854985[277] = 0;
   out_6054075049452854985[278] = 0;
   out_6054075049452854985[279] = 0;
   out_6054075049452854985[280] = 0;
   out_6054075049452854985[281] = 0;
   out_6054075049452854985[282] = 0;
   out_6054075049452854985[283] = 0;
   out_6054075049452854985[284] = 0;
   out_6054075049452854985[285] = 1;
   out_6054075049452854985[286] = 0;
   out_6054075049452854985[287] = 0;
   out_6054075049452854985[288] = 0;
   out_6054075049452854985[289] = 0;
   out_6054075049452854985[290] = 0;
   out_6054075049452854985[291] = 0;
   out_6054075049452854985[292] = 0;
   out_6054075049452854985[293] = 0;
   out_6054075049452854985[294] = 0;
   out_6054075049452854985[295] = 0;
   out_6054075049452854985[296] = 0;
   out_6054075049452854985[297] = 0;
   out_6054075049452854985[298] = 0;
   out_6054075049452854985[299] = 0;
   out_6054075049452854985[300] = 0;
   out_6054075049452854985[301] = 0;
   out_6054075049452854985[302] = 0;
   out_6054075049452854985[303] = 0;
   out_6054075049452854985[304] = 1;
   out_6054075049452854985[305] = 0;
   out_6054075049452854985[306] = 0;
   out_6054075049452854985[307] = 0;
   out_6054075049452854985[308] = 0;
   out_6054075049452854985[309] = 0;
   out_6054075049452854985[310] = 0;
   out_6054075049452854985[311] = 0;
   out_6054075049452854985[312] = 0;
   out_6054075049452854985[313] = 0;
   out_6054075049452854985[314] = 0;
   out_6054075049452854985[315] = 0;
   out_6054075049452854985[316] = 0;
   out_6054075049452854985[317] = 0;
   out_6054075049452854985[318] = 0;
   out_6054075049452854985[319] = 0;
   out_6054075049452854985[320] = 0;
   out_6054075049452854985[321] = 0;
   out_6054075049452854985[322] = 0;
   out_6054075049452854985[323] = 1;
}
void h_4(double *state, double *unused, double *out_6655442631106970131) {
   out_6655442631106970131[0] = state[6] + state[9];
   out_6655442631106970131[1] = state[7] + state[10];
   out_6655442631106970131[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_8062649880378168975) {
   out_8062649880378168975[0] = 0;
   out_8062649880378168975[1] = 0;
   out_8062649880378168975[2] = 0;
   out_8062649880378168975[3] = 0;
   out_8062649880378168975[4] = 0;
   out_8062649880378168975[5] = 0;
   out_8062649880378168975[6] = 1;
   out_8062649880378168975[7] = 0;
   out_8062649880378168975[8] = 0;
   out_8062649880378168975[9] = 1;
   out_8062649880378168975[10] = 0;
   out_8062649880378168975[11] = 0;
   out_8062649880378168975[12] = 0;
   out_8062649880378168975[13] = 0;
   out_8062649880378168975[14] = 0;
   out_8062649880378168975[15] = 0;
   out_8062649880378168975[16] = 0;
   out_8062649880378168975[17] = 0;
   out_8062649880378168975[18] = 0;
   out_8062649880378168975[19] = 0;
   out_8062649880378168975[20] = 0;
   out_8062649880378168975[21] = 0;
   out_8062649880378168975[22] = 0;
   out_8062649880378168975[23] = 0;
   out_8062649880378168975[24] = 0;
   out_8062649880378168975[25] = 1;
   out_8062649880378168975[26] = 0;
   out_8062649880378168975[27] = 0;
   out_8062649880378168975[28] = 1;
   out_8062649880378168975[29] = 0;
   out_8062649880378168975[30] = 0;
   out_8062649880378168975[31] = 0;
   out_8062649880378168975[32] = 0;
   out_8062649880378168975[33] = 0;
   out_8062649880378168975[34] = 0;
   out_8062649880378168975[35] = 0;
   out_8062649880378168975[36] = 0;
   out_8062649880378168975[37] = 0;
   out_8062649880378168975[38] = 0;
   out_8062649880378168975[39] = 0;
   out_8062649880378168975[40] = 0;
   out_8062649880378168975[41] = 0;
   out_8062649880378168975[42] = 0;
   out_8062649880378168975[43] = 0;
   out_8062649880378168975[44] = 1;
   out_8062649880378168975[45] = 0;
   out_8062649880378168975[46] = 0;
   out_8062649880378168975[47] = 1;
   out_8062649880378168975[48] = 0;
   out_8062649880378168975[49] = 0;
   out_8062649880378168975[50] = 0;
   out_8062649880378168975[51] = 0;
   out_8062649880378168975[52] = 0;
   out_8062649880378168975[53] = 0;
}
void h_10(double *state, double *unused, double *out_3512459092109698476) {
   out_3512459092109698476[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_3512459092109698476[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_3512459092109698476[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_905102126078144708) {
   out_905102126078144708[0] = 0;
   out_905102126078144708[1] = 9.8100000000000005*cos(state[1]);
   out_905102126078144708[2] = 0;
   out_905102126078144708[3] = 0;
   out_905102126078144708[4] = -state[8];
   out_905102126078144708[5] = state[7];
   out_905102126078144708[6] = 0;
   out_905102126078144708[7] = state[5];
   out_905102126078144708[8] = -state[4];
   out_905102126078144708[9] = 0;
   out_905102126078144708[10] = 0;
   out_905102126078144708[11] = 0;
   out_905102126078144708[12] = 1;
   out_905102126078144708[13] = 0;
   out_905102126078144708[14] = 0;
   out_905102126078144708[15] = 1;
   out_905102126078144708[16] = 0;
   out_905102126078144708[17] = 0;
   out_905102126078144708[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_905102126078144708[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_905102126078144708[20] = 0;
   out_905102126078144708[21] = state[8];
   out_905102126078144708[22] = 0;
   out_905102126078144708[23] = -state[6];
   out_905102126078144708[24] = -state[5];
   out_905102126078144708[25] = 0;
   out_905102126078144708[26] = state[3];
   out_905102126078144708[27] = 0;
   out_905102126078144708[28] = 0;
   out_905102126078144708[29] = 0;
   out_905102126078144708[30] = 0;
   out_905102126078144708[31] = 1;
   out_905102126078144708[32] = 0;
   out_905102126078144708[33] = 0;
   out_905102126078144708[34] = 1;
   out_905102126078144708[35] = 0;
   out_905102126078144708[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_905102126078144708[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_905102126078144708[38] = 0;
   out_905102126078144708[39] = -state[7];
   out_905102126078144708[40] = state[6];
   out_905102126078144708[41] = 0;
   out_905102126078144708[42] = state[4];
   out_905102126078144708[43] = -state[3];
   out_905102126078144708[44] = 0;
   out_905102126078144708[45] = 0;
   out_905102126078144708[46] = 0;
   out_905102126078144708[47] = 0;
   out_905102126078144708[48] = 0;
   out_905102126078144708[49] = 0;
   out_905102126078144708[50] = 1;
   out_905102126078144708[51] = 0;
   out_905102126078144708[52] = 0;
   out_905102126078144708[53] = 1;
}
void h_13(double *state, double *unused, double *out_7431566447311514882) {
   out_7431566447311514882[0] = state[3];
   out_7431566447311514882[1] = state[4];
   out_7431566447311514882[2] = state[5];
}
void H_13(double *state, double *unused, double *out_2773462985014681712) {
   out_2773462985014681712[0] = 0;
   out_2773462985014681712[1] = 0;
   out_2773462985014681712[2] = 0;
   out_2773462985014681712[3] = 1;
   out_2773462985014681712[4] = 0;
   out_2773462985014681712[5] = 0;
   out_2773462985014681712[6] = 0;
   out_2773462985014681712[7] = 0;
   out_2773462985014681712[8] = 0;
   out_2773462985014681712[9] = 0;
   out_2773462985014681712[10] = 0;
   out_2773462985014681712[11] = 0;
   out_2773462985014681712[12] = 0;
   out_2773462985014681712[13] = 0;
   out_2773462985014681712[14] = 0;
   out_2773462985014681712[15] = 0;
   out_2773462985014681712[16] = 0;
   out_2773462985014681712[17] = 0;
   out_2773462985014681712[18] = 0;
   out_2773462985014681712[19] = 0;
   out_2773462985014681712[20] = 0;
   out_2773462985014681712[21] = 0;
   out_2773462985014681712[22] = 1;
   out_2773462985014681712[23] = 0;
   out_2773462985014681712[24] = 0;
   out_2773462985014681712[25] = 0;
   out_2773462985014681712[26] = 0;
   out_2773462985014681712[27] = 0;
   out_2773462985014681712[28] = 0;
   out_2773462985014681712[29] = 0;
   out_2773462985014681712[30] = 0;
   out_2773462985014681712[31] = 0;
   out_2773462985014681712[32] = 0;
   out_2773462985014681712[33] = 0;
   out_2773462985014681712[34] = 0;
   out_2773462985014681712[35] = 0;
   out_2773462985014681712[36] = 0;
   out_2773462985014681712[37] = 0;
   out_2773462985014681712[38] = 0;
   out_2773462985014681712[39] = 0;
   out_2773462985014681712[40] = 0;
   out_2773462985014681712[41] = 1;
   out_2773462985014681712[42] = 0;
   out_2773462985014681712[43] = 0;
   out_2773462985014681712[44] = 0;
   out_2773462985014681712[45] = 0;
   out_2773462985014681712[46] = 0;
   out_2773462985014681712[47] = 0;
   out_2773462985014681712[48] = 0;
   out_2773462985014681712[49] = 0;
   out_2773462985014681712[50] = 0;
   out_2773462985014681712[51] = 0;
   out_2773462985014681712[52] = 0;
   out_2773462985014681712[53] = 0;
}
void h_14(double *state, double *unused, double *out_9222793400682572262) {
   out_9222793400682572262[0] = state[6];
   out_9222793400682572262[1] = state[7];
   out_9222793400682572262[2] = state[8];
}
void H_14(double *state, double *unused, double *out_6420853336991898112) {
   out_6420853336991898112[0] = 0;
   out_6420853336991898112[1] = 0;
   out_6420853336991898112[2] = 0;
   out_6420853336991898112[3] = 0;
   out_6420853336991898112[4] = 0;
   out_6420853336991898112[5] = 0;
   out_6420853336991898112[6] = 1;
   out_6420853336991898112[7] = 0;
   out_6420853336991898112[8] = 0;
   out_6420853336991898112[9] = 0;
   out_6420853336991898112[10] = 0;
   out_6420853336991898112[11] = 0;
   out_6420853336991898112[12] = 0;
   out_6420853336991898112[13] = 0;
   out_6420853336991898112[14] = 0;
   out_6420853336991898112[15] = 0;
   out_6420853336991898112[16] = 0;
   out_6420853336991898112[17] = 0;
   out_6420853336991898112[18] = 0;
   out_6420853336991898112[19] = 0;
   out_6420853336991898112[20] = 0;
   out_6420853336991898112[21] = 0;
   out_6420853336991898112[22] = 0;
   out_6420853336991898112[23] = 0;
   out_6420853336991898112[24] = 0;
   out_6420853336991898112[25] = 1;
   out_6420853336991898112[26] = 0;
   out_6420853336991898112[27] = 0;
   out_6420853336991898112[28] = 0;
   out_6420853336991898112[29] = 0;
   out_6420853336991898112[30] = 0;
   out_6420853336991898112[31] = 0;
   out_6420853336991898112[32] = 0;
   out_6420853336991898112[33] = 0;
   out_6420853336991898112[34] = 0;
   out_6420853336991898112[35] = 0;
   out_6420853336991898112[36] = 0;
   out_6420853336991898112[37] = 0;
   out_6420853336991898112[38] = 0;
   out_6420853336991898112[39] = 0;
   out_6420853336991898112[40] = 0;
   out_6420853336991898112[41] = 0;
   out_6420853336991898112[42] = 0;
   out_6420853336991898112[43] = 0;
   out_6420853336991898112[44] = 1;
   out_6420853336991898112[45] = 0;
   out_6420853336991898112[46] = 0;
   out_6420853336991898112[47] = 0;
   out_6420853336991898112[48] = 0;
   out_6420853336991898112[49] = 0;
   out_6420853336991898112[50] = 0;
   out_6420853336991898112[51] = 0;
   out_6420853336991898112[52] = 0;
   out_6420853336991898112[53] = 0;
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

void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_4, H_4, NULL, in_z, in_R, in_ea, MAHA_THRESH_4);
}
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_10, H_10, NULL, in_z, in_R, in_ea, MAHA_THRESH_10);
}
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_13, H_13, NULL, in_z, in_R, in_ea, MAHA_THRESH_13);
}
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_14, H_14, NULL, in_z, in_R, in_ea, MAHA_THRESH_14);
}
void pose_err_fun(double *nom_x, double *delta_x, double *out_1470813240209633652) {
  err_fun(nom_x, delta_x, out_1470813240209633652);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_3155884348138568428) {
  inv_err_fun(nom_x, true_x, out_3155884348138568428);
}
void pose_H_mod_fun(double *state, double *out_7308488878323456368) {
  H_mod_fun(state, out_7308488878323456368);
}
void pose_f_fun(double *state, double dt, double *out_468959595634694726) {
  f_fun(state,  dt, out_468959595634694726);
}
void pose_F_fun(double *state, double dt, double *out_6054075049452854985) {
  F_fun(state,  dt, out_6054075049452854985);
}
void pose_h_4(double *state, double *unused, double *out_6655442631106970131) {
  h_4(state, unused, out_6655442631106970131);
}
void pose_H_4(double *state, double *unused, double *out_8062649880378168975) {
  H_4(state, unused, out_8062649880378168975);
}
void pose_h_10(double *state, double *unused, double *out_3512459092109698476) {
  h_10(state, unused, out_3512459092109698476);
}
void pose_H_10(double *state, double *unused, double *out_905102126078144708) {
  H_10(state, unused, out_905102126078144708);
}
void pose_h_13(double *state, double *unused, double *out_7431566447311514882) {
  h_13(state, unused, out_7431566447311514882);
}
void pose_H_13(double *state, double *unused, double *out_2773462985014681712) {
  H_13(state, unused, out_2773462985014681712);
}
void pose_h_14(double *state, double *unused, double *out_9222793400682572262) {
  h_14(state, unused, out_9222793400682572262);
}
void pose_H_14(double *state, double *unused, double *out_6420853336991898112) {
  H_14(state, unused, out_6420853336991898112);
}
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt) {
  predict(in_x, in_P, in_Q, dt);
}
}

const EKF pose = {
  .name = "pose",
  .kinds = { 4, 10, 13, 14 },
  .feature_kinds = {  },
  .f_fun = pose_f_fun,
  .F_fun = pose_F_fun,
  .err_fun = pose_err_fun,
  .inv_err_fun = pose_inv_err_fun,
  .H_mod_fun = pose_H_mod_fun,
  .predict = pose_predict,
  .hs = {
    { 4, pose_h_4 },
    { 10, pose_h_10 },
    { 13, pose_h_13 },
    { 14, pose_h_14 },
  },
  .Hs = {
    { 4, pose_H_4 },
    { 10, pose_H_10 },
    { 13, pose_H_13 },
    { 14, pose_H_14 },
  },
  .updates = {
    { 4, pose_update_4 },
    { 10, pose_update_10 },
    { 13, pose_update_13 },
    { 14, pose_update_14 },
  },
  .Hes = {
  },
  .sets = {
  },
  .extra_routines = {
  },
};

ekf_lib_init(pose)
