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
void err_fun(double *nom_x, double *delta_x, double *out_1047835083163524999) {
   out_1047835083163524999[0] = delta_x[0] + nom_x[0];
   out_1047835083163524999[1] = delta_x[1] + nom_x[1];
   out_1047835083163524999[2] = delta_x[2] + nom_x[2];
   out_1047835083163524999[3] = delta_x[3] + nom_x[3];
   out_1047835083163524999[4] = delta_x[4] + nom_x[4];
   out_1047835083163524999[5] = delta_x[5] + nom_x[5];
   out_1047835083163524999[6] = delta_x[6] + nom_x[6];
   out_1047835083163524999[7] = delta_x[7] + nom_x[7];
   out_1047835083163524999[8] = delta_x[8] + nom_x[8];
   out_1047835083163524999[9] = delta_x[9] + nom_x[9];
   out_1047835083163524999[10] = delta_x[10] + nom_x[10];
   out_1047835083163524999[11] = delta_x[11] + nom_x[11];
   out_1047835083163524999[12] = delta_x[12] + nom_x[12];
   out_1047835083163524999[13] = delta_x[13] + nom_x[13];
   out_1047835083163524999[14] = delta_x[14] + nom_x[14];
   out_1047835083163524999[15] = delta_x[15] + nom_x[15];
   out_1047835083163524999[16] = delta_x[16] + nom_x[16];
   out_1047835083163524999[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_6178636040404027364) {
   out_6178636040404027364[0] = -nom_x[0] + true_x[0];
   out_6178636040404027364[1] = -nom_x[1] + true_x[1];
   out_6178636040404027364[2] = -nom_x[2] + true_x[2];
   out_6178636040404027364[3] = -nom_x[3] + true_x[3];
   out_6178636040404027364[4] = -nom_x[4] + true_x[4];
   out_6178636040404027364[5] = -nom_x[5] + true_x[5];
   out_6178636040404027364[6] = -nom_x[6] + true_x[6];
   out_6178636040404027364[7] = -nom_x[7] + true_x[7];
   out_6178636040404027364[8] = -nom_x[8] + true_x[8];
   out_6178636040404027364[9] = -nom_x[9] + true_x[9];
   out_6178636040404027364[10] = -nom_x[10] + true_x[10];
   out_6178636040404027364[11] = -nom_x[11] + true_x[11];
   out_6178636040404027364[12] = -nom_x[12] + true_x[12];
   out_6178636040404027364[13] = -nom_x[13] + true_x[13];
   out_6178636040404027364[14] = -nom_x[14] + true_x[14];
   out_6178636040404027364[15] = -nom_x[15] + true_x[15];
   out_6178636040404027364[16] = -nom_x[16] + true_x[16];
   out_6178636040404027364[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_8112518122659687687) {
   out_8112518122659687687[0] = 1.0;
   out_8112518122659687687[1] = 0.0;
   out_8112518122659687687[2] = 0.0;
   out_8112518122659687687[3] = 0.0;
   out_8112518122659687687[4] = 0.0;
   out_8112518122659687687[5] = 0.0;
   out_8112518122659687687[6] = 0.0;
   out_8112518122659687687[7] = 0.0;
   out_8112518122659687687[8] = 0.0;
   out_8112518122659687687[9] = 0.0;
   out_8112518122659687687[10] = 0.0;
   out_8112518122659687687[11] = 0.0;
   out_8112518122659687687[12] = 0.0;
   out_8112518122659687687[13] = 0.0;
   out_8112518122659687687[14] = 0.0;
   out_8112518122659687687[15] = 0.0;
   out_8112518122659687687[16] = 0.0;
   out_8112518122659687687[17] = 0.0;
   out_8112518122659687687[18] = 0.0;
   out_8112518122659687687[19] = 1.0;
   out_8112518122659687687[20] = 0.0;
   out_8112518122659687687[21] = 0.0;
   out_8112518122659687687[22] = 0.0;
   out_8112518122659687687[23] = 0.0;
   out_8112518122659687687[24] = 0.0;
   out_8112518122659687687[25] = 0.0;
   out_8112518122659687687[26] = 0.0;
   out_8112518122659687687[27] = 0.0;
   out_8112518122659687687[28] = 0.0;
   out_8112518122659687687[29] = 0.0;
   out_8112518122659687687[30] = 0.0;
   out_8112518122659687687[31] = 0.0;
   out_8112518122659687687[32] = 0.0;
   out_8112518122659687687[33] = 0.0;
   out_8112518122659687687[34] = 0.0;
   out_8112518122659687687[35] = 0.0;
   out_8112518122659687687[36] = 0.0;
   out_8112518122659687687[37] = 0.0;
   out_8112518122659687687[38] = 1.0;
   out_8112518122659687687[39] = 0.0;
   out_8112518122659687687[40] = 0.0;
   out_8112518122659687687[41] = 0.0;
   out_8112518122659687687[42] = 0.0;
   out_8112518122659687687[43] = 0.0;
   out_8112518122659687687[44] = 0.0;
   out_8112518122659687687[45] = 0.0;
   out_8112518122659687687[46] = 0.0;
   out_8112518122659687687[47] = 0.0;
   out_8112518122659687687[48] = 0.0;
   out_8112518122659687687[49] = 0.0;
   out_8112518122659687687[50] = 0.0;
   out_8112518122659687687[51] = 0.0;
   out_8112518122659687687[52] = 0.0;
   out_8112518122659687687[53] = 0.0;
   out_8112518122659687687[54] = 0.0;
   out_8112518122659687687[55] = 0.0;
   out_8112518122659687687[56] = 0.0;
   out_8112518122659687687[57] = 1.0;
   out_8112518122659687687[58] = 0.0;
   out_8112518122659687687[59] = 0.0;
   out_8112518122659687687[60] = 0.0;
   out_8112518122659687687[61] = 0.0;
   out_8112518122659687687[62] = 0.0;
   out_8112518122659687687[63] = 0.0;
   out_8112518122659687687[64] = 0.0;
   out_8112518122659687687[65] = 0.0;
   out_8112518122659687687[66] = 0.0;
   out_8112518122659687687[67] = 0.0;
   out_8112518122659687687[68] = 0.0;
   out_8112518122659687687[69] = 0.0;
   out_8112518122659687687[70] = 0.0;
   out_8112518122659687687[71] = 0.0;
   out_8112518122659687687[72] = 0.0;
   out_8112518122659687687[73] = 0.0;
   out_8112518122659687687[74] = 0.0;
   out_8112518122659687687[75] = 0.0;
   out_8112518122659687687[76] = 1.0;
   out_8112518122659687687[77] = 0.0;
   out_8112518122659687687[78] = 0.0;
   out_8112518122659687687[79] = 0.0;
   out_8112518122659687687[80] = 0.0;
   out_8112518122659687687[81] = 0.0;
   out_8112518122659687687[82] = 0.0;
   out_8112518122659687687[83] = 0.0;
   out_8112518122659687687[84] = 0.0;
   out_8112518122659687687[85] = 0.0;
   out_8112518122659687687[86] = 0.0;
   out_8112518122659687687[87] = 0.0;
   out_8112518122659687687[88] = 0.0;
   out_8112518122659687687[89] = 0.0;
   out_8112518122659687687[90] = 0.0;
   out_8112518122659687687[91] = 0.0;
   out_8112518122659687687[92] = 0.0;
   out_8112518122659687687[93] = 0.0;
   out_8112518122659687687[94] = 0.0;
   out_8112518122659687687[95] = 1.0;
   out_8112518122659687687[96] = 0.0;
   out_8112518122659687687[97] = 0.0;
   out_8112518122659687687[98] = 0.0;
   out_8112518122659687687[99] = 0.0;
   out_8112518122659687687[100] = 0.0;
   out_8112518122659687687[101] = 0.0;
   out_8112518122659687687[102] = 0.0;
   out_8112518122659687687[103] = 0.0;
   out_8112518122659687687[104] = 0.0;
   out_8112518122659687687[105] = 0.0;
   out_8112518122659687687[106] = 0.0;
   out_8112518122659687687[107] = 0.0;
   out_8112518122659687687[108] = 0.0;
   out_8112518122659687687[109] = 0.0;
   out_8112518122659687687[110] = 0.0;
   out_8112518122659687687[111] = 0.0;
   out_8112518122659687687[112] = 0.0;
   out_8112518122659687687[113] = 0.0;
   out_8112518122659687687[114] = 1.0;
   out_8112518122659687687[115] = 0.0;
   out_8112518122659687687[116] = 0.0;
   out_8112518122659687687[117] = 0.0;
   out_8112518122659687687[118] = 0.0;
   out_8112518122659687687[119] = 0.0;
   out_8112518122659687687[120] = 0.0;
   out_8112518122659687687[121] = 0.0;
   out_8112518122659687687[122] = 0.0;
   out_8112518122659687687[123] = 0.0;
   out_8112518122659687687[124] = 0.0;
   out_8112518122659687687[125] = 0.0;
   out_8112518122659687687[126] = 0.0;
   out_8112518122659687687[127] = 0.0;
   out_8112518122659687687[128] = 0.0;
   out_8112518122659687687[129] = 0.0;
   out_8112518122659687687[130] = 0.0;
   out_8112518122659687687[131] = 0.0;
   out_8112518122659687687[132] = 0.0;
   out_8112518122659687687[133] = 1.0;
   out_8112518122659687687[134] = 0.0;
   out_8112518122659687687[135] = 0.0;
   out_8112518122659687687[136] = 0.0;
   out_8112518122659687687[137] = 0.0;
   out_8112518122659687687[138] = 0.0;
   out_8112518122659687687[139] = 0.0;
   out_8112518122659687687[140] = 0.0;
   out_8112518122659687687[141] = 0.0;
   out_8112518122659687687[142] = 0.0;
   out_8112518122659687687[143] = 0.0;
   out_8112518122659687687[144] = 0.0;
   out_8112518122659687687[145] = 0.0;
   out_8112518122659687687[146] = 0.0;
   out_8112518122659687687[147] = 0.0;
   out_8112518122659687687[148] = 0.0;
   out_8112518122659687687[149] = 0.0;
   out_8112518122659687687[150] = 0.0;
   out_8112518122659687687[151] = 0.0;
   out_8112518122659687687[152] = 1.0;
   out_8112518122659687687[153] = 0.0;
   out_8112518122659687687[154] = 0.0;
   out_8112518122659687687[155] = 0.0;
   out_8112518122659687687[156] = 0.0;
   out_8112518122659687687[157] = 0.0;
   out_8112518122659687687[158] = 0.0;
   out_8112518122659687687[159] = 0.0;
   out_8112518122659687687[160] = 0.0;
   out_8112518122659687687[161] = 0.0;
   out_8112518122659687687[162] = 0.0;
   out_8112518122659687687[163] = 0.0;
   out_8112518122659687687[164] = 0.0;
   out_8112518122659687687[165] = 0.0;
   out_8112518122659687687[166] = 0.0;
   out_8112518122659687687[167] = 0.0;
   out_8112518122659687687[168] = 0.0;
   out_8112518122659687687[169] = 0.0;
   out_8112518122659687687[170] = 0.0;
   out_8112518122659687687[171] = 1.0;
   out_8112518122659687687[172] = 0.0;
   out_8112518122659687687[173] = 0.0;
   out_8112518122659687687[174] = 0.0;
   out_8112518122659687687[175] = 0.0;
   out_8112518122659687687[176] = 0.0;
   out_8112518122659687687[177] = 0.0;
   out_8112518122659687687[178] = 0.0;
   out_8112518122659687687[179] = 0.0;
   out_8112518122659687687[180] = 0.0;
   out_8112518122659687687[181] = 0.0;
   out_8112518122659687687[182] = 0.0;
   out_8112518122659687687[183] = 0.0;
   out_8112518122659687687[184] = 0.0;
   out_8112518122659687687[185] = 0.0;
   out_8112518122659687687[186] = 0.0;
   out_8112518122659687687[187] = 0.0;
   out_8112518122659687687[188] = 0.0;
   out_8112518122659687687[189] = 0.0;
   out_8112518122659687687[190] = 1.0;
   out_8112518122659687687[191] = 0.0;
   out_8112518122659687687[192] = 0.0;
   out_8112518122659687687[193] = 0.0;
   out_8112518122659687687[194] = 0.0;
   out_8112518122659687687[195] = 0.0;
   out_8112518122659687687[196] = 0.0;
   out_8112518122659687687[197] = 0.0;
   out_8112518122659687687[198] = 0.0;
   out_8112518122659687687[199] = 0.0;
   out_8112518122659687687[200] = 0.0;
   out_8112518122659687687[201] = 0.0;
   out_8112518122659687687[202] = 0.0;
   out_8112518122659687687[203] = 0.0;
   out_8112518122659687687[204] = 0.0;
   out_8112518122659687687[205] = 0.0;
   out_8112518122659687687[206] = 0.0;
   out_8112518122659687687[207] = 0.0;
   out_8112518122659687687[208] = 0.0;
   out_8112518122659687687[209] = 1.0;
   out_8112518122659687687[210] = 0.0;
   out_8112518122659687687[211] = 0.0;
   out_8112518122659687687[212] = 0.0;
   out_8112518122659687687[213] = 0.0;
   out_8112518122659687687[214] = 0.0;
   out_8112518122659687687[215] = 0.0;
   out_8112518122659687687[216] = 0.0;
   out_8112518122659687687[217] = 0.0;
   out_8112518122659687687[218] = 0.0;
   out_8112518122659687687[219] = 0.0;
   out_8112518122659687687[220] = 0.0;
   out_8112518122659687687[221] = 0.0;
   out_8112518122659687687[222] = 0.0;
   out_8112518122659687687[223] = 0.0;
   out_8112518122659687687[224] = 0.0;
   out_8112518122659687687[225] = 0.0;
   out_8112518122659687687[226] = 0.0;
   out_8112518122659687687[227] = 0.0;
   out_8112518122659687687[228] = 1.0;
   out_8112518122659687687[229] = 0.0;
   out_8112518122659687687[230] = 0.0;
   out_8112518122659687687[231] = 0.0;
   out_8112518122659687687[232] = 0.0;
   out_8112518122659687687[233] = 0.0;
   out_8112518122659687687[234] = 0.0;
   out_8112518122659687687[235] = 0.0;
   out_8112518122659687687[236] = 0.0;
   out_8112518122659687687[237] = 0.0;
   out_8112518122659687687[238] = 0.0;
   out_8112518122659687687[239] = 0.0;
   out_8112518122659687687[240] = 0.0;
   out_8112518122659687687[241] = 0.0;
   out_8112518122659687687[242] = 0.0;
   out_8112518122659687687[243] = 0.0;
   out_8112518122659687687[244] = 0.0;
   out_8112518122659687687[245] = 0.0;
   out_8112518122659687687[246] = 0.0;
   out_8112518122659687687[247] = 1.0;
   out_8112518122659687687[248] = 0.0;
   out_8112518122659687687[249] = 0.0;
   out_8112518122659687687[250] = 0.0;
   out_8112518122659687687[251] = 0.0;
   out_8112518122659687687[252] = 0.0;
   out_8112518122659687687[253] = 0.0;
   out_8112518122659687687[254] = 0.0;
   out_8112518122659687687[255] = 0.0;
   out_8112518122659687687[256] = 0.0;
   out_8112518122659687687[257] = 0.0;
   out_8112518122659687687[258] = 0.0;
   out_8112518122659687687[259] = 0.0;
   out_8112518122659687687[260] = 0.0;
   out_8112518122659687687[261] = 0.0;
   out_8112518122659687687[262] = 0.0;
   out_8112518122659687687[263] = 0.0;
   out_8112518122659687687[264] = 0.0;
   out_8112518122659687687[265] = 0.0;
   out_8112518122659687687[266] = 1.0;
   out_8112518122659687687[267] = 0.0;
   out_8112518122659687687[268] = 0.0;
   out_8112518122659687687[269] = 0.0;
   out_8112518122659687687[270] = 0.0;
   out_8112518122659687687[271] = 0.0;
   out_8112518122659687687[272] = 0.0;
   out_8112518122659687687[273] = 0.0;
   out_8112518122659687687[274] = 0.0;
   out_8112518122659687687[275] = 0.0;
   out_8112518122659687687[276] = 0.0;
   out_8112518122659687687[277] = 0.0;
   out_8112518122659687687[278] = 0.0;
   out_8112518122659687687[279] = 0.0;
   out_8112518122659687687[280] = 0.0;
   out_8112518122659687687[281] = 0.0;
   out_8112518122659687687[282] = 0.0;
   out_8112518122659687687[283] = 0.0;
   out_8112518122659687687[284] = 0.0;
   out_8112518122659687687[285] = 1.0;
   out_8112518122659687687[286] = 0.0;
   out_8112518122659687687[287] = 0.0;
   out_8112518122659687687[288] = 0.0;
   out_8112518122659687687[289] = 0.0;
   out_8112518122659687687[290] = 0.0;
   out_8112518122659687687[291] = 0.0;
   out_8112518122659687687[292] = 0.0;
   out_8112518122659687687[293] = 0.0;
   out_8112518122659687687[294] = 0.0;
   out_8112518122659687687[295] = 0.0;
   out_8112518122659687687[296] = 0.0;
   out_8112518122659687687[297] = 0.0;
   out_8112518122659687687[298] = 0.0;
   out_8112518122659687687[299] = 0.0;
   out_8112518122659687687[300] = 0.0;
   out_8112518122659687687[301] = 0.0;
   out_8112518122659687687[302] = 0.0;
   out_8112518122659687687[303] = 0.0;
   out_8112518122659687687[304] = 1.0;
   out_8112518122659687687[305] = 0.0;
   out_8112518122659687687[306] = 0.0;
   out_8112518122659687687[307] = 0.0;
   out_8112518122659687687[308] = 0.0;
   out_8112518122659687687[309] = 0.0;
   out_8112518122659687687[310] = 0.0;
   out_8112518122659687687[311] = 0.0;
   out_8112518122659687687[312] = 0.0;
   out_8112518122659687687[313] = 0.0;
   out_8112518122659687687[314] = 0.0;
   out_8112518122659687687[315] = 0.0;
   out_8112518122659687687[316] = 0.0;
   out_8112518122659687687[317] = 0.0;
   out_8112518122659687687[318] = 0.0;
   out_8112518122659687687[319] = 0.0;
   out_8112518122659687687[320] = 0.0;
   out_8112518122659687687[321] = 0.0;
   out_8112518122659687687[322] = 0.0;
   out_8112518122659687687[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_7367964351014181462) {
   out_7367964351014181462[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_7367964351014181462[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_7367964351014181462[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_7367964351014181462[3] = dt*state[12] + state[3];
   out_7367964351014181462[4] = dt*state[13] + state[4];
   out_7367964351014181462[5] = dt*state[14] + state[5];
   out_7367964351014181462[6] = state[6];
   out_7367964351014181462[7] = state[7];
   out_7367964351014181462[8] = state[8];
   out_7367964351014181462[9] = state[9];
   out_7367964351014181462[10] = state[10];
   out_7367964351014181462[11] = state[11];
   out_7367964351014181462[12] = state[12];
   out_7367964351014181462[13] = state[13];
   out_7367964351014181462[14] = state[14];
   out_7367964351014181462[15] = state[15];
   out_7367964351014181462[16] = state[16];
   out_7367964351014181462[17] = state[17];
}
void F_fun(double *state, double dt, double *out_6880794432536001661) {
   out_6880794432536001661[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6880794432536001661[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6880794432536001661[2] = 0;
   out_6880794432536001661[3] = 0;
   out_6880794432536001661[4] = 0;
   out_6880794432536001661[5] = 0;
   out_6880794432536001661[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6880794432536001661[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6880794432536001661[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6880794432536001661[9] = 0;
   out_6880794432536001661[10] = 0;
   out_6880794432536001661[11] = 0;
   out_6880794432536001661[12] = 0;
   out_6880794432536001661[13] = 0;
   out_6880794432536001661[14] = 0;
   out_6880794432536001661[15] = 0;
   out_6880794432536001661[16] = 0;
   out_6880794432536001661[17] = 0;
   out_6880794432536001661[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_6880794432536001661[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_6880794432536001661[20] = 0;
   out_6880794432536001661[21] = 0;
   out_6880794432536001661[22] = 0;
   out_6880794432536001661[23] = 0;
   out_6880794432536001661[24] = 0;
   out_6880794432536001661[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_6880794432536001661[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_6880794432536001661[27] = 0;
   out_6880794432536001661[28] = 0;
   out_6880794432536001661[29] = 0;
   out_6880794432536001661[30] = 0;
   out_6880794432536001661[31] = 0;
   out_6880794432536001661[32] = 0;
   out_6880794432536001661[33] = 0;
   out_6880794432536001661[34] = 0;
   out_6880794432536001661[35] = 0;
   out_6880794432536001661[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6880794432536001661[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6880794432536001661[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6880794432536001661[39] = 0;
   out_6880794432536001661[40] = 0;
   out_6880794432536001661[41] = 0;
   out_6880794432536001661[42] = 0;
   out_6880794432536001661[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6880794432536001661[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6880794432536001661[45] = 0;
   out_6880794432536001661[46] = 0;
   out_6880794432536001661[47] = 0;
   out_6880794432536001661[48] = 0;
   out_6880794432536001661[49] = 0;
   out_6880794432536001661[50] = 0;
   out_6880794432536001661[51] = 0;
   out_6880794432536001661[52] = 0;
   out_6880794432536001661[53] = 0;
   out_6880794432536001661[54] = 0;
   out_6880794432536001661[55] = 0;
   out_6880794432536001661[56] = 0;
   out_6880794432536001661[57] = 1;
   out_6880794432536001661[58] = 0;
   out_6880794432536001661[59] = 0;
   out_6880794432536001661[60] = 0;
   out_6880794432536001661[61] = 0;
   out_6880794432536001661[62] = 0;
   out_6880794432536001661[63] = 0;
   out_6880794432536001661[64] = 0;
   out_6880794432536001661[65] = 0;
   out_6880794432536001661[66] = dt;
   out_6880794432536001661[67] = 0;
   out_6880794432536001661[68] = 0;
   out_6880794432536001661[69] = 0;
   out_6880794432536001661[70] = 0;
   out_6880794432536001661[71] = 0;
   out_6880794432536001661[72] = 0;
   out_6880794432536001661[73] = 0;
   out_6880794432536001661[74] = 0;
   out_6880794432536001661[75] = 0;
   out_6880794432536001661[76] = 1;
   out_6880794432536001661[77] = 0;
   out_6880794432536001661[78] = 0;
   out_6880794432536001661[79] = 0;
   out_6880794432536001661[80] = 0;
   out_6880794432536001661[81] = 0;
   out_6880794432536001661[82] = 0;
   out_6880794432536001661[83] = 0;
   out_6880794432536001661[84] = 0;
   out_6880794432536001661[85] = dt;
   out_6880794432536001661[86] = 0;
   out_6880794432536001661[87] = 0;
   out_6880794432536001661[88] = 0;
   out_6880794432536001661[89] = 0;
   out_6880794432536001661[90] = 0;
   out_6880794432536001661[91] = 0;
   out_6880794432536001661[92] = 0;
   out_6880794432536001661[93] = 0;
   out_6880794432536001661[94] = 0;
   out_6880794432536001661[95] = 1;
   out_6880794432536001661[96] = 0;
   out_6880794432536001661[97] = 0;
   out_6880794432536001661[98] = 0;
   out_6880794432536001661[99] = 0;
   out_6880794432536001661[100] = 0;
   out_6880794432536001661[101] = 0;
   out_6880794432536001661[102] = 0;
   out_6880794432536001661[103] = 0;
   out_6880794432536001661[104] = dt;
   out_6880794432536001661[105] = 0;
   out_6880794432536001661[106] = 0;
   out_6880794432536001661[107] = 0;
   out_6880794432536001661[108] = 0;
   out_6880794432536001661[109] = 0;
   out_6880794432536001661[110] = 0;
   out_6880794432536001661[111] = 0;
   out_6880794432536001661[112] = 0;
   out_6880794432536001661[113] = 0;
   out_6880794432536001661[114] = 1;
   out_6880794432536001661[115] = 0;
   out_6880794432536001661[116] = 0;
   out_6880794432536001661[117] = 0;
   out_6880794432536001661[118] = 0;
   out_6880794432536001661[119] = 0;
   out_6880794432536001661[120] = 0;
   out_6880794432536001661[121] = 0;
   out_6880794432536001661[122] = 0;
   out_6880794432536001661[123] = 0;
   out_6880794432536001661[124] = 0;
   out_6880794432536001661[125] = 0;
   out_6880794432536001661[126] = 0;
   out_6880794432536001661[127] = 0;
   out_6880794432536001661[128] = 0;
   out_6880794432536001661[129] = 0;
   out_6880794432536001661[130] = 0;
   out_6880794432536001661[131] = 0;
   out_6880794432536001661[132] = 0;
   out_6880794432536001661[133] = 1;
   out_6880794432536001661[134] = 0;
   out_6880794432536001661[135] = 0;
   out_6880794432536001661[136] = 0;
   out_6880794432536001661[137] = 0;
   out_6880794432536001661[138] = 0;
   out_6880794432536001661[139] = 0;
   out_6880794432536001661[140] = 0;
   out_6880794432536001661[141] = 0;
   out_6880794432536001661[142] = 0;
   out_6880794432536001661[143] = 0;
   out_6880794432536001661[144] = 0;
   out_6880794432536001661[145] = 0;
   out_6880794432536001661[146] = 0;
   out_6880794432536001661[147] = 0;
   out_6880794432536001661[148] = 0;
   out_6880794432536001661[149] = 0;
   out_6880794432536001661[150] = 0;
   out_6880794432536001661[151] = 0;
   out_6880794432536001661[152] = 1;
   out_6880794432536001661[153] = 0;
   out_6880794432536001661[154] = 0;
   out_6880794432536001661[155] = 0;
   out_6880794432536001661[156] = 0;
   out_6880794432536001661[157] = 0;
   out_6880794432536001661[158] = 0;
   out_6880794432536001661[159] = 0;
   out_6880794432536001661[160] = 0;
   out_6880794432536001661[161] = 0;
   out_6880794432536001661[162] = 0;
   out_6880794432536001661[163] = 0;
   out_6880794432536001661[164] = 0;
   out_6880794432536001661[165] = 0;
   out_6880794432536001661[166] = 0;
   out_6880794432536001661[167] = 0;
   out_6880794432536001661[168] = 0;
   out_6880794432536001661[169] = 0;
   out_6880794432536001661[170] = 0;
   out_6880794432536001661[171] = 1;
   out_6880794432536001661[172] = 0;
   out_6880794432536001661[173] = 0;
   out_6880794432536001661[174] = 0;
   out_6880794432536001661[175] = 0;
   out_6880794432536001661[176] = 0;
   out_6880794432536001661[177] = 0;
   out_6880794432536001661[178] = 0;
   out_6880794432536001661[179] = 0;
   out_6880794432536001661[180] = 0;
   out_6880794432536001661[181] = 0;
   out_6880794432536001661[182] = 0;
   out_6880794432536001661[183] = 0;
   out_6880794432536001661[184] = 0;
   out_6880794432536001661[185] = 0;
   out_6880794432536001661[186] = 0;
   out_6880794432536001661[187] = 0;
   out_6880794432536001661[188] = 0;
   out_6880794432536001661[189] = 0;
   out_6880794432536001661[190] = 1;
   out_6880794432536001661[191] = 0;
   out_6880794432536001661[192] = 0;
   out_6880794432536001661[193] = 0;
   out_6880794432536001661[194] = 0;
   out_6880794432536001661[195] = 0;
   out_6880794432536001661[196] = 0;
   out_6880794432536001661[197] = 0;
   out_6880794432536001661[198] = 0;
   out_6880794432536001661[199] = 0;
   out_6880794432536001661[200] = 0;
   out_6880794432536001661[201] = 0;
   out_6880794432536001661[202] = 0;
   out_6880794432536001661[203] = 0;
   out_6880794432536001661[204] = 0;
   out_6880794432536001661[205] = 0;
   out_6880794432536001661[206] = 0;
   out_6880794432536001661[207] = 0;
   out_6880794432536001661[208] = 0;
   out_6880794432536001661[209] = 1;
   out_6880794432536001661[210] = 0;
   out_6880794432536001661[211] = 0;
   out_6880794432536001661[212] = 0;
   out_6880794432536001661[213] = 0;
   out_6880794432536001661[214] = 0;
   out_6880794432536001661[215] = 0;
   out_6880794432536001661[216] = 0;
   out_6880794432536001661[217] = 0;
   out_6880794432536001661[218] = 0;
   out_6880794432536001661[219] = 0;
   out_6880794432536001661[220] = 0;
   out_6880794432536001661[221] = 0;
   out_6880794432536001661[222] = 0;
   out_6880794432536001661[223] = 0;
   out_6880794432536001661[224] = 0;
   out_6880794432536001661[225] = 0;
   out_6880794432536001661[226] = 0;
   out_6880794432536001661[227] = 0;
   out_6880794432536001661[228] = 1;
   out_6880794432536001661[229] = 0;
   out_6880794432536001661[230] = 0;
   out_6880794432536001661[231] = 0;
   out_6880794432536001661[232] = 0;
   out_6880794432536001661[233] = 0;
   out_6880794432536001661[234] = 0;
   out_6880794432536001661[235] = 0;
   out_6880794432536001661[236] = 0;
   out_6880794432536001661[237] = 0;
   out_6880794432536001661[238] = 0;
   out_6880794432536001661[239] = 0;
   out_6880794432536001661[240] = 0;
   out_6880794432536001661[241] = 0;
   out_6880794432536001661[242] = 0;
   out_6880794432536001661[243] = 0;
   out_6880794432536001661[244] = 0;
   out_6880794432536001661[245] = 0;
   out_6880794432536001661[246] = 0;
   out_6880794432536001661[247] = 1;
   out_6880794432536001661[248] = 0;
   out_6880794432536001661[249] = 0;
   out_6880794432536001661[250] = 0;
   out_6880794432536001661[251] = 0;
   out_6880794432536001661[252] = 0;
   out_6880794432536001661[253] = 0;
   out_6880794432536001661[254] = 0;
   out_6880794432536001661[255] = 0;
   out_6880794432536001661[256] = 0;
   out_6880794432536001661[257] = 0;
   out_6880794432536001661[258] = 0;
   out_6880794432536001661[259] = 0;
   out_6880794432536001661[260] = 0;
   out_6880794432536001661[261] = 0;
   out_6880794432536001661[262] = 0;
   out_6880794432536001661[263] = 0;
   out_6880794432536001661[264] = 0;
   out_6880794432536001661[265] = 0;
   out_6880794432536001661[266] = 1;
   out_6880794432536001661[267] = 0;
   out_6880794432536001661[268] = 0;
   out_6880794432536001661[269] = 0;
   out_6880794432536001661[270] = 0;
   out_6880794432536001661[271] = 0;
   out_6880794432536001661[272] = 0;
   out_6880794432536001661[273] = 0;
   out_6880794432536001661[274] = 0;
   out_6880794432536001661[275] = 0;
   out_6880794432536001661[276] = 0;
   out_6880794432536001661[277] = 0;
   out_6880794432536001661[278] = 0;
   out_6880794432536001661[279] = 0;
   out_6880794432536001661[280] = 0;
   out_6880794432536001661[281] = 0;
   out_6880794432536001661[282] = 0;
   out_6880794432536001661[283] = 0;
   out_6880794432536001661[284] = 0;
   out_6880794432536001661[285] = 1;
   out_6880794432536001661[286] = 0;
   out_6880794432536001661[287] = 0;
   out_6880794432536001661[288] = 0;
   out_6880794432536001661[289] = 0;
   out_6880794432536001661[290] = 0;
   out_6880794432536001661[291] = 0;
   out_6880794432536001661[292] = 0;
   out_6880794432536001661[293] = 0;
   out_6880794432536001661[294] = 0;
   out_6880794432536001661[295] = 0;
   out_6880794432536001661[296] = 0;
   out_6880794432536001661[297] = 0;
   out_6880794432536001661[298] = 0;
   out_6880794432536001661[299] = 0;
   out_6880794432536001661[300] = 0;
   out_6880794432536001661[301] = 0;
   out_6880794432536001661[302] = 0;
   out_6880794432536001661[303] = 0;
   out_6880794432536001661[304] = 1;
   out_6880794432536001661[305] = 0;
   out_6880794432536001661[306] = 0;
   out_6880794432536001661[307] = 0;
   out_6880794432536001661[308] = 0;
   out_6880794432536001661[309] = 0;
   out_6880794432536001661[310] = 0;
   out_6880794432536001661[311] = 0;
   out_6880794432536001661[312] = 0;
   out_6880794432536001661[313] = 0;
   out_6880794432536001661[314] = 0;
   out_6880794432536001661[315] = 0;
   out_6880794432536001661[316] = 0;
   out_6880794432536001661[317] = 0;
   out_6880794432536001661[318] = 0;
   out_6880794432536001661[319] = 0;
   out_6880794432536001661[320] = 0;
   out_6880794432536001661[321] = 0;
   out_6880794432536001661[322] = 0;
   out_6880794432536001661[323] = 1;
}
void h_4(double *state, double *unused, double *out_9036437147975180659) {
   out_9036437147975180659[0] = state[6] + state[9];
   out_9036437147975180659[1] = state[7] + state[10];
   out_9036437147975180659[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_3405703271359143123) {
   out_3405703271359143123[0] = 0;
   out_3405703271359143123[1] = 0;
   out_3405703271359143123[2] = 0;
   out_3405703271359143123[3] = 0;
   out_3405703271359143123[4] = 0;
   out_3405703271359143123[5] = 0;
   out_3405703271359143123[6] = 1;
   out_3405703271359143123[7] = 0;
   out_3405703271359143123[8] = 0;
   out_3405703271359143123[9] = 1;
   out_3405703271359143123[10] = 0;
   out_3405703271359143123[11] = 0;
   out_3405703271359143123[12] = 0;
   out_3405703271359143123[13] = 0;
   out_3405703271359143123[14] = 0;
   out_3405703271359143123[15] = 0;
   out_3405703271359143123[16] = 0;
   out_3405703271359143123[17] = 0;
   out_3405703271359143123[18] = 0;
   out_3405703271359143123[19] = 0;
   out_3405703271359143123[20] = 0;
   out_3405703271359143123[21] = 0;
   out_3405703271359143123[22] = 0;
   out_3405703271359143123[23] = 0;
   out_3405703271359143123[24] = 0;
   out_3405703271359143123[25] = 1;
   out_3405703271359143123[26] = 0;
   out_3405703271359143123[27] = 0;
   out_3405703271359143123[28] = 1;
   out_3405703271359143123[29] = 0;
   out_3405703271359143123[30] = 0;
   out_3405703271359143123[31] = 0;
   out_3405703271359143123[32] = 0;
   out_3405703271359143123[33] = 0;
   out_3405703271359143123[34] = 0;
   out_3405703271359143123[35] = 0;
   out_3405703271359143123[36] = 0;
   out_3405703271359143123[37] = 0;
   out_3405703271359143123[38] = 0;
   out_3405703271359143123[39] = 0;
   out_3405703271359143123[40] = 0;
   out_3405703271359143123[41] = 0;
   out_3405703271359143123[42] = 0;
   out_3405703271359143123[43] = 0;
   out_3405703271359143123[44] = 1;
   out_3405703271359143123[45] = 0;
   out_3405703271359143123[46] = 0;
   out_3405703271359143123[47] = 1;
   out_3405703271359143123[48] = 0;
   out_3405703271359143123[49] = 0;
   out_3405703271359143123[50] = 0;
   out_3405703271359143123[51] = 0;
   out_3405703271359143123[52] = 0;
   out_3405703271359143123[53] = 0;
}
void h_10(double *state, double *unused, double *out_1830971771362818292) {
   out_1830971771362818292[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_1830971771362818292[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_1830971771362818292[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_8579283686614738609) {
   out_8579283686614738609[0] = 0;
   out_8579283686614738609[1] = 9.8100000000000005*cos(state[1]);
   out_8579283686614738609[2] = 0;
   out_8579283686614738609[3] = 0;
   out_8579283686614738609[4] = -state[8];
   out_8579283686614738609[5] = state[7];
   out_8579283686614738609[6] = 0;
   out_8579283686614738609[7] = state[5];
   out_8579283686614738609[8] = -state[4];
   out_8579283686614738609[9] = 0;
   out_8579283686614738609[10] = 0;
   out_8579283686614738609[11] = 0;
   out_8579283686614738609[12] = 1;
   out_8579283686614738609[13] = 0;
   out_8579283686614738609[14] = 0;
   out_8579283686614738609[15] = 1;
   out_8579283686614738609[16] = 0;
   out_8579283686614738609[17] = 0;
   out_8579283686614738609[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_8579283686614738609[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_8579283686614738609[20] = 0;
   out_8579283686614738609[21] = state[8];
   out_8579283686614738609[22] = 0;
   out_8579283686614738609[23] = -state[6];
   out_8579283686614738609[24] = -state[5];
   out_8579283686614738609[25] = 0;
   out_8579283686614738609[26] = state[3];
   out_8579283686614738609[27] = 0;
   out_8579283686614738609[28] = 0;
   out_8579283686614738609[29] = 0;
   out_8579283686614738609[30] = 0;
   out_8579283686614738609[31] = 1;
   out_8579283686614738609[32] = 0;
   out_8579283686614738609[33] = 0;
   out_8579283686614738609[34] = 1;
   out_8579283686614738609[35] = 0;
   out_8579283686614738609[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_8579283686614738609[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_8579283686614738609[38] = 0;
   out_8579283686614738609[39] = -state[7];
   out_8579283686614738609[40] = state[6];
   out_8579283686614738609[41] = 0;
   out_8579283686614738609[42] = state[4];
   out_8579283686614738609[43] = -state[3];
   out_8579283686614738609[44] = 0;
   out_8579283686614738609[45] = 0;
   out_8579283686614738609[46] = 0;
   out_8579283686614738609[47] = 0;
   out_8579283686614738609[48] = 0;
   out_8579283686614738609[49] = 0;
   out_8579283686614738609[50] = 1;
   out_8579283686614738609[51] = 0;
   out_8579283686614738609[52] = 0;
   out_8579283686614738609[53] = 1;
}
void h_13(double *state, double *unused, double *out_2884346219082340034) {
   out_2884346219082340034[0] = state[3];
   out_2884346219082340034[1] = state[4];
   out_2884346219082340034[2] = state[5];
}
void H_13(double *state, double *unused, double *out_7239458734661667147) {
   out_7239458734661667147[0] = 0;
   out_7239458734661667147[1] = 0;
   out_7239458734661667147[2] = 0;
   out_7239458734661667147[3] = 1;
   out_7239458734661667147[4] = 0;
   out_7239458734661667147[5] = 0;
   out_7239458734661667147[6] = 0;
   out_7239458734661667147[7] = 0;
   out_7239458734661667147[8] = 0;
   out_7239458734661667147[9] = 0;
   out_7239458734661667147[10] = 0;
   out_7239458734661667147[11] = 0;
   out_7239458734661667147[12] = 0;
   out_7239458734661667147[13] = 0;
   out_7239458734661667147[14] = 0;
   out_7239458734661667147[15] = 0;
   out_7239458734661667147[16] = 0;
   out_7239458734661667147[17] = 0;
   out_7239458734661667147[18] = 0;
   out_7239458734661667147[19] = 0;
   out_7239458734661667147[20] = 0;
   out_7239458734661667147[21] = 0;
   out_7239458734661667147[22] = 1;
   out_7239458734661667147[23] = 0;
   out_7239458734661667147[24] = 0;
   out_7239458734661667147[25] = 0;
   out_7239458734661667147[26] = 0;
   out_7239458734661667147[27] = 0;
   out_7239458734661667147[28] = 0;
   out_7239458734661667147[29] = 0;
   out_7239458734661667147[30] = 0;
   out_7239458734661667147[31] = 0;
   out_7239458734661667147[32] = 0;
   out_7239458734661667147[33] = 0;
   out_7239458734661667147[34] = 0;
   out_7239458734661667147[35] = 0;
   out_7239458734661667147[36] = 0;
   out_7239458734661667147[37] = 0;
   out_7239458734661667147[38] = 0;
   out_7239458734661667147[39] = 0;
   out_7239458734661667147[40] = 0;
   out_7239458734661667147[41] = 1;
   out_7239458734661667147[42] = 0;
   out_7239458734661667147[43] = 0;
   out_7239458734661667147[44] = 0;
   out_7239458734661667147[45] = 0;
   out_7239458734661667147[46] = 0;
   out_7239458734661667147[47] = 0;
   out_7239458734661667147[48] = 0;
   out_7239458734661667147[49] = 0;
   out_7239458734661667147[50] = 0;
   out_7239458734661667147[51] = 0;
   out_7239458734661667147[52] = 0;
   out_7239458734661667147[53] = 0;
}
void h_14(double *state, double *unused, double *out_5519604347041240237) {
   out_5519604347041240237[0] = state[6];
   out_5519604347041240237[1] = state[7];
   out_5519604347041240237[2] = state[8];
}
void H_14(double *state, double *unused, double *out_6488491703654515419) {
   out_6488491703654515419[0] = 0;
   out_6488491703654515419[1] = 0;
   out_6488491703654515419[2] = 0;
   out_6488491703654515419[3] = 0;
   out_6488491703654515419[4] = 0;
   out_6488491703654515419[5] = 0;
   out_6488491703654515419[6] = 1;
   out_6488491703654515419[7] = 0;
   out_6488491703654515419[8] = 0;
   out_6488491703654515419[9] = 0;
   out_6488491703654515419[10] = 0;
   out_6488491703654515419[11] = 0;
   out_6488491703654515419[12] = 0;
   out_6488491703654515419[13] = 0;
   out_6488491703654515419[14] = 0;
   out_6488491703654515419[15] = 0;
   out_6488491703654515419[16] = 0;
   out_6488491703654515419[17] = 0;
   out_6488491703654515419[18] = 0;
   out_6488491703654515419[19] = 0;
   out_6488491703654515419[20] = 0;
   out_6488491703654515419[21] = 0;
   out_6488491703654515419[22] = 0;
   out_6488491703654515419[23] = 0;
   out_6488491703654515419[24] = 0;
   out_6488491703654515419[25] = 1;
   out_6488491703654515419[26] = 0;
   out_6488491703654515419[27] = 0;
   out_6488491703654515419[28] = 0;
   out_6488491703654515419[29] = 0;
   out_6488491703654515419[30] = 0;
   out_6488491703654515419[31] = 0;
   out_6488491703654515419[32] = 0;
   out_6488491703654515419[33] = 0;
   out_6488491703654515419[34] = 0;
   out_6488491703654515419[35] = 0;
   out_6488491703654515419[36] = 0;
   out_6488491703654515419[37] = 0;
   out_6488491703654515419[38] = 0;
   out_6488491703654515419[39] = 0;
   out_6488491703654515419[40] = 0;
   out_6488491703654515419[41] = 0;
   out_6488491703654515419[42] = 0;
   out_6488491703654515419[43] = 0;
   out_6488491703654515419[44] = 1;
   out_6488491703654515419[45] = 0;
   out_6488491703654515419[46] = 0;
   out_6488491703654515419[47] = 0;
   out_6488491703654515419[48] = 0;
   out_6488491703654515419[49] = 0;
   out_6488491703654515419[50] = 0;
   out_6488491703654515419[51] = 0;
   out_6488491703654515419[52] = 0;
   out_6488491703654515419[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_1047835083163524999) {
  err_fun(nom_x, delta_x, out_1047835083163524999);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_6178636040404027364) {
  inv_err_fun(nom_x, true_x, out_6178636040404027364);
}
void pose_H_mod_fun(double *state, double *out_8112518122659687687) {
  H_mod_fun(state, out_8112518122659687687);
}
void pose_f_fun(double *state, double dt, double *out_7367964351014181462) {
  f_fun(state,  dt, out_7367964351014181462);
}
void pose_F_fun(double *state, double dt, double *out_6880794432536001661) {
  F_fun(state,  dt, out_6880794432536001661);
}
void pose_h_4(double *state, double *unused, double *out_9036437147975180659) {
  h_4(state, unused, out_9036437147975180659);
}
void pose_H_4(double *state, double *unused, double *out_3405703271359143123) {
  H_4(state, unused, out_3405703271359143123);
}
void pose_h_10(double *state, double *unused, double *out_1830971771362818292) {
  h_10(state, unused, out_1830971771362818292);
}
void pose_H_10(double *state, double *unused, double *out_8579283686614738609) {
  H_10(state, unused, out_8579283686614738609);
}
void pose_h_13(double *state, double *unused, double *out_2884346219082340034) {
  h_13(state, unused, out_2884346219082340034);
}
void pose_H_13(double *state, double *unused, double *out_7239458734661667147) {
  H_13(state, unused, out_7239458734661667147);
}
void pose_h_14(double *state, double *unused, double *out_5519604347041240237) {
  h_14(state, unused, out_5519604347041240237);
}
void pose_H_14(double *state, double *unused, double *out_6488491703654515419) {
  H_14(state, unused, out_6488491703654515419);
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
