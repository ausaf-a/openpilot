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
void err_fun(double *nom_x, double *delta_x, double *out_8086846970718508240) {
   out_8086846970718508240[0] = delta_x[0] + nom_x[0];
   out_8086846970718508240[1] = delta_x[1] + nom_x[1];
   out_8086846970718508240[2] = delta_x[2] + nom_x[2];
   out_8086846970718508240[3] = delta_x[3] + nom_x[3];
   out_8086846970718508240[4] = delta_x[4] + nom_x[4];
   out_8086846970718508240[5] = delta_x[5] + nom_x[5];
   out_8086846970718508240[6] = delta_x[6] + nom_x[6];
   out_8086846970718508240[7] = delta_x[7] + nom_x[7];
   out_8086846970718508240[8] = delta_x[8] + nom_x[8];
   out_8086846970718508240[9] = delta_x[9] + nom_x[9];
   out_8086846970718508240[10] = delta_x[10] + nom_x[10];
   out_8086846970718508240[11] = delta_x[11] + nom_x[11];
   out_8086846970718508240[12] = delta_x[12] + nom_x[12];
   out_8086846970718508240[13] = delta_x[13] + nom_x[13];
   out_8086846970718508240[14] = delta_x[14] + nom_x[14];
   out_8086846970718508240[15] = delta_x[15] + nom_x[15];
   out_8086846970718508240[16] = delta_x[16] + nom_x[16];
   out_8086846970718508240[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_1832655502744749984) {
   out_1832655502744749984[0] = -nom_x[0] + true_x[0];
   out_1832655502744749984[1] = -nom_x[1] + true_x[1];
   out_1832655502744749984[2] = -nom_x[2] + true_x[2];
   out_1832655502744749984[3] = -nom_x[3] + true_x[3];
   out_1832655502744749984[4] = -nom_x[4] + true_x[4];
   out_1832655502744749984[5] = -nom_x[5] + true_x[5];
   out_1832655502744749984[6] = -nom_x[6] + true_x[6];
   out_1832655502744749984[7] = -nom_x[7] + true_x[7];
   out_1832655502744749984[8] = -nom_x[8] + true_x[8];
   out_1832655502744749984[9] = -nom_x[9] + true_x[9];
   out_1832655502744749984[10] = -nom_x[10] + true_x[10];
   out_1832655502744749984[11] = -nom_x[11] + true_x[11];
   out_1832655502744749984[12] = -nom_x[12] + true_x[12];
   out_1832655502744749984[13] = -nom_x[13] + true_x[13];
   out_1832655502744749984[14] = -nom_x[14] + true_x[14];
   out_1832655502744749984[15] = -nom_x[15] + true_x[15];
   out_1832655502744749984[16] = -nom_x[16] + true_x[16];
   out_1832655502744749984[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_1411228292023966277) {
   out_1411228292023966277[0] = 1.0;
   out_1411228292023966277[1] = 0.0;
   out_1411228292023966277[2] = 0.0;
   out_1411228292023966277[3] = 0.0;
   out_1411228292023966277[4] = 0.0;
   out_1411228292023966277[5] = 0.0;
   out_1411228292023966277[6] = 0.0;
   out_1411228292023966277[7] = 0.0;
   out_1411228292023966277[8] = 0.0;
   out_1411228292023966277[9] = 0.0;
   out_1411228292023966277[10] = 0.0;
   out_1411228292023966277[11] = 0.0;
   out_1411228292023966277[12] = 0.0;
   out_1411228292023966277[13] = 0.0;
   out_1411228292023966277[14] = 0.0;
   out_1411228292023966277[15] = 0.0;
   out_1411228292023966277[16] = 0.0;
   out_1411228292023966277[17] = 0.0;
   out_1411228292023966277[18] = 0.0;
   out_1411228292023966277[19] = 1.0;
   out_1411228292023966277[20] = 0.0;
   out_1411228292023966277[21] = 0.0;
   out_1411228292023966277[22] = 0.0;
   out_1411228292023966277[23] = 0.0;
   out_1411228292023966277[24] = 0.0;
   out_1411228292023966277[25] = 0.0;
   out_1411228292023966277[26] = 0.0;
   out_1411228292023966277[27] = 0.0;
   out_1411228292023966277[28] = 0.0;
   out_1411228292023966277[29] = 0.0;
   out_1411228292023966277[30] = 0.0;
   out_1411228292023966277[31] = 0.0;
   out_1411228292023966277[32] = 0.0;
   out_1411228292023966277[33] = 0.0;
   out_1411228292023966277[34] = 0.0;
   out_1411228292023966277[35] = 0.0;
   out_1411228292023966277[36] = 0.0;
   out_1411228292023966277[37] = 0.0;
   out_1411228292023966277[38] = 1.0;
   out_1411228292023966277[39] = 0.0;
   out_1411228292023966277[40] = 0.0;
   out_1411228292023966277[41] = 0.0;
   out_1411228292023966277[42] = 0.0;
   out_1411228292023966277[43] = 0.0;
   out_1411228292023966277[44] = 0.0;
   out_1411228292023966277[45] = 0.0;
   out_1411228292023966277[46] = 0.0;
   out_1411228292023966277[47] = 0.0;
   out_1411228292023966277[48] = 0.0;
   out_1411228292023966277[49] = 0.0;
   out_1411228292023966277[50] = 0.0;
   out_1411228292023966277[51] = 0.0;
   out_1411228292023966277[52] = 0.0;
   out_1411228292023966277[53] = 0.0;
   out_1411228292023966277[54] = 0.0;
   out_1411228292023966277[55] = 0.0;
   out_1411228292023966277[56] = 0.0;
   out_1411228292023966277[57] = 1.0;
   out_1411228292023966277[58] = 0.0;
   out_1411228292023966277[59] = 0.0;
   out_1411228292023966277[60] = 0.0;
   out_1411228292023966277[61] = 0.0;
   out_1411228292023966277[62] = 0.0;
   out_1411228292023966277[63] = 0.0;
   out_1411228292023966277[64] = 0.0;
   out_1411228292023966277[65] = 0.0;
   out_1411228292023966277[66] = 0.0;
   out_1411228292023966277[67] = 0.0;
   out_1411228292023966277[68] = 0.0;
   out_1411228292023966277[69] = 0.0;
   out_1411228292023966277[70] = 0.0;
   out_1411228292023966277[71] = 0.0;
   out_1411228292023966277[72] = 0.0;
   out_1411228292023966277[73] = 0.0;
   out_1411228292023966277[74] = 0.0;
   out_1411228292023966277[75] = 0.0;
   out_1411228292023966277[76] = 1.0;
   out_1411228292023966277[77] = 0.0;
   out_1411228292023966277[78] = 0.0;
   out_1411228292023966277[79] = 0.0;
   out_1411228292023966277[80] = 0.0;
   out_1411228292023966277[81] = 0.0;
   out_1411228292023966277[82] = 0.0;
   out_1411228292023966277[83] = 0.0;
   out_1411228292023966277[84] = 0.0;
   out_1411228292023966277[85] = 0.0;
   out_1411228292023966277[86] = 0.0;
   out_1411228292023966277[87] = 0.0;
   out_1411228292023966277[88] = 0.0;
   out_1411228292023966277[89] = 0.0;
   out_1411228292023966277[90] = 0.0;
   out_1411228292023966277[91] = 0.0;
   out_1411228292023966277[92] = 0.0;
   out_1411228292023966277[93] = 0.0;
   out_1411228292023966277[94] = 0.0;
   out_1411228292023966277[95] = 1.0;
   out_1411228292023966277[96] = 0.0;
   out_1411228292023966277[97] = 0.0;
   out_1411228292023966277[98] = 0.0;
   out_1411228292023966277[99] = 0.0;
   out_1411228292023966277[100] = 0.0;
   out_1411228292023966277[101] = 0.0;
   out_1411228292023966277[102] = 0.0;
   out_1411228292023966277[103] = 0.0;
   out_1411228292023966277[104] = 0.0;
   out_1411228292023966277[105] = 0.0;
   out_1411228292023966277[106] = 0.0;
   out_1411228292023966277[107] = 0.0;
   out_1411228292023966277[108] = 0.0;
   out_1411228292023966277[109] = 0.0;
   out_1411228292023966277[110] = 0.0;
   out_1411228292023966277[111] = 0.0;
   out_1411228292023966277[112] = 0.0;
   out_1411228292023966277[113] = 0.0;
   out_1411228292023966277[114] = 1.0;
   out_1411228292023966277[115] = 0.0;
   out_1411228292023966277[116] = 0.0;
   out_1411228292023966277[117] = 0.0;
   out_1411228292023966277[118] = 0.0;
   out_1411228292023966277[119] = 0.0;
   out_1411228292023966277[120] = 0.0;
   out_1411228292023966277[121] = 0.0;
   out_1411228292023966277[122] = 0.0;
   out_1411228292023966277[123] = 0.0;
   out_1411228292023966277[124] = 0.0;
   out_1411228292023966277[125] = 0.0;
   out_1411228292023966277[126] = 0.0;
   out_1411228292023966277[127] = 0.0;
   out_1411228292023966277[128] = 0.0;
   out_1411228292023966277[129] = 0.0;
   out_1411228292023966277[130] = 0.0;
   out_1411228292023966277[131] = 0.0;
   out_1411228292023966277[132] = 0.0;
   out_1411228292023966277[133] = 1.0;
   out_1411228292023966277[134] = 0.0;
   out_1411228292023966277[135] = 0.0;
   out_1411228292023966277[136] = 0.0;
   out_1411228292023966277[137] = 0.0;
   out_1411228292023966277[138] = 0.0;
   out_1411228292023966277[139] = 0.0;
   out_1411228292023966277[140] = 0.0;
   out_1411228292023966277[141] = 0.0;
   out_1411228292023966277[142] = 0.0;
   out_1411228292023966277[143] = 0.0;
   out_1411228292023966277[144] = 0.0;
   out_1411228292023966277[145] = 0.0;
   out_1411228292023966277[146] = 0.0;
   out_1411228292023966277[147] = 0.0;
   out_1411228292023966277[148] = 0.0;
   out_1411228292023966277[149] = 0.0;
   out_1411228292023966277[150] = 0.0;
   out_1411228292023966277[151] = 0.0;
   out_1411228292023966277[152] = 1.0;
   out_1411228292023966277[153] = 0.0;
   out_1411228292023966277[154] = 0.0;
   out_1411228292023966277[155] = 0.0;
   out_1411228292023966277[156] = 0.0;
   out_1411228292023966277[157] = 0.0;
   out_1411228292023966277[158] = 0.0;
   out_1411228292023966277[159] = 0.0;
   out_1411228292023966277[160] = 0.0;
   out_1411228292023966277[161] = 0.0;
   out_1411228292023966277[162] = 0.0;
   out_1411228292023966277[163] = 0.0;
   out_1411228292023966277[164] = 0.0;
   out_1411228292023966277[165] = 0.0;
   out_1411228292023966277[166] = 0.0;
   out_1411228292023966277[167] = 0.0;
   out_1411228292023966277[168] = 0.0;
   out_1411228292023966277[169] = 0.0;
   out_1411228292023966277[170] = 0.0;
   out_1411228292023966277[171] = 1.0;
   out_1411228292023966277[172] = 0.0;
   out_1411228292023966277[173] = 0.0;
   out_1411228292023966277[174] = 0.0;
   out_1411228292023966277[175] = 0.0;
   out_1411228292023966277[176] = 0.0;
   out_1411228292023966277[177] = 0.0;
   out_1411228292023966277[178] = 0.0;
   out_1411228292023966277[179] = 0.0;
   out_1411228292023966277[180] = 0.0;
   out_1411228292023966277[181] = 0.0;
   out_1411228292023966277[182] = 0.0;
   out_1411228292023966277[183] = 0.0;
   out_1411228292023966277[184] = 0.0;
   out_1411228292023966277[185] = 0.0;
   out_1411228292023966277[186] = 0.0;
   out_1411228292023966277[187] = 0.0;
   out_1411228292023966277[188] = 0.0;
   out_1411228292023966277[189] = 0.0;
   out_1411228292023966277[190] = 1.0;
   out_1411228292023966277[191] = 0.0;
   out_1411228292023966277[192] = 0.0;
   out_1411228292023966277[193] = 0.0;
   out_1411228292023966277[194] = 0.0;
   out_1411228292023966277[195] = 0.0;
   out_1411228292023966277[196] = 0.0;
   out_1411228292023966277[197] = 0.0;
   out_1411228292023966277[198] = 0.0;
   out_1411228292023966277[199] = 0.0;
   out_1411228292023966277[200] = 0.0;
   out_1411228292023966277[201] = 0.0;
   out_1411228292023966277[202] = 0.0;
   out_1411228292023966277[203] = 0.0;
   out_1411228292023966277[204] = 0.0;
   out_1411228292023966277[205] = 0.0;
   out_1411228292023966277[206] = 0.0;
   out_1411228292023966277[207] = 0.0;
   out_1411228292023966277[208] = 0.0;
   out_1411228292023966277[209] = 1.0;
   out_1411228292023966277[210] = 0.0;
   out_1411228292023966277[211] = 0.0;
   out_1411228292023966277[212] = 0.0;
   out_1411228292023966277[213] = 0.0;
   out_1411228292023966277[214] = 0.0;
   out_1411228292023966277[215] = 0.0;
   out_1411228292023966277[216] = 0.0;
   out_1411228292023966277[217] = 0.0;
   out_1411228292023966277[218] = 0.0;
   out_1411228292023966277[219] = 0.0;
   out_1411228292023966277[220] = 0.0;
   out_1411228292023966277[221] = 0.0;
   out_1411228292023966277[222] = 0.0;
   out_1411228292023966277[223] = 0.0;
   out_1411228292023966277[224] = 0.0;
   out_1411228292023966277[225] = 0.0;
   out_1411228292023966277[226] = 0.0;
   out_1411228292023966277[227] = 0.0;
   out_1411228292023966277[228] = 1.0;
   out_1411228292023966277[229] = 0.0;
   out_1411228292023966277[230] = 0.0;
   out_1411228292023966277[231] = 0.0;
   out_1411228292023966277[232] = 0.0;
   out_1411228292023966277[233] = 0.0;
   out_1411228292023966277[234] = 0.0;
   out_1411228292023966277[235] = 0.0;
   out_1411228292023966277[236] = 0.0;
   out_1411228292023966277[237] = 0.0;
   out_1411228292023966277[238] = 0.0;
   out_1411228292023966277[239] = 0.0;
   out_1411228292023966277[240] = 0.0;
   out_1411228292023966277[241] = 0.0;
   out_1411228292023966277[242] = 0.0;
   out_1411228292023966277[243] = 0.0;
   out_1411228292023966277[244] = 0.0;
   out_1411228292023966277[245] = 0.0;
   out_1411228292023966277[246] = 0.0;
   out_1411228292023966277[247] = 1.0;
   out_1411228292023966277[248] = 0.0;
   out_1411228292023966277[249] = 0.0;
   out_1411228292023966277[250] = 0.0;
   out_1411228292023966277[251] = 0.0;
   out_1411228292023966277[252] = 0.0;
   out_1411228292023966277[253] = 0.0;
   out_1411228292023966277[254] = 0.0;
   out_1411228292023966277[255] = 0.0;
   out_1411228292023966277[256] = 0.0;
   out_1411228292023966277[257] = 0.0;
   out_1411228292023966277[258] = 0.0;
   out_1411228292023966277[259] = 0.0;
   out_1411228292023966277[260] = 0.0;
   out_1411228292023966277[261] = 0.0;
   out_1411228292023966277[262] = 0.0;
   out_1411228292023966277[263] = 0.0;
   out_1411228292023966277[264] = 0.0;
   out_1411228292023966277[265] = 0.0;
   out_1411228292023966277[266] = 1.0;
   out_1411228292023966277[267] = 0.0;
   out_1411228292023966277[268] = 0.0;
   out_1411228292023966277[269] = 0.0;
   out_1411228292023966277[270] = 0.0;
   out_1411228292023966277[271] = 0.0;
   out_1411228292023966277[272] = 0.0;
   out_1411228292023966277[273] = 0.0;
   out_1411228292023966277[274] = 0.0;
   out_1411228292023966277[275] = 0.0;
   out_1411228292023966277[276] = 0.0;
   out_1411228292023966277[277] = 0.0;
   out_1411228292023966277[278] = 0.0;
   out_1411228292023966277[279] = 0.0;
   out_1411228292023966277[280] = 0.0;
   out_1411228292023966277[281] = 0.0;
   out_1411228292023966277[282] = 0.0;
   out_1411228292023966277[283] = 0.0;
   out_1411228292023966277[284] = 0.0;
   out_1411228292023966277[285] = 1.0;
   out_1411228292023966277[286] = 0.0;
   out_1411228292023966277[287] = 0.0;
   out_1411228292023966277[288] = 0.0;
   out_1411228292023966277[289] = 0.0;
   out_1411228292023966277[290] = 0.0;
   out_1411228292023966277[291] = 0.0;
   out_1411228292023966277[292] = 0.0;
   out_1411228292023966277[293] = 0.0;
   out_1411228292023966277[294] = 0.0;
   out_1411228292023966277[295] = 0.0;
   out_1411228292023966277[296] = 0.0;
   out_1411228292023966277[297] = 0.0;
   out_1411228292023966277[298] = 0.0;
   out_1411228292023966277[299] = 0.0;
   out_1411228292023966277[300] = 0.0;
   out_1411228292023966277[301] = 0.0;
   out_1411228292023966277[302] = 0.0;
   out_1411228292023966277[303] = 0.0;
   out_1411228292023966277[304] = 1.0;
   out_1411228292023966277[305] = 0.0;
   out_1411228292023966277[306] = 0.0;
   out_1411228292023966277[307] = 0.0;
   out_1411228292023966277[308] = 0.0;
   out_1411228292023966277[309] = 0.0;
   out_1411228292023966277[310] = 0.0;
   out_1411228292023966277[311] = 0.0;
   out_1411228292023966277[312] = 0.0;
   out_1411228292023966277[313] = 0.0;
   out_1411228292023966277[314] = 0.0;
   out_1411228292023966277[315] = 0.0;
   out_1411228292023966277[316] = 0.0;
   out_1411228292023966277[317] = 0.0;
   out_1411228292023966277[318] = 0.0;
   out_1411228292023966277[319] = 0.0;
   out_1411228292023966277[320] = 0.0;
   out_1411228292023966277[321] = 0.0;
   out_1411228292023966277[322] = 0.0;
   out_1411228292023966277[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_6842285793791481627) {
   out_6842285793791481627[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_6842285793791481627[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_6842285793791481627[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_6842285793791481627[3] = dt*state[12] + state[3];
   out_6842285793791481627[4] = dt*state[13] + state[4];
   out_6842285793791481627[5] = dt*state[14] + state[5];
   out_6842285793791481627[6] = state[6];
   out_6842285793791481627[7] = state[7];
   out_6842285793791481627[8] = state[8];
   out_6842285793791481627[9] = state[9];
   out_6842285793791481627[10] = state[10];
   out_6842285793791481627[11] = state[11];
   out_6842285793791481627[12] = state[12];
   out_6842285793791481627[13] = state[13];
   out_6842285793791481627[14] = state[14];
   out_6842285793791481627[15] = state[15];
   out_6842285793791481627[16] = state[16];
   out_6842285793791481627[17] = state[17];
}
void F_fun(double *state, double dt, double *out_8315803097925666579) {
   out_8315803097925666579[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_8315803097925666579[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_8315803097925666579[2] = 0;
   out_8315803097925666579[3] = 0;
   out_8315803097925666579[4] = 0;
   out_8315803097925666579[5] = 0;
   out_8315803097925666579[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_8315803097925666579[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_8315803097925666579[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_8315803097925666579[9] = 0;
   out_8315803097925666579[10] = 0;
   out_8315803097925666579[11] = 0;
   out_8315803097925666579[12] = 0;
   out_8315803097925666579[13] = 0;
   out_8315803097925666579[14] = 0;
   out_8315803097925666579[15] = 0;
   out_8315803097925666579[16] = 0;
   out_8315803097925666579[17] = 0;
   out_8315803097925666579[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_8315803097925666579[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_8315803097925666579[20] = 0;
   out_8315803097925666579[21] = 0;
   out_8315803097925666579[22] = 0;
   out_8315803097925666579[23] = 0;
   out_8315803097925666579[24] = 0;
   out_8315803097925666579[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_8315803097925666579[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_8315803097925666579[27] = 0;
   out_8315803097925666579[28] = 0;
   out_8315803097925666579[29] = 0;
   out_8315803097925666579[30] = 0;
   out_8315803097925666579[31] = 0;
   out_8315803097925666579[32] = 0;
   out_8315803097925666579[33] = 0;
   out_8315803097925666579[34] = 0;
   out_8315803097925666579[35] = 0;
   out_8315803097925666579[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_8315803097925666579[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_8315803097925666579[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_8315803097925666579[39] = 0;
   out_8315803097925666579[40] = 0;
   out_8315803097925666579[41] = 0;
   out_8315803097925666579[42] = 0;
   out_8315803097925666579[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_8315803097925666579[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_8315803097925666579[45] = 0;
   out_8315803097925666579[46] = 0;
   out_8315803097925666579[47] = 0;
   out_8315803097925666579[48] = 0;
   out_8315803097925666579[49] = 0;
   out_8315803097925666579[50] = 0;
   out_8315803097925666579[51] = 0;
   out_8315803097925666579[52] = 0;
   out_8315803097925666579[53] = 0;
   out_8315803097925666579[54] = 0;
   out_8315803097925666579[55] = 0;
   out_8315803097925666579[56] = 0;
   out_8315803097925666579[57] = 1;
   out_8315803097925666579[58] = 0;
   out_8315803097925666579[59] = 0;
   out_8315803097925666579[60] = 0;
   out_8315803097925666579[61] = 0;
   out_8315803097925666579[62] = 0;
   out_8315803097925666579[63] = 0;
   out_8315803097925666579[64] = 0;
   out_8315803097925666579[65] = 0;
   out_8315803097925666579[66] = dt;
   out_8315803097925666579[67] = 0;
   out_8315803097925666579[68] = 0;
   out_8315803097925666579[69] = 0;
   out_8315803097925666579[70] = 0;
   out_8315803097925666579[71] = 0;
   out_8315803097925666579[72] = 0;
   out_8315803097925666579[73] = 0;
   out_8315803097925666579[74] = 0;
   out_8315803097925666579[75] = 0;
   out_8315803097925666579[76] = 1;
   out_8315803097925666579[77] = 0;
   out_8315803097925666579[78] = 0;
   out_8315803097925666579[79] = 0;
   out_8315803097925666579[80] = 0;
   out_8315803097925666579[81] = 0;
   out_8315803097925666579[82] = 0;
   out_8315803097925666579[83] = 0;
   out_8315803097925666579[84] = 0;
   out_8315803097925666579[85] = dt;
   out_8315803097925666579[86] = 0;
   out_8315803097925666579[87] = 0;
   out_8315803097925666579[88] = 0;
   out_8315803097925666579[89] = 0;
   out_8315803097925666579[90] = 0;
   out_8315803097925666579[91] = 0;
   out_8315803097925666579[92] = 0;
   out_8315803097925666579[93] = 0;
   out_8315803097925666579[94] = 0;
   out_8315803097925666579[95] = 1;
   out_8315803097925666579[96] = 0;
   out_8315803097925666579[97] = 0;
   out_8315803097925666579[98] = 0;
   out_8315803097925666579[99] = 0;
   out_8315803097925666579[100] = 0;
   out_8315803097925666579[101] = 0;
   out_8315803097925666579[102] = 0;
   out_8315803097925666579[103] = 0;
   out_8315803097925666579[104] = dt;
   out_8315803097925666579[105] = 0;
   out_8315803097925666579[106] = 0;
   out_8315803097925666579[107] = 0;
   out_8315803097925666579[108] = 0;
   out_8315803097925666579[109] = 0;
   out_8315803097925666579[110] = 0;
   out_8315803097925666579[111] = 0;
   out_8315803097925666579[112] = 0;
   out_8315803097925666579[113] = 0;
   out_8315803097925666579[114] = 1;
   out_8315803097925666579[115] = 0;
   out_8315803097925666579[116] = 0;
   out_8315803097925666579[117] = 0;
   out_8315803097925666579[118] = 0;
   out_8315803097925666579[119] = 0;
   out_8315803097925666579[120] = 0;
   out_8315803097925666579[121] = 0;
   out_8315803097925666579[122] = 0;
   out_8315803097925666579[123] = 0;
   out_8315803097925666579[124] = 0;
   out_8315803097925666579[125] = 0;
   out_8315803097925666579[126] = 0;
   out_8315803097925666579[127] = 0;
   out_8315803097925666579[128] = 0;
   out_8315803097925666579[129] = 0;
   out_8315803097925666579[130] = 0;
   out_8315803097925666579[131] = 0;
   out_8315803097925666579[132] = 0;
   out_8315803097925666579[133] = 1;
   out_8315803097925666579[134] = 0;
   out_8315803097925666579[135] = 0;
   out_8315803097925666579[136] = 0;
   out_8315803097925666579[137] = 0;
   out_8315803097925666579[138] = 0;
   out_8315803097925666579[139] = 0;
   out_8315803097925666579[140] = 0;
   out_8315803097925666579[141] = 0;
   out_8315803097925666579[142] = 0;
   out_8315803097925666579[143] = 0;
   out_8315803097925666579[144] = 0;
   out_8315803097925666579[145] = 0;
   out_8315803097925666579[146] = 0;
   out_8315803097925666579[147] = 0;
   out_8315803097925666579[148] = 0;
   out_8315803097925666579[149] = 0;
   out_8315803097925666579[150] = 0;
   out_8315803097925666579[151] = 0;
   out_8315803097925666579[152] = 1;
   out_8315803097925666579[153] = 0;
   out_8315803097925666579[154] = 0;
   out_8315803097925666579[155] = 0;
   out_8315803097925666579[156] = 0;
   out_8315803097925666579[157] = 0;
   out_8315803097925666579[158] = 0;
   out_8315803097925666579[159] = 0;
   out_8315803097925666579[160] = 0;
   out_8315803097925666579[161] = 0;
   out_8315803097925666579[162] = 0;
   out_8315803097925666579[163] = 0;
   out_8315803097925666579[164] = 0;
   out_8315803097925666579[165] = 0;
   out_8315803097925666579[166] = 0;
   out_8315803097925666579[167] = 0;
   out_8315803097925666579[168] = 0;
   out_8315803097925666579[169] = 0;
   out_8315803097925666579[170] = 0;
   out_8315803097925666579[171] = 1;
   out_8315803097925666579[172] = 0;
   out_8315803097925666579[173] = 0;
   out_8315803097925666579[174] = 0;
   out_8315803097925666579[175] = 0;
   out_8315803097925666579[176] = 0;
   out_8315803097925666579[177] = 0;
   out_8315803097925666579[178] = 0;
   out_8315803097925666579[179] = 0;
   out_8315803097925666579[180] = 0;
   out_8315803097925666579[181] = 0;
   out_8315803097925666579[182] = 0;
   out_8315803097925666579[183] = 0;
   out_8315803097925666579[184] = 0;
   out_8315803097925666579[185] = 0;
   out_8315803097925666579[186] = 0;
   out_8315803097925666579[187] = 0;
   out_8315803097925666579[188] = 0;
   out_8315803097925666579[189] = 0;
   out_8315803097925666579[190] = 1;
   out_8315803097925666579[191] = 0;
   out_8315803097925666579[192] = 0;
   out_8315803097925666579[193] = 0;
   out_8315803097925666579[194] = 0;
   out_8315803097925666579[195] = 0;
   out_8315803097925666579[196] = 0;
   out_8315803097925666579[197] = 0;
   out_8315803097925666579[198] = 0;
   out_8315803097925666579[199] = 0;
   out_8315803097925666579[200] = 0;
   out_8315803097925666579[201] = 0;
   out_8315803097925666579[202] = 0;
   out_8315803097925666579[203] = 0;
   out_8315803097925666579[204] = 0;
   out_8315803097925666579[205] = 0;
   out_8315803097925666579[206] = 0;
   out_8315803097925666579[207] = 0;
   out_8315803097925666579[208] = 0;
   out_8315803097925666579[209] = 1;
   out_8315803097925666579[210] = 0;
   out_8315803097925666579[211] = 0;
   out_8315803097925666579[212] = 0;
   out_8315803097925666579[213] = 0;
   out_8315803097925666579[214] = 0;
   out_8315803097925666579[215] = 0;
   out_8315803097925666579[216] = 0;
   out_8315803097925666579[217] = 0;
   out_8315803097925666579[218] = 0;
   out_8315803097925666579[219] = 0;
   out_8315803097925666579[220] = 0;
   out_8315803097925666579[221] = 0;
   out_8315803097925666579[222] = 0;
   out_8315803097925666579[223] = 0;
   out_8315803097925666579[224] = 0;
   out_8315803097925666579[225] = 0;
   out_8315803097925666579[226] = 0;
   out_8315803097925666579[227] = 0;
   out_8315803097925666579[228] = 1;
   out_8315803097925666579[229] = 0;
   out_8315803097925666579[230] = 0;
   out_8315803097925666579[231] = 0;
   out_8315803097925666579[232] = 0;
   out_8315803097925666579[233] = 0;
   out_8315803097925666579[234] = 0;
   out_8315803097925666579[235] = 0;
   out_8315803097925666579[236] = 0;
   out_8315803097925666579[237] = 0;
   out_8315803097925666579[238] = 0;
   out_8315803097925666579[239] = 0;
   out_8315803097925666579[240] = 0;
   out_8315803097925666579[241] = 0;
   out_8315803097925666579[242] = 0;
   out_8315803097925666579[243] = 0;
   out_8315803097925666579[244] = 0;
   out_8315803097925666579[245] = 0;
   out_8315803097925666579[246] = 0;
   out_8315803097925666579[247] = 1;
   out_8315803097925666579[248] = 0;
   out_8315803097925666579[249] = 0;
   out_8315803097925666579[250] = 0;
   out_8315803097925666579[251] = 0;
   out_8315803097925666579[252] = 0;
   out_8315803097925666579[253] = 0;
   out_8315803097925666579[254] = 0;
   out_8315803097925666579[255] = 0;
   out_8315803097925666579[256] = 0;
   out_8315803097925666579[257] = 0;
   out_8315803097925666579[258] = 0;
   out_8315803097925666579[259] = 0;
   out_8315803097925666579[260] = 0;
   out_8315803097925666579[261] = 0;
   out_8315803097925666579[262] = 0;
   out_8315803097925666579[263] = 0;
   out_8315803097925666579[264] = 0;
   out_8315803097925666579[265] = 0;
   out_8315803097925666579[266] = 1;
   out_8315803097925666579[267] = 0;
   out_8315803097925666579[268] = 0;
   out_8315803097925666579[269] = 0;
   out_8315803097925666579[270] = 0;
   out_8315803097925666579[271] = 0;
   out_8315803097925666579[272] = 0;
   out_8315803097925666579[273] = 0;
   out_8315803097925666579[274] = 0;
   out_8315803097925666579[275] = 0;
   out_8315803097925666579[276] = 0;
   out_8315803097925666579[277] = 0;
   out_8315803097925666579[278] = 0;
   out_8315803097925666579[279] = 0;
   out_8315803097925666579[280] = 0;
   out_8315803097925666579[281] = 0;
   out_8315803097925666579[282] = 0;
   out_8315803097925666579[283] = 0;
   out_8315803097925666579[284] = 0;
   out_8315803097925666579[285] = 1;
   out_8315803097925666579[286] = 0;
   out_8315803097925666579[287] = 0;
   out_8315803097925666579[288] = 0;
   out_8315803097925666579[289] = 0;
   out_8315803097925666579[290] = 0;
   out_8315803097925666579[291] = 0;
   out_8315803097925666579[292] = 0;
   out_8315803097925666579[293] = 0;
   out_8315803097925666579[294] = 0;
   out_8315803097925666579[295] = 0;
   out_8315803097925666579[296] = 0;
   out_8315803097925666579[297] = 0;
   out_8315803097925666579[298] = 0;
   out_8315803097925666579[299] = 0;
   out_8315803097925666579[300] = 0;
   out_8315803097925666579[301] = 0;
   out_8315803097925666579[302] = 0;
   out_8315803097925666579[303] = 0;
   out_8315803097925666579[304] = 1;
   out_8315803097925666579[305] = 0;
   out_8315803097925666579[306] = 0;
   out_8315803097925666579[307] = 0;
   out_8315803097925666579[308] = 0;
   out_8315803097925666579[309] = 0;
   out_8315803097925666579[310] = 0;
   out_8315803097925666579[311] = 0;
   out_8315803097925666579[312] = 0;
   out_8315803097925666579[313] = 0;
   out_8315803097925666579[314] = 0;
   out_8315803097925666579[315] = 0;
   out_8315803097925666579[316] = 0;
   out_8315803097925666579[317] = 0;
   out_8315803097925666579[318] = 0;
   out_8315803097925666579[319] = 0;
   out_8315803097925666579[320] = 0;
   out_8315803097925666579[321] = 0;
   out_8315803097925666579[322] = 0;
   out_8315803097925666579[323] = 1;
}
void h_4(double *state, double *unused, double *out_8662315820550819928) {
   out_8662315820550819928[0] = state[6] + state[9];
   out_8662315820550819928[1] = state[7] + state[10];
   out_8662315820550819928[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_213280810141068173) {
   out_213280810141068173[0] = 0;
   out_213280810141068173[1] = 0;
   out_213280810141068173[2] = 0;
   out_213280810141068173[3] = 0;
   out_213280810141068173[4] = 0;
   out_213280810141068173[5] = 0;
   out_213280810141068173[6] = 1;
   out_213280810141068173[7] = 0;
   out_213280810141068173[8] = 0;
   out_213280810141068173[9] = 1;
   out_213280810141068173[10] = 0;
   out_213280810141068173[11] = 0;
   out_213280810141068173[12] = 0;
   out_213280810141068173[13] = 0;
   out_213280810141068173[14] = 0;
   out_213280810141068173[15] = 0;
   out_213280810141068173[16] = 0;
   out_213280810141068173[17] = 0;
   out_213280810141068173[18] = 0;
   out_213280810141068173[19] = 0;
   out_213280810141068173[20] = 0;
   out_213280810141068173[21] = 0;
   out_213280810141068173[22] = 0;
   out_213280810141068173[23] = 0;
   out_213280810141068173[24] = 0;
   out_213280810141068173[25] = 1;
   out_213280810141068173[26] = 0;
   out_213280810141068173[27] = 0;
   out_213280810141068173[28] = 1;
   out_213280810141068173[29] = 0;
   out_213280810141068173[30] = 0;
   out_213280810141068173[31] = 0;
   out_213280810141068173[32] = 0;
   out_213280810141068173[33] = 0;
   out_213280810141068173[34] = 0;
   out_213280810141068173[35] = 0;
   out_213280810141068173[36] = 0;
   out_213280810141068173[37] = 0;
   out_213280810141068173[38] = 0;
   out_213280810141068173[39] = 0;
   out_213280810141068173[40] = 0;
   out_213280810141068173[41] = 0;
   out_213280810141068173[42] = 0;
   out_213280810141068173[43] = 0;
   out_213280810141068173[44] = 1;
   out_213280810141068173[45] = 0;
   out_213280810141068173[46] = 0;
   out_213280810141068173[47] = 1;
   out_213280810141068173[48] = 0;
   out_213280810141068173[49] = 0;
   out_213280810141068173[50] = 0;
   out_213280810141068173[51] = 0;
   out_213280810141068173[52] = 0;
   out_213280810141068173[53] = 0;
}
void h_10(double *state, double *unused, double *out_6619901673616343321) {
   out_6619901673616343321[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_6619901673616343321[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_6619901673616343321[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_8974468264798008424) {
   out_8974468264798008424[0] = 0;
   out_8974468264798008424[1] = 9.8100000000000005*cos(state[1]);
   out_8974468264798008424[2] = 0;
   out_8974468264798008424[3] = 0;
   out_8974468264798008424[4] = -state[8];
   out_8974468264798008424[5] = state[7];
   out_8974468264798008424[6] = 0;
   out_8974468264798008424[7] = state[5];
   out_8974468264798008424[8] = -state[4];
   out_8974468264798008424[9] = 0;
   out_8974468264798008424[10] = 0;
   out_8974468264798008424[11] = 0;
   out_8974468264798008424[12] = 1;
   out_8974468264798008424[13] = 0;
   out_8974468264798008424[14] = 0;
   out_8974468264798008424[15] = 1;
   out_8974468264798008424[16] = 0;
   out_8974468264798008424[17] = 0;
   out_8974468264798008424[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_8974468264798008424[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_8974468264798008424[20] = 0;
   out_8974468264798008424[21] = state[8];
   out_8974468264798008424[22] = 0;
   out_8974468264798008424[23] = -state[6];
   out_8974468264798008424[24] = -state[5];
   out_8974468264798008424[25] = 0;
   out_8974468264798008424[26] = state[3];
   out_8974468264798008424[27] = 0;
   out_8974468264798008424[28] = 0;
   out_8974468264798008424[29] = 0;
   out_8974468264798008424[30] = 0;
   out_8974468264798008424[31] = 1;
   out_8974468264798008424[32] = 0;
   out_8974468264798008424[33] = 0;
   out_8974468264798008424[34] = 1;
   out_8974468264798008424[35] = 0;
   out_8974468264798008424[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_8974468264798008424[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_8974468264798008424[38] = 0;
   out_8974468264798008424[39] = -state[7];
   out_8974468264798008424[40] = state[6];
   out_8974468264798008424[41] = 0;
   out_8974468264798008424[42] = state[4];
   out_8974468264798008424[43] = -state[3];
   out_8974468264798008424[44] = 0;
   out_8974468264798008424[45] = 0;
   out_8974468264798008424[46] = 0;
   out_8974468264798008424[47] = 0;
   out_8974468264798008424[48] = 0;
   out_8974468264798008424[49] = 0;
   out_8974468264798008424[50] = 1;
   out_8974468264798008424[51] = 0;
   out_8974468264798008424[52] = 0;
   out_8974468264798008424[53] = 1;
}
void h_13(double *state, double *unused, double *out_6733221293471296944) {
   out_6733221293471296944[0] = state[3];
   out_6733221293471296944[1] = state[4];
   out_6733221293471296944[2] = state[5];
}
void H_13(double *state, double *unused, double *out_2998993015191264628) {
   out_2998993015191264628[0] = 0;
   out_2998993015191264628[1] = 0;
   out_2998993015191264628[2] = 0;
   out_2998993015191264628[3] = 1;
   out_2998993015191264628[4] = 0;
   out_2998993015191264628[5] = 0;
   out_2998993015191264628[6] = 0;
   out_2998993015191264628[7] = 0;
   out_2998993015191264628[8] = 0;
   out_2998993015191264628[9] = 0;
   out_2998993015191264628[10] = 0;
   out_2998993015191264628[11] = 0;
   out_2998993015191264628[12] = 0;
   out_2998993015191264628[13] = 0;
   out_2998993015191264628[14] = 0;
   out_2998993015191264628[15] = 0;
   out_2998993015191264628[16] = 0;
   out_2998993015191264628[17] = 0;
   out_2998993015191264628[18] = 0;
   out_2998993015191264628[19] = 0;
   out_2998993015191264628[20] = 0;
   out_2998993015191264628[21] = 0;
   out_2998993015191264628[22] = 1;
   out_2998993015191264628[23] = 0;
   out_2998993015191264628[24] = 0;
   out_2998993015191264628[25] = 0;
   out_2998993015191264628[26] = 0;
   out_2998993015191264628[27] = 0;
   out_2998993015191264628[28] = 0;
   out_2998993015191264628[29] = 0;
   out_2998993015191264628[30] = 0;
   out_2998993015191264628[31] = 0;
   out_2998993015191264628[32] = 0;
   out_2998993015191264628[33] = 0;
   out_2998993015191264628[34] = 0;
   out_2998993015191264628[35] = 0;
   out_2998993015191264628[36] = 0;
   out_2998993015191264628[37] = 0;
   out_2998993015191264628[38] = 0;
   out_2998993015191264628[39] = 0;
   out_2998993015191264628[40] = 0;
   out_2998993015191264628[41] = 1;
   out_2998993015191264628[42] = 0;
   out_2998993015191264628[43] = 0;
   out_2998993015191264628[44] = 0;
   out_2998993015191264628[45] = 0;
   out_2998993015191264628[46] = 0;
   out_2998993015191264628[47] = 0;
   out_2998993015191264628[48] = 0;
   out_2998993015191264628[49] = 0;
   out_2998993015191264628[50] = 0;
   out_2998993015191264628[51] = 0;
   out_2998993015191264628[52] = 0;
   out_2998993015191264628[53] = 0;
}
void h_14(double *state, double *unused, double *out_5104146620306377122) {
   out_5104146620306377122[0] = state[6];
   out_5104146620306377122[1] = state[7];
   out_5104146620306377122[2] = state[8];
}
void H_14(double *state, double *unused, double *out_3749960046198416356) {
   out_3749960046198416356[0] = 0;
   out_3749960046198416356[1] = 0;
   out_3749960046198416356[2] = 0;
   out_3749960046198416356[3] = 0;
   out_3749960046198416356[4] = 0;
   out_3749960046198416356[5] = 0;
   out_3749960046198416356[6] = 1;
   out_3749960046198416356[7] = 0;
   out_3749960046198416356[8] = 0;
   out_3749960046198416356[9] = 0;
   out_3749960046198416356[10] = 0;
   out_3749960046198416356[11] = 0;
   out_3749960046198416356[12] = 0;
   out_3749960046198416356[13] = 0;
   out_3749960046198416356[14] = 0;
   out_3749960046198416356[15] = 0;
   out_3749960046198416356[16] = 0;
   out_3749960046198416356[17] = 0;
   out_3749960046198416356[18] = 0;
   out_3749960046198416356[19] = 0;
   out_3749960046198416356[20] = 0;
   out_3749960046198416356[21] = 0;
   out_3749960046198416356[22] = 0;
   out_3749960046198416356[23] = 0;
   out_3749960046198416356[24] = 0;
   out_3749960046198416356[25] = 1;
   out_3749960046198416356[26] = 0;
   out_3749960046198416356[27] = 0;
   out_3749960046198416356[28] = 0;
   out_3749960046198416356[29] = 0;
   out_3749960046198416356[30] = 0;
   out_3749960046198416356[31] = 0;
   out_3749960046198416356[32] = 0;
   out_3749960046198416356[33] = 0;
   out_3749960046198416356[34] = 0;
   out_3749960046198416356[35] = 0;
   out_3749960046198416356[36] = 0;
   out_3749960046198416356[37] = 0;
   out_3749960046198416356[38] = 0;
   out_3749960046198416356[39] = 0;
   out_3749960046198416356[40] = 0;
   out_3749960046198416356[41] = 0;
   out_3749960046198416356[42] = 0;
   out_3749960046198416356[43] = 0;
   out_3749960046198416356[44] = 1;
   out_3749960046198416356[45] = 0;
   out_3749960046198416356[46] = 0;
   out_3749960046198416356[47] = 0;
   out_3749960046198416356[48] = 0;
   out_3749960046198416356[49] = 0;
   out_3749960046198416356[50] = 0;
   out_3749960046198416356[51] = 0;
   out_3749960046198416356[52] = 0;
   out_3749960046198416356[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_8086846970718508240) {
  err_fun(nom_x, delta_x, out_8086846970718508240);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_1832655502744749984) {
  inv_err_fun(nom_x, true_x, out_1832655502744749984);
}
void pose_H_mod_fun(double *state, double *out_1411228292023966277) {
  H_mod_fun(state, out_1411228292023966277);
}
void pose_f_fun(double *state, double dt, double *out_6842285793791481627) {
  f_fun(state,  dt, out_6842285793791481627);
}
void pose_F_fun(double *state, double dt, double *out_8315803097925666579) {
  F_fun(state,  dt, out_8315803097925666579);
}
void pose_h_4(double *state, double *unused, double *out_8662315820550819928) {
  h_4(state, unused, out_8662315820550819928);
}
void pose_H_4(double *state, double *unused, double *out_213280810141068173) {
  H_4(state, unused, out_213280810141068173);
}
void pose_h_10(double *state, double *unused, double *out_6619901673616343321) {
  h_10(state, unused, out_6619901673616343321);
}
void pose_H_10(double *state, double *unused, double *out_8974468264798008424) {
  H_10(state, unused, out_8974468264798008424);
}
void pose_h_13(double *state, double *unused, double *out_6733221293471296944) {
  h_13(state, unused, out_6733221293471296944);
}
void pose_H_13(double *state, double *unused, double *out_2998993015191264628) {
  H_13(state, unused, out_2998993015191264628);
}
void pose_h_14(double *state, double *unused, double *out_5104146620306377122) {
  h_14(state, unused, out_5104146620306377122);
}
void pose_H_14(double *state, double *unused, double *out_3749960046198416356) {
  H_14(state, unused, out_3749960046198416356);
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
