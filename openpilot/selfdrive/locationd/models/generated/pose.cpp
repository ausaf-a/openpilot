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
void err_fun(double *nom_x, double *delta_x, double *out_1530194889534217080) {
   out_1530194889534217080[0] = delta_x[0] + nom_x[0];
   out_1530194889534217080[1] = delta_x[1] + nom_x[1];
   out_1530194889534217080[2] = delta_x[2] + nom_x[2];
   out_1530194889534217080[3] = delta_x[3] + nom_x[3];
   out_1530194889534217080[4] = delta_x[4] + nom_x[4];
   out_1530194889534217080[5] = delta_x[5] + nom_x[5];
   out_1530194889534217080[6] = delta_x[6] + nom_x[6];
   out_1530194889534217080[7] = delta_x[7] + nom_x[7];
   out_1530194889534217080[8] = delta_x[8] + nom_x[8];
   out_1530194889534217080[9] = delta_x[9] + nom_x[9];
   out_1530194889534217080[10] = delta_x[10] + nom_x[10];
   out_1530194889534217080[11] = delta_x[11] + nom_x[11];
   out_1530194889534217080[12] = delta_x[12] + nom_x[12];
   out_1530194889534217080[13] = delta_x[13] + nom_x[13];
   out_1530194889534217080[14] = delta_x[14] + nom_x[14];
   out_1530194889534217080[15] = delta_x[15] + nom_x[15];
   out_1530194889534217080[16] = delta_x[16] + nom_x[16];
   out_1530194889534217080[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_4355352519586840218) {
   out_4355352519586840218[0] = -nom_x[0] + true_x[0];
   out_4355352519586840218[1] = -nom_x[1] + true_x[1];
   out_4355352519586840218[2] = -nom_x[2] + true_x[2];
   out_4355352519586840218[3] = -nom_x[3] + true_x[3];
   out_4355352519586840218[4] = -nom_x[4] + true_x[4];
   out_4355352519586840218[5] = -nom_x[5] + true_x[5];
   out_4355352519586840218[6] = -nom_x[6] + true_x[6];
   out_4355352519586840218[7] = -nom_x[7] + true_x[7];
   out_4355352519586840218[8] = -nom_x[8] + true_x[8];
   out_4355352519586840218[9] = -nom_x[9] + true_x[9];
   out_4355352519586840218[10] = -nom_x[10] + true_x[10];
   out_4355352519586840218[11] = -nom_x[11] + true_x[11];
   out_4355352519586840218[12] = -nom_x[12] + true_x[12];
   out_4355352519586840218[13] = -nom_x[13] + true_x[13];
   out_4355352519586840218[14] = -nom_x[14] + true_x[14];
   out_4355352519586840218[15] = -nom_x[15] + true_x[15];
   out_4355352519586840218[16] = -nom_x[16] + true_x[16];
   out_4355352519586840218[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_2054470334240449610) {
   out_2054470334240449610[0] = 1.0;
   out_2054470334240449610[1] = 0.0;
   out_2054470334240449610[2] = 0.0;
   out_2054470334240449610[3] = 0.0;
   out_2054470334240449610[4] = 0.0;
   out_2054470334240449610[5] = 0.0;
   out_2054470334240449610[6] = 0.0;
   out_2054470334240449610[7] = 0.0;
   out_2054470334240449610[8] = 0.0;
   out_2054470334240449610[9] = 0.0;
   out_2054470334240449610[10] = 0.0;
   out_2054470334240449610[11] = 0.0;
   out_2054470334240449610[12] = 0.0;
   out_2054470334240449610[13] = 0.0;
   out_2054470334240449610[14] = 0.0;
   out_2054470334240449610[15] = 0.0;
   out_2054470334240449610[16] = 0.0;
   out_2054470334240449610[17] = 0.0;
   out_2054470334240449610[18] = 0.0;
   out_2054470334240449610[19] = 1.0;
   out_2054470334240449610[20] = 0.0;
   out_2054470334240449610[21] = 0.0;
   out_2054470334240449610[22] = 0.0;
   out_2054470334240449610[23] = 0.0;
   out_2054470334240449610[24] = 0.0;
   out_2054470334240449610[25] = 0.0;
   out_2054470334240449610[26] = 0.0;
   out_2054470334240449610[27] = 0.0;
   out_2054470334240449610[28] = 0.0;
   out_2054470334240449610[29] = 0.0;
   out_2054470334240449610[30] = 0.0;
   out_2054470334240449610[31] = 0.0;
   out_2054470334240449610[32] = 0.0;
   out_2054470334240449610[33] = 0.0;
   out_2054470334240449610[34] = 0.0;
   out_2054470334240449610[35] = 0.0;
   out_2054470334240449610[36] = 0.0;
   out_2054470334240449610[37] = 0.0;
   out_2054470334240449610[38] = 1.0;
   out_2054470334240449610[39] = 0.0;
   out_2054470334240449610[40] = 0.0;
   out_2054470334240449610[41] = 0.0;
   out_2054470334240449610[42] = 0.0;
   out_2054470334240449610[43] = 0.0;
   out_2054470334240449610[44] = 0.0;
   out_2054470334240449610[45] = 0.0;
   out_2054470334240449610[46] = 0.0;
   out_2054470334240449610[47] = 0.0;
   out_2054470334240449610[48] = 0.0;
   out_2054470334240449610[49] = 0.0;
   out_2054470334240449610[50] = 0.0;
   out_2054470334240449610[51] = 0.0;
   out_2054470334240449610[52] = 0.0;
   out_2054470334240449610[53] = 0.0;
   out_2054470334240449610[54] = 0.0;
   out_2054470334240449610[55] = 0.0;
   out_2054470334240449610[56] = 0.0;
   out_2054470334240449610[57] = 1.0;
   out_2054470334240449610[58] = 0.0;
   out_2054470334240449610[59] = 0.0;
   out_2054470334240449610[60] = 0.0;
   out_2054470334240449610[61] = 0.0;
   out_2054470334240449610[62] = 0.0;
   out_2054470334240449610[63] = 0.0;
   out_2054470334240449610[64] = 0.0;
   out_2054470334240449610[65] = 0.0;
   out_2054470334240449610[66] = 0.0;
   out_2054470334240449610[67] = 0.0;
   out_2054470334240449610[68] = 0.0;
   out_2054470334240449610[69] = 0.0;
   out_2054470334240449610[70] = 0.0;
   out_2054470334240449610[71] = 0.0;
   out_2054470334240449610[72] = 0.0;
   out_2054470334240449610[73] = 0.0;
   out_2054470334240449610[74] = 0.0;
   out_2054470334240449610[75] = 0.0;
   out_2054470334240449610[76] = 1.0;
   out_2054470334240449610[77] = 0.0;
   out_2054470334240449610[78] = 0.0;
   out_2054470334240449610[79] = 0.0;
   out_2054470334240449610[80] = 0.0;
   out_2054470334240449610[81] = 0.0;
   out_2054470334240449610[82] = 0.0;
   out_2054470334240449610[83] = 0.0;
   out_2054470334240449610[84] = 0.0;
   out_2054470334240449610[85] = 0.0;
   out_2054470334240449610[86] = 0.0;
   out_2054470334240449610[87] = 0.0;
   out_2054470334240449610[88] = 0.0;
   out_2054470334240449610[89] = 0.0;
   out_2054470334240449610[90] = 0.0;
   out_2054470334240449610[91] = 0.0;
   out_2054470334240449610[92] = 0.0;
   out_2054470334240449610[93] = 0.0;
   out_2054470334240449610[94] = 0.0;
   out_2054470334240449610[95] = 1.0;
   out_2054470334240449610[96] = 0.0;
   out_2054470334240449610[97] = 0.0;
   out_2054470334240449610[98] = 0.0;
   out_2054470334240449610[99] = 0.0;
   out_2054470334240449610[100] = 0.0;
   out_2054470334240449610[101] = 0.0;
   out_2054470334240449610[102] = 0.0;
   out_2054470334240449610[103] = 0.0;
   out_2054470334240449610[104] = 0.0;
   out_2054470334240449610[105] = 0.0;
   out_2054470334240449610[106] = 0.0;
   out_2054470334240449610[107] = 0.0;
   out_2054470334240449610[108] = 0.0;
   out_2054470334240449610[109] = 0.0;
   out_2054470334240449610[110] = 0.0;
   out_2054470334240449610[111] = 0.0;
   out_2054470334240449610[112] = 0.0;
   out_2054470334240449610[113] = 0.0;
   out_2054470334240449610[114] = 1.0;
   out_2054470334240449610[115] = 0.0;
   out_2054470334240449610[116] = 0.0;
   out_2054470334240449610[117] = 0.0;
   out_2054470334240449610[118] = 0.0;
   out_2054470334240449610[119] = 0.0;
   out_2054470334240449610[120] = 0.0;
   out_2054470334240449610[121] = 0.0;
   out_2054470334240449610[122] = 0.0;
   out_2054470334240449610[123] = 0.0;
   out_2054470334240449610[124] = 0.0;
   out_2054470334240449610[125] = 0.0;
   out_2054470334240449610[126] = 0.0;
   out_2054470334240449610[127] = 0.0;
   out_2054470334240449610[128] = 0.0;
   out_2054470334240449610[129] = 0.0;
   out_2054470334240449610[130] = 0.0;
   out_2054470334240449610[131] = 0.0;
   out_2054470334240449610[132] = 0.0;
   out_2054470334240449610[133] = 1.0;
   out_2054470334240449610[134] = 0.0;
   out_2054470334240449610[135] = 0.0;
   out_2054470334240449610[136] = 0.0;
   out_2054470334240449610[137] = 0.0;
   out_2054470334240449610[138] = 0.0;
   out_2054470334240449610[139] = 0.0;
   out_2054470334240449610[140] = 0.0;
   out_2054470334240449610[141] = 0.0;
   out_2054470334240449610[142] = 0.0;
   out_2054470334240449610[143] = 0.0;
   out_2054470334240449610[144] = 0.0;
   out_2054470334240449610[145] = 0.0;
   out_2054470334240449610[146] = 0.0;
   out_2054470334240449610[147] = 0.0;
   out_2054470334240449610[148] = 0.0;
   out_2054470334240449610[149] = 0.0;
   out_2054470334240449610[150] = 0.0;
   out_2054470334240449610[151] = 0.0;
   out_2054470334240449610[152] = 1.0;
   out_2054470334240449610[153] = 0.0;
   out_2054470334240449610[154] = 0.0;
   out_2054470334240449610[155] = 0.0;
   out_2054470334240449610[156] = 0.0;
   out_2054470334240449610[157] = 0.0;
   out_2054470334240449610[158] = 0.0;
   out_2054470334240449610[159] = 0.0;
   out_2054470334240449610[160] = 0.0;
   out_2054470334240449610[161] = 0.0;
   out_2054470334240449610[162] = 0.0;
   out_2054470334240449610[163] = 0.0;
   out_2054470334240449610[164] = 0.0;
   out_2054470334240449610[165] = 0.0;
   out_2054470334240449610[166] = 0.0;
   out_2054470334240449610[167] = 0.0;
   out_2054470334240449610[168] = 0.0;
   out_2054470334240449610[169] = 0.0;
   out_2054470334240449610[170] = 0.0;
   out_2054470334240449610[171] = 1.0;
   out_2054470334240449610[172] = 0.0;
   out_2054470334240449610[173] = 0.0;
   out_2054470334240449610[174] = 0.0;
   out_2054470334240449610[175] = 0.0;
   out_2054470334240449610[176] = 0.0;
   out_2054470334240449610[177] = 0.0;
   out_2054470334240449610[178] = 0.0;
   out_2054470334240449610[179] = 0.0;
   out_2054470334240449610[180] = 0.0;
   out_2054470334240449610[181] = 0.0;
   out_2054470334240449610[182] = 0.0;
   out_2054470334240449610[183] = 0.0;
   out_2054470334240449610[184] = 0.0;
   out_2054470334240449610[185] = 0.0;
   out_2054470334240449610[186] = 0.0;
   out_2054470334240449610[187] = 0.0;
   out_2054470334240449610[188] = 0.0;
   out_2054470334240449610[189] = 0.0;
   out_2054470334240449610[190] = 1.0;
   out_2054470334240449610[191] = 0.0;
   out_2054470334240449610[192] = 0.0;
   out_2054470334240449610[193] = 0.0;
   out_2054470334240449610[194] = 0.0;
   out_2054470334240449610[195] = 0.0;
   out_2054470334240449610[196] = 0.0;
   out_2054470334240449610[197] = 0.0;
   out_2054470334240449610[198] = 0.0;
   out_2054470334240449610[199] = 0.0;
   out_2054470334240449610[200] = 0.0;
   out_2054470334240449610[201] = 0.0;
   out_2054470334240449610[202] = 0.0;
   out_2054470334240449610[203] = 0.0;
   out_2054470334240449610[204] = 0.0;
   out_2054470334240449610[205] = 0.0;
   out_2054470334240449610[206] = 0.0;
   out_2054470334240449610[207] = 0.0;
   out_2054470334240449610[208] = 0.0;
   out_2054470334240449610[209] = 1.0;
   out_2054470334240449610[210] = 0.0;
   out_2054470334240449610[211] = 0.0;
   out_2054470334240449610[212] = 0.0;
   out_2054470334240449610[213] = 0.0;
   out_2054470334240449610[214] = 0.0;
   out_2054470334240449610[215] = 0.0;
   out_2054470334240449610[216] = 0.0;
   out_2054470334240449610[217] = 0.0;
   out_2054470334240449610[218] = 0.0;
   out_2054470334240449610[219] = 0.0;
   out_2054470334240449610[220] = 0.0;
   out_2054470334240449610[221] = 0.0;
   out_2054470334240449610[222] = 0.0;
   out_2054470334240449610[223] = 0.0;
   out_2054470334240449610[224] = 0.0;
   out_2054470334240449610[225] = 0.0;
   out_2054470334240449610[226] = 0.0;
   out_2054470334240449610[227] = 0.0;
   out_2054470334240449610[228] = 1.0;
   out_2054470334240449610[229] = 0.0;
   out_2054470334240449610[230] = 0.0;
   out_2054470334240449610[231] = 0.0;
   out_2054470334240449610[232] = 0.0;
   out_2054470334240449610[233] = 0.0;
   out_2054470334240449610[234] = 0.0;
   out_2054470334240449610[235] = 0.0;
   out_2054470334240449610[236] = 0.0;
   out_2054470334240449610[237] = 0.0;
   out_2054470334240449610[238] = 0.0;
   out_2054470334240449610[239] = 0.0;
   out_2054470334240449610[240] = 0.0;
   out_2054470334240449610[241] = 0.0;
   out_2054470334240449610[242] = 0.0;
   out_2054470334240449610[243] = 0.0;
   out_2054470334240449610[244] = 0.0;
   out_2054470334240449610[245] = 0.0;
   out_2054470334240449610[246] = 0.0;
   out_2054470334240449610[247] = 1.0;
   out_2054470334240449610[248] = 0.0;
   out_2054470334240449610[249] = 0.0;
   out_2054470334240449610[250] = 0.0;
   out_2054470334240449610[251] = 0.0;
   out_2054470334240449610[252] = 0.0;
   out_2054470334240449610[253] = 0.0;
   out_2054470334240449610[254] = 0.0;
   out_2054470334240449610[255] = 0.0;
   out_2054470334240449610[256] = 0.0;
   out_2054470334240449610[257] = 0.0;
   out_2054470334240449610[258] = 0.0;
   out_2054470334240449610[259] = 0.0;
   out_2054470334240449610[260] = 0.0;
   out_2054470334240449610[261] = 0.0;
   out_2054470334240449610[262] = 0.0;
   out_2054470334240449610[263] = 0.0;
   out_2054470334240449610[264] = 0.0;
   out_2054470334240449610[265] = 0.0;
   out_2054470334240449610[266] = 1.0;
   out_2054470334240449610[267] = 0.0;
   out_2054470334240449610[268] = 0.0;
   out_2054470334240449610[269] = 0.0;
   out_2054470334240449610[270] = 0.0;
   out_2054470334240449610[271] = 0.0;
   out_2054470334240449610[272] = 0.0;
   out_2054470334240449610[273] = 0.0;
   out_2054470334240449610[274] = 0.0;
   out_2054470334240449610[275] = 0.0;
   out_2054470334240449610[276] = 0.0;
   out_2054470334240449610[277] = 0.0;
   out_2054470334240449610[278] = 0.0;
   out_2054470334240449610[279] = 0.0;
   out_2054470334240449610[280] = 0.0;
   out_2054470334240449610[281] = 0.0;
   out_2054470334240449610[282] = 0.0;
   out_2054470334240449610[283] = 0.0;
   out_2054470334240449610[284] = 0.0;
   out_2054470334240449610[285] = 1.0;
   out_2054470334240449610[286] = 0.0;
   out_2054470334240449610[287] = 0.0;
   out_2054470334240449610[288] = 0.0;
   out_2054470334240449610[289] = 0.0;
   out_2054470334240449610[290] = 0.0;
   out_2054470334240449610[291] = 0.0;
   out_2054470334240449610[292] = 0.0;
   out_2054470334240449610[293] = 0.0;
   out_2054470334240449610[294] = 0.0;
   out_2054470334240449610[295] = 0.0;
   out_2054470334240449610[296] = 0.0;
   out_2054470334240449610[297] = 0.0;
   out_2054470334240449610[298] = 0.0;
   out_2054470334240449610[299] = 0.0;
   out_2054470334240449610[300] = 0.0;
   out_2054470334240449610[301] = 0.0;
   out_2054470334240449610[302] = 0.0;
   out_2054470334240449610[303] = 0.0;
   out_2054470334240449610[304] = 1.0;
   out_2054470334240449610[305] = 0.0;
   out_2054470334240449610[306] = 0.0;
   out_2054470334240449610[307] = 0.0;
   out_2054470334240449610[308] = 0.0;
   out_2054470334240449610[309] = 0.0;
   out_2054470334240449610[310] = 0.0;
   out_2054470334240449610[311] = 0.0;
   out_2054470334240449610[312] = 0.0;
   out_2054470334240449610[313] = 0.0;
   out_2054470334240449610[314] = 0.0;
   out_2054470334240449610[315] = 0.0;
   out_2054470334240449610[316] = 0.0;
   out_2054470334240449610[317] = 0.0;
   out_2054470334240449610[318] = 0.0;
   out_2054470334240449610[319] = 0.0;
   out_2054470334240449610[320] = 0.0;
   out_2054470334240449610[321] = 0.0;
   out_2054470334240449610[322] = 0.0;
   out_2054470334240449610[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_1197553383820488859) {
   out_1197553383820488859[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_1197553383820488859[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_1197553383820488859[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_1197553383820488859[3] = dt*state[12] + state[3];
   out_1197553383820488859[4] = dt*state[13] + state[4];
   out_1197553383820488859[5] = dt*state[14] + state[5];
   out_1197553383820488859[6] = state[6];
   out_1197553383820488859[7] = state[7];
   out_1197553383820488859[8] = state[8];
   out_1197553383820488859[9] = state[9];
   out_1197553383820488859[10] = state[10];
   out_1197553383820488859[11] = state[11];
   out_1197553383820488859[12] = state[12];
   out_1197553383820488859[13] = state[13];
   out_1197553383820488859[14] = state[14];
   out_1197553383820488859[15] = state[15];
   out_1197553383820488859[16] = state[16];
   out_1197553383820488859[17] = state[17];
}
void F_fun(double *state, double dt, double *out_3193557465340184302) {
   out_3193557465340184302[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_3193557465340184302[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_3193557465340184302[2] = 0;
   out_3193557465340184302[3] = 0;
   out_3193557465340184302[4] = 0;
   out_3193557465340184302[5] = 0;
   out_3193557465340184302[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_3193557465340184302[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_3193557465340184302[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_3193557465340184302[9] = 0;
   out_3193557465340184302[10] = 0;
   out_3193557465340184302[11] = 0;
   out_3193557465340184302[12] = 0;
   out_3193557465340184302[13] = 0;
   out_3193557465340184302[14] = 0;
   out_3193557465340184302[15] = 0;
   out_3193557465340184302[16] = 0;
   out_3193557465340184302[17] = 0;
   out_3193557465340184302[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_3193557465340184302[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_3193557465340184302[20] = 0;
   out_3193557465340184302[21] = 0;
   out_3193557465340184302[22] = 0;
   out_3193557465340184302[23] = 0;
   out_3193557465340184302[24] = 0;
   out_3193557465340184302[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_3193557465340184302[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_3193557465340184302[27] = 0;
   out_3193557465340184302[28] = 0;
   out_3193557465340184302[29] = 0;
   out_3193557465340184302[30] = 0;
   out_3193557465340184302[31] = 0;
   out_3193557465340184302[32] = 0;
   out_3193557465340184302[33] = 0;
   out_3193557465340184302[34] = 0;
   out_3193557465340184302[35] = 0;
   out_3193557465340184302[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_3193557465340184302[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_3193557465340184302[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_3193557465340184302[39] = 0;
   out_3193557465340184302[40] = 0;
   out_3193557465340184302[41] = 0;
   out_3193557465340184302[42] = 0;
   out_3193557465340184302[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_3193557465340184302[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_3193557465340184302[45] = 0;
   out_3193557465340184302[46] = 0;
   out_3193557465340184302[47] = 0;
   out_3193557465340184302[48] = 0;
   out_3193557465340184302[49] = 0;
   out_3193557465340184302[50] = 0;
   out_3193557465340184302[51] = 0;
   out_3193557465340184302[52] = 0;
   out_3193557465340184302[53] = 0;
   out_3193557465340184302[54] = 0;
   out_3193557465340184302[55] = 0;
   out_3193557465340184302[56] = 0;
   out_3193557465340184302[57] = 1;
   out_3193557465340184302[58] = 0;
   out_3193557465340184302[59] = 0;
   out_3193557465340184302[60] = 0;
   out_3193557465340184302[61] = 0;
   out_3193557465340184302[62] = 0;
   out_3193557465340184302[63] = 0;
   out_3193557465340184302[64] = 0;
   out_3193557465340184302[65] = 0;
   out_3193557465340184302[66] = dt;
   out_3193557465340184302[67] = 0;
   out_3193557465340184302[68] = 0;
   out_3193557465340184302[69] = 0;
   out_3193557465340184302[70] = 0;
   out_3193557465340184302[71] = 0;
   out_3193557465340184302[72] = 0;
   out_3193557465340184302[73] = 0;
   out_3193557465340184302[74] = 0;
   out_3193557465340184302[75] = 0;
   out_3193557465340184302[76] = 1;
   out_3193557465340184302[77] = 0;
   out_3193557465340184302[78] = 0;
   out_3193557465340184302[79] = 0;
   out_3193557465340184302[80] = 0;
   out_3193557465340184302[81] = 0;
   out_3193557465340184302[82] = 0;
   out_3193557465340184302[83] = 0;
   out_3193557465340184302[84] = 0;
   out_3193557465340184302[85] = dt;
   out_3193557465340184302[86] = 0;
   out_3193557465340184302[87] = 0;
   out_3193557465340184302[88] = 0;
   out_3193557465340184302[89] = 0;
   out_3193557465340184302[90] = 0;
   out_3193557465340184302[91] = 0;
   out_3193557465340184302[92] = 0;
   out_3193557465340184302[93] = 0;
   out_3193557465340184302[94] = 0;
   out_3193557465340184302[95] = 1;
   out_3193557465340184302[96] = 0;
   out_3193557465340184302[97] = 0;
   out_3193557465340184302[98] = 0;
   out_3193557465340184302[99] = 0;
   out_3193557465340184302[100] = 0;
   out_3193557465340184302[101] = 0;
   out_3193557465340184302[102] = 0;
   out_3193557465340184302[103] = 0;
   out_3193557465340184302[104] = dt;
   out_3193557465340184302[105] = 0;
   out_3193557465340184302[106] = 0;
   out_3193557465340184302[107] = 0;
   out_3193557465340184302[108] = 0;
   out_3193557465340184302[109] = 0;
   out_3193557465340184302[110] = 0;
   out_3193557465340184302[111] = 0;
   out_3193557465340184302[112] = 0;
   out_3193557465340184302[113] = 0;
   out_3193557465340184302[114] = 1;
   out_3193557465340184302[115] = 0;
   out_3193557465340184302[116] = 0;
   out_3193557465340184302[117] = 0;
   out_3193557465340184302[118] = 0;
   out_3193557465340184302[119] = 0;
   out_3193557465340184302[120] = 0;
   out_3193557465340184302[121] = 0;
   out_3193557465340184302[122] = 0;
   out_3193557465340184302[123] = 0;
   out_3193557465340184302[124] = 0;
   out_3193557465340184302[125] = 0;
   out_3193557465340184302[126] = 0;
   out_3193557465340184302[127] = 0;
   out_3193557465340184302[128] = 0;
   out_3193557465340184302[129] = 0;
   out_3193557465340184302[130] = 0;
   out_3193557465340184302[131] = 0;
   out_3193557465340184302[132] = 0;
   out_3193557465340184302[133] = 1;
   out_3193557465340184302[134] = 0;
   out_3193557465340184302[135] = 0;
   out_3193557465340184302[136] = 0;
   out_3193557465340184302[137] = 0;
   out_3193557465340184302[138] = 0;
   out_3193557465340184302[139] = 0;
   out_3193557465340184302[140] = 0;
   out_3193557465340184302[141] = 0;
   out_3193557465340184302[142] = 0;
   out_3193557465340184302[143] = 0;
   out_3193557465340184302[144] = 0;
   out_3193557465340184302[145] = 0;
   out_3193557465340184302[146] = 0;
   out_3193557465340184302[147] = 0;
   out_3193557465340184302[148] = 0;
   out_3193557465340184302[149] = 0;
   out_3193557465340184302[150] = 0;
   out_3193557465340184302[151] = 0;
   out_3193557465340184302[152] = 1;
   out_3193557465340184302[153] = 0;
   out_3193557465340184302[154] = 0;
   out_3193557465340184302[155] = 0;
   out_3193557465340184302[156] = 0;
   out_3193557465340184302[157] = 0;
   out_3193557465340184302[158] = 0;
   out_3193557465340184302[159] = 0;
   out_3193557465340184302[160] = 0;
   out_3193557465340184302[161] = 0;
   out_3193557465340184302[162] = 0;
   out_3193557465340184302[163] = 0;
   out_3193557465340184302[164] = 0;
   out_3193557465340184302[165] = 0;
   out_3193557465340184302[166] = 0;
   out_3193557465340184302[167] = 0;
   out_3193557465340184302[168] = 0;
   out_3193557465340184302[169] = 0;
   out_3193557465340184302[170] = 0;
   out_3193557465340184302[171] = 1;
   out_3193557465340184302[172] = 0;
   out_3193557465340184302[173] = 0;
   out_3193557465340184302[174] = 0;
   out_3193557465340184302[175] = 0;
   out_3193557465340184302[176] = 0;
   out_3193557465340184302[177] = 0;
   out_3193557465340184302[178] = 0;
   out_3193557465340184302[179] = 0;
   out_3193557465340184302[180] = 0;
   out_3193557465340184302[181] = 0;
   out_3193557465340184302[182] = 0;
   out_3193557465340184302[183] = 0;
   out_3193557465340184302[184] = 0;
   out_3193557465340184302[185] = 0;
   out_3193557465340184302[186] = 0;
   out_3193557465340184302[187] = 0;
   out_3193557465340184302[188] = 0;
   out_3193557465340184302[189] = 0;
   out_3193557465340184302[190] = 1;
   out_3193557465340184302[191] = 0;
   out_3193557465340184302[192] = 0;
   out_3193557465340184302[193] = 0;
   out_3193557465340184302[194] = 0;
   out_3193557465340184302[195] = 0;
   out_3193557465340184302[196] = 0;
   out_3193557465340184302[197] = 0;
   out_3193557465340184302[198] = 0;
   out_3193557465340184302[199] = 0;
   out_3193557465340184302[200] = 0;
   out_3193557465340184302[201] = 0;
   out_3193557465340184302[202] = 0;
   out_3193557465340184302[203] = 0;
   out_3193557465340184302[204] = 0;
   out_3193557465340184302[205] = 0;
   out_3193557465340184302[206] = 0;
   out_3193557465340184302[207] = 0;
   out_3193557465340184302[208] = 0;
   out_3193557465340184302[209] = 1;
   out_3193557465340184302[210] = 0;
   out_3193557465340184302[211] = 0;
   out_3193557465340184302[212] = 0;
   out_3193557465340184302[213] = 0;
   out_3193557465340184302[214] = 0;
   out_3193557465340184302[215] = 0;
   out_3193557465340184302[216] = 0;
   out_3193557465340184302[217] = 0;
   out_3193557465340184302[218] = 0;
   out_3193557465340184302[219] = 0;
   out_3193557465340184302[220] = 0;
   out_3193557465340184302[221] = 0;
   out_3193557465340184302[222] = 0;
   out_3193557465340184302[223] = 0;
   out_3193557465340184302[224] = 0;
   out_3193557465340184302[225] = 0;
   out_3193557465340184302[226] = 0;
   out_3193557465340184302[227] = 0;
   out_3193557465340184302[228] = 1;
   out_3193557465340184302[229] = 0;
   out_3193557465340184302[230] = 0;
   out_3193557465340184302[231] = 0;
   out_3193557465340184302[232] = 0;
   out_3193557465340184302[233] = 0;
   out_3193557465340184302[234] = 0;
   out_3193557465340184302[235] = 0;
   out_3193557465340184302[236] = 0;
   out_3193557465340184302[237] = 0;
   out_3193557465340184302[238] = 0;
   out_3193557465340184302[239] = 0;
   out_3193557465340184302[240] = 0;
   out_3193557465340184302[241] = 0;
   out_3193557465340184302[242] = 0;
   out_3193557465340184302[243] = 0;
   out_3193557465340184302[244] = 0;
   out_3193557465340184302[245] = 0;
   out_3193557465340184302[246] = 0;
   out_3193557465340184302[247] = 1;
   out_3193557465340184302[248] = 0;
   out_3193557465340184302[249] = 0;
   out_3193557465340184302[250] = 0;
   out_3193557465340184302[251] = 0;
   out_3193557465340184302[252] = 0;
   out_3193557465340184302[253] = 0;
   out_3193557465340184302[254] = 0;
   out_3193557465340184302[255] = 0;
   out_3193557465340184302[256] = 0;
   out_3193557465340184302[257] = 0;
   out_3193557465340184302[258] = 0;
   out_3193557465340184302[259] = 0;
   out_3193557465340184302[260] = 0;
   out_3193557465340184302[261] = 0;
   out_3193557465340184302[262] = 0;
   out_3193557465340184302[263] = 0;
   out_3193557465340184302[264] = 0;
   out_3193557465340184302[265] = 0;
   out_3193557465340184302[266] = 1;
   out_3193557465340184302[267] = 0;
   out_3193557465340184302[268] = 0;
   out_3193557465340184302[269] = 0;
   out_3193557465340184302[270] = 0;
   out_3193557465340184302[271] = 0;
   out_3193557465340184302[272] = 0;
   out_3193557465340184302[273] = 0;
   out_3193557465340184302[274] = 0;
   out_3193557465340184302[275] = 0;
   out_3193557465340184302[276] = 0;
   out_3193557465340184302[277] = 0;
   out_3193557465340184302[278] = 0;
   out_3193557465340184302[279] = 0;
   out_3193557465340184302[280] = 0;
   out_3193557465340184302[281] = 0;
   out_3193557465340184302[282] = 0;
   out_3193557465340184302[283] = 0;
   out_3193557465340184302[284] = 0;
   out_3193557465340184302[285] = 1;
   out_3193557465340184302[286] = 0;
   out_3193557465340184302[287] = 0;
   out_3193557465340184302[288] = 0;
   out_3193557465340184302[289] = 0;
   out_3193557465340184302[290] = 0;
   out_3193557465340184302[291] = 0;
   out_3193557465340184302[292] = 0;
   out_3193557465340184302[293] = 0;
   out_3193557465340184302[294] = 0;
   out_3193557465340184302[295] = 0;
   out_3193557465340184302[296] = 0;
   out_3193557465340184302[297] = 0;
   out_3193557465340184302[298] = 0;
   out_3193557465340184302[299] = 0;
   out_3193557465340184302[300] = 0;
   out_3193557465340184302[301] = 0;
   out_3193557465340184302[302] = 0;
   out_3193557465340184302[303] = 0;
   out_3193557465340184302[304] = 1;
   out_3193557465340184302[305] = 0;
   out_3193557465340184302[306] = 0;
   out_3193557465340184302[307] = 0;
   out_3193557465340184302[308] = 0;
   out_3193557465340184302[309] = 0;
   out_3193557465340184302[310] = 0;
   out_3193557465340184302[311] = 0;
   out_3193557465340184302[312] = 0;
   out_3193557465340184302[313] = 0;
   out_3193557465340184302[314] = 0;
   out_3193557465340184302[315] = 0;
   out_3193557465340184302[316] = 0;
   out_3193557465340184302[317] = 0;
   out_3193557465340184302[318] = 0;
   out_3193557465340184302[319] = 0;
   out_3193557465340184302[320] = 0;
   out_3193557465340184302[321] = 0;
   out_3193557465340184302[322] = 0;
   out_3193557465340184302[323] = 1;
}
void h_4(double *state, double *unused, double *out_8570198844882031114) {
   out_8570198844882031114[0] = state[6] + state[9];
   out_8570198844882031114[1] = state[7] + state[10];
   out_8570198844882031114[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_112466070272954931) {
   out_112466070272954931[0] = 0;
   out_112466070272954931[1] = 0;
   out_112466070272954931[2] = 0;
   out_112466070272954931[3] = 0;
   out_112466070272954931[4] = 0;
   out_112466070272954931[5] = 0;
   out_112466070272954931[6] = 1;
   out_112466070272954931[7] = 0;
   out_112466070272954931[8] = 0;
   out_112466070272954931[9] = 1;
   out_112466070272954931[10] = 0;
   out_112466070272954931[11] = 0;
   out_112466070272954931[12] = 0;
   out_112466070272954931[13] = 0;
   out_112466070272954931[14] = 0;
   out_112466070272954931[15] = 0;
   out_112466070272954931[16] = 0;
   out_112466070272954931[17] = 0;
   out_112466070272954931[18] = 0;
   out_112466070272954931[19] = 0;
   out_112466070272954931[20] = 0;
   out_112466070272954931[21] = 0;
   out_112466070272954931[22] = 0;
   out_112466070272954931[23] = 0;
   out_112466070272954931[24] = 0;
   out_112466070272954931[25] = 1;
   out_112466070272954931[26] = 0;
   out_112466070272954931[27] = 0;
   out_112466070272954931[28] = 1;
   out_112466070272954931[29] = 0;
   out_112466070272954931[30] = 0;
   out_112466070272954931[31] = 0;
   out_112466070272954931[32] = 0;
   out_112466070272954931[33] = 0;
   out_112466070272954931[34] = 0;
   out_112466070272954931[35] = 0;
   out_112466070272954931[36] = 0;
   out_112466070272954931[37] = 0;
   out_112466070272954931[38] = 0;
   out_112466070272954931[39] = 0;
   out_112466070272954931[40] = 0;
   out_112466070272954931[41] = 0;
   out_112466070272954931[42] = 0;
   out_112466070272954931[43] = 0;
   out_112466070272954931[44] = 1;
   out_112466070272954931[45] = 0;
   out_112466070272954931[46] = 0;
   out_112466070272954931[47] = 1;
   out_112466070272954931[48] = 0;
   out_112466070272954931[49] = 0;
   out_112466070272954931[50] = 0;
   out_112466070272954931[51] = 0;
   out_112466070272954931[52] = 0;
   out_112466070272954931[53] = 0;
}
void h_10(double *state, double *unused, double *out_1689170587107491589) {
   out_1689170587107491589[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_1689170587107491589[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_1689170587107491589[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_6391831454240669838) {
   out_6391831454240669838[0] = 0;
   out_6391831454240669838[1] = 9.8100000000000005*cos(state[1]);
   out_6391831454240669838[2] = 0;
   out_6391831454240669838[3] = 0;
   out_6391831454240669838[4] = -state[8];
   out_6391831454240669838[5] = state[7];
   out_6391831454240669838[6] = 0;
   out_6391831454240669838[7] = state[5];
   out_6391831454240669838[8] = -state[4];
   out_6391831454240669838[9] = 0;
   out_6391831454240669838[10] = 0;
   out_6391831454240669838[11] = 0;
   out_6391831454240669838[12] = 1;
   out_6391831454240669838[13] = 0;
   out_6391831454240669838[14] = 0;
   out_6391831454240669838[15] = 1;
   out_6391831454240669838[16] = 0;
   out_6391831454240669838[17] = 0;
   out_6391831454240669838[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_6391831454240669838[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_6391831454240669838[20] = 0;
   out_6391831454240669838[21] = state[8];
   out_6391831454240669838[22] = 0;
   out_6391831454240669838[23] = -state[6];
   out_6391831454240669838[24] = -state[5];
   out_6391831454240669838[25] = 0;
   out_6391831454240669838[26] = state[3];
   out_6391831454240669838[27] = 0;
   out_6391831454240669838[28] = 0;
   out_6391831454240669838[29] = 0;
   out_6391831454240669838[30] = 0;
   out_6391831454240669838[31] = 1;
   out_6391831454240669838[32] = 0;
   out_6391831454240669838[33] = 0;
   out_6391831454240669838[34] = 1;
   out_6391831454240669838[35] = 0;
   out_6391831454240669838[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_6391831454240669838[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_6391831454240669838[38] = 0;
   out_6391831454240669838[39] = -state[7];
   out_6391831454240669838[40] = state[6];
   out_6391831454240669838[41] = 0;
   out_6391831454240669838[42] = state[4];
   out_6391831454240669838[43] = -state[3];
   out_6391831454240669838[44] = 0;
   out_6391831454240669838[45] = 0;
   out_6391831454240669838[46] = 0;
   out_6391831454240669838[47] = 0;
   out_6391831454240669838[48] = 0;
   out_6391831454240669838[49] = 0;
   out_6391831454240669838[50] = 1;
   out_6391831454240669838[51] = 0;
   out_6391831454240669838[52] = 0;
   out_6391831454240669838[53] = 1;
}
void h_13(double *state, double *unused, double *out_2347834408324591967) {
   out_2347834408324591967[0] = state[3];
   out_2347834408324591967[1] = state[4];
   out_2347834408324591967[2] = state[5];
}
void H_13(double *state, double *unused, double *out_7723097278589655860) {
   out_7723097278589655860[0] = 0;
   out_7723097278589655860[1] = 0;
   out_7723097278589655860[2] = 0;
   out_7723097278589655860[3] = 1;
   out_7723097278589655860[4] = 0;
   out_7723097278589655860[5] = 0;
   out_7723097278589655860[6] = 0;
   out_7723097278589655860[7] = 0;
   out_7723097278589655860[8] = 0;
   out_7723097278589655860[9] = 0;
   out_7723097278589655860[10] = 0;
   out_7723097278589655860[11] = 0;
   out_7723097278589655860[12] = 0;
   out_7723097278589655860[13] = 0;
   out_7723097278589655860[14] = 0;
   out_7723097278589655860[15] = 0;
   out_7723097278589655860[16] = 0;
   out_7723097278589655860[17] = 0;
   out_7723097278589655860[18] = 0;
   out_7723097278589655860[19] = 0;
   out_7723097278589655860[20] = 0;
   out_7723097278589655860[21] = 0;
   out_7723097278589655860[22] = 1;
   out_7723097278589655860[23] = 0;
   out_7723097278589655860[24] = 0;
   out_7723097278589655860[25] = 0;
   out_7723097278589655860[26] = 0;
   out_7723097278589655860[27] = 0;
   out_7723097278589655860[28] = 0;
   out_7723097278589655860[29] = 0;
   out_7723097278589655860[30] = 0;
   out_7723097278589655860[31] = 0;
   out_7723097278589655860[32] = 0;
   out_7723097278589655860[33] = 0;
   out_7723097278589655860[34] = 0;
   out_7723097278589655860[35] = 0;
   out_7723097278589655860[36] = 0;
   out_7723097278589655860[37] = 0;
   out_7723097278589655860[38] = 0;
   out_7723097278589655860[39] = 0;
   out_7723097278589655860[40] = 0;
   out_7723097278589655860[41] = 1;
   out_7723097278589655860[42] = 0;
   out_7723097278589655860[43] = 0;
   out_7723097278589655860[44] = 0;
   out_7723097278589655860[45] = 0;
   out_7723097278589655860[46] = 0;
   out_7723097278589655860[47] = 0;
   out_7723097278589655860[48] = 0;
   out_7723097278589655860[49] = 0;
   out_7723097278589655860[50] = 0;
   out_7723097278589655860[51] = 0;
   out_7723097278589655860[52] = 0;
   out_7723097278589655860[53] = 0;
}
void h_14(double *state, double *unused, double *out_4294829790110204734) {
   out_4294829790110204734[0] = state[6];
   out_4294829790110204734[1] = state[7];
   out_4294829790110204734[2] = state[8];
}
void H_14(double *state, double *unused, double *out_4075706926612439460) {
   out_4075706926612439460[0] = 0;
   out_4075706926612439460[1] = 0;
   out_4075706926612439460[2] = 0;
   out_4075706926612439460[3] = 0;
   out_4075706926612439460[4] = 0;
   out_4075706926612439460[5] = 0;
   out_4075706926612439460[6] = 1;
   out_4075706926612439460[7] = 0;
   out_4075706926612439460[8] = 0;
   out_4075706926612439460[9] = 0;
   out_4075706926612439460[10] = 0;
   out_4075706926612439460[11] = 0;
   out_4075706926612439460[12] = 0;
   out_4075706926612439460[13] = 0;
   out_4075706926612439460[14] = 0;
   out_4075706926612439460[15] = 0;
   out_4075706926612439460[16] = 0;
   out_4075706926612439460[17] = 0;
   out_4075706926612439460[18] = 0;
   out_4075706926612439460[19] = 0;
   out_4075706926612439460[20] = 0;
   out_4075706926612439460[21] = 0;
   out_4075706926612439460[22] = 0;
   out_4075706926612439460[23] = 0;
   out_4075706926612439460[24] = 0;
   out_4075706926612439460[25] = 1;
   out_4075706926612439460[26] = 0;
   out_4075706926612439460[27] = 0;
   out_4075706926612439460[28] = 0;
   out_4075706926612439460[29] = 0;
   out_4075706926612439460[30] = 0;
   out_4075706926612439460[31] = 0;
   out_4075706926612439460[32] = 0;
   out_4075706926612439460[33] = 0;
   out_4075706926612439460[34] = 0;
   out_4075706926612439460[35] = 0;
   out_4075706926612439460[36] = 0;
   out_4075706926612439460[37] = 0;
   out_4075706926612439460[38] = 0;
   out_4075706926612439460[39] = 0;
   out_4075706926612439460[40] = 0;
   out_4075706926612439460[41] = 0;
   out_4075706926612439460[42] = 0;
   out_4075706926612439460[43] = 0;
   out_4075706926612439460[44] = 1;
   out_4075706926612439460[45] = 0;
   out_4075706926612439460[46] = 0;
   out_4075706926612439460[47] = 0;
   out_4075706926612439460[48] = 0;
   out_4075706926612439460[49] = 0;
   out_4075706926612439460[50] = 0;
   out_4075706926612439460[51] = 0;
   out_4075706926612439460[52] = 0;
   out_4075706926612439460[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_1530194889534217080) {
  err_fun(nom_x, delta_x, out_1530194889534217080);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_4355352519586840218) {
  inv_err_fun(nom_x, true_x, out_4355352519586840218);
}
void pose_H_mod_fun(double *state, double *out_2054470334240449610) {
  H_mod_fun(state, out_2054470334240449610);
}
void pose_f_fun(double *state, double dt, double *out_1197553383820488859) {
  f_fun(state,  dt, out_1197553383820488859);
}
void pose_F_fun(double *state, double dt, double *out_3193557465340184302) {
  F_fun(state,  dt, out_3193557465340184302);
}
void pose_h_4(double *state, double *unused, double *out_8570198844882031114) {
  h_4(state, unused, out_8570198844882031114);
}
void pose_H_4(double *state, double *unused, double *out_112466070272954931) {
  H_4(state, unused, out_112466070272954931);
}
void pose_h_10(double *state, double *unused, double *out_1689170587107491589) {
  h_10(state, unused, out_1689170587107491589);
}
void pose_H_10(double *state, double *unused, double *out_6391831454240669838) {
  H_10(state, unused, out_6391831454240669838);
}
void pose_h_13(double *state, double *unused, double *out_2347834408324591967) {
  h_13(state, unused, out_2347834408324591967);
}
void pose_H_13(double *state, double *unused, double *out_7723097278589655860) {
  H_13(state, unused, out_7723097278589655860);
}
void pose_h_14(double *state, double *unused, double *out_4294829790110204734) {
  h_14(state, unused, out_4294829790110204734);
}
void pose_H_14(double *state, double *unused, double *out_4075706926612439460) {
  H_14(state, unused, out_4075706926612439460);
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
