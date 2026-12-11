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
void err_fun(double *nom_x, double *delta_x, double *out_6705013030222066122) {
   out_6705013030222066122[0] = delta_x[0] + nom_x[0];
   out_6705013030222066122[1] = delta_x[1] + nom_x[1];
   out_6705013030222066122[2] = delta_x[2] + nom_x[2];
   out_6705013030222066122[3] = delta_x[3] + nom_x[3];
   out_6705013030222066122[4] = delta_x[4] + nom_x[4];
   out_6705013030222066122[5] = delta_x[5] + nom_x[5];
   out_6705013030222066122[6] = delta_x[6] + nom_x[6];
   out_6705013030222066122[7] = delta_x[7] + nom_x[7];
   out_6705013030222066122[8] = delta_x[8] + nom_x[8];
   out_6705013030222066122[9] = delta_x[9] + nom_x[9];
   out_6705013030222066122[10] = delta_x[10] + nom_x[10];
   out_6705013030222066122[11] = delta_x[11] + nom_x[11];
   out_6705013030222066122[12] = delta_x[12] + nom_x[12];
   out_6705013030222066122[13] = delta_x[13] + nom_x[13];
   out_6705013030222066122[14] = delta_x[14] + nom_x[14];
   out_6705013030222066122[15] = delta_x[15] + nom_x[15];
   out_6705013030222066122[16] = delta_x[16] + nom_x[16];
   out_6705013030222066122[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_4957628118064432280) {
   out_4957628118064432280[0] = -nom_x[0] + true_x[0];
   out_4957628118064432280[1] = -nom_x[1] + true_x[1];
   out_4957628118064432280[2] = -nom_x[2] + true_x[2];
   out_4957628118064432280[3] = -nom_x[3] + true_x[3];
   out_4957628118064432280[4] = -nom_x[4] + true_x[4];
   out_4957628118064432280[5] = -nom_x[5] + true_x[5];
   out_4957628118064432280[6] = -nom_x[6] + true_x[6];
   out_4957628118064432280[7] = -nom_x[7] + true_x[7];
   out_4957628118064432280[8] = -nom_x[8] + true_x[8];
   out_4957628118064432280[9] = -nom_x[9] + true_x[9];
   out_4957628118064432280[10] = -nom_x[10] + true_x[10];
   out_4957628118064432280[11] = -nom_x[11] + true_x[11];
   out_4957628118064432280[12] = -nom_x[12] + true_x[12];
   out_4957628118064432280[13] = -nom_x[13] + true_x[13];
   out_4957628118064432280[14] = -nom_x[14] + true_x[14];
   out_4957628118064432280[15] = -nom_x[15] + true_x[15];
   out_4957628118064432280[16] = -nom_x[16] + true_x[16];
   out_4957628118064432280[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_6379878568986691961) {
   out_6379878568986691961[0] = 1.0;
   out_6379878568986691961[1] = 0.0;
   out_6379878568986691961[2] = 0.0;
   out_6379878568986691961[3] = 0.0;
   out_6379878568986691961[4] = 0.0;
   out_6379878568986691961[5] = 0.0;
   out_6379878568986691961[6] = 0.0;
   out_6379878568986691961[7] = 0.0;
   out_6379878568986691961[8] = 0.0;
   out_6379878568986691961[9] = 0.0;
   out_6379878568986691961[10] = 0.0;
   out_6379878568986691961[11] = 0.0;
   out_6379878568986691961[12] = 0.0;
   out_6379878568986691961[13] = 0.0;
   out_6379878568986691961[14] = 0.0;
   out_6379878568986691961[15] = 0.0;
   out_6379878568986691961[16] = 0.0;
   out_6379878568986691961[17] = 0.0;
   out_6379878568986691961[18] = 0.0;
   out_6379878568986691961[19] = 1.0;
   out_6379878568986691961[20] = 0.0;
   out_6379878568986691961[21] = 0.0;
   out_6379878568986691961[22] = 0.0;
   out_6379878568986691961[23] = 0.0;
   out_6379878568986691961[24] = 0.0;
   out_6379878568986691961[25] = 0.0;
   out_6379878568986691961[26] = 0.0;
   out_6379878568986691961[27] = 0.0;
   out_6379878568986691961[28] = 0.0;
   out_6379878568986691961[29] = 0.0;
   out_6379878568986691961[30] = 0.0;
   out_6379878568986691961[31] = 0.0;
   out_6379878568986691961[32] = 0.0;
   out_6379878568986691961[33] = 0.0;
   out_6379878568986691961[34] = 0.0;
   out_6379878568986691961[35] = 0.0;
   out_6379878568986691961[36] = 0.0;
   out_6379878568986691961[37] = 0.0;
   out_6379878568986691961[38] = 1.0;
   out_6379878568986691961[39] = 0.0;
   out_6379878568986691961[40] = 0.0;
   out_6379878568986691961[41] = 0.0;
   out_6379878568986691961[42] = 0.0;
   out_6379878568986691961[43] = 0.0;
   out_6379878568986691961[44] = 0.0;
   out_6379878568986691961[45] = 0.0;
   out_6379878568986691961[46] = 0.0;
   out_6379878568986691961[47] = 0.0;
   out_6379878568986691961[48] = 0.0;
   out_6379878568986691961[49] = 0.0;
   out_6379878568986691961[50] = 0.0;
   out_6379878568986691961[51] = 0.0;
   out_6379878568986691961[52] = 0.0;
   out_6379878568986691961[53] = 0.0;
   out_6379878568986691961[54] = 0.0;
   out_6379878568986691961[55] = 0.0;
   out_6379878568986691961[56] = 0.0;
   out_6379878568986691961[57] = 1.0;
   out_6379878568986691961[58] = 0.0;
   out_6379878568986691961[59] = 0.0;
   out_6379878568986691961[60] = 0.0;
   out_6379878568986691961[61] = 0.0;
   out_6379878568986691961[62] = 0.0;
   out_6379878568986691961[63] = 0.0;
   out_6379878568986691961[64] = 0.0;
   out_6379878568986691961[65] = 0.0;
   out_6379878568986691961[66] = 0.0;
   out_6379878568986691961[67] = 0.0;
   out_6379878568986691961[68] = 0.0;
   out_6379878568986691961[69] = 0.0;
   out_6379878568986691961[70] = 0.0;
   out_6379878568986691961[71] = 0.0;
   out_6379878568986691961[72] = 0.0;
   out_6379878568986691961[73] = 0.0;
   out_6379878568986691961[74] = 0.0;
   out_6379878568986691961[75] = 0.0;
   out_6379878568986691961[76] = 1.0;
   out_6379878568986691961[77] = 0.0;
   out_6379878568986691961[78] = 0.0;
   out_6379878568986691961[79] = 0.0;
   out_6379878568986691961[80] = 0.0;
   out_6379878568986691961[81] = 0.0;
   out_6379878568986691961[82] = 0.0;
   out_6379878568986691961[83] = 0.0;
   out_6379878568986691961[84] = 0.0;
   out_6379878568986691961[85] = 0.0;
   out_6379878568986691961[86] = 0.0;
   out_6379878568986691961[87] = 0.0;
   out_6379878568986691961[88] = 0.0;
   out_6379878568986691961[89] = 0.0;
   out_6379878568986691961[90] = 0.0;
   out_6379878568986691961[91] = 0.0;
   out_6379878568986691961[92] = 0.0;
   out_6379878568986691961[93] = 0.0;
   out_6379878568986691961[94] = 0.0;
   out_6379878568986691961[95] = 1.0;
   out_6379878568986691961[96] = 0.0;
   out_6379878568986691961[97] = 0.0;
   out_6379878568986691961[98] = 0.0;
   out_6379878568986691961[99] = 0.0;
   out_6379878568986691961[100] = 0.0;
   out_6379878568986691961[101] = 0.0;
   out_6379878568986691961[102] = 0.0;
   out_6379878568986691961[103] = 0.0;
   out_6379878568986691961[104] = 0.0;
   out_6379878568986691961[105] = 0.0;
   out_6379878568986691961[106] = 0.0;
   out_6379878568986691961[107] = 0.0;
   out_6379878568986691961[108] = 0.0;
   out_6379878568986691961[109] = 0.0;
   out_6379878568986691961[110] = 0.0;
   out_6379878568986691961[111] = 0.0;
   out_6379878568986691961[112] = 0.0;
   out_6379878568986691961[113] = 0.0;
   out_6379878568986691961[114] = 1.0;
   out_6379878568986691961[115] = 0.0;
   out_6379878568986691961[116] = 0.0;
   out_6379878568986691961[117] = 0.0;
   out_6379878568986691961[118] = 0.0;
   out_6379878568986691961[119] = 0.0;
   out_6379878568986691961[120] = 0.0;
   out_6379878568986691961[121] = 0.0;
   out_6379878568986691961[122] = 0.0;
   out_6379878568986691961[123] = 0.0;
   out_6379878568986691961[124] = 0.0;
   out_6379878568986691961[125] = 0.0;
   out_6379878568986691961[126] = 0.0;
   out_6379878568986691961[127] = 0.0;
   out_6379878568986691961[128] = 0.0;
   out_6379878568986691961[129] = 0.0;
   out_6379878568986691961[130] = 0.0;
   out_6379878568986691961[131] = 0.0;
   out_6379878568986691961[132] = 0.0;
   out_6379878568986691961[133] = 1.0;
   out_6379878568986691961[134] = 0.0;
   out_6379878568986691961[135] = 0.0;
   out_6379878568986691961[136] = 0.0;
   out_6379878568986691961[137] = 0.0;
   out_6379878568986691961[138] = 0.0;
   out_6379878568986691961[139] = 0.0;
   out_6379878568986691961[140] = 0.0;
   out_6379878568986691961[141] = 0.0;
   out_6379878568986691961[142] = 0.0;
   out_6379878568986691961[143] = 0.0;
   out_6379878568986691961[144] = 0.0;
   out_6379878568986691961[145] = 0.0;
   out_6379878568986691961[146] = 0.0;
   out_6379878568986691961[147] = 0.0;
   out_6379878568986691961[148] = 0.0;
   out_6379878568986691961[149] = 0.0;
   out_6379878568986691961[150] = 0.0;
   out_6379878568986691961[151] = 0.0;
   out_6379878568986691961[152] = 1.0;
   out_6379878568986691961[153] = 0.0;
   out_6379878568986691961[154] = 0.0;
   out_6379878568986691961[155] = 0.0;
   out_6379878568986691961[156] = 0.0;
   out_6379878568986691961[157] = 0.0;
   out_6379878568986691961[158] = 0.0;
   out_6379878568986691961[159] = 0.0;
   out_6379878568986691961[160] = 0.0;
   out_6379878568986691961[161] = 0.0;
   out_6379878568986691961[162] = 0.0;
   out_6379878568986691961[163] = 0.0;
   out_6379878568986691961[164] = 0.0;
   out_6379878568986691961[165] = 0.0;
   out_6379878568986691961[166] = 0.0;
   out_6379878568986691961[167] = 0.0;
   out_6379878568986691961[168] = 0.0;
   out_6379878568986691961[169] = 0.0;
   out_6379878568986691961[170] = 0.0;
   out_6379878568986691961[171] = 1.0;
   out_6379878568986691961[172] = 0.0;
   out_6379878568986691961[173] = 0.0;
   out_6379878568986691961[174] = 0.0;
   out_6379878568986691961[175] = 0.0;
   out_6379878568986691961[176] = 0.0;
   out_6379878568986691961[177] = 0.0;
   out_6379878568986691961[178] = 0.0;
   out_6379878568986691961[179] = 0.0;
   out_6379878568986691961[180] = 0.0;
   out_6379878568986691961[181] = 0.0;
   out_6379878568986691961[182] = 0.0;
   out_6379878568986691961[183] = 0.0;
   out_6379878568986691961[184] = 0.0;
   out_6379878568986691961[185] = 0.0;
   out_6379878568986691961[186] = 0.0;
   out_6379878568986691961[187] = 0.0;
   out_6379878568986691961[188] = 0.0;
   out_6379878568986691961[189] = 0.0;
   out_6379878568986691961[190] = 1.0;
   out_6379878568986691961[191] = 0.0;
   out_6379878568986691961[192] = 0.0;
   out_6379878568986691961[193] = 0.0;
   out_6379878568986691961[194] = 0.0;
   out_6379878568986691961[195] = 0.0;
   out_6379878568986691961[196] = 0.0;
   out_6379878568986691961[197] = 0.0;
   out_6379878568986691961[198] = 0.0;
   out_6379878568986691961[199] = 0.0;
   out_6379878568986691961[200] = 0.0;
   out_6379878568986691961[201] = 0.0;
   out_6379878568986691961[202] = 0.0;
   out_6379878568986691961[203] = 0.0;
   out_6379878568986691961[204] = 0.0;
   out_6379878568986691961[205] = 0.0;
   out_6379878568986691961[206] = 0.0;
   out_6379878568986691961[207] = 0.0;
   out_6379878568986691961[208] = 0.0;
   out_6379878568986691961[209] = 1.0;
   out_6379878568986691961[210] = 0.0;
   out_6379878568986691961[211] = 0.0;
   out_6379878568986691961[212] = 0.0;
   out_6379878568986691961[213] = 0.0;
   out_6379878568986691961[214] = 0.0;
   out_6379878568986691961[215] = 0.0;
   out_6379878568986691961[216] = 0.0;
   out_6379878568986691961[217] = 0.0;
   out_6379878568986691961[218] = 0.0;
   out_6379878568986691961[219] = 0.0;
   out_6379878568986691961[220] = 0.0;
   out_6379878568986691961[221] = 0.0;
   out_6379878568986691961[222] = 0.0;
   out_6379878568986691961[223] = 0.0;
   out_6379878568986691961[224] = 0.0;
   out_6379878568986691961[225] = 0.0;
   out_6379878568986691961[226] = 0.0;
   out_6379878568986691961[227] = 0.0;
   out_6379878568986691961[228] = 1.0;
   out_6379878568986691961[229] = 0.0;
   out_6379878568986691961[230] = 0.0;
   out_6379878568986691961[231] = 0.0;
   out_6379878568986691961[232] = 0.0;
   out_6379878568986691961[233] = 0.0;
   out_6379878568986691961[234] = 0.0;
   out_6379878568986691961[235] = 0.0;
   out_6379878568986691961[236] = 0.0;
   out_6379878568986691961[237] = 0.0;
   out_6379878568986691961[238] = 0.0;
   out_6379878568986691961[239] = 0.0;
   out_6379878568986691961[240] = 0.0;
   out_6379878568986691961[241] = 0.0;
   out_6379878568986691961[242] = 0.0;
   out_6379878568986691961[243] = 0.0;
   out_6379878568986691961[244] = 0.0;
   out_6379878568986691961[245] = 0.0;
   out_6379878568986691961[246] = 0.0;
   out_6379878568986691961[247] = 1.0;
   out_6379878568986691961[248] = 0.0;
   out_6379878568986691961[249] = 0.0;
   out_6379878568986691961[250] = 0.0;
   out_6379878568986691961[251] = 0.0;
   out_6379878568986691961[252] = 0.0;
   out_6379878568986691961[253] = 0.0;
   out_6379878568986691961[254] = 0.0;
   out_6379878568986691961[255] = 0.0;
   out_6379878568986691961[256] = 0.0;
   out_6379878568986691961[257] = 0.0;
   out_6379878568986691961[258] = 0.0;
   out_6379878568986691961[259] = 0.0;
   out_6379878568986691961[260] = 0.0;
   out_6379878568986691961[261] = 0.0;
   out_6379878568986691961[262] = 0.0;
   out_6379878568986691961[263] = 0.0;
   out_6379878568986691961[264] = 0.0;
   out_6379878568986691961[265] = 0.0;
   out_6379878568986691961[266] = 1.0;
   out_6379878568986691961[267] = 0.0;
   out_6379878568986691961[268] = 0.0;
   out_6379878568986691961[269] = 0.0;
   out_6379878568986691961[270] = 0.0;
   out_6379878568986691961[271] = 0.0;
   out_6379878568986691961[272] = 0.0;
   out_6379878568986691961[273] = 0.0;
   out_6379878568986691961[274] = 0.0;
   out_6379878568986691961[275] = 0.0;
   out_6379878568986691961[276] = 0.0;
   out_6379878568986691961[277] = 0.0;
   out_6379878568986691961[278] = 0.0;
   out_6379878568986691961[279] = 0.0;
   out_6379878568986691961[280] = 0.0;
   out_6379878568986691961[281] = 0.0;
   out_6379878568986691961[282] = 0.0;
   out_6379878568986691961[283] = 0.0;
   out_6379878568986691961[284] = 0.0;
   out_6379878568986691961[285] = 1.0;
   out_6379878568986691961[286] = 0.0;
   out_6379878568986691961[287] = 0.0;
   out_6379878568986691961[288] = 0.0;
   out_6379878568986691961[289] = 0.0;
   out_6379878568986691961[290] = 0.0;
   out_6379878568986691961[291] = 0.0;
   out_6379878568986691961[292] = 0.0;
   out_6379878568986691961[293] = 0.0;
   out_6379878568986691961[294] = 0.0;
   out_6379878568986691961[295] = 0.0;
   out_6379878568986691961[296] = 0.0;
   out_6379878568986691961[297] = 0.0;
   out_6379878568986691961[298] = 0.0;
   out_6379878568986691961[299] = 0.0;
   out_6379878568986691961[300] = 0.0;
   out_6379878568986691961[301] = 0.0;
   out_6379878568986691961[302] = 0.0;
   out_6379878568986691961[303] = 0.0;
   out_6379878568986691961[304] = 1.0;
   out_6379878568986691961[305] = 0.0;
   out_6379878568986691961[306] = 0.0;
   out_6379878568986691961[307] = 0.0;
   out_6379878568986691961[308] = 0.0;
   out_6379878568986691961[309] = 0.0;
   out_6379878568986691961[310] = 0.0;
   out_6379878568986691961[311] = 0.0;
   out_6379878568986691961[312] = 0.0;
   out_6379878568986691961[313] = 0.0;
   out_6379878568986691961[314] = 0.0;
   out_6379878568986691961[315] = 0.0;
   out_6379878568986691961[316] = 0.0;
   out_6379878568986691961[317] = 0.0;
   out_6379878568986691961[318] = 0.0;
   out_6379878568986691961[319] = 0.0;
   out_6379878568986691961[320] = 0.0;
   out_6379878568986691961[321] = 0.0;
   out_6379878568986691961[322] = 0.0;
   out_6379878568986691961[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_4653236079524416200) {
   out_4653236079524416200[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_4653236079524416200[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_4653236079524416200[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_4653236079524416200[3] = dt*state[12] + state[3];
   out_4653236079524416200[4] = dt*state[13] + state[4];
   out_4653236079524416200[5] = dt*state[14] + state[5];
   out_4653236079524416200[6] = state[6];
   out_4653236079524416200[7] = state[7];
   out_4653236079524416200[8] = state[8];
   out_4653236079524416200[9] = state[9];
   out_4653236079524416200[10] = state[10];
   out_4653236079524416200[11] = state[11];
   out_4653236079524416200[12] = state[12];
   out_4653236079524416200[13] = state[13];
   out_4653236079524416200[14] = state[14];
   out_4653236079524416200[15] = state[15];
   out_4653236079524416200[16] = state[16];
   out_4653236079524416200[17] = state[17];
}
void F_fun(double *state, double dt, double *out_4679187539924506332) {
   out_4679187539924506332[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4679187539924506332[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4679187539924506332[2] = 0;
   out_4679187539924506332[3] = 0;
   out_4679187539924506332[4] = 0;
   out_4679187539924506332[5] = 0;
   out_4679187539924506332[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4679187539924506332[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4679187539924506332[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4679187539924506332[9] = 0;
   out_4679187539924506332[10] = 0;
   out_4679187539924506332[11] = 0;
   out_4679187539924506332[12] = 0;
   out_4679187539924506332[13] = 0;
   out_4679187539924506332[14] = 0;
   out_4679187539924506332[15] = 0;
   out_4679187539924506332[16] = 0;
   out_4679187539924506332[17] = 0;
   out_4679187539924506332[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4679187539924506332[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4679187539924506332[20] = 0;
   out_4679187539924506332[21] = 0;
   out_4679187539924506332[22] = 0;
   out_4679187539924506332[23] = 0;
   out_4679187539924506332[24] = 0;
   out_4679187539924506332[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4679187539924506332[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4679187539924506332[27] = 0;
   out_4679187539924506332[28] = 0;
   out_4679187539924506332[29] = 0;
   out_4679187539924506332[30] = 0;
   out_4679187539924506332[31] = 0;
   out_4679187539924506332[32] = 0;
   out_4679187539924506332[33] = 0;
   out_4679187539924506332[34] = 0;
   out_4679187539924506332[35] = 0;
   out_4679187539924506332[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4679187539924506332[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4679187539924506332[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4679187539924506332[39] = 0;
   out_4679187539924506332[40] = 0;
   out_4679187539924506332[41] = 0;
   out_4679187539924506332[42] = 0;
   out_4679187539924506332[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4679187539924506332[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4679187539924506332[45] = 0;
   out_4679187539924506332[46] = 0;
   out_4679187539924506332[47] = 0;
   out_4679187539924506332[48] = 0;
   out_4679187539924506332[49] = 0;
   out_4679187539924506332[50] = 0;
   out_4679187539924506332[51] = 0;
   out_4679187539924506332[52] = 0;
   out_4679187539924506332[53] = 0;
   out_4679187539924506332[54] = 0;
   out_4679187539924506332[55] = 0;
   out_4679187539924506332[56] = 0;
   out_4679187539924506332[57] = 1;
   out_4679187539924506332[58] = 0;
   out_4679187539924506332[59] = 0;
   out_4679187539924506332[60] = 0;
   out_4679187539924506332[61] = 0;
   out_4679187539924506332[62] = 0;
   out_4679187539924506332[63] = 0;
   out_4679187539924506332[64] = 0;
   out_4679187539924506332[65] = 0;
   out_4679187539924506332[66] = dt;
   out_4679187539924506332[67] = 0;
   out_4679187539924506332[68] = 0;
   out_4679187539924506332[69] = 0;
   out_4679187539924506332[70] = 0;
   out_4679187539924506332[71] = 0;
   out_4679187539924506332[72] = 0;
   out_4679187539924506332[73] = 0;
   out_4679187539924506332[74] = 0;
   out_4679187539924506332[75] = 0;
   out_4679187539924506332[76] = 1;
   out_4679187539924506332[77] = 0;
   out_4679187539924506332[78] = 0;
   out_4679187539924506332[79] = 0;
   out_4679187539924506332[80] = 0;
   out_4679187539924506332[81] = 0;
   out_4679187539924506332[82] = 0;
   out_4679187539924506332[83] = 0;
   out_4679187539924506332[84] = 0;
   out_4679187539924506332[85] = dt;
   out_4679187539924506332[86] = 0;
   out_4679187539924506332[87] = 0;
   out_4679187539924506332[88] = 0;
   out_4679187539924506332[89] = 0;
   out_4679187539924506332[90] = 0;
   out_4679187539924506332[91] = 0;
   out_4679187539924506332[92] = 0;
   out_4679187539924506332[93] = 0;
   out_4679187539924506332[94] = 0;
   out_4679187539924506332[95] = 1;
   out_4679187539924506332[96] = 0;
   out_4679187539924506332[97] = 0;
   out_4679187539924506332[98] = 0;
   out_4679187539924506332[99] = 0;
   out_4679187539924506332[100] = 0;
   out_4679187539924506332[101] = 0;
   out_4679187539924506332[102] = 0;
   out_4679187539924506332[103] = 0;
   out_4679187539924506332[104] = dt;
   out_4679187539924506332[105] = 0;
   out_4679187539924506332[106] = 0;
   out_4679187539924506332[107] = 0;
   out_4679187539924506332[108] = 0;
   out_4679187539924506332[109] = 0;
   out_4679187539924506332[110] = 0;
   out_4679187539924506332[111] = 0;
   out_4679187539924506332[112] = 0;
   out_4679187539924506332[113] = 0;
   out_4679187539924506332[114] = 1;
   out_4679187539924506332[115] = 0;
   out_4679187539924506332[116] = 0;
   out_4679187539924506332[117] = 0;
   out_4679187539924506332[118] = 0;
   out_4679187539924506332[119] = 0;
   out_4679187539924506332[120] = 0;
   out_4679187539924506332[121] = 0;
   out_4679187539924506332[122] = 0;
   out_4679187539924506332[123] = 0;
   out_4679187539924506332[124] = 0;
   out_4679187539924506332[125] = 0;
   out_4679187539924506332[126] = 0;
   out_4679187539924506332[127] = 0;
   out_4679187539924506332[128] = 0;
   out_4679187539924506332[129] = 0;
   out_4679187539924506332[130] = 0;
   out_4679187539924506332[131] = 0;
   out_4679187539924506332[132] = 0;
   out_4679187539924506332[133] = 1;
   out_4679187539924506332[134] = 0;
   out_4679187539924506332[135] = 0;
   out_4679187539924506332[136] = 0;
   out_4679187539924506332[137] = 0;
   out_4679187539924506332[138] = 0;
   out_4679187539924506332[139] = 0;
   out_4679187539924506332[140] = 0;
   out_4679187539924506332[141] = 0;
   out_4679187539924506332[142] = 0;
   out_4679187539924506332[143] = 0;
   out_4679187539924506332[144] = 0;
   out_4679187539924506332[145] = 0;
   out_4679187539924506332[146] = 0;
   out_4679187539924506332[147] = 0;
   out_4679187539924506332[148] = 0;
   out_4679187539924506332[149] = 0;
   out_4679187539924506332[150] = 0;
   out_4679187539924506332[151] = 0;
   out_4679187539924506332[152] = 1;
   out_4679187539924506332[153] = 0;
   out_4679187539924506332[154] = 0;
   out_4679187539924506332[155] = 0;
   out_4679187539924506332[156] = 0;
   out_4679187539924506332[157] = 0;
   out_4679187539924506332[158] = 0;
   out_4679187539924506332[159] = 0;
   out_4679187539924506332[160] = 0;
   out_4679187539924506332[161] = 0;
   out_4679187539924506332[162] = 0;
   out_4679187539924506332[163] = 0;
   out_4679187539924506332[164] = 0;
   out_4679187539924506332[165] = 0;
   out_4679187539924506332[166] = 0;
   out_4679187539924506332[167] = 0;
   out_4679187539924506332[168] = 0;
   out_4679187539924506332[169] = 0;
   out_4679187539924506332[170] = 0;
   out_4679187539924506332[171] = 1;
   out_4679187539924506332[172] = 0;
   out_4679187539924506332[173] = 0;
   out_4679187539924506332[174] = 0;
   out_4679187539924506332[175] = 0;
   out_4679187539924506332[176] = 0;
   out_4679187539924506332[177] = 0;
   out_4679187539924506332[178] = 0;
   out_4679187539924506332[179] = 0;
   out_4679187539924506332[180] = 0;
   out_4679187539924506332[181] = 0;
   out_4679187539924506332[182] = 0;
   out_4679187539924506332[183] = 0;
   out_4679187539924506332[184] = 0;
   out_4679187539924506332[185] = 0;
   out_4679187539924506332[186] = 0;
   out_4679187539924506332[187] = 0;
   out_4679187539924506332[188] = 0;
   out_4679187539924506332[189] = 0;
   out_4679187539924506332[190] = 1;
   out_4679187539924506332[191] = 0;
   out_4679187539924506332[192] = 0;
   out_4679187539924506332[193] = 0;
   out_4679187539924506332[194] = 0;
   out_4679187539924506332[195] = 0;
   out_4679187539924506332[196] = 0;
   out_4679187539924506332[197] = 0;
   out_4679187539924506332[198] = 0;
   out_4679187539924506332[199] = 0;
   out_4679187539924506332[200] = 0;
   out_4679187539924506332[201] = 0;
   out_4679187539924506332[202] = 0;
   out_4679187539924506332[203] = 0;
   out_4679187539924506332[204] = 0;
   out_4679187539924506332[205] = 0;
   out_4679187539924506332[206] = 0;
   out_4679187539924506332[207] = 0;
   out_4679187539924506332[208] = 0;
   out_4679187539924506332[209] = 1;
   out_4679187539924506332[210] = 0;
   out_4679187539924506332[211] = 0;
   out_4679187539924506332[212] = 0;
   out_4679187539924506332[213] = 0;
   out_4679187539924506332[214] = 0;
   out_4679187539924506332[215] = 0;
   out_4679187539924506332[216] = 0;
   out_4679187539924506332[217] = 0;
   out_4679187539924506332[218] = 0;
   out_4679187539924506332[219] = 0;
   out_4679187539924506332[220] = 0;
   out_4679187539924506332[221] = 0;
   out_4679187539924506332[222] = 0;
   out_4679187539924506332[223] = 0;
   out_4679187539924506332[224] = 0;
   out_4679187539924506332[225] = 0;
   out_4679187539924506332[226] = 0;
   out_4679187539924506332[227] = 0;
   out_4679187539924506332[228] = 1;
   out_4679187539924506332[229] = 0;
   out_4679187539924506332[230] = 0;
   out_4679187539924506332[231] = 0;
   out_4679187539924506332[232] = 0;
   out_4679187539924506332[233] = 0;
   out_4679187539924506332[234] = 0;
   out_4679187539924506332[235] = 0;
   out_4679187539924506332[236] = 0;
   out_4679187539924506332[237] = 0;
   out_4679187539924506332[238] = 0;
   out_4679187539924506332[239] = 0;
   out_4679187539924506332[240] = 0;
   out_4679187539924506332[241] = 0;
   out_4679187539924506332[242] = 0;
   out_4679187539924506332[243] = 0;
   out_4679187539924506332[244] = 0;
   out_4679187539924506332[245] = 0;
   out_4679187539924506332[246] = 0;
   out_4679187539924506332[247] = 1;
   out_4679187539924506332[248] = 0;
   out_4679187539924506332[249] = 0;
   out_4679187539924506332[250] = 0;
   out_4679187539924506332[251] = 0;
   out_4679187539924506332[252] = 0;
   out_4679187539924506332[253] = 0;
   out_4679187539924506332[254] = 0;
   out_4679187539924506332[255] = 0;
   out_4679187539924506332[256] = 0;
   out_4679187539924506332[257] = 0;
   out_4679187539924506332[258] = 0;
   out_4679187539924506332[259] = 0;
   out_4679187539924506332[260] = 0;
   out_4679187539924506332[261] = 0;
   out_4679187539924506332[262] = 0;
   out_4679187539924506332[263] = 0;
   out_4679187539924506332[264] = 0;
   out_4679187539924506332[265] = 0;
   out_4679187539924506332[266] = 1;
   out_4679187539924506332[267] = 0;
   out_4679187539924506332[268] = 0;
   out_4679187539924506332[269] = 0;
   out_4679187539924506332[270] = 0;
   out_4679187539924506332[271] = 0;
   out_4679187539924506332[272] = 0;
   out_4679187539924506332[273] = 0;
   out_4679187539924506332[274] = 0;
   out_4679187539924506332[275] = 0;
   out_4679187539924506332[276] = 0;
   out_4679187539924506332[277] = 0;
   out_4679187539924506332[278] = 0;
   out_4679187539924506332[279] = 0;
   out_4679187539924506332[280] = 0;
   out_4679187539924506332[281] = 0;
   out_4679187539924506332[282] = 0;
   out_4679187539924506332[283] = 0;
   out_4679187539924506332[284] = 0;
   out_4679187539924506332[285] = 1;
   out_4679187539924506332[286] = 0;
   out_4679187539924506332[287] = 0;
   out_4679187539924506332[288] = 0;
   out_4679187539924506332[289] = 0;
   out_4679187539924506332[290] = 0;
   out_4679187539924506332[291] = 0;
   out_4679187539924506332[292] = 0;
   out_4679187539924506332[293] = 0;
   out_4679187539924506332[294] = 0;
   out_4679187539924506332[295] = 0;
   out_4679187539924506332[296] = 0;
   out_4679187539924506332[297] = 0;
   out_4679187539924506332[298] = 0;
   out_4679187539924506332[299] = 0;
   out_4679187539924506332[300] = 0;
   out_4679187539924506332[301] = 0;
   out_4679187539924506332[302] = 0;
   out_4679187539924506332[303] = 0;
   out_4679187539924506332[304] = 1;
   out_4679187539924506332[305] = 0;
   out_4679187539924506332[306] = 0;
   out_4679187539924506332[307] = 0;
   out_4679187539924506332[308] = 0;
   out_4679187539924506332[309] = 0;
   out_4679187539924506332[310] = 0;
   out_4679187539924506332[311] = 0;
   out_4679187539924506332[312] = 0;
   out_4679187539924506332[313] = 0;
   out_4679187539924506332[314] = 0;
   out_4679187539924506332[315] = 0;
   out_4679187539924506332[316] = 0;
   out_4679187539924506332[317] = 0;
   out_4679187539924506332[318] = 0;
   out_4679187539924506332[319] = 0;
   out_4679187539924506332[320] = 0;
   out_4679187539924506332[321] = 0;
   out_4679187539924506332[322] = 0;
   out_4679187539924506332[323] = 1;
}
void h_4(double *state, double *unused, double *out_6302854792028730619) {
   out_6302854792028730619[0] = state[6] + state[9];
   out_6302854792028730619[1] = state[7] + state[10];
   out_6302854792028730619[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_7577826050869590065) {
   out_7577826050869590065[0] = 0;
   out_7577826050869590065[1] = 0;
   out_7577826050869590065[2] = 0;
   out_7577826050869590065[3] = 0;
   out_7577826050869590065[4] = 0;
   out_7577826050869590065[5] = 0;
   out_7577826050869590065[6] = 1;
   out_7577826050869590065[7] = 0;
   out_7577826050869590065[8] = 0;
   out_7577826050869590065[9] = 1;
   out_7577826050869590065[10] = 0;
   out_7577826050869590065[11] = 0;
   out_7577826050869590065[12] = 0;
   out_7577826050869590065[13] = 0;
   out_7577826050869590065[14] = 0;
   out_7577826050869590065[15] = 0;
   out_7577826050869590065[16] = 0;
   out_7577826050869590065[17] = 0;
   out_7577826050869590065[18] = 0;
   out_7577826050869590065[19] = 0;
   out_7577826050869590065[20] = 0;
   out_7577826050869590065[21] = 0;
   out_7577826050869590065[22] = 0;
   out_7577826050869590065[23] = 0;
   out_7577826050869590065[24] = 0;
   out_7577826050869590065[25] = 1;
   out_7577826050869590065[26] = 0;
   out_7577826050869590065[27] = 0;
   out_7577826050869590065[28] = 1;
   out_7577826050869590065[29] = 0;
   out_7577826050869590065[30] = 0;
   out_7577826050869590065[31] = 0;
   out_7577826050869590065[32] = 0;
   out_7577826050869590065[33] = 0;
   out_7577826050869590065[34] = 0;
   out_7577826050869590065[35] = 0;
   out_7577826050869590065[36] = 0;
   out_7577826050869590065[37] = 0;
   out_7577826050869590065[38] = 0;
   out_7577826050869590065[39] = 0;
   out_7577826050869590065[40] = 0;
   out_7577826050869590065[41] = 0;
   out_7577826050869590065[42] = 0;
   out_7577826050869590065[43] = 0;
   out_7577826050869590065[44] = 1;
   out_7577826050869590065[45] = 0;
   out_7577826050869590065[46] = 0;
   out_7577826050869590065[47] = 1;
   out_7577826050869590065[48] = 0;
   out_7577826050869590065[49] = 0;
   out_7577826050869590065[50] = 0;
   out_7577826050869590065[51] = 0;
   out_7577826050869590065[52] = 0;
   out_7577826050869590065[53] = 0;
}
void h_10(double *state, double *unused, double *out_3859245835407653307) {
   out_3859245835407653307[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_3859245835407653307[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_3859245835407653307[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_3562441126355049097) {
   out_3562441126355049097[0] = 0;
   out_3562441126355049097[1] = 9.8100000000000005*cos(state[1]);
   out_3562441126355049097[2] = 0;
   out_3562441126355049097[3] = 0;
   out_3562441126355049097[4] = -state[8];
   out_3562441126355049097[5] = state[7];
   out_3562441126355049097[6] = 0;
   out_3562441126355049097[7] = state[5];
   out_3562441126355049097[8] = -state[4];
   out_3562441126355049097[9] = 0;
   out_3562441126355049097[10] = 0;
   out_3562441126355049097[11] = 0;
   out_3562441126355049097[12] = 1;
   out_3562441126355049097[13] = 0;
   out_3562441126355049097[14] = 0;
   out_3562441126355049097[15] = 1;
   out_3562441126355049097[16] = 0;
   out_3562441126355049097[17] = 0;
   out_3562441126355049097[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_3562441126355049097[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_3562441126355049097[20] = 0;
   out_3562441126355049097[21] = state[8];
   out_3562441126355049097[22] = 0;
   out_3562441126355049097[23] = -state[6];
   out_3562441126355049097[24] = -state[5];
   out_3562441126355049097[25] = 0;
   out_3562441126355049097[26] = state[3];
   out_3562441126355049097[27] = 0;
   out_3562441126355049097[28] = 0;
   out_3562441126355049097[29] = 0;
   out_3562441126355049097[30] = 0;
   out_3562441126355049097[31] = 1;
   out_3562441126355049097[32] = 0;
   out_3562441126355049097[33] = 0;
   out_3562441126355049097[34] = 1;
   out_3562441126355049097[35] = 0;
   out_3562441126355049097[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_3562441126355049097[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_3562441126355049097[38] = 0;
   out_3562441126355049097[39] = -state[7];
   out_3562441126355049097[40] = state[6];
   out_3562441126355049097[41] = 0;
   out_3562441126355049097[42] = state[4];
   out_3562441126355049097[43] = -state[3];
   out_3562441126355049097[44] = 0;
   out_3562441126355049097[45] = 0;
   out_3562441126355049097[46] = 0;
   out_3562441126355049097[47] = 0;
   out_3562441126355049097[48] = 0;
   out_3562441126355049097[49] = 0;
   out_3562441126355049097[50] = 1;
   out_3562441126355049097[51] = 0;
   out_3562441126355049097[52] = 0;
   out_3562441126355049097[53] = 1;
}
void h_13(double *state, double *unused, double *out_1801363886957492976) {
   out_1801363886957492976[0] = state[3];
   out_1801363886957492976[1] = state[4];
   out_1801363886957492976[2] = state[5];
}
void H_13(double *state, double *unused, double *out_7656644197507628750) {
   out_7656644197507628750[0] = 0;
   out_7656644197507628750[1] = 0;
   out_7656644197507628750[2] = 0;
   out_7656644197507628750[3] = 1;
   out_7656644197507628750[4] = 0;
   out_7656644197507628750[5] = 0;
   out_7656644197507628750[6] = 0;
   out_7656644197507628750[7] = 0;
   out_7656644197507628750[8] = 0;
   out_7656644197507628750[9] = 0;
   out_7656644197507628750[10] = 0;
   out_7656644197507628750[11] = 0;
   out_7656644197507628750[12] = 0;
   out_7656644197507628750[13] = 0;
   out_7656644197507628750[14] = 0;
   out_7656644197507628750[15] = 0;
   out_7656644197507628750[16] = 0;
   out_7656644197507628750[17] = 0;
   out_7656644197507628750[18] = 0;
   out_7656644197507628750[19] = 0;
   out_7656644197507628750[20] = 0;
   out_7656644197507628750[21] = 0;
   out_7656644197507628750[22] = 1;
   out_7656644197507628750[23] = 0;
   out_7656644197507628750[24] = 0;
   out_7656644197507628750[25] = 0;
   out_7656644197507628750[26] = 0;
   out_7656644197507628750[27] = 0;
   out_7656644197507628750[28] = 0;
   out_7656644197507628750[29] = 0;
   out_7656644197507628750[30] = 0;
   out_7656644197507628750[31] = 0;
   out_7656644197507628750[32] = 0;
   out_7656644197507628750[33] = 0;
   out_7656644197507628750[34] = 0;
   out_7656644197507628750[35] = 0;
   out_7656644197507628750[36] = 0;
   out_7656644197507628750[37] = 0;
   out_7656644197507628750[38] = 0;
   out_7656644197507628750[39] = 0;
   out_7656644197507628750[40] = 0;
   out_7656644197507628750[41] = 1;
   out_7656644197507628750[42] = 0;
   out_7656644197507628750[43] = 0;
   out_7656644197507628750[44] = 0;
   out_7656644197507628750[45] = 0;
   out_7656644197507628750[46] = 0;
   out_7656644197507628750[47] = 0;
   out_7656644197507628750[48] = 0;
   out_7656644197507628750[49] = 0;
   out_7656644197507628750[50] = 0;
   out_7656644197507628750[51] = 0;
   out_7656644197507628750[52] = 0;
   out_7656644197507628750[53] = 0;
}
void h_14(double *state, double *unused, double *out_2751889217425676836) {
   out_2751889217425676836[0] = state[6];
   out_2751889217425676836[1] = state[7];
   out_2751889217425676836[2] = state[8];
}
void H_14(double *state, double *unused, double *out_6905677166500477022) {
   out_6905677166500477022[0] = 0;
   out_6905677166500477022[1] = 0;
   out_6905677166500477022[2] = 0;
   out_6905677166500477022[3] = 0;
   out_6905677166500477022[4] = 0;
   out_6905677166500477022[5] = 0;
   out_6905677166500477022[6] = 1;
   out_6905677166500477022[7] = 0;
   out_6905677166500477022[8] = 0;
   out_6905677166500477022[9] = 0;
   out_6905677166500477022[10] = 0;
   out_6905677166500477022[11] = 0;
   out_6905677166500477022[12] = 0;
   out_6905677166500477022[13] = 0;
   out_6905677166500477022[14] = 0;
   out_6905677166500477022[15] = 0;
   out_6905677166500477022[16] = 0;
   out_6905677166500477022[17] = 0;
   out_6905677166500477022[18] = 0;
   out_6905677166500477022[19] = 0;
   out_6905677166500477022[20] = 0;
   out_6905677166500477022[21] = 0;
   out_6905677166500477022[22] = 0;
   out_6905677166500477022[23] = 0;
   out_6905677166500477022[24] = 0;
   out_6905677166500477022[25] = 1;
   out_6905677166500477022[26] = 0;
   out_6905677166500477022[27] = 0;
   out_6905677166500477022[28] = 0;
   out_6905677166500477022[29] = 0;
   out_6905677166500477022[30] = 0;
   out_6905677166500477022[31] = 0;
   out_6905677166500477022[32] = 0;
   out_6905677166500477022[33] = 0;
   out_6905677166500477022[34] = 0;
   out_6905677166500477022[35] = 0;
   out_6905677166500477022[36] = 0;
   out_6905677166500477022[37] = 0;
   out_6905677166500477022[38] = 0;
   out_6905677166500477022[39] = 0;
   out_6905677166500477022[40] = 0;
   out_6905677166500477022[41] = 0;
   out_6905677166500477022[42] = 0;
   out_6905677166500477022[43] = 0;
   out_6905677166500477022[44] = 1;
   out_6905677166500477022[45] = 0;
   out_6905677166500477022[46] = 0;
   out_6905677166500477022[47] = 0;
   out_6905677166500477022[48] = 0;
   out_6905677166500477022[49] = 0;
   out_6905677166500477022[50] = 0;
   out_6905677166500477022[51] = 0;
   out_6905677166500477022[52] = 0;
   out_6905677166500477022[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_6705013030222066122) {
  err_fun(nom_x, delta_x, out_6705013030222066122);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_4957628118064432280) {
  inv_err_fun(nom_x, true_x, out_4957628118064432280);
}
void pose_H_mod_fun(double *state, double *out_6379878568986691961) {
  H_mod_fun(state, out_6379878568986691961);
}
void pose_f_fun(double *state, double dt, double *out_4653236079524416200) {
  f_fun(state,  dt, out_4653236079524416200);
}
void pose_F_fun(double *state, double dt, double *out_4679187539924506332) {
  F_fun(state,  dt, out_4679187539924506332);
}
void pose_h_4(double *state, double *unused, double *out_6302854792028730619) {
  h_4(state, unused, out_6302854792028730619);
}
void pose_H_4(double *state, double *unused, double *out_7577826050869590065) {
  H_4(state, unused, out_7577826050869590065);
}
void pose_h_10(double *state, double *unused, double *out_3859245835407653307) {
  h_10(state, unused, out_3859245835407653307);
}
void pose_H_10(double *state, double *unused, double *out_3562441126355049097) {
  H_10(state, unused, out_3562441126355049097);
}
void pose_h_13(double *state, double *unused, double *out_1801363886957492976) {
  h_13(state, unused, out_1801363886957492976);
}
void pose_H_13(double *state, double *unused, double *out_7656644197507628750) {
  H_13(state, unused, out_7656644197507628750);
}
void pose_h_14(double *state, double *unused, double *out_2751889217425676836) {
  h_14(state, unused, out_2751889217425676836);
}
void pose_H_14(double *state, double *unused, double *out_6905677166500477022) {
  H_14(state, unused, out_6905677166500477022);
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
