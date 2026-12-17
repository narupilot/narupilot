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
void err_fun(double *nom_x, double *delta_x, double *out_1238379461206333091) {
   out_1238379461206333091[0] = delta_x[0] + nom_x[0];
   out_1238379461206333091[1] = delta_x[1] + nom_x[1];
   out_1238379461206333091[2] = delta_x[2] + nom_x[2];
   out_1238379461206333091[3] = delta_x[3] + nom_x[3];
   out_1238379461206333091[4] = delta_x[4] + nom_x[4];
   out_1238379461206333091[5] = delta_x[5] + nom_x[5];
   out_1238379461206333091[6] = delta_x[6] + nom_x[6];
   out_1238379461206333091[7] = delta_x[7] + nom_x[7];
   out_1238379461206333091[8] = delta_x[8] + nom_x[8];
   out_1238379461206333091[9] = delta_x[9] + nom_x[9];
   out_1238379461206333091[10] = delta_x[10] + nom_x[10];
   out_1238379461206333091[11] = delta_x[11] + nom_x[11];
   out_1238379461206333091[12] = delta_x[12] + nom_x[12];
   out_1238379461206333091[13] = delta_x[13] + nom_x[13];
   out_1238379461206333091[14] = delta_x[14] + nom_x[14];
   out_1238379461206333091[15] = delta_x[15] + nom_x[15];
   out_1238379461206333091[16] = delta_x[16] + nom_x[16];
   out_1238379461206333091[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_4305920598922162900) {
   out_4305920598922162900[0] = -nom_x[0] + true_x[0];
   out_4305920598922162900[1] = -nom_x[1] + true_x[1];
   out_4305920598922162900[2] = -nom_x[2] + true_x[2];
   out_4305920598922162900[3] = -nom_x[3] + true_x[3];
   out_4305920598922162900[4] = -nom_x[4] + true_x[4];
   out_4305920598922162900[5] = -nom_x[5] + true_x[5];
   out_4305920598922162900[6] = -nom_x[6] + true_x[6];
   out_4305920598922162900[7] = -nom_x[7] + true_x[7];
   out_4305920598922162900[8] = -nom_x[8] + true_x[8];
   out_4305920598922162900[9] = -nom_x[9] + true_x[9];
   out_4305920598922162900[10] = -nom_x[10] + true_x[10];
   out_4305920598922162900[11] = -nom_x[11] + true_x[11];
   out_4305920598922162900[12] = -nom_x[12] + true_x[12];
   out_4305920598922162900[13] = -nom_x[13] + true_x[13];
   out_4305920598922162900[14] = -nom_x[14] + true_x[14];
   out_4305920598922162900[15] = -nom_x[15] + true_x[15];
   out_4305920598922162900[16] = -nom_x[16] + true_x[16];
   out_4305920598922162900[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_3073803944124589155) {
   out_3073803944124589155[0] = 1.0;
   out_3073803944124589155[1] = 0.0;
   out_3073803944124589155[2] = 0.0;
   out_3073803944124589155[3] = 0.0;
   out_3073803944124589155[4] = 0.0;
   out_3073803944124589155[5] = 0.0;
   out_3073803944124589155[6] = 0.0;
   out_3073803944124589155[7] = 0.0;
   out_3073803944124589155[8] = 0.0;
   out_3073803944124589155[9] = 0.0;
   out_3073803944124589155[10] = 0.0;
   out_3073803944124589155[11] = 0.0;
   out_3073803944124589155[12] = 0.0;
   out_3073803944124589155[13] = 0.0;
   out_3073803944124589155[14] = 0.0;
   out_3073803944124589155[15] = 0.0;
   out_3073803944124589155[16] = 0.0;
   out_3073803944124589155[17] = 0.0;
   out_3073803944124589155[18] = 0.0;
   out_3073803944124589155[19] = 1.0;
   out_3073803944124589155[20] = 0.0;
   out_3073803944124589155[21] = 0.0;
   out_3073803944124589155[22] = 0.0;
   out_3073803944124589155[23] = 0.0;
   out_3073803944124589155[24] = 0.0;
   out_3073803944124589155[25] = 0.0;
   out_3073803944124589155[26] = 0.0;
   out_3073803944124589155[27] = 0.0;
   out_3073803944124589155[28] = 0.0;
   out_3073803944124589155[29] = 0.0;
   out_3073803944124589155[30] = 0.0;
   out_3073803944124589155[31] = 0.0;
   out_3073803944124589155[32] = 0.0;
   out_3073803944124589155[33] = 0.0;
   out_3073803944124589155[34] = 0.0;
   out_3073803944124589155[35] = 0.0;
   out_3073803944124589155[36] = 0.0;
   out_3073803944124589155[37] = 0.0;
   out_3073803944124589155[38] = 1.0;
   out_3073803944124589155[39] = 0.0;
   out_3073803944124589155[40] = 0.0;
   out_3073803944124589155[41] = 0.0;
   out_3073803944124589155[42] = 0.0;
   out_3073803944124589155[43] = 0.0;
   out_3073803944124589155[44] = 0.0;
   out_3073803944124589155[45] = 0.0;
   out_3073803944124589155[46] = 0.0;
   out_3073803944124589155[47] = 0.0;
   out_3073803944124589155[48] = 0.0;
   out_3073803944124589155[49] = 0.0;
   out_3073803944124589155[50] = 0.0;
   out_3073803944124589155[51] = 0.0;
   out_3073803944124589155[52] = 0.0;
   out_3073803944124589155[53] = 0.0;
   out_3073803944124589155[54] = 0.0;
   out_3073803944124589155[55] = 0.0;
   out_3073803944124589155[56] = 0.0;
   out_3073803944124589155[57] = 1.0;
   out_3073803944124589155[58] = 0.0;
   out_3073803944124589155[59] = 0.0;
   out_3073803944124589155[60] = 0.0;
   out_3073803944124589155[61] = 0.0;
   out_3073803944124589155[62] = 0.0;
   out_3073803944124589155[63] = 0.0;
   out_3073803944124589155[64] = 0.0;
   out_3073803944124589155[65] = 0.0;
   out_3073803944124589155[66] = 0.0;
   out_3073803944124589155[67] = 0.0;
   out_3073803944124589155[68] = 0.0;
   out_3073803944124589155[69] = 0.0;
   out_3073803944124589155[70] = 0.0;
   out_3073803944124589155[71] = 0.0;
   out_3073803944124589155[72] = 0.0;
   out_3073803944124589155[73] = 0.0;
   out_3073803944124589155[74] = 0.0;
   out_3073803944124589155[75] = 0.0;
   out_3073803944124589155[76] = 1.0;
   out_3073803944124589155[77] = 0.0;
   out_3073803944124589155[78] = 0.0;
   out_3073803944124589155[79] = 0.0;
   out_3073803944124589155[80] = 0.0;
   out_3073803944124589155[81] = 0.0;
   out_3073803944124589155[82] = 0.0;
   out_3073803944124589155[83] = 0.0;
   out_3073803944124589155[84] = 0.0;
   out_3073803944124589155[85] = 0.0;
   out_3073803944124589155[86] = 0.0;
   out_3073803944124589155[87] = 0.0;
   out_3073803944124589155[88] = 0.0;
   out_3073803944124589155[89] = 0.0;
   out_3073803944124589155[90] = 0.0;
   out_3073803944124589155[91] = 0.0;
   out_3073803944124589155[92] = 0.0;
   out_3073803944124589155[93] = 0.0;
   out_3073803944124589155[94] = 0.0;
   out_3073803944124589155[95] = 1.0;
   out_3073803944124589155[96] = 0.0;
   out_3073803944124589155[97] = 0.0;
   out_3073803944124589155[98] = 0.0;
   out_3073803944124589155[99] = 0.0;
   out_3073803944124589155[100] = 0.0;
   out_3073803944124589155[101] = 0.0;
   out_3073803944124589155[102] = 0.0;
   out_3073803944124589155[103] = 0.0;
   out_3073803944124589155[104] = 0.0;
   out_3073803944124589155[105] = 0.0;
   out_3073803944124589155[106] = 0.0;
   out_3073803944124589155[107] = 0.0;
   out_3073803944124589155[108] = 0.0;
   out_3073803944124589155[109] = 0.0;
   out_3073803944124589155[110] = 0.0;
   out_3073803944124589155[111] = 0.0;
   out_3073803944124589155[112] = 0.0;
   out_3073803944124589155[113] = 0.0;
   out_3073803944124589155[114] = 1.0;
   out_3073803944124589155[115] = 0.0;
   out_3073803944124589155[116] = 0.0;
   out_3073803944124589155[117] = 0.0;
   out_3073803944124589155[118] = 0.0;
   out_3073803944124589155[119] = 0.0;
   out_3073803944124589155[120] = 0.0;
   out_3073803944124589155[121] = 0.0;
   out_3073803944124589155[122] = 0.0;
   out_3073803944124589155[123] = 0.0;
   out_3073803944124589155[124] = 0.0;
   out_3073803944124589155[125] = 0.0;
   out_3073803944124589155[126] = 0.0;
   out_3073803944124589155[127] = 0.0;
   out_3073803944124589155[128] = 0.0;
   out_3073803944124589155[129] = 0.0;
   out_3073803944124589155[130] = 0.0;
   out_3073803944124589155[131] = 0.0;
   out_3073803944124589155[132] = 0.0;
   out_3073803944124589155[133] = 1.0;
   out_3073803944124589155[134] = 0.0;
   out_3073803944124589155[135] = 0.0;
   out_3073803944124589155[136] = 0.0;
   out_3073803944124589155[137] = 0.0;
   out_3073803944124589155[138] = 0.0;
   out_3073803944124589155[139] = 0.0;
   out_3073803944124589155[140] = 0.0;
   out_3073803944124589155[141] = 0.0;
   out_3073803944124589155[142] = 0.0;
   out_3073803944124589155[143] = 0.0;
   out_3073803944124589155[144] = 0.0;
   out_3073803944124589155[145] = 0.0;
   out_3073803944124589155[146] = 0.0;
   out_3073803944124589155[147] = 0.0;
   out_3073803944124589155[148] = 0.0;
   out_3073803944124589155[149] = 0.0;
   out_3073803944124589155[150] = 0.0;
   out_3073803944124589155[151] = 0.0;
   out_3073803944124589155[152] = 1.0;
   out_3073803944124589155[153] = 0.0;
   out_3073803944124589155[154] = 0.0;
   out_3073803944124589155[155] = 0.0;
   out_3073803944124589155[156] = 0.0;
   out_3073803944124589155[157] = 0.0;
   out_3073803944124589155[158] = 0.0;
   out_3073803944124589155[159] = 0.0;
   out_3073803944124589155[160] = 0.0;
   out_3073803944124589155[161] = 0.0;
   out_3073803944124589155[162] = 0.0;
   out_3073803944124589155[163] = 0.0;
   out_3073803944124589155[164] = 0.0;
   out_3073803944124589155[165] = 0.0;
   out_3073803944124589155[166] = 0.0;
   out_3073803944124589155[167] = 0.0;
   out_3073803944124589155[168] = 0.0;
   out_3073803944124589155[169] = 0.0;
   out_3073803944124589155[170] = 0.0;
   out_3073803944124589155[171] = 1.0;
   out_3073803944124589155[172] = 0.0;
   out_3073803944124589155[173] = 0.0;
   out_3073803944124589155[174] = 0.0;
   out_3073803944124589155[175] = 0.0;
   out_3073803944124589155[176] = 0.0;
   out_3073803944124589155[177] = 0.0;
   out_3073803944124589155[178] = 0.0;
   out_3073803944124589155[179] = 0.0;
   out_3073803944124589155[180] = 0.0;
   out_3073803944124589155[181] = 0.0;
   out_3073803944124589155[182] = 0.0;
   out_3073803944124589155[183] = 0.0;
   out_3073803944124589155[184] = 0.0;
   out_3073803944124589155[185] = 0.0;
   out_3073803944124589155[186] = 0.0;
   out_3073803944124589155[187] = 0.0;
   out_3073803944124589155[188] = 0.0;
   out_3073803944124589155[189] = 0.0;
   out_3073803944124589155[190] = 1.0;
   out_3073803944124589155[191] = 0.0;
   out_3073803944124589155[192] = 0.0;
   out_3073803944124589155[193] = 0.0;
   out_3073803944124589155[194] = 0.0;
   out_3073803944124589155[195] = 0.0;
   out_3073803944124589155[196] = 0.0;
   out_3073803944124589155[197] = 0.0;
   out_3073803944124589155[198] = 0.0;
   out_3073803944124589155[199] = 0.0;
   out_3073803944124589155[200] = 0.0;
   out_3073803944124589155[201] = 0.0;
   out_3073803944124589155[202] = 0.0;
   out_3073803944124589155[203] = 0.0;
   out_3073803944124589155[204] = 0.0;
   out_3073803944124589155[205] = 0.0;
   out_3073803944124589155[206] = 0.0;
   out_3073803944124589155[207] = 0.0;
   out_3073803944124589155[208] = 0.0;
   out_3073803944124589155[209] = 1.0;
   out_3073803944124589155[210] = 0.0;
   out_3073803944124589155[211] = 0.0;
   out_3073803944124589155[212] = 0.0;
   out_3073803944124589155[213] = 0.0;
   out_3073803944124589155[214] = 0.0;
   out_3073803944124589155[215] = 0.0;
   out_3073803944124589155[216] = 0.0;
   out_3073803944124589155[217] = 0.0;
   out_3073803944124589155[218] = 0.0;
   out_3073803944124589155[219] = 0.0;
   out_3073803944124589155[220] = 0.0;
   out_3073803944124589155[221] = 0.0;
   out_3073803944124589155[222] = 0.0;
   out_3073803944124589155[223] = 0.0;
   out_3073803944124589155[224] = 0.0;
   out_3073803944124589155[225] = 0.0;
   out_3073803944124589155[226] = 0.0;
   out_3073803944124589155[227] = 0.0;
   out_3073803944124589155[228] = 1.0;
   out_3073803944124589155[229] = 0.0;
   out_3073803944124589155[230] = 0.0;
   out_3073803944124589155[231] = 0.0;
   out_3073803944124589155[232] = 0.0;
   out_3073803944124589155[233] = 0.0;
   out_3073803944124589155[234] = 0.0;
   out_3073803944124589155[235] = 0.0;
   out_3073803944124589155[236] = 0.0;
   out_3073803944124589155[237] = 0.0;
   out_3073803944124589155[238] = 0.0;
   out_3073803944124589155[239] = 0.0;
   out_3073803944124589155[240] = 0.0;
   out_3073803944124589155[241] = 0.0;
   out_3073803944124589155[242] = 0.0;
   out_3073803944124589155[243] = 0.0;
   out_3073803944124589155[244] = 0.0;
   out_3073803944124589155[245] = 0.0;
   out_3073803944124589155[246] = 0.0;
   out_3073803944124589155[247] = 1.0;
   out_3073803944124589155[248] = 0.0;
   out_3073803944124589155[249] = 0.0;
   out_3073803944124589155[250] = 0.0;
   out_3073803944124589155[251] = 0.0;
   out_3073803944124589155[252] = 0.0;
   out_3073803944124589155[253] = 0.0;
   out_3073803944124589155[254] = 0.0;
   out_3073803944124589155[255] = 0.0;
   out_3073803944124589155[256] = 0.0;
   out_3073803944124589155[257] = 0.0;
   out_3073803944124589155[258] = 0.0;
   out_3073803944124589155[259] = 0.0;
   out_3073803944124589155[260] = 0.0;
   out_3073803944124589155[261] = 0.0;
   out_3073803944124589155[262] = 0.0;
   out_3073803944124589155[263] = 0.0;
   out_3073803944124589155[264] = 0.0;
   out_3073803944124589155[265] = 0.0;
   out_3073803944124589155[266] = 1.0;
   out_3073803944124589155[267] = 0.0;
   out_3073803944124589155[268] = 0.0;
   out_3073803944124589155[269] = 0.0;
   out_3073803944124589155[270] = 0.0;
   out_3073803944124589155[271] = 0.0;
   out_3073803944124589155[272] = 0.0;
   out_3073803944124589155[273] = 0.0;
   out_3073803944124589155[274] = 0.0;
   out_3073803944124589155[275] = 0.0;
   out_3073803944124589155[276] = 0.0;
   out_3073803944124589155[277] = 0.0;
   out_3073803944124589155[278] = 0.0;
   out_3073803944124589155[279] = 0.0;
   out_3073803944124589155[280] = 0.0;
   out_3073803944124589155[281] = 0.0;
   out_3073803944124589155[282] = 0.0;
   out_3073803944124589155[283] = 0.0;
   out_3073803944124589155[284] = 0.0;
   out_3073803944124589155[285] = 1.0;
   out_3073803944124589155[286] = 0.0;
   out_3073803944124589155[287] = 0.0;
   out_3073803944124589155[288] = 0.0;
   out_3073803944124589155[289] = 0.0;
   out_3073803944124589155[290] = 0.0;
   out_3073803944124589155[291] = 0.0;
   out_3073803944124589155[292] = 0.0;
   out_3073803944124589155[293] = 0.0;
   out_3073803944124589155[294] = 0.0;
   out_3073803944124589155[295] = 0.0;
   out_3073803944124589155[296] = 0.0;
   out_3073803944124589155[297] = 0.0;
   out_3073803944124589155[298] = 0.0;
   out_3073803944124589155[299] = 0.0;
   out_3073803944124589155[300] = 0.0;
   out_3073803944124589155[301] = 0.0;
   out_3073803944124589155[302] = 0.0;
   out_3073803944124589155[303] = 0.0;
   out_3073803944124589155[304] = 1.0;
   out_3073803944124589155[305] = 0.0;
   out_3073803944124589155[306] = 0.0;
   out_3073803944124589155[307] = 0.0;
   out_3073803944124589155[308] = 0.0;
   out_3073803944124589155[309] = 0.0;
   out_3073803944124589155[310] = 0.0;
   out_3073803944124589155[311] = 0.0;
   out_3073803944124589155[312] = 0.0;
   out_3073803944124589155[313] = 0.0;
   out_3073803944124589155[314] = 0.0;
   out_3073803944124589155[315] = 0.0;
   out_3073803944124589155[316] = 0.0;
   out_3073803944124589155[317] = 0.0;
   out_3073803944124589155[318] = 0.0;
   out_3073803944124589155[319] = 0.0;
   out_3073803944124589155[320] = 0.0;
   out_3073803944124589155[321] = 0.0;
   out_3073803944124589155[322] = 0.0;
   out_3073803944124589155[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_2040415302563733794) {
   out_2040415302563733794[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_2040415302563733794[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_2040415302563733794[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_2040415302563733794[3] = dt*state[12] + state[3];
   out_2040415302563733794[4] = dt*state[13] + state[4];
   out_2040415302563733794[5] = dt*state[14] + state[5];
   out_2040415302563733794[6] = state[6];
   out_2040415302563733794[7] = state[7];
   out_2040415302563733794[8] = state[8];
   out_2040415302563733794[9] = state[9];
   out_2040415302563733794[10] = state[10];
   out_2040415302563733794[11] = state[11];
   out_2040415302563733794[12] = state[12];
   out_2040415302563733794[13] = state[13];
   out_2040415302563733794[14] = state[14];
   out_2040415302563733794[15] = state[15];
   out_2040415302563733794[16] = state[16];
   out_2040415302563733794[17] = state[17];
}
void F_fun(double *state, double dt, double *out_5632339988251977988) {
   out_5632339988251977988[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_5632339988251977988[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_5632339988251977988[2] = 0;
   out_5632339988251977988[3] = 0;
   out_5632339988251977988[4] = 0;
   out_5632339988251977988[5] = 0;
   out_5632339988251977988[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_5632339988251977988[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_5632339988251977988[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_5632339988251977988[9] = 0;
   out_5632339988251977988[10] = 0;
   out_5632339988251977988[11] = 0;
   out_5632339988251977988[12] = 0;
   out_5632339988251977988[13] = 0;
   out_5632339988251977988[14] = 0;
   out_5632339988251977988[15] = 0;
   out_5632339988251977988[16] = 0;
   out_5632339988251977988[17] = 0;
   out_5632339988251977988[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_5632339988251977988[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_5632339988251977988[20] = 0;
   out_5632339988251977988[21] = 0;
   out_5632339988251977988[22] = 0;
   out_5632339988251977988[23] = 0;
   out_5632339988251977988[24] = 0;
   out_5632339988251977988[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_5632339988251977988[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_5632339988251977988[27] = 0;
   out_5632339988251977988[28] = 0;
   out_5632339988251977988[29] = 0;
   out_5632339988251977988[30] = 0;
   out_5632339988251977988[31] = 0;
   out_5632339988251977988[32] = 0;
   out_5632339988251977988[33] = 0;
   out_5632339988251977988[34] = 0;
   out_5632339988251977988[35] = 0;
   out_5632339988251977988[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_5632339988251977988[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_5632339988251977988[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_5632339988251977988[39] = 0;
   out_5632339988251977988[40] = 0;
   out_5632339988251977988[41] = 0;
   out_5632339988251977988[42] = 0;
   out_5632339988251977988[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_5632339988251977988[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_5632339988251977988[45] = 0;
   out_5632339988251977988[46] = 0;
   out_5632339988251977988[47] = 0;
   out_5632339988251977988[48] = 0;
   out_5632339988251977988[49] = 0;
   out_5632339988251977988[50] = 0;
   out_5632339988251977988[51] = 0;
   out_5632339988251977988[52] = 0;
   out_5632339988251977988[53] = 0;
   out_5632339988251977988[54] = 0;
   out_5632339988251977988[55] = 0;
   out_5632339988251977988[56] = 0;
   out_5632339988251977988[57] = 1;
   out_5632339988251977988[58] = 0;
   out_5632339988251977988[59] = 0;
   out_5632339988251977988[60] = 0;
   out_5632339988251977988[61] = 0;
   out_5632339988251977988[62] = 0;
   out_5632339988251977988[63] = 0;
   out_5632339988251977988[64] = 0;
   out_5632339988251977988[65] = 0;
   out_5632339988251977988[66] = dt;
   out_5632339988251977988[67] = 0;
   out_5632339988251977988[68] = 0;
   out_5632339988251977988[69] = 0;
   out_5632339988251977988[70] = 0;
   out_5632339988251977988[71] = 0;
   out_5632339988251977988[72] = 0;
   out_5632339988251977988[73] = 0;
   out_5632339988251977988[74] = 0;
   out_5632339988251977988[75] = 0;
   out_5632339988251977988[76] = 1;
   out_5632339988251977988[77] = 0;
   out_5632339988251977988[78] = 0;
   out_5632339988251977988[79] = 0;
   out_5632339988251977988[80] = 0;
   out_5632339988251977988[81] = 0;
   out_5632339988251977988[82] = 0;
   out_5632339988251977988[83] = 0;
   out_5632339988251977988[84] = 0;
   out_5632339988251977988[85] = dt;
   out_5632339988251977988[86] = 0;
   out_5632339988251977988[87] = 0;
   out_5632339988251977988[88] = 0;
   out_5632339988251977988[89] = 0;
   out_5632339988251977988[90] = 0;
   out_5632339988251977988[91] = 0;
   out_5632339988251977988[92] = 0;
   out_5632339988251977988[93] = 0;
   out_5632339988251977988[94] = 0;
   out_5632339988251977988[95] = 1;
   out_5632339988251977988[96] = 0;
   out_5632339988251977988[97] = 0;
   out_5632339988251977988[98] = 0;
   out_5632339988251977988[99] = 0;
   out_5632339988251977988[100] = 0;
   out_5632339988251977988[101] = 0;
   out_5632339988251977988[102] = 0;
   out_5632339988251977988[103] = 0;
   out_5632339988251977988[104] = dt;
   out_5632339988251977988[105] = 0;
   out_5632339988251977988[106] = 0;
   out_5632339988251977988[107] = 0;
   out_5632339988251977988[108] = 0;
   out_5632339988251977988[109] = 0;
   out_5632339988251977988[110] = 0;
   out_5632339988251977988[111] = 0;
   out_5632339988251977988[112] = 0;
   out_5632339988251977988[113] = 0;
   out_5632339988251977988[114] = 1;
   out_5632339988251977988[115] = 0;
   out_5632339988251977988[116] = 0;
   out_5632339988251977988[117] = 0;
   out_5632339988251977988[118] = 0;
   out_5632339988251977988[119] = 0;
   out_5632339988251977988[120] = 0;
   out_5632339988251977988[121] = 0;
   out_5632339988251977988[122] = 0;
   out_5632339988251977988[123] = 0;
   out_5632339988251977988[124] = 0;
   out_5632339988251977988[125] = 0;
   out_5632339988251977988[126] = 0;
   out_5632339988251977988[127] = 0;
   out_5632339988251977988[128] = 0;
   out_5632339988251977988[129] = 0;
   out_5632339988251977988[130] = 0;
   out_5632339988251977988[131] = 0;
   out_5632339988251977988[132] = 0;
   out_5632339988251977988[133] = 1;
   out_5632339988251977988[134] = 0;
   out_5632339988251977988[135] = 0;
   out_5632339988251977988[136] = 0;
   out_5632339988251977988[137] = 0;
   out_5632339988251977988[138] = 0;
   out_5632339988251977988[139] = 0;
   out_5632339988251977988[140] = 0;
   out_5632339988251977988[141] = 0;
   out_5632339988251977988[142] = 0;
   out_5632339988251977988[143] = 0;
   out_5632339988251977988[144] = 0;
   out_5632339988251977988[145] = 0;
   out_5632339988251977988[146] = 0;
   out_5632339988251977988[147] = 0;
   out_5632339988251977988[148] = 0;
   out_5632339988251977988[149] = 0;
   out_5632339988251977988[150] = 0;
   out_5632339988251977988[151] = 0;
   out_5632339988251977988[152] = 1;
   out_5632339988251977988[153] = 0;
   out_5632339988251977988[154] = 0;
   out_5632339988251977988[155] = 0;
   out_5632339988251977988[156] = 0;
   out_5632339988251977988[157] = 0;
   out_5632339988251977988[158] = 0;
   out_5632339988251977988[159] = 0;
   out_5632339988251977988[160] = 0;
   out_5632339988251977988[161] = 0;
   out_5632339988251977988[162] = 0;
   out_5632339988251977988[163] = 0;
   out_5632339988251977988[164] = 0;
   out_5632339988251977988[165] = 0;
   out_5632339988251977988[166] = 0;
   out_5632339988251977988[167] = 0;
   out_5632339988251977988[168] = 0;
   out_5632339988251977988[169] = 0;
   out_5632339988251977988[170] = 0;
   out_5632339988251977988[171] = 1;
   out_5632339988251977988[172] = 0;
   out_5632339988251977988[173] = 0;
   out_5632339988251977988[174] = 0;
   out_5632339988251977988[175] = 0;
   out_5632339988251977988[176] = 0;
   out_5632339988251977988[177] = 0;
   out_5632339988251977988[178] = 0;
   out_5632339988251977988[179] = 0;
   out_5632339988251977988[180] = 0;
   out_5632339988251977988[181] = 0;
   out_5632339988251977988[182] = 0;
   out_5632339988251977988[183] = 0;
   out_5632339988251977988[184] = 0;
   out_5632339988251977988[185] = 0;
   out_5632339988251977988[186] = 0;
   out_5632339988251977988[187] = 0;
   out_5632339988251977988[188] = 0;
   out_5632339988251977988[189] = 0;
   out_5632339988251977988[190] = 1;
   out_5632339988251977988[191] = 0;
   out_5632339988251977988[192] = 0;
   out_5632339988251977988[193] = 0;
   out_5632339988251977988[194] = 0;
   out_5632339988251977988[195] = 0;
   out_5632339988251977988[196] = 0;
   out_5632339988251977988[197] = 0;
   out_5632339988251977988[198] = 0;
   out_5632339988251977988[199] = 0;
   out_5632339988251977988[200] = 0;
   out_5632339988251977988[201] = 0;
   out_5632339988251977988[202] = 0;
   out_5632339988251977988[203] = 0;
   out_5632339988251977988[204] = 0;
   out_5632339988251977988[205] = 0;
   out_5632339988251977988[206] = 0;
   out_5632339988251977988[207] = 0;
   out_5632339988251977988[208] = 0;
   out_5632339988251977988[209] = 1;
   out_5632339988251977988[210] = 0;
   out_5632339988251977988[211] = 0;
   out_5632339988251977988[212] = 0;
   out_5632339988251977988[213] = 0;
   out_5632339988251977988[214] = 0;
   out_5632339988251977988[215] = 0;
   out_5632339988251977988[216] = 0;
   out_5632339988251977988[217] = 0;
   out_5632339988251977988[218] = 0;
   out_5632339988251977988[219] = 0;
   out_5632339988251977988[220] = 0;
   out_5632339988251977988[221] = 0;
   out_5632339988251977988[222] = 0;
   out_5632339988251977988[223] = 0;
   out_5632339988251977988[224] = 0;
   out_5632339988251977988[225] = 0;
   out_5632339988251977988[226] = 0;
   out_5632339988251977988[227] = 0;
   out_5632339988251977988[228] = 1;
   out_5632339988251977988[229] = 0;
   out_5632339988251977988[230] = 0;
   out_5632339988251977988[231] = 0;
   out_5632339988251977988[232] = 0;
   out_5632339988251977988[233] = 0;
   out_5632339988251977988[234] = 0;
   out_5632339988251977988[235] = 0;
   out_5632339988251977988[236] = 0;
   out_5632339988251977988[237] = 0;
   out_5632339988251977988[238] = 0;
   out_5632339988251977988[239] = 0;
   out_5632339988251977988[240] = 0;
   out_5632339988251977988[241] = 0;
   out_5632339988251977988[242] = 0;
   out_5632339988251977988[243] = 0;
   out_5632339988251977988[244] = 0;
   out_5632339988251977988[245] = 0;
   out_5632339988251977988[246] = 0;
   out_5632339988251977988[247] = 1;
   out_5632339988251977988[248] = 0;
   out_5632339988251977988[249] = 0;
   out_5632339988251977988[250] = 0;
   out_5632339988251977988[251] = 0;
   out_5632339988251977988[252] = 0;
   out_5632339988251977988[253] = 0;
   out_5632339988251977988[254] = 0;
   out_5632339988251977988[255] = 0;
   out_5632339988251977988[256] = 0;
   out_5632339988251977988[257] = 0;
   out_5632339988251977988[258] = 0;
   out_5632339988251977988[259] = 0;
   out_5632339988251977988[260] = 0;
   out_5632339988251977988[261] = 0;
   out_5632339988251977988[262] = 0;
   out_5632339988251977988[263] = 0;
   out_5632339988251977988[264] = 0;
   out_5632339988251977988[265] = 0;
   out_5632339988251977988[266] = 1;
   out_5632339988251977988[267] = 0;
   out_5632339988251977988[268] = 0;
   out_5632339988251977988[269] = 0;
   out_5632339988251977988[270] = 0;
   out_5632339988251977988[271] = 0;
   out_5632339988251977988[272] = 0;
   out_5632339988251977988[273] = 0;
   out_5632339988251977988[274] = 0;
   out_5632339988251977988[275] = 0;
   out_5632339988251977988[276] = 0;
   out_5632339988251977988[277] = 0;
   out_5632339988251977988[278] = 0;
   out_5632339988251977988[279] = 0;
   out_5632339988251977988[280] = 0;
   out_5632339988251977988[281] = 0;
   out_5632339988251977988[282] = 0;
   out_5632339988251977988[283] = 0;
   out_5632339988251977988[284] = 0;
   out_5632339988251977988[285] = 1;
   out_5632339988251977988[286] = 0;
   out_5632339988251977988[287] = 0;
   out_5632339988251977988[288] = 0;
   out_5632339988251977988[289] = 0;
   out_5632339988251977988[290] = 0;
   out_5632339988251977988[291] = 0;
   out_5632339988251977988[292] = 0;
   out_5632339988251977988[293] = 0;
   out_5632339988251977988[294] = 0;
   out_5632339988251977988[295] = 0;
   out_5632339988251977988[296] = 0;
   out_5632339988251977988[297] = 0;
   out_5632339988251977988[298] = 0;
   out_5632339988251977988[299] = 0;
   out_5632339988251977988[300] = 0;
   out_5632339988251977988[301] = 0;
   out_5632339988251977988[302] = 0;
   out_5632339988251977988[303] = 0;
   out_5632339988251977988[304] = 1;
   out_5632339988251977988[305] = 0;
   out_5632339988251977988[306] = 0;
   out_5632339988251977988[307] = 0;
   out_5632339988251977988[308] = 0;
   out_5632339988251977988[309] = 0;
   out_5632339988251977988[310] = 0;
   out_5632339988251977988[311] = 0;
   out_5632339988251977988[312] = 0;
   out_5632339988251977988[313] = 0;
   out_5632339988251977988[314] = 0;
   out_5632339988251977988[315] = 0;
   out_5632339988251977988[316] = 0;
   out_5632339988251977988[317] = 0;
   out_5632339988251977988[318] = 0;
   out_5632339988251977988[319] = 0;
   out_5632339988251977988[320] = 0;
   out_5632339988251977988[321] = 0;
   out_5632339988251977988[322] = 0;
   out_5632339988251977988[323] = 1;
}
void h_4(double *state, double *unused, double *out_1626469795642219184) {
   out_1626469795642219184[0] = state[6] + state[9];
   out_1626469795642219184[1] = state[7] + state[10];
   out_1626469795642219184[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_2078714440914491580) {
   out_2078714440914491580[0] = 0;
   out_2078714440914491580[1] = 0;
   out_2078714440914491580[2] = 0;
   out_2078714440914491580[3] = 0;
   out_2078714440914491580[4] = 0;
   out_2078714440914491580[5] = 0;
   out_2078714440914491580[6] = 1;
   out_2078714440914491580[7] = 0;
   out_2078714440914491580[8] = 0;
   out_2078714440914491580[9] = 1;
   out_2078714440914491580[10] = 0;
   out_2078714440914491580[11] = 0;
   out_2078714440914491580[12] = 0;
   out_2078714440914491580[13] = 0;
   out_2078714440914491580[14] = 0;
   out_2078714440914491580[15] = 0;
   out_2078714440914491580[16] = 0;
   out_2078714440914491580[17] = 0;
   out_2078714440914491580[18] = 0;
   out_2078714440914491580[19] = 0;
   out_2078714440914491580[20] = 0;
   out_2078714440914491580[21] = 0;
   out_2078714440914491580[22] = 0;
   out_2078714440914491580[23] = 0;
   out_2078714440914491580[24] = 0;
   out_2078714440914491580[25] = 1;
   out_2078714440914491580[26] = 0;
   out_2078714440914491580[27] = 0;
   out_2078714440914491580[28] = 1;
   out_2078714440914491580[29] = 0;
   out_2078714440914491580[30] = 0;
   out_2078714440914491580[31] = 0;
   out_2078714440914491580[32] = 0;
   out_2078714440914491580[33] = 0;
   out_2078714440914491580[34] = 0;
   out_2078714440914491580[35] = 0;
   out_2078714440914491580[36] = 0;
   out_2078714440914491580[37] = 0;
   out_2078714440914491580[38] = 0;
   out_2078714440914491580[39] = 0;
   out_2078714440914491580[40] = 0;
   out_2078714440914491580[41] = 0;
   out_2078714440914491580[42] = 0;
   out_2078714440914491580[43] = 0;
   out_2078714440914491580[44] = 1;
   out_2078714440914491580[45] = 0;
   out_2078714440914491580[46] = 0;
   out_2078714440914491580[47] = 1;
   out_2078714440914491580[48] = 0;
   out_2078714440914491580[49] = 0;
   out_2078714440914491580[50] = 0;
   out_2078714440914491580[51] = 0;
   out_2078714440914491580[52] = 0;
   out_2078714440914491580[53] = 0;
}
void h_10(double *state, double *unused, double *out_55903748684044464) {
   out_55903748684044464[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_55903748684044464[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_55903748684044464[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_6268991071525744042) {
   out_6268991071525744042[0] = 0;
   out_6268991071525744042[1] = 9.8100000000000005*cos(state[1]);
   out_6268991071525744042[2] = 0;
   out_6268991071525744042[3] = 0;
   out_6268991071525744042[4] = -state[8];
   out_6268991071525744042[5] = state[7];
   out_6268991071525744042[6] = 0;
   out_6268991071525744042[7] = state[5];
   out_6268991071525744042[8] = -state[4];
   out_6268991071525744042[9] = 0;
   out_6268991071525744042[10] = 0;
   out_6268991071525744042[11] = 0;
   out_6268991071525744042[12] = 1;
   out_6268991071525744042[13] = 0;
   out_6268991071525744042[14] = 0;
   out_6268991071525744042[15] = 1;
   out_6268991071525744042[16] = 0;
   out_6268991071525744042[17] = 0;
   out_6268991071525744042[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_6268991071525744042[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_6268991071525744042[20] = 0;
   out_6268991071525744042[21] = state[8];
   out_6268991071525744042[22] = 0;
   out_6268991071525744042[23] = -state[6];
   out_6268991071525744042[24] = -state[5];
   out_6268991071525744042[25] = 0;
   out_6268991071525744042[26] = state[3];
   out_6268991071525744042[27] = 0;
   out_6268991071525744042[28] = 0;
   out_6268991071525744042[29] = 0;
   out_6268991071525744042[30] = 0;
   out_6268991071525744042[31] = 1;
   out_6268991071525744042[32] = 0;
   out_6268991071525744042[33] = 0;
   out_6268991071525744042[34] = 1;
   out_6268991071525744042[35] = 0;
   out_6268991071525744042[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_6268991071525744042[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_6268991071525744042[38] = 0;
   out_6268991071525744042[39] = -state[7];
   out_6268991071525744042[40] = state[6];
   out_6268991071525744042[41] = 0;
   out_6268991071525744042[42] = state[4];
   out_6268991071525744042[43] = -state[3];
   out_6268991071525744042[44] = 0;
   out_6268991071525744042[45] = 0;
   out_6268991071525744042[46] = 0;
   out_6268991071525744042[47] = 0;
   out_6268991071525744042[48] = 0;
   out_6268991071525744042[49] = 0;
   out_6268991071525744042[50] = 1;
   out_6268991071525744042[51] = 0;
   out_6268991071525744042[52] = 0;
   out_6268991071525744042[53] = 1;
}
void h_13(double *state, double *unused, double *out_7503537591462324240) {
   out_7503537591462324240[0] = state[3];
   out_7503537591462324240[1] = state[4];
   out_7503537591462324240[2] = state[5];
}
void H_13(double *state, double *unused, double *out_1755041022388032444) {
   out_1755041022388032444[0] = 0;
   out_1755041022388032444[1] = 0;
   out_1755041022388032444[2] = 0;
   out_1755041022388032444[3] = 1;
   out_1755041022388032444[4] = 0;
   out_1755041022388032444[5] = 0;
   out_1755041022388032444[6] = 0;
   out_1755041022388032444[7] = 0;
   out_1755041022388032444[8] = 0;
   out_1755041022388032444[9] = 0;
   out_1755041022388032444[10] = 0;
   out_1755041022388032444[11] = 0;
   out_1755041022388032444[12] = 0;
   out_1755041022388032444[13] = 0;
   out_1755041022388032444[14] = 0;
   out_1755041022388032444[15] = 0;
   out_1755041022388032444[16] = 0;
   out_1755041022388032444[17] = 0;
   out_1755041022388032444[18] = 0;
   out_1755041022388032444[19] = 0;
   out_1755041022388032444[20] = 0;
   out_1755041022388032444[21] = 0;
   out_1755041022388032444[22] = 1;
   out_1755041022388032444[23] = 0;
   out_1755041022388032444[24] = 0;
   out_1755041022388032444[25] = 0;
   out_1755041022388032444[26] = 0;
   out_1755041022388032444[27] = 0;
   out_1755041022388032444[28] = 0;
   out_1755041022388032444[29] = 0;
   out_1755041022388032444[30] = 0;
   out_1755041022388032444[31] = 0;
   out_1755041022388032444[32] = 0;
   out_1755041022388032444[33] = 0;
   out_1755041022388032444[34] = 0;
   out_1755041022388032444[35] = 0;
   out_1755041022388032444[36] = 0;
   out_1755041022388032444[37] = 0;
   out_1755041022388032444[38] = 0;
   out_1755041022388032444[39] = 0;
   out_1755041022388032444[40] = 0;
   out_1755041022388032444[41] = 1;
   out_1755041022388032444[42] = 0;
   out_1755041022388032444[43] = 0;
   out_1755041022388032444[44] = 0;
   out_1755041022388032444[45] = 0;
   out_1755041022388032444[46] = 0;
   out_1755041022388032444[47] = 0;
   out_1755041022388032444[48] = 0;
   out_1755041022388032444[49] = 0;
   out_1755041022388032444[50] = 0;
   out_1755041022388032444[51] = 0;
   out_1755041022388032444[52] = 0;
   out_1755041022388032444[53] = 0;
}
void h_14(double *state, double *unused, double *out_2772033354521973483) {
   out_2772033354521973483[0] = state[6];
   out_2772033354521973483[1] = state[7];
   out_2772033354521973483[2] = state[8];
}
void H_14(double *state, double *unused, double *out_1004073991380880716) {
   out_1004073991380880716[0] = 0;
   out_1004073991380880716[1] = 0;
   out_1004073991380880716[2] = 0;
   out_1004073991380880716[3] = 0;
   out_1004073991380880716[4] = 0;
   out_1004073991380880716[5] = 0;
   out_1004073991380880716[6] = 1;
   out_1004073991380880716[7] = 0;
   out_1004073991380880716[8] = 0;
   out_1004073991380880716[9] = 0;
   out_1004073991380880716[10] = 0;
   out_1004073991380880716[11] = 0;
   out_1004073991380880716[12] = 0;
   out_1004073991380880716[13] = 0;
   out_1004073991380880716[14] = 0;
   out_1004073991380880716[15] = 0;
   out_1004073991380880716[16] = 0;
   out_1004073991380880716[17] = 0;
   out_1004073991380880716[18] = 0;
   out_1004073991380880716[19] = 0;
   out_1004073991380880716[20] = 0;
   out_1004073991380880716[21] = 0;
   out_1004073991380880716[22] = 0;
   out_1004073991380880716[23] = 0;
   out_1004073991380880716[24] = 0;
   out_1004073991380880716[25] = 1;
   out_1004073991380880716[26] = 0;
   out_1004073991380880716[27] = 0;
   out_1004073991380880716[28] = 0;
   out_1004073991380880716[29] = 0;
   out_1004073991380880716[30] = 0;
   out_1004073991380880716[31] = 0;
   out_1004073991380880716[32] = 0;
   out_1004073991380880716[33] = 0;
   out_1004073991380880716[34] = 0;
   out_1004073991380880716[35] = 0;
   out_1004073991380880716[36] = 0;
   out_1004073991380880716[37] = 0;
   out_1004073991380880716[38] = 0;
   out_1004073991380880716[39] = 0;
   out_1004073991380880716[40] = 0;
   out_1004073991380880716[41] = 0;
   out_1004073991380880716[42] = 0;
   out_1004073991380880716[43] = 0;
   out_1004073991380880716[44] = 1;
   out_1004073991380880716[45] = 0;
   out_1004073991380880716[46] = 0;
   out_1004073991380880716[47] = 0;
   out_1004073991380880716[48] = 0;
   out_1004073991380880716[49] = 0;
   out_1004073991380880716[50] = 0;
   out_1004073991380880716[51] = 0;
   out_1004073991380880716[52] = 0;
   out_1004073991380880716[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_1238379461206333091) {
  err_fun(nom_x, delta_x, out_1238379461206333091);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_4305920598922162900) {
  inv_err_fun(nom_x, true_x, out_4305920598922162900);
}
void pose_H_mod_fun(double *state, double *out_3073803944124589155) {
  H_mod_fun(state, out_3073803944124589155);
}
void pose_f_fun(double *state, double dt, double *out_2040415302563733794) {
  f_fun(state,  dt, out_2040415302563733794);
}
void pose_F_fun(double *state, double dt, double *out_5632339988251977988) {
  F_fun(state,  dt, out_5632339988251977988);
}
void pose_h_4(double *state, double *unused, double *out_1626469795642219184) {
  h_4(state, unused, out_1626469795642219184);
}
void pose_H_4(double *state, double *unused, double *out_2078714440914491580) {
  H_4(state, unused, out_2078714440914491580);
}
void pose_h_10(double *state, double *unused, double *out_55903748684044464) {
  h_10(state, unused, out_55903748684044464);
}
void pose_H_10(double *state, double *unused, double *out_6268991071525744042) {
  H_10(state, unused, out_6268991071525744042);
}
void pose_h_13(double *state, double *unused, double *out_7503537591462324240) {
  h_13(state, unused, out_7503537591462324240);
}
void pose_H_13(double *state, double *unused, double *out_1755041022388032444) {
  H_13(state, unused, out_1755041022388032444);
}
void pose_h_14(double *state, double *unused, double *out_2772033354521973483) {
  h_14(state, unused, out_2772033354521973483);
}
void pose_H_14(double *state, double *unused, double *out_1004073991380880716) {
  H_14(state, unused, out_1004073991380880716);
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
