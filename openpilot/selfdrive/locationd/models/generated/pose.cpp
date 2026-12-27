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
void err_fun(double *nom_x, double *delta_x, double *out_1589697277853998242) {
   out_1589697277853998242[0] = delta_x[0] + nom_x[0];
   out_1589697277853998242[1] = delta_x[1] + nom_x[1];
   out_1589697277853998242[2] = delta_x[2] + nom_x[2];
   out_1589697277853998242[3] = delta_x[3] + nom_x[3];
   out_1589697277853998242[4] = delta_x[4] + nom_x[4];
   out_1589697277853998242[5] = delta_x[5] + nom_x[5];
   out_1589697277853998242[6] = delta_x[6] + nom_x[6];
   out_1589697277853998242[7] = delta_x[7] + nom_x[7];
   out_1589697277853998242[8] = delta_x[8] + nom_x[8];
   out_1589697277853998242[9] = delta_x[9] + nom_x[9];
   out_1589697277853998242[10] = delta_x[10] + nom_x[10];
   out_1589697277853998242[11] = delta_x[11] + nom_x[11];
   out_1589697277853998242[12] = delta_x[12] + nom_x[12];
   out_1589697277853998242[13] = delta_x[13] + nom_x[13];
   out_1589697277853998242[14] = delta_x[14] + nom_x[14];
   out_1589697277853998242[15] = delta_x[15] + nom_x[15];
   out_1589697277853998242[16] = delta_x[16] + nom_x[16];
   out_1589697277853998242[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_3457364781121344120) {
   out_3457364781121344120[0] = -nom_x[0] + true_x[0];
   out_3457364781121344120[1] = -nom_x[1] + true_x[1];
   out_3457364781121344120[2] = -nom_x[2] + true_x[2];
   out_3457364781121344120[3] = -nom_x[3] + true_x[3];
   out_3457364781121344120[4] = -nom_x[4] + true_x[4];
   out_3457364781121344120[5] = -nom_x[5] + true_x[5];
   out_3457364781121344120[6] = -nom_x[6] + true_x[6];
   out_3457364781121344120[7] = -nom_x[7] + true_x[7];
   out_3457364781121344120[8] = -nom_x[8] + true_x[8];
   out_3457364781121344120[9] = -nom_x[9] + true_x[9];
   out_3457364781121344120[10] = -nom_x[10] + true_x[10];
   out_3457364781121344120[11] = -nom_x[11] + true_x[11];
   out_3457364781121344120[12] = -nom_x[12] + true_x[12];
   out_3457364781121344120[13] = -nom_x[13] + true_x[13];
   out_3457364781121344120[14] = -nom_x[14] + true_x[14];
   out_3457364781121344120[15] = -nom_x[15] + true_x[15];
   out_3457364781121344120[16] = -nom_x[16] + true_x[16];
   out_3457364781121344120[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_3379468287080003591) {
   out_3379468287080003591[0] = 1.0;
   out_3379468287080003591[1] = 0.0;
   out_3379468287080003591[2] = 0.0;
   out_3379468287080003591[3] = 0.0;
   out_3379468287080003591[4] = 0.0;
   out_3379468287080003591[5] = 0.0;
   out_3379468287080003591[6] = 0.0;
   out_3379468287080003591[7] = 0.0;
   out_3379468287080003591[8] = 0.0;
   out_3379468287080003591[9] = 0.0;
   out_3379468287080003591[10] = 0.0;
   out_3379468287080003591[11] = 0.0;
   out_3379468287080003591[12] = 0.0;
   out_3379468287080003591[13] = 0.0;
   out_3379468287080003591[14] = 0.0;
   out_3379468287080003591[15] = 0.0;
   out_3379468287080003591[16] = 0.0;
   out_3379468287080003591[17] = 0.0;
   out_3379468287080003591[18] = 0.0;
   out_3379468287080003591[19] = 1.0;
   out_3379468287080003591[20] = 0.0;
   out_3379468287080003591[21] = 0.0;
   out_3379468287080003591[22] = 0.0;
   out_3379468287080003591[23] = 0.0;
   out_3379468287080003591[24] = 0.0;
   out_3379468287080003591[25] = 0.0;
   out_3379468287080003591[26] = 0.0;
   out_3379468287080003591[27] = 0.0;
   out_3379468287080003591[28] = 0.0;
   out_3379468287080003591[29] = 0.0;
   out_3379468287080003591[30] = 0.0;
   out_3379468287080003591[31] = 0.0;
   out_3379468287080003591[32] = 0.0;
   out_3379468287080003591[33] = 0.0;
   out_3379468287080003591[34] = 0.0;
   out_3379468287080003591[35] = 0.0;
   out_3379468287080003591[36] = 0.0;
   out_3379468287080003591[37] = 0.0;
   out_3379468287080003591[38] = 1.0;
   out_3379468287080003591[39] = 0.0;
   out_3379468287080003591[40] = 0.0;
   out_3379468287080003591[41] = 0.0;
   out_3379468287080003591[42] = 0.0;
   out_3379468287080003591[43] = 0.0;
   out_3379468287080003591[44] = 0.0;
   out_3379468287080003591[45] = 0.0;
   out_3379468287080003591[46] = 0.0;
   out_3379468287080003591[47] = 0.0;
   out_3379468287080003591[48] = 0.0;
   out_3379468287080003591[49] = 0.0;
   out_3379468287080003591[50] = 0.0;
   out_3379468287080003591[51] = 0.0;
   out_3379468287080003591[52] = 0.0;
   out_3379468287080003591[53] = 0.0;
   out_3379468287080003591[54] = 0.0;
   out_3379468287080003591[55] = 0.0;
   out_3379468287080003591[56] = 0.0;
   out_3379468287080003591[57] = 1.0;
   out_3379468287080003591[58] = 0.0;
   out_3379468287080003591[59] = 0.0;
   out_3379468287080003591[60] = 0.0;
   out_3379468287080003591[61] = 0.0;
   out_3379468287080003591[62] = 0.0;
   out_3379468287080003591[63] = 0.0;
   out_3379468287080003591[64] = 0.0;
   out_3379468287080003591[65] = 0.0;
   out_3379468287080003591[66] = 0.0;
   out_3379468287080003591[67] = 0.0;
   out_3379468287080003591[68] = 0.0;
   out_3379468287080003591[69] = 0.0;
   out_3379468287080003591[70] = 0.0;
   out_3379468287080003591[71] = 0.0;
   out_3379468287080003591[72] = 0.0;
   out_3379468287080003591[73] = 0.0;
   out_3379468287080003591[74] = 0.0;
   out_3379468287080003591[75] = 0.0;
   out_3379468287080003591[76] = 1.0;
   out_3379468287080003591[77] = 0.0;
   out_3379468287080003591[78] = 0.0;
   out_3379468287080003591[79] = 0.0;
   out_3379468287080003591[80] = 0.0;
   out_3379468287080003591[81] = 0.0;
   out_3379468287080003591[82] = 0.0;
   out_3379468287080003591[83] = 0.0;
   out_3379468287080003591[84] = 0.0;
   out_3379468287080003591[85] = 0.0;
   out_3379468287080003591[86] = 0.0;
   out_3379468287080003591[87] = 0.0;
   out_3379468287080003591[88] = 0.0;
   out_3379468287080003591[89] = 0.0;
   out_3379468287080003591[90] = 0.0;
   out_3379468287080003591[91] = 0.0;
   out_3379468287080003591[92] = 0.0;
   out_3379468287080003591[93] = 0.0;
   out_3379468287080003591[94] = 0.0;
   out_3379468287080003591[95] = 1.0;
   out_3379468287080003591[96] = 0.0;
   out_3379468287080003591[97] = 0.0;
   out_3379468287080003591[98] = 0.0;
   out_3379468287080003591[99] = 0.0;
   out_3379468287080003591[100] = 0.0;
   out_3379468287080003591[101] = 0.0;
   out_3379468287080003591[102] = 0.0;
   out_3379468287080003591[103] = 0.0;
   out_3379468287080003591[104] = 0.0;
   out_3379468287080003591[105] = 0.0;
   out_3379468287080003591[106] = 0.0;
   out_3379468287080003591[107] = 0.0;
   out_3379468287080003591[108] = 0.0;
   out_3379468287080003591[109] = 0.0;
   out_3379468287080003591[110] = 0.0;
   out_3379468287080003591[111] = 0.0;
   out_3379468287080003591[112] = 0.0;
   out_3379468287080003591[113] = 0.0;
   out_3379468287080003591[114] = 1.0;
   out_3379468287080003591[115] = 0.0;
   out_3379468287080003591[116] = 0.0;
   out_3379468287080003591[117] = 0.0;
   out_3379468287080003591[118] = 0.0;
   out_3379468287080003591[119] = 0.0;
   out_3379468287080003591[120] = 0.0;
   out_3379468287080003591[121] = 0.0;
   out_3379468287080003591[122] = 0.0;
   out_3379468287080003591[123] = 0.0;
   out_3379468287080003591[124] = 0.0;
   out_3379468287080003591[125] = 0.0;
   out_3379468287080003591[126] = 0.0;
   out_3379468287080003591[127] = 0.0;
   out_3379468287080003591[128] = 0.0;
   out_3379468287080003591[129] = 0.0;
   out_3379468287080003591[130] = 0.0;
   out_3379468287080003591[131] = 0.0;
   out_3379468287080003591[132] = 0.0;
   out_3379468287080003591[133] = 1.0;
   out_3379468287080003591[134] = 0.0;
   out_3379468287080003591[135] = 0.0;
   out_3379468287080003591[136] = 0.0;
   out_3379468287080003591[137] = 0.0;
   out_3379468287080003591[138] = 0.0;
   out_3379468287080003591[139] = 0.0;
   out_3379468287080003591[140] = 0.0;
   out_3379468287080003591[141] = 0.0;
   out_3379468287080003591[142] = 0.0;
   out_3379468287080003591[143] = 0.0;
   out_3379468287080003591[144] = 0.0;
   out_3379468287080003591[145] = 0.0;
   out_3379468287080003591[146] = 0.0;
   out_3379468287080003591[147] = 0.0;
   out_3379468287080003591[148] = 0.0;
   out_3379468287080003591[149] = 0.0;
   out_3379468287080003591[150] = 0.0;
   out_3379468287080003591[151] = 0.0;
   out_3379468287080003591[152] = 1.0;
   out_3379468287080003591[153] = 0.0;
   out_3379468287080003591[154] = 0.0;
   out_3379468287080003591[155] = 0.0;
   out_3379468287080003591[156] = 0.0;
   out_3379468287080003591[157] = 0.0;
   out_3379468287080003591[158] = 0.0;
   out_3379468287080003591[159] = 0.0;
   out_3379468287080003591[160] = 0.0;
   out_3379468287080003591[161] = 0.0;
   out_3379468287080003591[162] = 0.0;
   out_3379468287080003591[163] = 0.0;
   out_3379468287080003591[164] = 0.0;
   out_3379468287080003591[165] = 0.0;
   out_3379468287080003591[166] = 0.0;
   out_3379468287080003591[167] = 0.0;
   out_3379468287080003591[168] = 0.0;
   out_3379468287080003591[169] = 0.0;
   out_3379468287080003591[170] = 0.0;
   out_3379468287080003591[171] = 1.0;
   out_3379468287080003591[172] = 0.0;
   out_3379468287080003591[173] = 0.0;
   out_3379468287080003591[174] = 0.0;
   out_3379468287080003591[175] = 0.0;
   out_3379468287080003591[176] = 0.0;
   out_3379468287080003591[177] = 0.0;
   out_3379468287080003591[178] = 0.0;
   out_3379468287080003591[179] = 0.0;
   out_3379468287080003591[180] = 0.0;
   out_3379468287080003591[181] = 0.0;
   out_3379468287080003591[182] = 0.0;
   out_3379468287080003591[183] = 0.0;
   out_3379468287080003591[184] = 0.0;
   out_3379468287080003591[185] = 0.0;
   out_3379468287080003591[186] = 0.0;
   out_3379468287080003591[187] = 0.0;
   out_3379468287080003591[188] = 0.0;
   out_3379468287080003591[189] = 0.0;
   out_3379468287080003591[190] = 1.0;
   out_3379468287080003591[191] = 0.0;
   out_3379468287080003591[192] = 0.0;
   out_3379468287080003591[193] = 0.0;
   out_3379468287080003591[194] = 0.0;
   out_3379468287080003591[195] = 0.0;
   out_3379468287080003591[196] = 0.0;
   out_3379468287080003591[197] = 0.0;
   out_3379468287080003591[198] = 0.0;
   out_3379468287080003591[199] = 0.0;
   out_3379468287080003591[200] = 0.0;
   out_3379468287080003591[201] = 0.0;
   out_3379468287080003591[202] = 0.0;
   out_3379468287080003591[203] = 0.0;
   out_3379468287080003591[204] = 0.0;
   out_3379468287080003591[205] = 0.0;
   out_3379468287080003591[206] = 0.0;
   out_3379468287080003591[207] = 0.0;
   out_3379468287080003591[208] = 0.0;
   out_3379468287080003591[209] = 1.0;
   out_3379468287080003591[210] = 0.0;
   out_3379468287080003591[211] = 0.0;
   out_3379468287080003591[212] = 0.0;
   out_3379468287080003591[213] = 0.0;
   out_3379468287080003591[214] = 0.0;
   out_3379468287080003591[215] = 0.0;
   out_3379468287080003591[216] = 0.0;
   out_3379468287080003591[217] = 0.0;
   out_3379468287080003591[218] = 0.0;
   out_3379468287080003591[219] = 0.0;
   out_3379468287080003591[220] = 0.0;
   out_3379468287080003591[221] = 0.0;
   out_3379468287080003591[222] = 0.0;
   out_3379468287080003591[223] = 0.0;
   out_3379468287080003591[224] = 0.0;
   out_3379468287080003591[225] = 0.0;
   out_3379468287080003591[226] = 0.0;
   out_3379468287080003591[227] = 0.0;
   out_3379468287080003591[228] = 1.0;
   out_3379468287080003591[229] = 0.0;
   out_3379468287080003591[230] = 0.0;
   out_3379468287080003591[231] = 0.0;
   out_3379468287080003591[232] = 0.0;
   out_3379468287080003591[233] = 0.0;
   out_3379468287080003591[234] = 0.0;
   out_3379468287080003591[235] = 0.0;
   out_3379468287080003591[236] = 0.0;
   out_3379468287080003591[237] = 0.0;
   out_3379468287080003591[238] = 0.0;
   out_3379468287080003591[239] = 0.0;
   out_3379468287080003591[240] = 0.0;
   out_3379468287080003591[241] = 0.0;
   out_3379468287080003591[242] = 0.0;
   out_3379468287080003591[243] = 0.0;
   out_3379468287080003591[244] = 0.0;
   out_3379468287080003591[245] = 0.0;
   out_3379468287080003591[246] = 0.0;
   out_3379468287080003591[247] = 1.0;
   out_3379468287080003591[248] = 0.0;
   out_3379468287080003591[249] = 0.0;
   out_3379468287080003591[250] = 0.0;
   out_3379468287080003591[251] = 0.0;
   out_3379468287080003591[252] = 0.0;
   out_3379468287080003591[253] = 0.0;
   out_3379468287080003591[254] = 0.0;
   out_3379468287080003591[255] = 0.0;
   out_3379468287080003591[256] = 0.0;
   out_3379468287080003591[257] = 0.0;
   out_3379468287080003591[258] = 0.0;
   out_3379468287080003591[259] = 0.0;
   out_3379468287080003591[260] = 0.0;
   out_3379468287080003591[261] = 0.0;
   out_3379468287080003591[262] = 0.0;
   out_3379468287080003591[263] = 0.0;
   out_3379468287080003591[264] = 0.0;
   out_3379468287080003591[265] = 0.0;
   out_3379468287080003591[266] = 1.0;
   out_3379468287080003591[267] = 0.0;
   out_3379468287080003591[268] = 0.0;
   out_3379468287080003591[269] = 0.0;
   out_3379468287080003591[270] = 0.0;
   out_3379468287080003591[271] = 0.0;
   out_3379468287080003591[272] = 0.0;
   out_3379468287080003591[273] = 0.0;
   out_3379468287080003591[274] = 0.0;
   out_3379468287080003591[275] = 0.0;
   out_3379468287080003591[276] = 0.0;
   out_3379468287080003591[277] = 0.0;
   out_3379468287080003591[278] = 0.0;
   out_3379468287080003591[279] = 0.0;
   out_3379468287080003591[280] = 0.0;
   out_3379468287080003591[281] = 0.0;
   out_3379468287080003591[282] = 0.0;
   out_3379468287080003591[283] = 0.0;
   out_3379468287080003591[284] = 0.0;
   out_3379468287080003591[285] = 1.0;
   out_3379468287080003591[286] = 0.0;
   out_3379468287080003591[287] = 0.0;
   out_3379468287080003591[288] = 0.0;
   out_3379468287080003591[289] = 0.0;
   out_3379468287080003591[290] = 0.0;
   out_3379468287080003591[291] = 0.0;
   out_3379468287080003591[292] = 0.0;
   out_3379468287080003591[293] = 0.0;
   out_3379468287080003591[294] = 0.0;
   out_3379468287080003591[295] = 0.0;
   out_3379468287080003591[296] = 0.0;
   out_3379468287080003591[297] = 0.0;
   out_3379468287080003591[298] = 0.0;
   out_3379468287080003591[299] = 0.0;
   out_3379468287080003591[300] = 0.0;
   out_3379468287080003591[301] = 0.0;
   out_3379468287080003591[302] = 0.0;
   out_3379468287080003591[303] = 0.0;
   out_3379468287080003591[304] = 1.0;
   out_3379468287080003591[305] = 0.0;
   out_3379468287080003591[306] = 0.0;
   out_3379468287080003591[307] = 0.0;
   out_3379468287080003591[308] = 0.0;
   out_3379468287080003591[309] = 0.0;
   out_3379468287080003591[310] = 0.0;
   out_3379468287080003591[311] = 0.0;
   out_3379468287080003591[312] = 0.0;
   out_3379468287080003591[313] = 0.0;
   out_3379468287080003591[314] = 0.0;
   out_3379468287080003591[315] = 0.0;
   out_3379468287080003591[316] = 0.0;
   out_3379468287080003591[317] = 0.0;
   out_3379468287080003591[318] = 0.0;
   out_3379468287080003591[319] = 0.0;
   out_3379468287080003591[320] = 0.0;
   out_3379468287080003591[321] = 0.0;
   out_3379468287080003591[322] = 0.0;
   out_3379468287080003591[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_2011945001812704732) {
   out_2011945001812704732[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_2011945001812704732[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_2011945001812704732[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_2011945001812704732[3] = dt*state[12] + state[3];
   out_2011945001812704732[4] = dt*state[13] + state[4];
   out_2011945001812704732[5] = dt*state[14] + state[5];
   out_2011945001812704732[6] = state[6];
   out_2011945001812704732[7] = state[7];
   out_2011945001812704732[8] = state[8];
   out_2011945001812704732[9] = state[9];
   out_2011945001812704732[10] = state[10];
   out_2011945001812704732[11] = state[11];
   out_2011945001812704732[12] = state[12];
   out_2011945001812704732[13] = state[13];
   out_2011945001812704732[14] = state[14];
   out_2011945001812704732[15] = state[15];
   out_2011945001812704732[16] = state[16];
   out_2011945001812704732[17] = state[17];
}
void F_fun(double *state, double dt, double *out_6614841611086795745) {
   out_6614841611086795745[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6614841611086795745[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6614841611086795745[2] = 0;
   out_6614841611086795745[3] = 0;
   out_6614841611086795745[4] = 0;
   out_6614841611086795745[5] = 0;
   out_6614841611086795745[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6614841611086795745[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6614841611086795745[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6614841611086795745[9] = 0;
   out_6614841611086795745[10] = 0;
   out_6614841611086795745[11] = 0;
   out_6614841611086795745[12] = 0;
   out_6614841611086795745[13] = 0;
   out_6614841611086795745[14] = 0;
   out_6614841611086795745[15] = 0;
   out_6614841611086795745[16] = 0;
   out_6614841611086795745[17] = 0;
   out_6614841611086795745[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_6614841611086795745[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_6614841611086795745[20] = 0;
   out_6614841611086795745[21] = 0;
   out_6614841611086795745[22] = 0;
   out_6614841611086795745[23] = 0;
   out_6614841611086795745[24] = 0;
   out_6614841611086795745[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_6614841611086795745[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_6614841611086795745[27] = 0;
   out_6614841611086795745[28] = 0;
   out_6614841611086795745[29] = 0;
   out_6614841611086795745[30] = 0;
   out_6614841611086795745[31] = 0;
   out_6614841611086795745[32] = 0;
   out_6614841611086795745[33] = 0;
   out_6614841611086795745[34] = 0;
   out_6614841611086795745[35] = 0;
   out_6614841611086795745[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6614841611086795745[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6614841611086795745[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6614841611086795745[39] = 0;
   out_6614841611086795745[40] = 0;
   out_6614841611086795745[41] = 0;
   out_6614841611086795745[42] = 0;
   out_6614841611086795745[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6614841611086795745[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6614841611086795745[45] = 0;
   out_6614841611086795745[46] = 0;
   out_6614841611086795745[47] = 0;
   out_6614841611086795745[48] = 0;
   out_6614841611086795745[49] = 0;
   out_6614841611086795745[50] = 0;
   out_6614841611086795745[51] = 0;
   out_6614841611086795745[52] = 0;
   out_6614841611086795745[53] = 0;
   out_6614841611086795745[54] = 0;
   out_6614841611086795745[55] = 0;
   out_6614841611086795745[56] = 0;
   out_6614841611086795745[57] = 1;
   out_6614841611086795745[58] = 0;
   out_6614841611086795745[59] = 0;
   out_6614841611086795745[60] = 0;
   out_6614841611086795745[61] = 0;
   out_6614841611086795745[62] = 0;
   out_6614841611086795745[63] = 0;
   out_6614841611086795745[64] = 0;
   out_6614841611086795745[65] = 0;
   out_6614841611086795745[66] = dt;
   out_6614841611086795745[67] = 0;
   out_6614841611086795745[68] = 0;
   out_6614841611086795745[69] = 0;
   out_6614841611086795745[70] = 0;
   out_6614841611086795745[71] = 0;
   out_6614841611086795745[72] = 0;
   out_6614841611086795745[73] = 0;
   out_6614841611086795745[74] = 0;
   out_6614841611086795745[75] = 0;
   out_6614841611086795745[76] = 1;
   out_6614841611086795745[77] = 0;
   out_6614841611086795745[78] = 0;
   out_6614841611086795745[79] = 0;
   out_6614841611086795745[80] = 0;
   out_6614841611086795745[81] = 0;
   out_6614841611086795745[82] = 0;
   out_6614841611086795745[83] = 0;
   out_6614841611086795745[84] = 0;
   out_6614841611086795745[85] = dt;
   out_6614841611086795745[86] = 0;
   out_6614841611086795745[87] = 0;
   out_6614841611086795745[88] = 0;
   out_6614841611086795745[89] = 0;
   out_6614841611086795745[90] = 0;
   out_6614841611086795745[91] = 0;
   out_6614841611086795745[92] = 0;
   out_6614841611086795745[93] = 0;
   out_6614841611086795745[94] = 0;
   out_6614841611086795745[95] = 1;
   out_6614841611086795745[96] = 0;
   out_6614841611086795745[97] = 0;
   out_6614841611086795745[98] = 0;
   out_6614841611086795745[99] = 0;
   out_6614841611086795745[100] = 0;
   out_6614841611086795745[101] = 0;
   out_6614841611086795745[102] = 0;
   out_6614841611086795745[103] = 0;
   out_6614841611086795745[104] = dt;
   out_6614841611086795745[105] = 0;
   out_6614841611086795745[106] = 0;
   out_6614841611086795745[107] = 0;
   out_6614841611086795745[108] = 0;
   out_6614841611086795745[109] = 0;
   out_6614841611086795745[110] = 0;
   out_6614841611086795745[111] = 0;
   out_6614841611086795745[112] = 0;
   out_6614841611086795745[113] = 0;
   out_6614841611086795745[114] = 1;
   out_6614841611086795745[115] = 0;
   out_6614841611086795745[116] = 0;
   out_6614841611086795745[117] = 0;
   out_6614841611086795745[118] = 0;
   out_6614841611086795745[119] = 0;
   out_6614841611086795745[120] = 0;
   out_6614841611086795745[121] = 0;
   out_6614841611086795745[122] = 0;
   out_6614841611086795745[123] = 0;
   out_6614841611086795745[124] = 0;
   out_6614841611086795745[125] = 0;
   out_6614841611086795745[126] = 0;
   out_6614841611086795745[127] = 0;
   out_6614841611086795745[128] = 0;
   out_6614841611086795745[129] = 0;
   out_6614841611086795745[130] = 0;
   out_6614841611086795745[131] = 0;
   out_6614841611086795745[132] = 0;
   out_6614841611086795745[133] = 1;
   out_6614841611086795745[134] = 0;
   out_6614841611086795745[135] = 0;
   out_6614841611086795745[136] = 0;
   out_6614841611086795745[137] = 0;
   out_6614841611086795745[138] = 0;
   out_6614841611086795745[139] = 0;
   out_6614841611086795745[140] = 0;
   out_6614841611086795745[141] = 0;
   out_6614841611086795745[142] = 0;
   out_6614841611086795745[143] = 0;
   out_6614841611086795745[144] = 0;
   out_6614841611086795745[145] = 0;
   out_6614841611086795745[146] = 0;
   out_6614841611086795745[147] = 0;
   out_6614841611086795745[148] = 0;
   out_6614841611086795745[149] = 0;
   out_6614841611086795745[150] = 0;
   out_6614841611086795745[151] = 0;
   out_6614841611086795745[152] = 1;
   out_6614841611086795745[153] = 0;
   out_6614841611086795745[154] = 0;
   out_6614841611086795745[155] = 0;
   out_6614841611086795745[156] = 0;
   out_6614841611086795745[157] = 0;
   out_6614841611086795745[158] = 0;
   out_6614841611086795745[159] = 0;
   out_6614841611086795745[160] = 0;
   out_6614841611086795745[161] = 0;
   out_6614841611086795745[162] = 0;
   out_6614841611086795745[163] = 0;
   out_6614841611086795745[164] = 0;
   out_6614841611086795745[165] = 0;
   out_6614841611086795745[166] = 0;
   out_6614841611086795745[167] = 0;
   out_6614841611086795745[168] = 0;
   out_6614841611086795745[169] = 0;
   out_6614841611086795745[170] = 0;
   out_6614841611086795745[171] = 1;
   out_6614841611086795745[172] = 0;
   out_6614841611086795745[173] = 0;
   out_6614841611086795745[174] = 0;
   out_6614841611086795745[175] = 0;
   out_6614841611086795745[176] = 0;
   out_6614841611086795745[177] = 0;
   out_6614841611086795745[178] = 0;
   out_6614841611086795745[179] = 0;
   out_6614841611086795745[180] = 0;
   out_6614841611086795745[181] = 0;
   out_6614841611086795745[182] = 0;
   out_6614841611086795745[183] = 0;
   out_6614841611086795745[184] = 0;
   out_6614841611086795745[185] = 0;
   out_6614841611086795745[186] = 0;
   out_6614841611086795745[187] = 0;
   out_6614841611086795745[188] = 0;
   out_6614841611086795745[189] = 0;
   out_6614841611086795745[190] = 1;
   out_6614841611086795745[191] = 0;
   out_6614841611086795745[192] = 0;
   out_6614841611086795745[193] = 0;
   out_6614841611086795745[194] = 0;
   out_6614841611086795745[195] = 0;
   out_6614841611086795745[196] = 0;
   out_6614841611086795745[197] = 0;
   out_6614841611086795745[198] = 0;
   out_6614841611086795745[199] = 0;
   out_6614841611086795745[200] = 0;
   out_6614841611086795745[201] = 0;
   out_6614841611086795745[202] = 0;
   out_6614841611086795745[203] = 0;
   out_6614841611086795745[204] = 0;
   out_6614841611086795745[205] = 0;
   out_6614841611086795745[206] = 0;
   out_6614841611086795745[207] = 0;
   out_6614841611086795745[208] = 0;
   out_6614841611086795745[209] = 1;
   out_6614841611086795745[210] = 0;
   out_6614841611086795745[211] = 0;
   out_6614841611086795745[212] = 0;
   out_6614841611086795745[213] = 0;
   out_6614841611086795745[214] = 0;
   out_6614841611086795745[215] = 0;
   out_6614841611086795745[216] = 0;
   out_6614841611086795745[217] = 0;
   out_6614841611086795745[218] = 0;
   out_6614841611086795745[219] = 0;
   out_6614841611086795745[220] = 0;
   out_6614841611086795745[221] = 0;
   out_6614841611086795745[222] = 0;
   out_6614841611086795745[223] = 0;
   out_6614841611086795745[224] = 0;
   out_6614841611086795745[225] = 0;
   out_6614841611086795745[226] = 0;
   out_6614841611086795745[227] = 0;
   out_6614841611086795745[228] = 1;
   out_6614841611086795745[229] = 0;
   out_6614841611086795745[230] = 0;
   out_6614841611086795745[231] = 0;
   out_6614841611086795745[232] = 0;
   out_6614841611086795745[233] = 0;
   out_6614841611086795745[234] = 0;
   out_6614841611086795745[235] = 0;
   out_6614841611086795745[236] = 0;
   out_6614841611086795745[237] = 0;
   out_6614841611086795745[238] = 0;
   out_6614841611086795745[239] = 0;
   out_6614841611086795745[240] = 0;
   out_6614841611086795745[241] = 0;
   out_6614841611086795745[242] = 0;
   out_6614841611086795745[243] = 0;
   out_6614841611086795745[244] = 0;
   out_6614841611086795745[245] = 0;
   out_6614841611086795745[246] = 0;
   out_6614841611086795745[247] = 1;
   out_6614841611086795745[248] = 0;
   out_6614841611086795745[249] = 0;
   out_6614841611086795745[250] = 0;
   out_6614841611086795745[251] = 0;
   out_6614841611086795745[252] = 0;
   out_6614841611086795745[253] = 0;
   out_6614841611086795745[254] = 0;
   out_6614841611086795745[255] = 0;
   out_6614841611086795745[256] = 0;
   out_6614841611086795745[257] = 0;
   out_6614841611086795745[258] = 0;
   out_6614841611086795745[259] = 0;
   out_6614841611086795745[260] = 0;
   out_6614841611086795745[261] = 0;
   out_6614841611086795745[262] = 0;
   out_6614841611086795745[263] = 0;
   out_6614841611086795745[264] = 0;
   out_6614841611086795745[265] = 0;
   out_6614841611086795745[266] = 1;
   out_6614841611086795745[267] = 0;
   out_6614841611086795745[268] = 0;
   out_6614841611086795745[269] = 0;
   out_6614841611086795745[270] = 0;
   out_6614841611086795745[271] = 0;
   out_6614841611086795745[272] = 0;
   out_6614841611086795745[273] = 0;
   out_6614841611086795745[274] = 0;
   out_6614841611086795745[275] = 0;
   out_6614841611086795745[276] = 0;
   out_6614841611086795745[277] = 0;
   out_6614841611086795745[278] = 0;
   out_6614841611086795745[279] = 0;
   out_6614841611086795745[280] = 0;
   out_6614841611086795745[281] = 0;
   out_6614841611086795745[282] = 0;
   out_6614841611086795745[283] = 0;
   out_6614841611086795745[284] = 0;
   out_6614841611086795745[285] = 1;
   out_6614841611086795745[286] = 0;
   out_6614841611086795745[287] = 0;
   out_6614841611086795745[288] = 0;
   out_6614841611086795745[289] = 0;
   out_6614841611086795745[290] = 0;
   out_6614841611086795745[291] = 0;
   out_6614841611086795745[292] = 0;
   out_6614841611086795745[293] = 0;
   out_6614841611086795745[294] = 0;
   out_6614841611086795745[295] = 0;
   out_6614841611086795745[296] = 0;
   out_6614841611086795745[297] = 0;
   out_6614841611086795745[298] = 0;
   out_6614841611086795745[299] = 0;
   out_6614841611086795745[300] = 0;
   out_6614841611086795745[301] = 0;
   out_6614841611086795745[302] = 0;
   out_6614841611086795745[303] = 0;
   out_6614841611086795745[304] = 1;
   out_6614841611086795745[305] = 0;
   out_6614841611086795745[306] = 0;
   out_6614841611086795745[307] = 0;
   out_6614841611086795745[308] = 0;
   out_6614841611086795745[309] = 0;
   out_6614841611086795745[310] = 0;
   out_6614841611086795745[311] = 0;
   out_6614841611086795745[312] = 0;
   out_6614841611086795745[313] = 0;
   out_6614841611086795745[314] = 0;
   out_6614841611086795745[315] = 0;
   out_6614841611086795745[316] = 0;
   out_6614841611086795745[317] = 0;
   out_6614841611086795745[318] = 0;
   out_6614841611086795745[319] = 0;
   out_6614841611086795745[320] = 0;
   out_6614841611086795745[321] = 0;
   out_6614841611086795745[322] = 0;
   out_6614841611086795745[323] = 1;
}
void h_4(double *state, double *unused, double *out_3719962410212591294) {
   out_3719962410212591294[0] = state[6] + state[9];
   out_3719962410212591294[1] = state[7] + state[10];
   out_3719962410212591294[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_1773050097959077144) {
   out_1773050097959077144[0] = 0;
   out_1773050097959077144[1] = 0;
   out_1773050097959077144[2] = 0;
   out_1773050097959077144[3] = 0;
   out_1773050097959077144[4] = 0;
   out_1773050097959077144[5] = 0;
   out_1773050097959077144[6] = 1;
   out_1773050097959077144[7] = 0;
   out_1773050097959077144[8] = 0;
   out_1773050097959077144[9] = 1;
   out_1773050097959077144[10] = 0;
   out_1773050097959077144[11] = 0;
   out_1773050097959077144[12] = 0;
   out_1773050097959077144[13] = 0;
   out_1773050097959077144[14] = 0;
   out_1773050097959077144[15] = 0;
   out_1773050097959077144[16] = 0;
   out_1773050097959077144[17] = 0;
   out_1773050097959077144[18] = 0;
   out_1773050097959077144[19] = 0;
   out_1773050097959077144[20] = 0;
   out_1773050097959077144[21] = 0;
   out_1773050097959077144[22] = 0;
   out_1773050097959077144[23] = 0;
   out_1773050097959077144[24] = 0;
   out_1773050097959077144[25] = 1;
   out_1773050097959077144[26] = 0;
   out_1773050097959077144[27] = 0;
   out_1773050097959077144[28] = 1;
   out_1773050097959077144[29] = 0;
   out_1773050097959077144[30] = 0;
   out_1773050097959077144[31] = 0;
   out_1773050097959077144[32] = 0;
   out_1773050097959077144[33] = 0;
   out_1773050097959077144[34] = 0;
   out_1773050097959077144[35] = 0;
   out_1773050097959077144[36] = 0;
   out_1773050097959077144[37] = 0;
   out_1773050097959077144[38] = 0;
   out_1773050097959077144[39] = 0;
   out_1773050097959077144[40] = 0;
   out_1773050097959077144[41] = 0;
   out_1773050097959077144[42] = 0;
   out_1773050097959077144[43] = 0;
   out_1773050097959077144[44] = 1;
   out_1773050097959077144[45] = 0;
   out_1773050097959077144[46] = 0;
   out_1773050097959077144[47] = 1;
   out_1773050097959077144[48] = 0;
   out_1773050097959077144[49] = 0;
   out_1773050097959077144[50] = 0;
   out_1773050097959077144[51] = 0;
   out_1773050097959077144[52] = 0;
   out_1773050097959077144[53] = 0;
}
void h_10(double *state, double *unused, double *out_5262520570011586669) {
   out_5262520570011586669[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_5262520570011586669[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_5262520570011586669[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_3353872335058944553) {
   out_3353872335058944553[0] = 0;
   out_3353872335058944553[1] = 9.8100000000000005*cos(state[1]);
   out_3353872335058944553[2] = 0;
   out_3353872335058944553[3] = 0;
   out_3353872335058944553[4] = -state[8];
   out_3353872335058944553[5] = state[7];
   out_3353872335058944553[6] = 0;
   out_3353872335058944553[7] = state[5];
   out_3353872335058944553[8] = -state[4];
   out_3353872335058944553[9] = 0;
   out_3353872335058944553[10] = 0;
   out_3353872335058944553[11] = 0;
   out_3353872335058944553[12] = 1;
   out_3353872335058944553[13] = 0;
   out_3353872335058944553[14] = 0;
   out_3353872335058944553[15] = 1;
   out_3353872335058944553[16] = 0;
   out_3353872335058944553[17] = 0;
   out_3353872335058944553[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_3353872335058944553[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_3353872335058944553[20] = 0;
   out_3353872335058944553[21] = state[8];
   out_3353872335058944553[22] = 0;
   out_3353872335058944553[23] = -state[6];
   out_3353872335058944553[24] = -state[5];
   out_3353872335058944553[25] = 0;
   out_3353872335058944553[26] = state[3];
   out_3353872335058944553[27] = 0;
   out_3353872335058944553[28] = 0;
   out_3353872335058944553[29] = 0;
   out_3353872335058944553[30] = 0;
   out_3353872335058944553[31] = 1;
   out_3353872335058944553[32] = 0;
   out_3353872335058944553[33] = 0;
   out_3353872335058944553[34] = 1;
   out_3353872335058944553[35] = 0;
   out_3353872335058944553[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_3353872335058944553[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_3353872335058944553[38] = 0;
   out_3353872335058944553[39] = -state[7];
   out_3353872335058944553[40] = state[6];
   out_3353872335058944553[41] = 0;
   out_3353872335058944553[42] = state[4];
   out_3353872335058944553[43] = -state[3];
   out_3353872335058944553[44] = 0;
   out_3353872335058944553[45] = 0;
   out_3353872335058944553[46] = 0;
   out_3353872335058944553[47] = 0;
   out_3353872335058944553[48] = 0;
   out_3353872335058944553[49] = 0;
   out_3353872335058944553[50] = 1;
   out_3353872335058944553[51] = 0;
   out_3353872335058944553[52] = 0;
   out_3353872335058944553[53] = 1;
}
void h_13(double *state, double *unused, double *out_7240358083194911393) {
   out_7240358083194911393[0] = state[3];
   out_7240358083194911393[1] = state[4];
   out_7240358083194911393[2] = state[5];
}
void H_13(double *state, double *unused, double *out_2060705365343446880) {
   out_2060705365343446880[0] = 0;
   out_2060705365343446880[1] = 0;
   out_2060705365343446880[2] = 0;
   out_2060705365343446880[3] = 1;
   out_2060705365343446880[4] = 0;
   out_2060705365343446880[5] = 0;
   out_2060705365343446880[6] = 0;
   out_2060705365343446880[7] = 0;
   out_2060705365343446880[8] = 0;
   out_2060705365343446880[9] = 0;
   out_2060705365343446880[10] = 0;
   out_2060705365343446880[11] = 0;
   out_2060705365343446880[12] = 0;
   out_2060705365343446880[13] = 0;
   out_2060705365343446880[14] = 0;
   out_2060705365343446880[15] = 0;
   out_2060705365343446880[16] = 0;
   out_2060705365343446880[17] = 0;
   out_2060705365343446880[18] = 0;
   out_2060705365343446880[19] = 0;
   out_2060705365343446880[20] = 0;
   out_2060705365343446880[21] = 0;
   out_2060705365343446880[22] = 1;
   out_2060705365343446880[23] = 0;
   out_2060705365343446880[24] = 0;
   out_2060705365343446880[25] = 0;
   out_2060705365343446880[26] = 0;
   out_2060705365343446880[27] = 0;
   out_2060705365343446880[28] = 0;
   out_2060705365343446880[29] = 0;
   out_2060705365343446880[30] = 0;
   out_2060705365343446880[31] = 0;
   out_2060705365343446880[32] = 0;
   out_2060705365343446880[33] = 0;
   out_2060705365343446880[34] = 0;
   out_2060705365343446880[35] = 0;
   out_2060705365343446880[36] = 0;
   out_2060705365343446880[37] = 0;
   out_2060705365343446880[38] = 0;
   out_2060705365343446880[39] = 0;
   out_2060705365343446880[40] = 0;
   out_2060705365343446880[41] = 1;
   out_2060705365343446880[42] = 0;
   out_2060705365343446880[43] = 0;
   out_2060705365343446880[44] = 0;
   out_2060705365343446880[45] = 0;
   out_2060705365343446880[46] = 0;
   out_2060705365343446880[47] = 0;
   out_2060705365343446880[48] = 0;
   out_2060705365343446880[49] = 0;
   out_2060705365343446880[50] = 0;
   out_2060705365343446880[51] = 0;
   out_2060705365343446880[52] = 0;
   out_2060705365343446880[53] = 0;
}
void h_14(double *state, double *unused, double *out_7456693343923245582) {
   out_7456693343923245582[0] = state[6];
   out_7456693343923245582[1] = state[7];
   out_7456693343923245582[2] = state[8];
}
void H_14(double *state, double *unused, double *out_1309738334336295152) {
   out_1309738334336295152[0] = 0;
   out_1309738334336295152[1] = 0;
   out_1309738334336295152[2] = 0;
   out_1309738334336295152[3] = 0;
   out_1309738334336295152[4] = 0;
   out_1309738334336295152[5] = 0;
   out_1309738334336295152[6] = 1;
   out_1309738334336295152[7] = 0;
   out_1309738334336295152[8] = 0;
   out_1309738334336295152[9] = 0;
   out_1309738334336295152[10] = 0;
   out_1309738334336295152[11] = 0;
   out_1309738334336295152[12] = 0;
   out_1309738334336295152[13] = 0;
   out_1309738334336295152[14] = 0;
   out_1309738334336295152[15] = 0;
   out_1309738334336295152[16] = 0;
   out_1309738334336295152[17] = 0;
   out_1309738334336295152[18] = 0;
   out_1309738334336295152[19] = 0;
   out_1309738334336295152[20] = 0;
   out_1309738334336295152[21] = 0;
   out_1309738334336295152[22] = 0;
   out_1309738334336295152[23] = 0;
   out_1309738334336295152[24] = 0;
   out_1309738334336295152[25] = 1;
   out_1309738334336295152[26] = 0;
   out_1309738334336295152[27] = 0;
   out_1309738334336295152[28] = 0;
   out_1309738334336295152[29] = 0;
   out_1309738334336295152[30] = 0;
   out_1309738334336295152[31] = 0;
   out_1309738334336295152[32] = 0;
   out_1309738334336295152[33] = 0;
   out_1309738334336295152[34] = 0;
   out_1309738334336295152[35] = 0;
   out_1309738334336295152[36] = 0;
   out_1309738334336295152[37] = 0;
   out_1309738334336295152[38] = 0;
   out_1309738334336295152[39] = 0;
   out_1309738334336295152[40] = 0;
   out_1309738334336295152[41] = 0;
   out_1309738334336295152[42] = 0;
   out_1309738334336295152[43] = 0;
   out_1309738334336295152[44] = 1;
   out_1309738334336295152[45] = 0;
   out_1309738334336295152[46] = 0;
   out_1309738334336295152[47] = 0;
   out_1309738334336295152[48] = 0;
   out_1309738334336295152[49] = 0;
   out_1309738334336295152[50] = 0;
   out_1309738334336295152[51] = 0;
   out_1309738334336295152[52] = 0;
   out_1309738334336295152[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_1589697277853998242) {
  err_fun(nom_x, delta_x, out_1589697277853998242);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_3457364781121344120) {
  inv_err_fun(nom_x, true_x, out_3457364781121344120);
}
void pose_H_mod_fun(double *state, double *out_3379468287080003591) {
  H_mod_fun(state, out_3379468287080003591);
}
void pose_f_fun(double *state, double dt, double *out_2011945001812704732) {
  f_fun(state,  dt, out_2011945001812704732);
}
void pose_F_fun(double *state, double dt, double *out_6614841611086795745) {
  F_fun(state,  dt, out_6614841611086795745);
}
void pose_h_4(double *state, double *unused, double *out_3719962410212591294) {
  h_4(state, unused, out_3719962410212591294);
}
void pose_H_4(double *state, double *unused, double *out_1773050097959077144) {
  H_4(state, unused, out_1773050097959077144);
}
void pose_h_10(double *state, double *unused, double *out_5262520570011586669) {
  h_10(state, unused, out_5262520570011586669);
}
void pose_H_10(double *state, double *unused, double *out_3353872335058944553) {
  H_10(state, unused, out_3353872335058944553);
}
void pose_h_13(double *state, double *unused, double *out_7240358083194911393) {
  h_13(state, unused, out_7240358083194911393);
}
void pose_H_13(double *state, double *unused, double *out_2060705365343446880) {
  H_13(state, unused, out_2060705365343446880);
}
void pose_h_14(double *state, double *unused, double *out_7456693343923245582) {
  h_14(state, unused, out_7456693343923245582);
}
void pose_H_14(double *state, double *unused, double *out_1309738334336295152) {
  H_14(state, unused, out_1309738334336295152);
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
