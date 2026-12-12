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
void err_fun(double *nom_x, double *delta_x, double *out_492273600512734908) {
   out_492273600512734908[0] = delta_x[0] + nom_x[0];
   out_492273600512734908[1] = delta_x[1] + nom_x[1];
   out_492273600512734908[2] = delta_x[2] + nom_x[2];
   out_492273600512734908[3] = delta_x[3] + nom_x[3];
   out_492273600512734908[4] = delta_x[4] + nom_x[4];
   out_492273600512734908[5] = delta_x[5] + nom_x[5];
   out_492273600512734908[6] = delta_x[6] + nom_x[6];
   out_492273600512734908[7] = delta_x[7] + nom_x[7];
   out_492273600512734908[8] = delta_x[8] + nom_x[8];
   out_492273600512734908[9] = delta_x[9] + nom_x[9];
   out_492273600512734908[10] = delta_x[10] + nom_x[10];
   out_492273600512734908[11] = delta_x[11] + nom_x[11];
   out_492273600512734908[12] = delta_x[12] + nom_x[12];
   out_492273600512734908[13] = delta_x[13] + nom_x[13];
   out_492273600512734908[14] = delta_x[14] + nom_x[14];
   out_492273600512734908[15] = delta_x[15] + nom_x[15];
   out_492273600512734908[16] = delta_x[16] + nom_x[16];
   out_492273600512734908[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_8407281318931278159) {
   out_8407281318931278159[0] = -nom_x[0] + true_x[0];
   out_8407281318931278159[1] = -nom_x[1] + true_x[1];
   out_8407281318931278159[2] = -nom_x[2] + true_x[2];
   out_8407281318931278159[3] = -nom_x[3] + true_x[3];
   out_8407281318931278159[4] = -nom_x[4] + true_x[4];
   out_8407281318931278159[5] = -nom_x[5] + true_x[5];
   out_8407281318931278159[6] = -nom_x[6] + true_x[6];
   out_8407281318931278159[7] = -nom_x[7] + true_x[7];
   out_8407281318931278159[8] = -nom_x[8] + true_x[8];
   out_8407281318931278159[9] = -nom_x[9] + true_x[9];
   out_8407281318931278159[10] = -nom_x[10] + true_x[10];
   out_8407281318931278159[11] = -nom_x[11] + true_x[11];
   out_8407281318931278159[12] = -nom_x[12] + true_x[12];
   out_8407281318931278159[13] = -nom_x[13] + true_x[13];
   out_8407281318931278159[14] = -nom_x[14] + true_x[14];
   out_8407281318931278159[15] = -nom_x[15] + true_x[15];
   out_8407281318931278159[16] = -nom_x[16] + true_x[16];
   out_8407281318931278159[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_6723437536627768986) {
   out_6723437536627768986[0] = 1.0;
   out_6723437536627768986[1] = 0.0;
   out_6723437536627768986[2] = 0.0;
   out_6723437536627768986[3] = 0.0;
   out_6723437536627768986[4] = 0.0;
   out_6723437536627768986[5] = 0.0;
   out_6723437536627768986[6] = 0.0;
   out_6723437536627768986[7] = 0.0;
   out_6723437536627768986[8] = 0.0;
   out_6723437536627768986[9] = 0.0;
   out_6723437536627768986[10] = 0.0;
   out_6723437536627768986[11] = 0.0;
   out_6723437536627768986[12] = 0.0;
   out_6723437536627768986[13] = 0.0;
   out_6723437536627768986[14] = 0.0;
   out_6723437536627768986[15] = 0.0;
   out_6723437536627768986[16] = 0.0;
   out_6723437536627768986[17] = 0.0;
   out_6723437536627768986[18] = 0.0;
   out_6723437536627768986[19] = 1.0;
   out_6723437536627768986[20] = 0.0;
   out_6723437536627768986[21] = 0.0;
   out_6723437536627768986[22] = 0.0;
   out_6723437536627768986[23] = 0.0;
   out_6723437536627768986[24] = 0.0;
   out_6723437536627768986[25] = 0.0;
   out_6723437536627768986[26] = 0.0;
   out_6723437536627768986[27] = 0.0;
   out_6723437536627768986[28] = 0.0;
   out_6723437536627768986[29] = 0.0;
   out_6723437536627768986[30] = 0.0;
   out_6723437536627768986[31] = 0.0;
   out_6723437536627768986[32] = 0.0;
   out_6723437536627768986[33] = 0.0;
   out_6723437536627768986[34] = 0.0;
   out_6723437536627768986[35] = 0.0;
   out_6723437536627768986[36] = 0.0;
   out_6723437536627768986[37] = 0.0;
   out_6723437536627768986[38] = 1.0;
   out_6723437536627768986[39] = 0.0;
   out_6723437536627768986[40] = 0.0;
   out_6723437536627768986[41] = 0.0;
   out_6723437536627768986[42] = 0.0;
   out_6723437536627768986[43] = 0.0;
   out_6723437536627768986[44] = 0.0;
   out_6723437536627768986[45] = 0.0;
   out_6723437536627768986[46] = 0.0;
   out_6723437536627768986[47] = 0.0;
   out_6723437536627768986[48] = 0.0;
   out_6723437536627768986[49] = 0.0;
   out_6723437536627768986[50] = 0.0;
   out_6723437536627768986[51] = 0.0;
   out_6723437536627768986[52] = 0.0;
   out_6723437536627768986[53] = 0.0;
   out_6723437536627768986[54] = 0.0;
   out_6723437536627768986[55] = 0.0;
   out_6723437536627768986[56] = 0.0;
   out_6723437536627768986[57] = 1.0;
   out_6723437536627768986[58] = 0.0;
   out_6723437536627768986[59] = 0.0;
   out_6723437536627768986[60] = 0.0;
   out_6723437536627768986[61] = 0.0;
   out_6723437536627768986[62] = 0.0;
   out_6723437536627768986[63] = 0.0;
   out_6723437536627768986[64] = 0.0;
   out_6723437536627768986[65] = 0.0;
   out_6723437536627768986[66] = 0.0;
   out_6723437536627768986[67] = 0.0;
   out_6723437536627768986[68] = 0.0;
   out_6723437536627768986[69] = 0.0;
   out_6723437536627768986[70] = 0.0;
   out_6723437536627768986[71] = 0.0;
   out_6723437536627768986[72] = 0.0;
   out_6723437536627768986[73] = 0.0;
   out_6723437536627768986[74] = 0.0;
   out_6723437536627768986[75] = 0.0;
   out_6723437536627768986[76] = 1.0;
   out_6723437536627768986[77] = 0.0;
   out_6723437536627768986[78] = 0.0;
   out_6723437536627768986[79] = 0.0;
   out_6723437536627768986[80] = 0.0;
   out_6723437536627768986[81] = 0.0;
   out_6723437536627768986[82] = 0.0;
   out_6723437536627768986[83] = 0.0;
   out_6723437536627768986[84] = 0.0;
   out_6723437536627768986[85] = 0.0;
   out_6723437536627768986[86] = 0.0;
   out_6723437536627768986[87] = 0.0;
   out_6723437536627768986[88] = 0.0;
   out_6723437536627768986[89] = 0.0;
   out_6723437536627768986[90] = 0.0;
   out_6723437536627768986[91] = 0.0;
   out_6723437536627768986[92] = 0.0;
   out_6723437536627768986[93] = 0.0;
   out_6723437536627768986[94] = 0.0;
   out_6723437536627768986[95] = 1.0;
   out_6723437536627768986[96] = 0.0;
   out_6723437536627768986[97] = 0.0;
   out_6723437536627768986[98] = 0.0;
   out_6723437536627768986[99] = 0.0;
   out_6723437536627768986[100] = 0.0;
   out_6723437536627768986[101] = 0.0;
   out_6723437536627768986[102] = 0.0;
   out_6723437536627768986[103] = 0.0;
   out_6723437536627768986[104] = 0.0;
   out_6723437536627768986[105] = 0.0;
   out_6723437536627768986[106] = 0.0;
   out_6723437536627768986[107] = 0.0;
   out_6723437536627768986[108] = 0.0;
   out_6723437536627768986[109] = 0.0;
   out_6723437536627768986[110] = 0.0;
   out_6723437536627768986[111] = 0.0;
   out_6723437536627768986[112] = 0.0;
   out_6723437536627768986[113] = 0.0;
   out_6723437536627768986[114] = 1.0;
   out_6723437536627768986[115] = 0.0;
   out_6723437536627768986[116] = 0.0;
   out_6723437536627768986[117] = 0.0;
   out_6723437536627768986[118] = 0.0;
   out_6723437536627768986[119] = 0.0;
   out_6723437536627768986[120] = 0.0;
   out_6723437536627768986[121] = 0.0;
   out_6723437536627768986[122] = 0.0;
   out_6723437536627768986[123] = 0.0;
   out_6723437536627768986[124] = 0.0;
   out_6723437536627768986[125] = 0.0;
   out_6723437536627768986[126] = 0.0;
   out_6723437536627768986[127] = 0.0;
   out_6723437536627768986[128] = 0.0;
   out_6723437536627768986[129] = 0.0;
   out_6723437536627768986[130] = 0.0;
   out_6723437536627768986[131] = 0.0;
   out_6723437536627768986[132] = 0.0;
   out_6723437536627768986[133] = 1.0;
   out_6723437536627768986[134] = 0.0;
   out_6723437536627768986[135] = 0.0;
   out_6723437536627768986[136] = 0.0;
   out_6723437536627768986[137] = 0.0;
   out_6723437536627768986[138] = 0.0;
   out_6723437536627768986[139] = 0.0;
   out_6723437536627768986[140] = 0.0;
   out_6723437536627768986[141] = 0.0;
   out_6723437536627768986[142] = 0.0;
   out_6723437536627768986[143] = 0.0;
   out_6723437536627768986[144] = 0.0;
   out_6723437536627768986[145] = 0.0;
   out_6723437536627768986[146] = 0.0;
   out_6723437536627768986[147] = 0.0;
   out_6723437536627768986[148] = 0.0;
   out_6723437536627768986[149] = 0.0;
   out_6723437536627768986[150] = 0.0;
   out_6723437536627768986[151] = 0.0;
   out_6723437536627768986[152] = 1.0;
   out_6723437536627768986[153] = 0.0;
   out_6723437536627768986[154] = 0.0;
   out_6723437536627768986[155] = 0.0;
   out_6723437536627768986[156] = 0.0;
   out_6723437536627768986[157] = 0.0;
   out_6723437536627768986[158] = 0.0;
   out_6723437536627768986[159] = 0.0;
   out_6723437536627768986[160] = 0.0;
   out_6723437536627768986[161] = 0.0;
   out_6723437536627768986[162] = 0.0;
   out_6723437536627768986[163] = 0.0;
   out_6723437536627768986[164] = 0.0;
   out_6723437536627768986[165] = 0.0;
   out_6723437536627768986[166] = 0.0;
   out_6723437536627768986[167] = 0.0;
   out_6723437536627768986[168] = 0.0;
   out_6723437536627768986[169] = 0.0;
   out_6723437536627768986[170] = 0.0;
   out_6723437536627768986[171] = 1.0;
   out_6723437536627768986[172] = 0.0;
   out_6723437536627768986[173] = 0.0;
   out_6723437536627768986[174] = 0.0;
   out_6723437536627768986[175] = 0.0;
   out_6723437536627768986[176] = 0.0;
   out_6723437536627768986[177] = 0.0;
   out_6723437536627768986[178] = 0.0;
   out_6723437536627768986[179] = 0.0;
   out_6723437536627768986[180] = 0.0;
   out_6723437536627768986[181] = 0.0;
   out_6723437536627768986[182] = 0.0;
   out_6723437536627768986[183] = 0.0;
   out_6723437536627768986[184] = 0.0;
   out_6723437536627768986[185] = 0.0;
   out_6723437536627768986[186] = 0.0;
   out_6723437536627768986[187] = 0.0;
   out_6723437536627768986[188] = 0.0;
   out_6723437536627768986[189] = 0.0;
   out_6723437536627768986[190] = 1.0;
   out_6723437536627768986[191] = 0.0;
   out_6723437536627768986[192] = 0.0;
   out_6723437536627768986[193] = 0.0;
   out_6723437536627768986[194] = 0.0;
   out_6723437536627768986[195] = 0.0;
   out_6723437536627768986[196] = 0.0;
   out_6723437536627768986[197] = 0.0;
   out_6723437536627768986[198] = 0.0;
   out_6723437536627768986[199] = 0.0;
   out_6723437536627768986[200] = 0.0;
   out_6723437536627768986[201] = 0.0;
   out_6723437536627768986[202] = 0.0;
   out_6723437536627768986[203] = 0.0;
   out_6723437536627768986[204] = 0.0;
   out_6723437536627768986[205] = 0.0;
   out_6723437536627768986[206] = 0.0;
   out_6723437536627768986[207] = 0.0;
   out_6723437536627768986[208] = 0.0;
   out_6723437536627768986[209] = 1.0;
   out_6723437536627768986[210] = 0.0;
   out_6723437536627768986[211] = 0.0;
   out_6723437536627768986[212] = 0.0;
   out_6723437536627768986[213] = 0.0;
   out_6723437536627768986[214] = 0.0;
   out_6723437536627768986[215] = 0.0;
   out_6723437536627768986[216] = 0.0;
   out_6723437536627768986[217] = 0.0;
   out_6723437536627768986[218] = 0.0;
   out_6723437536627768986[219] = 0.0;
   out_6723437536627768986[220] = 0.0;
   out_6723437536627768986[221] = 0.0;
   out_6723437536627768986[222] = 0.0;
   out_6723437536627768986[223] = 0.0;
   out_6723437536627768986[224] = 0.0;
   out_6723437536627768986[225] = 0.0;
   out_6723437536627768986[226] = 0.0;
   out_6723437536627768986[227] = 0.0;
   out_6723437536627768986[228] = 1.0;
   out_6723437536627768986[229] = 0.0;
   out_6723437536627768986[230] = 0.0;
   out_6723437536627768986[231] = 0.0;
   out_6723437536627768986[232] = 0.0;
   out_6723437536627768986[233] = 0.0;
   out_6723437536627768986[234] = 0.0;
   out_6723437536627768986[235] = 0.0;
   out_6723437536627768986[236] = 0.0;
   out_6723437536627768986[237] = 0.0;
   out_6723437536627768986[238] = 0.0;
   out_6723437536627768986[239] = 0.0;
   out_6723437536627768986[240] = 0.0;
   out_6723437536627768986[241] = 0.0;
   out_6723437536627768986[242] = 0.0;
   out_6723437536627768986[243] = 0.0;
   out_6723437536627768986[244] = 0.0;
   out_6723437536627768986[245] = 0.0;
   out_6723437536627768986[246] = 0.0;
   out_6723437536627768986[247] = 1.0;
   out_6723437536627768986[248] = 0.0;
   out_6723437536627768986[249] = 0.0;
   out_6723437536627768986[250] = 0.0;
   out_6723437536627768986[251] = 0.0;
   out_6723437536627768986[252] = 0.0;
   out_6723437536627768986[253] = 0.0;
   out_6723437536627768986[254] = 0.0;
   out_6723437536627768986[255] = 0.0;
   out_6723437536627768986[256] = 0.0;
   out_6723437536627768986[257] = 0.0;
   out_6723437536627768986[258] = 0.0;
   out_6723437536627768986[259] = 0.0;
   out_6723437536627768986[260] = 0.0;
   out_6723437536627768986[261] = 0.0;
   out_6723437536627768986[262] = 0.0;
   out_6723437536627768986[263] = 0.0;
   out_6723437536627768986[264] = 0.0;
   out_6723437536627768986[265] = 0.0;
   out_6723437536627768986[266] = 1.0;
   out_6723437536627768986[267] = 0.0;
   out_6723437536627768986[268] = 0.0;
   out_6723437536627768986[269] = 0.0;
   out_6723437536627768986[270] = 0.0;
   out_6723437536627768986[271] = 0.0;
   out_6723437536627768986[272] = 0.0;
   out_6723437536627768986[273] = 0.0;
   out_6723437536627768986[274] = 0.0;
   out_6723437536627768986[275] = 0.0;
   out_6723437536627768986[276] = 0.0;
   out_6723437536627768986[277] = 0.0;
   out_6723437536627768986[278] = 0.0;
   out_6723437536627768986[279] = 0.0;
   out_6723437536627768986[280] = 0.0;
   out_6723437536627768986[281] = 0.0;
   out_6723437536627768986[282] = 0.0;
   out_6723437536627768986[283] = 0.0;
   out_6723437536627768986[284] = 0.0;
   out_6723437536627768986[285] = 1.0;
   out_6723437536627768986[286] = 0.0;
   out_6723437536627768986[287] = 0.0;
   out_6723437536627768986[288] = 0.0;
   out_6723437536627768986[289] = 0.0;
   out_6723437536627768986[290] = 0.0;
   out_6723437536627768986[291] = 0.0;
   out_6723437536627768986[292] = 0.0;
   out_6723437536627768986[293] = 0.0;
   out_6723437536627768986[294] = 0.0;
   out_6723437536627768986[295] = 0.0;
   out_6723437536627768986[296] = 0.0;
   out_6723437536627768986[297] = 0.0;
   out_6723437536627768986[298] = 0.0;
   out_6723437536627768986[299] = 0.0;
   out_6723437536627768986[300] = 0.0;
   out_6723437536627768986[301] = 0.0;
   out_6723437536627768986[302] = 0.0;
   out_6723437536627768986[303] = 0.0;
   out_6723437536627768986[304] = 1.0;
   out_6723437536627768986[305] = 0.0;
   out_6723437536627768986[306] = 0.0;
   out_6723437536627768986[307] = 0.0;
   out_6723437536627768986[308] = 0.0;
   out_6723437536627768986[309] = 0.0;
   out_6723437536627768986[310] = 0.0;
   out_6723437536627768986[311] = 0.0;
   out_6723437536627768986[312] = 0.0;
   out_6723437536627768986[313] = 0.0;
   out_6723437536627768986[314] = 0.0;
   out_6723437536627768986[315] = 0.0;
   out_6723437536627768986[316] = 0.0;
   out_6723437536627768986[317] = 0.0;
   out_6723437536627768986[318] = 0.0;
   out_6723437536627768986[319] = 0.0;
   out_6723437536627768986[320] = 0.0;
   out_6723437536627768986[321] = 0.0;
   out_6723437536627768986[322] = 0.0;
   out_6723437536627768986[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_4296598753248623051) {
   out_4296598753248623051[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_4296598753248623051[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_4296598753248623051[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_4296598753248623051[3] = dt*state[12] + state[3];
   out_4296598753248623051[4] = dt*state[13] + state[4];
   out_4296598753248623051[5] = dt*state[14] + state[5];
   out_4296598753248623051[6] = state[6];
   out_4296598753248623051[7] = state[7];
   out_4296598753248623051[8] = state[8];
   out_4296598753248623051[9] = state[9];
   out_4296598753248623051[10] = state[10];
   out_4296598753248623051[11] = state[11];
   out_4296598753248623051[12] = state[12];
   out_4296598753248623051[13] = state[13];
   out_4296598753248623051[14] = state[14];
   out_4296598753248623051[15] = state[15];
   out_4296598753248623051[16] = state[16];
   out_4296598753248623051[17] = state[17];
}
void F_fun(double *state, double dt, double *out_8300217792148995060) {
   out_8300217792148995060[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_8300217792148995060[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_8300217792148995060[2] = 0;
   out_8300217792148995060[3] = 0;
   out_8300217792148995060[4] = 0;
   out_8300217792148995060[5] = 0;
   out_8300217792148995060[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_8300217792148995060[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_8300217792148995060[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_8300217792148995060[9] = 0;
   out_8300217792148995060[10] = 0;
   out_8300217792148995060[11] = 0;
   out_8300217792148995060[12] = 0;
   out_8300217792148995060[13] = 0;
   out_8300217792148995060[14] = 0;
   out_8300217792148995060[15] = 0;
   out_8300217792148995060[16] = 0;
   out_8300217792148995060[17] = 0;
   out_8300217792148995060[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_8300217792148995060[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_8300217792148995060[20] = 0;
   out_8300217792148995060[21] = 0;
   out_8300217792148995060[22] = 0;
   out_8300217792148995060[23] = 0;
   out_8300217792148995060[24] = 0;
   out_8300217792148995060[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_8300217792148995060[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_8300217792148995060[27] = 0;
   out_8300217792148995060[28] = 0;
   out_8300217792148995060[29] = 0;
   out_8300217792148995060[30] = 0;
   out_8300217792148995060[31] = 0;
   out_8300217792148995060[32] = 0;
   out_8300217792148995060[33] = 0;
   out_8300217792148995060[34] = 0;
   out_8300217792148995060[35] = 0;
   out_8300217792148995060[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_8300217792148995060[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_8300217792148995060[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_8300217792148995060[39] = 0;
   out_8300217792148995060[40] = 0;
   out_8300217792148995060[41] = 0;
   out_8300217792148995060[42] = 0;
   out_8300217792148995060[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_8300217792148995060[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_8300217792148995060[45] = 0;
   out_8300217792148995060[46] = 0;
   out_8300217792148995060[47] = 0;
   out_8300217792148995060[48] = 0;
   out_8300217792148995060[49] = 0;
   out_8300217792148995060[50] = 0;
   out_8300217792148995060[51] = 0;
   out_8300217792148995060[52] = 0;
   out_8300217792148995060[53] = 0;
   out_8300217792148995060[54] = 0;
   out_8300217792148995060[55] = 0;
   out_8300217792148995060[56] = 0;
   out_8300217792148995060[57] = 1;
   out_8300217792148995060[58] = 0;
   out_8300217792148995060[59] = 0;
   out_8300217792148995060[60] = 0;
   out_8300217792148995060[61] = 0;
   out_8300217792148995060[62] = 0;
   out_8300217792148995060[63] = 0;
   out_8300217792148995060[64] = 0;
   out_8300217792148995060[65] = 0;
   out_8300217792148995060[66] = dt;
   out_8300217792148995060[67] = 0;
   out_8300217792148995060[68] = 0;
   out_8300217792148995060[69] = 0;
   out_8300217792148995060[70] = 0;
   out_8300217792148995060[71] = 0;
   out_8300217792148995060[72] = 0;
   out_8300217792148995060[73] = 0;
   out_8300217792148995060[74] = 0;
   out_8300217792148995060[75] = 0;
   out_8300217792148995060[76] = 1;
   out_8300217792148995060[77] = 0;
   out_8300217792148995060[78] = 0;
   out_8300217792148995060[79] = 0;
   out_8300217792148995060[80] = 0;
   out_8300217792148995060[81] = 0;
   out_8300217792148995060[82] = 0;
   out_8300217792148995060[83] = 0;
   out_8300217792148995060[84] = 0;
   out_8300217792148995060[85] = dt;
   out_8300217792148995060[86] = 0;
   out_8300217792148995060[87] = 0;
   out_8300217792148995060[88] = 0;
   out_8300217792148995060[89] = 0;
   out_8300217792148995060[90] = 0;
   out_8300217792148995060[91] = 0;
   out_8300217792148995060[92] = 0;
   out_8300217792148995060[93] = 0;
   out_8300217792148995060[94] = 0;
   out_8300217792148995060[95] = 1;
   out_8300217792148995060[96] = 0;
   out_8300217792148995060[97] = 0;
   out_8300217792148995060[98] = 0;
   out_8300217792148995060[99] = 0;
   out_8300217792148995060[100] = 0;
   out_8300217792148995060[101] = 0;
   out_8300217792148995060[102] = 0;
   out_8300217792148995060[103] = 0;
   out_8300217792148995060[104] = dt;
   out_8300217792148995060[105] = 0;
   out_8300217792148995060[106] = 0;
   out_8300217792148995060[107] = 0;
   out_8300217792148995060[108] = 0;
   out_8300217792148995060[109] = 0;
   out_8300217792148995060[110] = 0;
   out_8300217792148995060[111] = 0;
   out_8300217792148995060[112] = 0;
   out_8300217792148995060[113] = 0;
   out_8300217792148995060[114] = 1;
   out_8300217792148995060[115] = 0;
   out_8300217792148995060[116] = 0;
   out_8300217792148995060[117] = 0;
   out_8300217792148995060[118] = 0;
   out_8300217792148995060[119] = 0;
   out_8300217792148995060[120] = 0;
   out_8300217792148995060[121] = 0;
   out_8300217792148995060[122] = 0;
   out_8300217792148995060[123] = 0;
   out_8300217792148995060[124] = 0;
   out_8300217792148995060[125] = 0;
   out_8300217792148995060[126] = 0;
   out_8300217792148995060[127] = 0;
   out_8300217792148995060[128] = 0;
   out_8300217792148995060[129] = 0;
   out_8300217792148995060[130] = 0;
   out_8300217792148995060[131] = 0;
   out_8300217792148995060[132] = 0;
   out_8300217792148995060[133] = 1;
   out_8300217792148995060[134] = 0;
   out_8300217792148995060[135] = 0;
   out_8300217792148995060[136] = 0;
   out_8300217792148995060[137] = 0;
   out_8300217792148995060[138] = 0;
   out_8300217792148995060[139] = 0;
   out_8300217792148995060[140] = 0;
   out_8300217792148995060[141] = 0;
   out_8300217792148995060[142] = 0;
   out_8300217792148995060[143] = 0;
   out_8300217792148995060[144] = 0;
   out_8300217792148995060[145] = 0;
   out_8300217792148995060[146] = 0;
   out_8300217792148995060[147] = 0;
   out_8300217792148995060[148] = 0;
   out_8300217792148995060[149] = 0;
   out_8300217792148995060[150] = 0;
   out_8300217792148995060[151] = 0;
   out_8300217792148995060[152] = 1;
   out_8300217792148995060[153] = 0;
   out_8300217792148995060[154] = 0;
   out_8300217792148995060[155] = 0;
   out_8300217792148995060[156] = 0;
   out_8300217792148995060[157] = 0;
   out_8300217792148995060[158] = 0;
   out_8300217792148995060[159] = 0;
   out_8300217792148995060[160] = 0;
   out_8300217792148995060[161] = 0;
   out_8300217792148995060[162] = 0;
   out_8300217792148995060[163] = 0;
   out_8300217792148995060[164] = 0;
   out_8300217792148995060[165] = 0;
   out_8300217792148995060[166] = 0;
   out_8300217792148995060[167] = 0;
   out_8300217792148995060[168] = 0;
   out_8300217792148995060[169] = 0;
   out_8300217792148995060[170] = 0;
   out_8300217792148995060[171] = 1;
   out_8300217792148995060[172] = 0;
   out_8300217792148995060[173] = 0;
   out_8300217792148995060[174] = 0;
   out_8300217792148995060[175] = 0;
   out_8300217792148995060[176] = 0;
   out_8300217792148995060[177] = 0;
   out_8300217792148995060[178] = 0;
   out_8300217792148995060[179] = 0;
   out_8300217792148995060[180] = 0;
   out_8300217792148995060[181] = 0;
   out_8300217792148995060[182] = 0;
   out_8300217792148995060[183] = 0;
   out_8300217792148995060[184] = 0;
   out_8300217792148995060[185] = 0;
   out_8300217792148995060[186] = 0;
   out_8300217792148995060[187] = 0;
   out_8300217792148995060[188] = 0;
   out_8300217792148995060[189] = 0;
   out_8300217792148995060[190] = 1;
   out_8300217792148995060[191] = 0;
   out_8300217792148995060[192] = 0;
   out_8300217792148995060[193] = 0;
   out_8300217792148995060[194] = 0;
   out_8300217792148995060[195] = 0;
   out_8300217792148995060[196] = 0;
   out_8300217792148995060[197] = 0;
   out_8300217792148995060[198] = 0;
   out_8300217792148995060[199] = 0;
   out_8300217792148995060[200] = 0;
   out_8300217792148995060[201] = 0;
   out_8300217792148995060[202] = 0;
   out_8300217792148995060[203] = 0;
   out_8300217792148995060[204] = 0;
   out_8300217792148995060[205] = 0;
   out_8300217792148995060[206] = 0;
   out_8300217792148995060[207] = 0;
   out_8300217792148995060[208] = 0;
   out_8300217792148995060[209] = 1;
   out_8300217792148995060[210] = 0;
   out_8300217792148995060[211] = 0;
   out_8300217792148995060[212] = 0;
   out_8300217792148995060[213] = 0;
   out_8300217792148995060[214] = 0;
   out_8300217792148995060[215] = 0;
   out_8300217792148995060[216] = 0;
   out_8300217792148995060[217] = 0;
   out_8300217792148995060[218] = 0;
   out_8300217792148995060[219] = 0;
   out_8300217792148995060[220] = 0;
   out_8300217792148995060[221] = 0;
   out_8300217792148995060[222] = 0;
   out_8300217792148995060[223] = 0;
   out_8300217792148995060[224] = 0;
   out_8300217792148995060[225] = 0;
   out_8300217792148995060[226] = 0;
   out_8300217792148995060[227] = 0;
   out_8300217792148995060[228] = 1;
   out_8300217792148995060[229] = 0;
   out_8300217792148995060[230] = 0;
   out_8300217792148995060[231] = 0;
   out_8300217792148995060[232] = 0;
   out_8300217792148995060[233] = 0;
   out_8300217792148995060[234] = 0;
   out_8300217792148995060[235] = 0;
   out_8300217792148995060[236] = 0;
   out_8300217792148995060[237] = 0;
   out_8300217792148995060[238] = 0;
   out_8300217792148995060[239] = 0;
   out_8300217792148995060[240] = 0;
   out_8300217792148995060[241] = 0;
   out_8300217792148995060[242] = 0;
   out_8300217792148995060[243] = 0;
   out_8300217792148995060[244] = 0;
   out_8300217792148995060[245] = 0;
   out_8300217792148995060[246] = 0;
   out_8300217792148995060[247] = 1;
   out_8300217792148995060[248] = 0;
   out_8300217792148995060[249] = 0;
   out_8300217792148995060[250] = 0;
   out_8300217792148995060[251] = 0;
   out_8300217792148995060[252] = 0;
   out_8300217792148995060[253] = 0;
   out_8300217792148995060[254] = 0;
   out_8300217792148995060[255] = 0;
   out_8300217792148995060[256] = 0;
   out_8300217792148995060[257] = 0;
   out_8300217792148995060[258] = 0;
   out_8300217792148995060[259] = 0;
   out_8300217792148995060[260] = 0;
   out_8300217792148995060[261] = 0;
   out_8300217792148995060[262] = 0;
   out_8300217792148995060[263] = 0;
   out_8300217792148995060[264] = 0;
   out_8300217792148995060[265] = 0;
   out_8300217792148995060[266] = 1;
   out_8300217792148995060[267] = 0;
   out_8300217792148995060[268] = 0;
   out_8300217792148995060[269] = 0;
   out_8300217792148995060[270] = 0;
   out_8300217792148995060[271] = 0;
   out_8300217792148995060[272] = 0;
   out_8300217792148995060[273] = 0;
   out_8300217792148995060[274] = 0;
   out_8300217792148995060[275] = 0;
   out_8300217792148995060[276] = 0;
   out_8300217792148995060[277] = 0;
   out_8300217792148995060[278] = 0;
   out_8300217792148995060[279] = 0;
   out_8300217792148995060[280] = 0;
   out_8300217792148995060[281] = 0;
   out_8300217792148995060[282] = 0;
   out_8300217792148995060[283] = 0;
   out_8300217792148995060[284] = 0;
   out_8300217792148995060[285] = 1;
   out_8300217792148995060[286] = 0;
   out_8300217792148995060[287] = 0;
   out_8300217792148995060[288] = 0;
   out_8300217792148995060[289] = 0;
   out_8300217792148995060[290] = 0;
   out_8300217792148995060[291] = 0;
   out_8300217792148995060[292] = 0;
   out_8300217792148995060[293] = 0;
   out_8300217792148995060[294] = 0;
   out_8300217792148995060[295] = 0;
   out_8300217792148995060[296] = 0;
   out_8300217792148995060[297] = 0;
   out_8300217792148995060[298] = 0;
   out_8300217792148995060[299] = 0;
   out_8300217792148995060[300] = 0;
   out_8300217792148995060[301] = 0;
   out_8300217792148995060[302] = 0;
   out_8300217792148995060[303] = 0;
   out_8300217792148995060[304] = 1;
   out_8300217792148995060[305] = 0;
   out_8300217792148995060[306] = 0;
   out_8300217792148995060[307] = 0;
   out_8300217792148995060[308] = 0;
   out_8300217792148995060[309] = 0;
   out_8300217792148995060[310] = 0;
   out_8300217792148995060[311] = 0;
   out_8300217792148995060[312] = 0;
   out_8300217792148995060[313] = 0;
   out_8300217792148995060[314] = 0;
   out_8300217792148995060[315] = 0;
   out_8300217792148995060[316] = 0;
   out_8300217792148995060[317] = 0;
   out_8300217792148995060[318] = 0;
   out_8300217792148995060[319] = 0;
   out_8300217792148995060[320] = 0;
   out_8300217792148995060[321] = 0;
   out_8300217792148995060[322] = 0;
   out_8300217792148995060[323] = 1;
}
void h_4(double *state, double *unused, double *out_3817639530133459314) {
   out_3817639530133459314[0] = state[6] + state[9];
   out_3817639530133459314[1] = state[7] + state[10];
   out_3817639530133459314[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_2220924129430052356) {
   out_2220924129430052356[0] = 0;
   out_2220924129430052356[1] = 0;
   out_2220924129430052356[2] = 0;
   out_2220924129430052356[3] = 0;
   out_2220924129430052356[4] = 0;
   out_2220924129430052356[5] = 0;
   out_2220924129430052356[6] = 1;
   out_2220924129430052356[7] = 0;
   out_2220924129430052356[8] = 0;
   out_2220924129430052356[9] = 1;
   out_2220924129430052356[10] = 0;
   out_2220924129430052356[11] = 0;
   out_2220924129430052356[12] = 0;
   out_2220924129430052356[13] = 0;
   out_2220924129430052356[14] = 0;
   out_2220924129430052356[15] = 0;
   out_2220924129430052356[16] = 0;
   out_2220924129430052356[17] = 0;
   out_2220924129430052356[18] = 0;
   out_2220924129430052356[19] = 0;
   out_2220924129430052356[20] = 0;
   out_2220924129430052356[21] = 0;
   out_2220924129430052356[22] = 0;
   out_2220924129430052356[23] = 0;
   out_2220924129430052356[24] = 0;
   out_2220924129430052356[25] = 1;
   out_2220924129430052356[26] = 0;
   out_2220924129430052356[27] = 0;
   out_2220924129430052356[28] = 1;
   out_2220924129430052356[29] = 0;
   out_2220924129430052356[30] = 0;
   out_2220924129430052356[31] = 0;
   out_2220924129430052356[32] = 0;
   out_2220924129430052356[33] = 0;
   out_2220924129430052356[34] = 0;
   out_2220924129430052356[35] = 0;
   out_2220924129430052356[36] = 0;
   out_2220924129430052356[37] = 0;
   out_2220924129430052356[38] = 0;
   out_2220924129430052356[39] = 0;
   out_2220924129430052356[40] = 0;
   out_2220924129430052356[41] = 0;
   out_2220924129430052356[42] = 0;
   out_2220924129430052356[43] = 0;
   out_2220924129430052356[44] = 1;
   out_2220924129430052356[45] = 0;
   out_2220924129430052356[46] = 0;
   out_2220924129430052356[47] = 1;
   out_2220924129430052356[48] = 0;
   out_2220924129430052356[49] = 0;
   out_2220924129430052356[50] = 0;
   out_2220924129430052356[51] = 0;
   out_2220924129430052356[52] = 0;
   out_2220924129430052356[53] = 0;
}
void h_10(double *state, double *unused, double *out_2816111016099942292) {
   out_2816111016099942292[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_2816111016099942292[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_2816111016099942292[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_7265272081507440162) {
   out_7265272081507440162[0] = 0;
   out_7265272081507440162[1] = 9.8100000000000005*cos(state[1]);
   out_7265272081507440162[2] = 0;
   out_7265272081507440162[3] = 0;
   out_7265272081507440162[4] = -state[8];
   out_7265272081507440162[5] = state[7];
   out_7265272081507440162[6] = 0;
   out_7265272081507440162[7] = state[5];
   out_7265272081507440162[8] = -state[4];
   out_7265272081507440162[9] = 0;
   out_7265272081507440162[10] = 0;
   out_7265272081507440162[11] = 0;
   out_7265272081507440162[12] = 1;
   out_7265272081507440162[13] = 0;
   out_7265272081507440162[14] = 0;
   out_7265272081507440162[15] = 1;
   out_7265272081507440162[16] = 0;
   out_7265272081507440162[17] = 0;
   out_7265272081507440162[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_7265272081507440162[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_7265272081507440162[20] = 0;
   out_7265272081507440162[21] = state[8];
   out_7265272081507440162[22] = 0;
   out_7265272081507440162[23] = -state[6];
   out_7265272081507440162[24] = -state[5];
   out_7265272081507440162[25] = 0;
   out_7265272081507440162[26] = state[3];
   out_7265272081507440162[27] = 0;
   out_7265272081507440162[28] = 0;
   out_7265272081507440162[29] = 0;
   out_7265272081507440162[30] = 0;
   out_7265272081507440162[31] = 1;
   out_7265272081507440162[32] = 0;
   out_7265272081507440162[33] = 0;
   out_7265272081507440162[34] = 1;
   out_7265272081507440162[35] = 0;
   out_7265272081507440162[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_7265272081507440162[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_7265272081507440162[38] = 0;
   out_7265272081507440162[39] = -state[7];
   out_7265272081507440162[40] = state[6];
   out_7265272081507440162[41] = 0;
   out_7265272081507440162[42] = state[4];
   out_7265272081507440162[43] = -state[3];
   out_7265272081507440162[44] = 0;
   out_7265272081507440162[45] = 0;
   out_7265272081507440162[46] = 0;
   out_7265272081507440162[47] = 0;
   out_7265272081507440162[48] = 0;
   out_7265272081507440162[49] = 0;
   out_7265272081507440162[50] = 1;
   out_7265272081507440162[51] = 0;
   out_7265272081507440162[52] = 0;
   out_7265272081507440162[53] = 1;
}
void h_13(double *state, double *unused, double *out_6358790570682522076) {
   out_6358790570682522076[0] = state[3];
   out_6358790570682522076[1] = state[4];
   out_6358790570682522076[2] = state[5];
}
void H_13(double *state, double *unused, double *out_991349695902280445) {
   out_991349695902280445[0] = 0;
   out_991349695902280445[1] = 0;
   out_991349695902280445[2] = 0;
   out_991349695902280445[3] = 1;
   out_991349695902280445[4] = 0;
   out_991349695902280445[5] = 0;
   out_991349695902280445[6] = 0;
   out_991349695902280445[7] = 0;
   out_991349695902280445[8] = 0;
   out_991349695902280445[9] = 0;
   out_991349695902280445[10] = 0;
   out_991349695902280445[11] = 0;
   out_991349695902280445[12] = 0;
   out_991349695902280445[13] = 0;
   out_991349695902280445[14] = 0;
   out_991349695902280445[15] = 0;
   out_991349695902280445[16] = 0;
   out_991349695902280445[17] = 0;
   out_991349695902280445[18] = 0;
   out_991349695902280445[19] = 0;
   out_991349695902280445[20] = 0;
   out_991349695902280445[21] = 0;
   out_991349695902280445[22] = 1;
   out_991349695902280445[23] = 0;
   out_991349695902280445[24] = 0;
   out_991349695902280445[25] = 0;
   out_991349695902280445[26] = 0;
   out_991349695902280445[27] = 0;
   out_991349695902280445[28] = 0;
   out_991349695902280445[29] = 0;
   out_991349695902280445[30] = 0;
   out_991349695902280445[31] = 0;
   out_991349695902280445[32] = 0;
   out_991349695902280445[33] = 0;
   out_991349695902280445[34] = 0;
   out_991349695902280445[35] = 0;
   out_991349695902280445[36] = 0;
   out_991349695902280445[37] = 0;
   out_991349695902280445[38] = 0;
   out_991349695902280445[39] = 0;
   out_991349695902280445[40] = 0;
   out_991349695902280445[41] = 1;
   out_991349695902280445[42] = 0;
   out_991349695902280445[43] = 0;
   out_991349695902280445[44] = 0;
   out_991349695902280445[45] = 0;
   out_991349695902280445[46] = 0;
   out_991349695902280445[47] = 0;
   out_991349695902280445[48] = 0;
   out_991349695902280445[49] = 0;
   out_991349695902280445[50] = 0;
   out_991349695902280445[51] = 0;
   out_991349695902280445[52] = 0;
   out_991349695902280445[53] = 0;
}
void h_14(double *state, double *unused, double *out_4875917183654411249) {
   out_4875917183654411249[0] = state[6];
   out_4875917183654411249[1] = state[7];
   out_4875917183654411249[2] = state[8];
}
void H_14(double *state, double *unused, double *out_1742316726909432173) {
   out_1742316726909432173[0] = 0;
   out_1742316726909432173[1] = 0;
   out_1742316726909432173[2] = 0;
   out_1742316726909432173[3] = 0;
   out_1742316726909432173[4] = 0;
   out_1742316726909432173[5] = 0;
   out_1742316726909432173[6] = 1;
   out_1742316726909432173[7] = 0;
   out_1742316726909432173[8] = 0;
   out_1742316726909432173[9] = 0;
   out_1742316726909432173[10] = 0;
   out_1742316726909432173[11] = 0;
   out_1742316726909432173[12] = 0;
   out_1742316726909432173[13] = 0;
   out_1742316726909432173[14] = 0;
   out_1742316726909432173[15] = 0;
   out_1742316726909432173[16] = 0;
   out_1742316726909432173[17] = 0;
   out_1742316726909432173[18] = 0;
   out_1742316726909432173[19] = 0;
   out_1742316726909432173[20] = 0;
   out_1742316726909432173[21] = 0;
   out_1742316726909432173[22] = 0;
   out_1742316726909432173[23] = 0;
   out_1742316726909432173[24] = 0;
   out_1742316726909432173[25] = 1;
   out_1742316726909432173[26] = 0;
   out_1742316726909432173[27] = 0;
   out_1742316726909432173[28] = 0;
   out_1742316726909432173[29] = 0;
   out_1742316726909432173[30] = 0;
   out_1742316726909432173[31] = 0;
   out_1742316726909432173[32] = 0;
   out_1742316726909432173[33] = 0;
   out_1742316726909432173[34] = 0;
   out_1742316726909432173[35] = 0;
   out_1742316726909432173[36] = 0;
   out_1742316726909432173[37] = 0;
   out_1742316726909432173[38] = 0;
   out_1742316726909432173[39] = 0;
   out_1742316726909432173[40] = 0;
   out_1742316726909432173[41] = 0;
   out_1742316726909432173[42] = 0;
   out_1742316726909432173[43] = 0;
   out_1742316726909432173[44] = 1;
   out_1742316726909432173[45] = 0;
   out_1742316726909432173[46] = 0;
   out_1742316726909432173[47] = 0;
   out_1742316726909432173[48] = 0;
   out_1742316726909432173[49] = 0;
   out_1742316726909432173[50] = 0;
   out_1742316726909432173[51] = 0;
   out_1742316726909432173[52] = 0;
   out_1742316726909432173[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_492273600512734908) {
  err_fun(nom_x, delta_x, out_492273600512734908);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_8407281318931278159) {
  inv_err_fun(nom_x, true_x, out_8407281318931278159);
}
void pose_H_mod_fun(double *state, double *out_6723437536627768986) {
  H_mod_fun(state, out_6723437536627768986);
}
void pose_f_fun(double *state, double dt, double *out_4296598753248623051) {
  f_fun(state,  dt, out_4296598753248623051);
}
void pose_F_fun(double *state, double dt, double *out_8300217792148995060) {
  F_fun(state,  dt, out_8300217792148995060);
}
void pose_h_4(double *state, double *unused, double *out_3817639530133459314) {
  h_4(state, unused, out_3817639530133459314);
}
void pose_H_4(double *state, double *unused, double *out_2220924129430052356) {
  H_4(state, unused, out_2220924129430052356);
}
void pose_h_10(double *state, double *unused, double *out_2816111016099942292) {
  h_10(state, unused, out_2816111016099942292);
}
void pose_H_10(double *state, double *unused, double *out_7265272081507440162) {
  H_10(state, unused, out_7265272081507440162);
}
void pose_h_13(double *state, double *unused, double *out_6358790570682522076) {
  h_13(state, unused, out_6358790570682522076);
}
void pose_H_13(double *state, double *unused, double *out_991349695902280445) {
  H_13(state, unused, out_991349695902280445);
}
void pose_h_14(double *state, double *unused, double *out_4875917183654411249) {
  h_14(state, unused, out_4875917183654411249);
}
void pose_H_14(double *state, double *unused, double *out_1742316726909432173) {
  H_14(state, unused, out_1742316726909432173);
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
