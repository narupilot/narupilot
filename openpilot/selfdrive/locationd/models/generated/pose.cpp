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
void err_fun(double *nom_x, double *delta_x, double *out_8894239327667045058) {
   out_8894239327667045058[0] = delta_x[0] + nom_x[0];
   out_8894239327667045058[1] = delta_x[1] + nom_x[1];
   out_8894239327667045058[2] = delta_x[2] + nom_x[2];
   out_8894239327667045058[3] = delta_x[3] + nom_x[3];
   out_8894239327667045058[4] = delta_x[4] + nom_x[4];
   out_8894239327667045058[5] = delta_x[5] + nom_x[5];
   out_8894239327667045058[6] = delta_x[6] + nom_x[6];
   out_8894239327667045058[7] = delta_x[7] + nom_x[7];
   out_8894239327667045058[8] = delta_x[8] + nom_x[8];
   out_8894239327667045058[9] = delta_x[9] + nom_x[9];
   out_8894239327667045058[10] = delta_x[10] + nom_x[10];
   out_8894239327667045058[11] = delta_x[11] + nom_x[11];
   out_8894239327667045058[12] = delta_x[12] + nom_x[12];
   out_8894239327667045058[13] = delta_x[13] + nom_x[13];
   out_8894239327667045058[14] = delta_x[14] + nom_x[14];
   out_8894239327667045058[15] = delta_x[15] + nom_x[15];
   out_8894239327667045058[16] = delta_x[16] + nom_x[16];
   out_8894239327667045058[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_209033784852755589) {
   out_209033784852755589[0] = -nom_x[0] + true_x[0];
   out_209033784852755589[1] = -nom_x[1] + true_x[1];
   out_209033784852755589[2] = -nom_x[2] + true_x[2];
   out_209033784852755589[3] = -nom_x[3] + true_x[3];
   out_209033784852755589[4] = -nom_x[4] + true_x[4];
   out_209033784852755589[5] = -nom_x[5] + true_x[5];
   out_209033784852755589[6] = -nom_x[6] + true_x[6];
   out_209033784852755589[7] = -nom_x[7] + true_x[7];
   out_209033784852755589[8] = -nom_x[8] + true_x[8];
   out_209033784852755589[9] = -nom_x[9] + true_x[9];
   out_209033784852755589[10] = -nom_x[10] + true_x[10];
   out_209033784852755589[11] = -nom_x[11] + true_x[11];
   out_209033784852755589[12] = -nom_x[12] + true_x[12];
   out_209033784852755589[13] = -nom_x[13] + true_x[13];
   out_209033784852755589[14] = -nom_x[14] + true_x[14];
   out_209033784852755589[15] = -nom_x[15] + true_x[15];
   out_209033784852755589[16] = -nom_x[16] + true_x[16];
   out_209033784852755589[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_4244796271207231996) {
   out_4244796271207231996[0] = 1.0;
   out_4244796271207231996[1] = 0.0;
   out_4244796271207231996[2] = 0.0;
   out_4244796271207231996[3] = 0.0;
   out_4244796271207231996[4] = 0.0;
   out_4244796271207231996[5] = 0.0;
   out_4244796271207231996[6] = 0.0;
   out_4244796271207231996[7] = 0.0;
   out_4244796271207231996[8] = 0.0;
   out_4244796271207231996[9] = 0.0;
   out_4244796271207231996[10] = 0.0;
   out_4244796271207231996[11] = 0.0;
   out_4244796271207231996[12] = 0.0;
   out_4244796271207231996[13] = 0.0;
   out_4244796271207231996[14] = 0.0;
   out_4244796271207231996[15] = 0.0;
   out_4244796271207231996[16] = 0.0;
   out_4244796271207231996[17] = 0.0;
   out_4244796271207231996[18] = 0.0;
   out_4244796271207231996[19] = 1.0;
   out_4244796271207231996[20] = 0.0;
   out_4244796271207231996[21] = 0.0;
   out_4244796271207231996[22] = 0.0;
   out_4244796271207231996[23] = 0.0;
   out_4244796271207231996[24] = 0.0;
   out_4244796271207231996[25] = 0.0;
   out_4244796271207231996[26] = 0.0;
   out_4244796271207231996[27] = 0.0;
   out_4244796271207231996[28] = 0.0;
   out_4244796271207231996[29] = 0.0;
   out_4244796271207231996[30] = 0.0;
   out_4244796271207231996[31] = 0.0;
   out_4244796271207231996[32] = 0.0;
   out_4244796271207231996[33] = 0.0;
   out_4244796271207231996[34] = 0.0;
   out_4244796271207231996[35] = 0.0;
   out_4244796271207231996[36] = 0.0;
   out_4244796271207231996[37] = 0.0;
   out_4244796271207231996[38] = 1.0;
   out_4244796271207231996[39] = 0.0;
   out_4244796271207231996[40] = 0.0;
   out_4244796271207231996[41] = 0.0;
   out_4244796271207231996[42] = 0.0;
   out_4244796271207231996[43] = 0.0;
   out_4244796271207231996[44] = 0.0;
   out_4244796271207231996[45] = 0.0;
   out_4244796271207231996[46] = 0.0;
   out_4244796271207231996[47] = 0.0;
   out_4244796271207231996[48] = 0.0;
   out_4244796271207231996[49] = 0.0;
   out_4244796271207231996[50] = 0.0;
   out_4244796271207231996[51] = 0.0;
   out_4244796271207231996[52] = 0.0;
   out_4244796271207231996[53] = 0.0;
   out_4244796271207231996[54] = 0.0;
   out_4244796271207231996[55] = 0.0;
   out_4244796271207231996[56] = 0.0;
   out_4244796271207231996[57] = 1.0;
   out_4244796271207231996[58] = 0.0;
   out_4244796271207231996[59] = 0.0;
   out_4244796271207231996[60] = 0.0;
   out_4244796271207231996[61] = 0.0;
   out_4244796271207231996[62] = 0.0;
   out_4244796271207231996[63] = 0.0;
   out_4244796271207231996[64] = 0.0;
   out_4244796271207231996[65] = 0.0;
   out_4244796271207231996[66] = 0.0;
   out_4244796271207231996[67] = 0.0;
   out_4244796271207231996[68] = 0.0;
   out_4244796271207231996[69] = 0.0;
   out_4244796271207231996[70] = 0.0;
   out_4244796271207231996[71] = 0.0;
   out_4244796271207231996[72] = 0.0;
   out_4244796271207231996[73] = 0.0;
   out_4244796271207231996[74] = 0.0;
   out_4244796271207231996[75] = 0.0;
   out_4244796271207231996[76] = 1.0;
   out_4244796271207231996[77] = 0.0;
   out_4244796271207231996[78] = 0.0;
   out_4244796271207231996[79] = 0.0;
   out_4244796271207231996[80] = 0.0;
   out_4244796271207231996[81] = 0.0;
   out_4244796271207231996[82] = 0.0;
   out_4244796271207231996[83] = 0.0;
   out_4244796271207231996[84] = 0.0;
   out_4244796271207231996[85] = 0.0;
   out_4244796271207231996[86] = 0.0;
   out_4244796271207231996[87] = 0.0;
   out_4244796271207231996[88] = 0.0;
   out_4244796271207231996[89] = 0.0;
   out_4244796271207231996[90] = 0.0;
   out_4244796271207231996[91] = 0.0;
   out_4244796271207231996[92] = 0.0;
   out_4244796271207231996[93] = 0.0;
   out_4244796271207231996[94] = 0.0;
   out_4244796271207231996[95] = 1.0;
   out_4244796271207231996[96] = 0.0;
   out_4244796271207231996[97] = 0.0;
   out_4244796271207231996[98] = 0.0;
   out_4244796271207231996[99] = 0.0;
   out_4244796271207231996[100] = 0.0;
   out_4244796271207231996[101] = 0.0;
   out_4244796271207231996[102] = 0.0;
   out_4244796271207231996[103] = 0.0;
   out_4244796271207231996[104] = 0.0;
   out_4244796271207231996[105] = 0.0;
   out_4244796271207231996[106] = 0.0;
   out_4244796271207231996[107] = 0.0;
   out_4244796271207231996[108] = 0.0;
   out_4244796271207231996[109] = 0.0;
   out_4244796271207231996[110] = 0.0;
   out_4244796271207231996[111] = 0.0;
   out_4244796271207231996[112] = 0.0;
   out_4244796271207231996[113] = 0.0;
   out_4244796271207231996[114] = 1.0;
   out_4244796271207231996[115] = 0.0;
   out_4244796271207231996[116] = 0.0;
   out_4244796271207231996[117] = 0.0;
   out_4244796271207231996[118] = 0.0;
   out_4244796271207231996[119] = 0.0;
   out_4244796271207231996[120] = 0.0;
   out_4244796271207231996[121] = 0.0;
   out_4244796271207231996[122] = 0.0;
   out_4244796271207231996[123] = 0.0;
   out_4244796271207231996[124] = 0.0;
   out_4244796271207231996[125] = 0.0;
   out_4244796271207231996[126] = 0.0;
   out_4244796271207231996[127] = 0.0;
   out_4244796271207231996[128] = 0.0;
   out_4244796271207231996[129] = 0.0;
   out_4244796271207231996[130] = 0.0;
   out_4244796271207231996[131] = 0.0;
   out_4244796271207231996[132] = 0.0;
   out_4244796271207231996[133] = 1.0;
   out_4244796271207231996[134] = 0.0;
   out_4244796271207231996[135] = 0.0;
   out_4244796271207231996[136] = 0.0;
   out_4244796271207231996[137] = 0.0;
   out_4244796271207231996[138] = 0.0;
   out_4244796271207231996[139] = 0.0;
   out_4244796271207231996[140] = 0.0;
   out_4244796271207231996[141] = 0.0;
   out_4244796271207231996[142] = 0.0;
   out_4244796271207231996[143] = 0.0;
   out_4244796271207231996[144] = 0.0;
   out_4244796271207231996[145] = 0.0;
   out_4244796271207231996[146] = 0.0;
   out_4244796271207231996[147] = 0.0;
   out_4244796271207231996[148] = 0.0;
   out_4244796271207231996[149] = 0.0;
   out_4244796271207231996[150] = 0.0;
   out_4244796271207231996[151] = 0.0;
   out_4244796271207231996[152] = 1.0;
   out_4244796271207231996[153] = 0.0;
   out_4244796271207231996[154] = 0.0;
   out_4244796271207231996[155] = 0.0;
   out_4244796271207231996[156] = 0.0;
   out_4244796271207231996[157] = 0.0;
   out_4244796271207231996[158] = 0.0;
   out_4244796271207231996[159] = 0.0;
   out_4244796271207231996[160] = 0.0;
   out_4244796271207231996[161] = 0.0;
   out_4244796271207231996[162] = 0.0;
   out_4244796271207231996[163] = 0.0;
   out_4244796271207231996[164] = 0.0;
   out_4244796271207231996[165] = 0.0;
   out_4244796271207231996[166] = 0.0;
   out_4244796271207231996[167] = 0.0;
   out_4244796271207231996[168] = 0.0;
   out_4244796271207231996[169] = 0.0;
   out_4244796271207231996[170] = 0.0;
   out_4244796271207231996[171] = 1.0;
   out_4244796271207231996[172] = 0.0;
   out_4244796271207231996[173] = 0.0;
   out_4244796271207231996[174] = 0.0;
   out_4244796271207231996[175] = 0.0;
   out_4244796271207231996[176] = 0.0;
   out_4244796271207231996[177] = 0.0;
   out_4244796271207231996[178] = 0.0;
   out_4244796271207231996[179] = 0.0;
   out_4244796271207231996[180] = 0.0;
   out_4244796271207231996[181] = 0.0;
   out_4244796271207231996[182] = 0.0;
   out_4244796271207231996[183] = 0.0;
   out_4244796271207231996[184] = 0.0;
   out_4244796271207231996[185] = 0.0;
   out_4244796271207231996[186] = 0.0;
   out_4244796271207231996[187] = 0.0;
   out_4244796271207231996[188] = 0.0;
   out_4244796271207231996[189] = 0.0;
   out_4244796271207231996[190] = 1.0;
   out_4244796271207231996[191] = 0.0;
   out_4244796271207231996[192] = 0.0;
   out_4244796271207231996[193] = 0.0;
   out_4244796271207231996[194] = 0.0;
   out_4244796271207231996[195] = 0.0;
   out_4244796271207231996[196] = 0.0;
   out_4244796271207231996[197] = 0.0;
   out_4244796271207231996[198] = 0.0;
   out_4244796271207231996[199] = 0.0;
   out_4244796271207231996[200] = 0.0;
   out_4244796271207231996[201] = 0.0;
   out_4244796271207231996[202] = 0.0;
   out_4244796271207231996[203] = 0.0;
   out_4244796271207231996[204] = 0.0;
   out_4244796271207231996[205] = 0.0;
   out_4244796271207231996[206] = 0.0;
   out_4244796271207231996[207] = 0.0;
   out_4244796271207231996[208] = 0.0;
   out_4244796271207231996[209] = 1.0;
   out_4244796271207231996[210] = 0.0;
   out_4244796271207231996[211] = 0.0;
   out_4244796271207231996[212] = 0.0;
   out_4244796271207231996[213] = 0.0;
   out_4244796271207231996[214] = 0.0;
   out_4244796271207231996[215] = 0.0;
   out_4244796271207231996[216] = 0.0;
   out_4244796271207231996[217] = 0.0;
   out_4244796271207231996[218] = 0.0;
   out_4244796271207231996[219] = 0.0;
   out_4244796271207231996[220] = 0.0;
   out_4244796271207231996[221] = 0.0;
   out_4244796271207231996[222] = 0.0;
   out_4244796271207231996[223] = 0.0;
   out_4244796271207231996[224] = 0.0;
   out_4244796271207231996[225] = 0.0;
   out_4244796271207231996[226] = 0.0;
   out_4244796271207231996[227] = 0.0;
   out_4244796271207231996[228] = 1.0;
   out_4244796271207231996[229] = 0.0;
   out_4244796271207231996[230] = 0.0;
   out_4244796271207231996[231] = 0.0;
   out_4244796271207231996[232] = 0.0;
   out_4244796271207231996[233] = 0.0;
   out_4244796271207231996[234] = 0.0;
   out_4244796271207231996[235] = 0.0;
   out_4244796271207231996[236] = 0.0;
   out_4244796271207231996[237] = 0.0;
   out_4244796271207231996[238] = 0.0;
   out_4244796271207231996[239] = 0.0;
   out_4244796271207231996[240] = 0.0;
   out_4244796271207231996[241] = 0.0;
   out_4244796271207231996[242] = 0.0;
   out_4244796271207231996[243] = 0.0;
   out_4244796271207231996[244] = 0.0;
   out_4244796271207231996[245] = 0.0;
   out_4244796271207231996[246] = 0.0;
   out_4244796271207231996[247] = 1.0;
   out_4244796271207231996[248] = 0.0;
   out_4244796271207231996[249] = 0.0;
   out_4244796271207231996[250] = 0.0;
   out_4244796271207231996[251] = 0.0;
   out_4244796271207231996[252] = 0.0;
   out_4244796271207231996[253] = 0.0;
   out_4244796271207231996[254] = 0.0;
   out_4244796271207231996[255] = 0.0;
   out_4244796271207231996[256] = 0.0;
   out_4244796271207231996[257] = 0.0;
   out_4244796271207231996[258] = 0.0;
   out_4244796271207231996[259] = 0.0;
   out_4244796271207231996[260] = 0.0;
   out_4244796271207231996[261] = 0.0;
   out_4244796271207231996[262] = 0.0;
   out_4244796271207231996[263] = 0.0;
   out_4244796271207231996[264] = 0.0;
   out_4244796271207231996[265] = 0.0;
   out_4244796271207231996[266] = 1.0;
   out_4244796271207231996[267] = 0.0;
   out_4244796271207231996[268] = 0.0;
   out_4244796271207231996[269] = 0.0;
   out_4244796271207231996[270] = 0.0;
   out_4244796271207231996[271] = 0.0;
   out_4244796271207231996[272] = 0.0;
   out_4244796271207231996[273] = 0.0;
   out_4244796271207231996[274] = 0.0;
   out_4244796271207231996[275] = 0.0;
   out_4244796271207231996[276] = 0.0;
   out_4244796271207231996[277] = 0.0;
   out_4244796271207231996[278] = 0.0;
   out_4244796271207231996[279] = 0.0;
   out_4244796271207231996[280] = 0.0;
   out_4244796271207231996[281] = 0.0;
   out_4244796271207231996[282] = 0.0;
   out_4244796271207231996[283] = 0.0;
   out_4244796271207231996[284] = 0.0;
   out_4244796271207231996[285] = 1.0;
   out_4244796271207231996[286] = 0.0;
   out_4244796271207231996[287] = 0.0;
   out_4244796271207231996[288] = 0.0;
   out_4244796271207231996[289] = 0.0;
   out_4244796271207231996[290] = 0.0;
   out_4244796271207231996[291] = 0.0;
   out_4244796271207231996[292] = 0.0;
   out_4244796271207231996[293] = 0.0;
   out_4244796271207231996[294] = 0.0;
   out_4244796271207231996[295] = 0.0;
   out_4244796271207231996[296] = 0.0;
   out_4244796271207231996[297] = 0.0;
   out_4244796271207231996[298] = 0.0;
   out_4244796271207231996[299] = 0.0;
   out_4244796271207231996[300] = 0.0;
   out_4244796271207231996[301] = 0.0;
   out_4244796271207231996[302] = 0.0;
   out_4244796271207231996[303] = 0.0;
   out_4244796271207231996[304] = 1.0;
   out_4244796271207231996[305] = 0.0;
   out_4244796271207231996[306] = 0.0;
   out_4244796271207231996[307] = 0.0;
   out_4244796271207231996[308] = 0.0;
   out_4244796271207231996[309] = 0.0;
   out_4244796271207231996[310] = 0.0;
   out_4244796271207231996[311] = 0.0;
   out_4244796271207231996[312] = 0.0;
   out_4244796271207231996[313] = 0.0;
   out_4244796271207231996[314] = 0.0;
   out_4244796271207231996[315] = 0.0;
   out_4244796271207231996[316] = 0.0;
   out_4244796271207231996[317] = 0.0;
   out_4244796271207231996[318] = 0.0;
   out_4244796271207231996[319] = 0.0;
   out_4244796271207231996[320] = 0.0;
   out_4244796271207231996[321] = 0.0;
   out_4244796271207231996[322] = 0.0;
   out_4244796271207231996[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_3181674439865676717) {
   out_3181674439865676717[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_3181674439865676717[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_3181674439865676717[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_3181674439865676717[3] = dt*state[12] + state[3];
   out_3181674439865676717[4] = dt*state[13] + state[4];
   out_3181674439865676717[5] = dt*state[14] + state[5];
   out_3181674439865676717[6] = state[6];
   out_3181674439865676717[7] = state[7];
   out_3181674439865676717[8] = state[8];
   out_3181674439865676717[9] = state[9];
   out_3181674439865676717[10] = state[10];
   out_3181674439865676717[11] = state[11];
   out_3181674439865676717[12] = state[12];
   out_3181674439865676717[13] = state[13];
   out_3181674439865676717[14] = state[14];
   out_3181674439865676717[15] = state[15];
   out_3181674439865676717[16] = state[16];
   out_3181674439865676717[17] = state[17];
}
void F_fun(double *state, double dt, double *out_4006367869255590431) {
   out_4006367869255590431[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4006367869255590431[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4006367869255590431[2] = 0;
   out_4006367869255590431[3] = 0;
   out_4006367869255590431[4] = 0;
   out_4006367869255590431[5] = 0;
   out_4006367869255590431[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4006367869255590431[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4006367869255590431[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4006367869255590431[9] = 0;
   out_4006367869255590431[10] = 0;
   out_4006367869255590431[11] = 0;
   out_4006367869255590431[12] = 0;
   out_4006367869255590431[13] = 0;
   out_4006367869255590431[14] = 0;
   out_4006367869255590431[15] = 0;
   out_4006367869255590431[16] = 0;
   out_4006367869255590431[17] = 0;
   out_4006367869255590431[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4006367869255590431[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4006367869255590431[20] = 0;
   out_4006367869255590431[21] = 0;
   out_4006367869255590431[22] = 0;
   out_4006367869255590431[23] = 0;
   out_4006367869255590431[24] = 0;
   out_4006367869255590431[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4006367869255590431[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4006367869255590431[27] = 0;
   out_4006367869255590431[28] = 0;
   out_4006367869255590431[29] = 0;
   out_4006367869255590431[30] = 0;
   out_4006367869255590431[31] = 0;
   out_4006367869255590431[32] = 0;
   out_4006367869255590431[33] = 0;
   out_4006367869255590431[34] = 0;
   out_4006367869255590431[35] = 0;
   out_4006367869255590431[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4006367869255590431[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4006367869255590431[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4006367869255590431[39] = 0;
   out_4006367869255590431[40] = 0;
   out_4006367869255590431[41] = 0;
   out_4006367869255590431[42] = 0;
   out_4006367869255590431[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4006367869255590431[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4006367869255590431[45] = 0;
   out_4006367869255590431[46] = 0;
   out_4006367869255590431[47] = 0;
   out_4006367869255590431[48] = 0;
   out_4006367869255590431[49] = 0;
   out_4006367869255590431[50] = 0;
   out_4006367869255590431[51] = 0;
   out_4006367869255590431[52] = 0;
   out_4006367869255590431[53] = 0;
   out_4006367869255590431[54] = 0;
   out_4006367869255590431[55] = 0;
   out_4006367869255590431[56] = 0;
   out_4006367869255590431[57] = 1;
   out_4006367869255590431[58] = 0;
   out_4006367869255590431[59] = 0;
   out_4006367869255590431[60] = 0;
   out_4006367869255590431[61] = 0;
   out_4006367869255590431[62] = 0;
   out_4006367869255590431[63] = 0;
   out_4006367869255590431[64] = 0;
   out_4006367869255590431[65] = 0;
   out_4006367869255590431[66] = dt;
   out_4006367869255590431[67] = 0;
   out_4006367869255590431[68] = 0;
   out_4006367869255590431[69] = 0;
   out_4006367869255590431[70] = 0;
   out_4006367869255590431[71] = 0;
   out_4006367869255590431[72] = 0;
   out_4006367869255590431[73] = 0;
   out_4006367869255590431[74] = 0;
   out_4006367869255590431[75] = 0;
   out_4006367869255590431[76] = 1;
   out_4006367869255590431[77] = 0;
   out_4006367869255590431[78] = 0;
   out_4006367869255590431[79] = 0;
   out_4006367869255590431[80] = 0;
   out_4006367869255590431[81] = 0;
   out_4006367869255590431[82] = 0;
   out_4006367869255590431[83] = 0;
   out_4006367869255590431[84] = 0;
   out_4006367869255590431[85] = dt;
   out_4006367869255590431[86] = 0;
   out_4006367869255590431[87] = 0;
   out_4006367869255590431[88] = 0;
   out_4006367869255590431[89] = 0;
   out_4006367869255590431[90] = 0;
   out_4006367869255590431[91] = 0;
   out_4006367869255590431[92] = 0;
   out_4006367869255590431[93] = 0;
   out_4006367869255590431[94] = 0;
   out_4006367869255590431[95] = 1;
   out_4006367869255590431[96] = 0;
   out_4006367869255590431[97] = 0;
   out_4006367869255590431[98] = 0;
   out_4006367869255590431[99] = 0;
   out_4006367869255590431[100] = 0;
   out_4006367869255590431[101] = 0;
   out_4006367869255590431[102] = 0;
   out_4006367869255590431[103] = 0;
   out_4006367869255590431[104] = dt;
   out_4006367869255590431[105] = 0;
   out_4006367869255590431[106] = 0;
   out_4006367869255590431[107] = 0;
   out_4006367869255590431[108] = 0;
   out_4006367869255590431[109] = 0;
   out_4006367869255590431[110] = 0;
   out_4006367869255590431[111] = 0;
   out_4006367869255590431[112] = 0;
   out_4006367869255590431[113] = 0;
   out_4006367869255590431[114] = 1;
   out_4006367869255590431[115] = 0;
   out_4006367869255590431[116] = 0;
   out_4006367869255590431[117] = 0;
   out_4006367869255590431[118] = 0;
   out_4006367869255590431[119] = 0;
   out_4006367869255590431[120] = 0;
   out_4006367869255590431[121] = 0;
   out_4006367869255590431[122] = 0;
   out_4006367869255590431[123] = 0;
   out_4006367869255590431[124] = 0;
   out_4006367869255590431[125] = 0;
   out_4006367869255590431[126] = 0;
   out_4006367869255590431[127] = 0;
   out_4006367869255590431[128] = 0;
   out_4006367869255590431[129] = 0;
   out_4006367869255590431[130] = 0;
   out_4006367869255590431[131] = 0;
   out_4006367869255590431[132] = 0;
   out_4006367869255590431[133] = 1;
   out_4006367869255590431[134] = 0;
   out_4006367869255590431[135] = 0;
   out_4006367869255590431[136] = 0;
   out_4006367869255590431[137] = 0;
   out_4006367869255590431[138] = 0;
   out_4006367869255590431[139] = 0;
   out_4006367869255590431[140] = 0;
   out_4006367869255590431[141] = 0;
   out_4006367869255590431[142] = 0;
   out_4006367869255590431[143] = 0;
   out_4006367869255590431[144] = 0;
   out_4006367869255590431[145] = 0;
   out_4006367869255590431[146] = 0;
   out_4006367869255590431[147] = 0;
   out_4006367869255590431[148] = 0;
   out_4006367869255590431[149] = 0;
   out_4006367869255590431[150] = 0;
   out_4006367869255590431[151] = 0;
   out_4006367869255590431[152] = 1;
   out_4006367869255590431[153] = 0;
   out_4006367869255590431[154] = 0;
   out_4006367869255590431[155] = 0;
   out_4006367869255590431[156] = 0;
   out_4006367869255590431[157] = 0;
   out_4006367869255590431[158] = 0;
   out_4006367869255590431[159] = 0;
   out_4006367869255590431[160] = 0;
   out_4006367869255590431[161] = 0;
   out_4006367869255590431[162] = 0;
   out_4006367869255590431[163] = 0;
   out_4006367869255590431[164] = 0;
   out_4006367869255590431[165] = 0;
   out_4006367869255590431[166] = 0;
   out_4006367869255590431[167] = 0;
   out_4006367869255590431[168] = 0;
   out_4006367869255590431[169] = 0;
   out_4006367869255590431[170] = 0;
   out_4006367869255590431[171] = 1;
   out_4006367869255590431[172] = 0;
   out_4006367869255590431[173] = 0;
   out_4006367869255590431[174] = 0;
   out_4006367869255590431[175] = 0;
   out_4006367869255590431[176] = 0;
   out_4006367869255590431[177] = 0;
   out_4006367869255590431[178] = 0;
   out_4006367869255590431[179] = 0;
   out_4006367869255590431[180] = 0;
   out_4006367869255590431[181] = 0;
   out_4006367869255590431[182] = 0;
   out_4006367869255590431[183] = 0;
   out_4006367869255590431[184] = 0;
   out_4006367869255590431[185] = 0;
   out_4006367869255590431[186] = 0;
   out_4006367869255590431[187] = 0;
   out_4006367869255590431[188] = 0;
   out_4006367869255590431[189] = 0;
   out_4006367869255590431[190] = 1;
   out_4006367869255590431[191] = 0;
   out_4006367869255590431[192] = 0;
   out_4006367869255590431[193] = 0;
   out_4006367869255590431[194] = 0;
   out_4006367869255590431[195] = 0;
   out_4006367869255590431[196] = 0;
   out_4006367869255590431[197] = 0;
   out_4006367869255590431[198] = 0;
   out_4006367869255590431[199] = 0;
   out_4006367869255590431[200] = 0;
   out_4006367869255590431[201] = 0;
   out_4006367869255590431[202] = 0;
   out_4006367869255590431[203] = 0;
   out_4006367869255590431[204] = 0;
   out_4006367869255590431[205] = 0;
   out_4006367869255590431[206] = 0;
   out_4006367869255590431[207] = 0;
   out_4006367869255590431[208] = 0;
   out_4006367869255590431[209] = 1;
   out_4006367869255590431[210] = 0;
   out_4006367869255590431[211] = 0;
   out_4006367869255590431[212] = 0;
   out_4006367869255590431[213] = 0;
   out_4006367869255590431[214] = 0;
   out_4006367869255590431[215] = 0;
   out_4006367869255590431[216] = 0;
   out_4006367869255590431[217] = 0;
   out_4006367869255590431[218] = 0;
   out_4006367869255590431[219] = 0;
   out_4006367869255590431[220] = 0;
   out_4006367869255590431[221] = 0;
   out_4006367869255590431[222] = 0;
   out_4006367869255590431[223] = 0;
   out_4006367869255590431[224] = 0;
   out_4006367869255590431[225] = 0;
   out_4006367869255590431[226] = 0;
   out_4006367869255590431[227] = 0;
   out_4006367869255590431[228] = 1;
   out_4006367869255590431[229] = 0;
   out_4006367869255590431[230] = 0;
   out_4006367869255590431[231] = 0;
   out_4006367869255590431[232] = 0;
   out_4006367869255590431[233] = 0;
   out_4006367869255590431[234] = 0;
   out_4006367869255590431[235] = 0;
   out_4006367869255590431[236] = 0;
   out_4006367869255590431[237] = 0;
   out_4006367869255590431[238] = 0;
   out_4006367869255590431[239] = 0;
   out_4006367869255590431[240] = 0;
   out_4006367869255590431[241] = 0;
   out_4006367869255590431[242] = 0;
   out_4006367869255590431[243] = 0;
   out_4006367869255590431[244] = 0;
   out_4006367869255590431[245] = 0;
   out_4006367869255590431[246] = 0;
   out_4006367869255590431[247] = 1;
   out_4006367869255590431[248] = 0;
   out_4006367869255590431[249] = 0;
   out_4006367869255590431[250] = 0;
   out_4006367869255590431[251] = 0;
   out_4006367869255590431[252] = 0;
   out_4006367869255590431[253] = 0;
   out_4006367869255590431[254] = 0;
   out_4006367869255590431[255] = 0;
   out_4006367869255590431[256] = 0;
   out_4006367869255590431[257] = 0;
   out_4006367869255590431[258] = 0;
   out_4006367869255590431[259] = 0;
   out_4006367869255590431[260] = 0;
   out_4006367869255590431[261] = 0;
   out_4006367869255590431[262] = 0;
   out_4006367869255590431[263] = 0;
   out_4006367869255590431[264] = 0;
   out_4006367869255590431[265] = 0;
   out_4006367869255590431[266] = 1;
   out_4006367869255590431[267] = 0;
   out_4006367869255590431[268] = 0;
   out_4006367869255590431[269] = 0;
   out_4006367869255590431[270] = 0;
   out_4006367869255590431[271] = 0;
   out_4006367869255590431[272] = 0;
   out_4006367869255590431[273] = 0;
   out_4006367869255590431[274] = 0;
   out_4006367869255590431[275] = 0;
   out_4006367869255590431[276] = 0;
   out_4006367869255590431[277] = 0;
   out_4006367869255590431[278] = 0;
   out_4006367869255590431[279] = 0;
   out_4006367869255590431[280] = 0;
   out_4006367869255590431[281] = 0;
   out_4006367869255590431[282] = 0;
   out_4006367869255590431[283] = 0;
   out_4006367869255590431[284] = 0;
   out_4006367869255590431[285] = 1;
   out_4006367869255590431[286] = 0;
   out_4006367869255590431[287] = 0;
   out_4006367869255590431[288] = 0;
   out_4006367869255590431[289] = 0;
   out_4006367869255590431[290] = 0;
   out_4006367869255590431[291] = 0;
   out_4006367869255590431[292] = 0;
   out_4006367869255590431[293] = 0;
   out_4006367869255590431[294] = 0;
   out_4006367869255590431[295] = 0;
   out_4006367869255590431[296] = 0;
   out_4006367869255590431[297] = 0;
   out_4006367869255590431[298] = 0;
   out_4006367869255590431[299] = 0;
   out_4006367869255590431[300] = 0;
   out_4006367869255590431[301] = 0;
   out_4006367869255590431[302] = 0;
   out_4006367869255590431[303] = 0;
   out_4006367869255590431[304] = 1;
   out_4006367869255590431[305] = 0;
   out_4006367869255590431[306] = 0;
   out_4006367869255590431[307] = 0;
   out_4006367869255590431[308] = 0;
   out_4006367869255590431[309] = 0;
   out_4006367869255590431[310] = 0;
   out_4006367869255590431[311] = 0;
   out_4006367869255590431[312] = 0;
   out_4006367869255590431[313] = 0;
   out_4006367869255590431[314] = 0;
   out_4006367869255590431[315] = 0;
   out_4006367869255590431[316] = 0;
   out_4006367869255590431[317] = 0;
   out_4006367869255590431[318] = 0;
   out_4006367869255590431[319] = 0;
   out_4006367869255590431[320] = 0;
   out_4006367869255590431[321] = 0;
   out_4006367869255590431[322] = 0;
   out_4006367869255590431[323] = 1;
}
void h_4(double *state, double *unused, double *out_9076835210232515653) {
   out_9076835210232515653[0] = state[6] + state[9];
   out_9076835210232515653[1] = state[7] + state[10];
   out_9076835210232515653[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_2351285367611455906) {
   out_2351285367611455906[0] = 0;
   out_2351285367611455906[1] = 0;
   out_2351285367611455906[2] = 0;
   out_2351285367611455906[3] = 0;
   out_2351285367611455906[4] = 0;
   out_2351285367611455906[5] = 0;
   out_2351285367611455906[6] = 1;
   out_2351285367611455906[7] = 0;
   out_2351285367611455906[8] = 0;
   out_2351285367611455906[9] = 1;
   out_2351285367611455906[10] = 0;
   out_2351285367611455906[11] = 0;
   out_2351285367611455906[12] = 0;
   out_2351285367611455906[13] = 0;
   out_2351285367611455906[14] = 0;
   out_2351285367611455906[15] = 0;
   out_2351285367611455906[16] = 0;
   out_2351285367611455906[17] = 0;
   out_2351285367611455906[18] = 0;
   out_2351285367611455906[19] = 0;
   out_2351285367611455906[20] = 0;
   out_2351285367611455906[21] = 0;
   out_2351285367611455906[22] = 0;
   out_2351285367611455906[23] = 0;
   out_2351285367611455906[24] = 0;
   out_2351285367611455906[25] = 1;
   out_2351285367611455906[26] = 0;
   out_2351285367611455906[27] = 0;
   out_2351285367611455906[28] = 1;
   out_2351285367611455906[29] = 0;
   out_2351285367611455906[30] = 0;
   out_2351285367611455906[31] = 0;
   out_2351285367611455906[32] = 0;
   out_2351285367611455906[33] = 0;
   out_2351285367611455906[34] = 0;
   out_2351285367611455906[35] = 0;
   out_2351285367611455906[36] = 0;
   out_2351285367611455906[37] = 0;
   out_2351285367611455906[38] = 0;
   out_2351285367611455906[39] = 0;
   out_2351285367611455906[40] = 0;
   out_2351285367611455906[41] = 0;
   out_2351285367611455906[42] = 0;
   out_2351285367611455906[43] = 0;
   out_2351285367611455906[44] = 1;
   out_2351285367611455906[45] = 0;
   out_2351285367611455906[46] = 0;
   out_2351285367611455906[47] = 1;
   out_2351285367611455906[48] = 0;
   out_2351285367611455906[49] = 0;
   out_2351285367611455906[50] = 0;
   out_2351285367611455906[51] = 0;
   out_2351285367611455906[52] = 0;
   out_2351285367611455906[53] = 0;
}
void h_10(double *state, double *unused, double *out_9121688699159486496) {
   out_9121688699159486496[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_9121688699159486496[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_9121688699159486496[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_8564583453205971163) {
   out_8564583453205971163[0] = 0;
   out_8564583453205971163[1] = 9.8100000000000005*cos(state[1]);
   out_8564583453205971163[2] = 0;
   out_8564583453205971163[3] = 0;
   out_8564583453205971163[4] = -state[8];
   out_8564583453205971163[5] = state[7];
   out_8564583453205971163[6] = 0;
   out_8564583453205971163[7] = state[5];
   out_8564583453205971163[8] = -state[4];
   out_8564583453205971163[9] = 0;
   out_8564583453205971163[10] = 0;
   out_8564583453205971163[11] = 0;
   out_8564583453205971163[12] = 1;
   out_8564583453205971163[13] = 0;
   out_8564583453205971163[14] = 0;
   out_8564583453205971163[15] = 1;
   out_8564583453205971163[16] = 0;
   out_8564583453205971163[17] = 0;
   out_8564583453205971163[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_8564583453205971163[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_8564583453205971163[20] = 0;
   out_8564583453205971163[21] = state[8];
   out_8564583453205971163[22] = 0;
   out_8564583453205971163[23] = -state[6];
   out_8564583453205971163[24] = -state[5];
   out_8564583453205971163[25] = 0;
   out_8564583453205971163[26] = state[3];
   out_8564583453205971163[27] = 0;
   out_8564583453205971163[28] = 0;
   out_8564583453205971163[29] = 0;
   out_8564583453205971163[30] = 0;
   out_8564583453205971163[31] = 1;
   out_8564583453205971163[32] = 0;
   out_8564583453205971163[33] = 0;
   out_8564583453205971163[34] = 1;
   out_8564583453205971163[35] = 0;
   out_8564583453205971163[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_8564583453205971163[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_8564583453205971163[38] = 0;
   out_8564583453205971163[39] = -state[7];
   out_8564583453205971163[40] = state[6];
   out_8564583453205971163[41] = 0;
   out_8564583453205971163[42] = state[4];
   out_8564583453205971163[43] = -state[3];
   out_8564583453205971163[44] = 0;
   out_8564583453205971163[45] = 0;
   out_8564583453205971163[46] = 0;
   out_8564583453205971163[47] = 0;
   out_8564583453205971163[48] = 0;
   out_8564583453205971163[49] = 0;
   out_8564583453205971163[50] = 1;
   out_8564583453205971163[51] = 0;
   out_8564583453205971163[52] = 0;
   out_8564583453205971163[53] = 1;
}
void h_13(double *state, double *unused, double *out_4099168786328838370) {
   out_4099168786328838370[0] = state[3];
   out_4099168786328838370[1] = state[4];
   out_4099168786328838370[2] = state[5];
}
void H_13(double *state, double *unused, double *out_5563559192943788707) {
   out_5563559192943788707[0] = 0;
   out_5563559192943788707[1] = 0;
   out_5563559192943788707[2] = 0;
   out_5563559192943788707[3] = 1;
   out_5563559192943788707[4] = 0;
   out_5563559192943788707[5] = 0;
   out_5563559192943788707[6] = 0;
   out_5563559192943788707[7] = 0;
   out_5563559192943788707[8] = 0;
   out_5563559192943788707[9] = 0;
   out_5563559192943788707[10] = 0;
   out_5563559192943788707[11] = 0;
   out_5563559192943788707[12] = 0;
   out_5563559192943788707[13] = 0;
   out_5563559192943788707[14] = 0;
   out_5563559192943788707[15] = 0;
   out_5563559192943788707[16] = 0;
   out_5563559192943788707[17] = 0;
   out_5563559192943788707[18] = 0;
   out_5563559192943788707[19] = 0;
   out_5563559192943788707[20] = 0;
   out_5563559192943788707[21] = 0;
   out_5563559192943788707[22] = 1;
   out_5563559192943788707[23] = 0;
   out_5563559192943788707[24] = 0;
   out_5563559192943788707[25] = 0;
   out_5563559192943788707[26] = 0;
   out_5563559192943788707[27] = 0;
   out_5563559192943788707[28] = 0;
   out_5563559192943788707[29] = 0;
   out_5563559192943788707[30] = 0;
   out_5563559192943788707[31] = 0;
   out_5563559192943788707[32] = 0;
   out_5563559192943788707[33] = 0;
   out_5563559192943788707[34] = 0;
   out_5563559192943788707[35] = 0;
   out_5563559192943788707[36] = 0;
   out_5563559192943788707[37] = 0;
   out_5563559192943788707[38] = 0;
   out_5563559192943788707[39] = 0;
   out_5563559192943788707[40] = 0;
   out_5563559192943788707[41] = 1;
   out_5563559192943788707[42] = 0;
   out_5563559192943788707[43] = 0;
   out_5563559192943788707[44] = 0;
   out_5563559192943788707[45] = 0;
   out_5563559192943788707[46] = 0;
   out_5563559192943788707[47] = 0;
   out_5563559192943788707[48] = 0;
   out_5563559192943788707[49] = 0;
   out_5563559192943788707[50] = 0;
   out_5563559192943788707[51] = 0;
   out_5563559192943788707[52] = 0;
   out_5563559192943788707[53] = 0;
}
void h_14(double *state, double *unused, double *out_5292866037937330696) {
   out_5292866037937330696[0] = state[6];
   out_5292866037937330696[1] = state[7];
   out_5292866037937330696[2] = state[8];
}
void H_14(double *state, double *unused, double *out_6314526223950940435) {
   out_6314526223950940435[0] = 0;
   out_6314526223950940435[1] = 0;
   out_6314526223950940435[2] = 0;
   out_6314526223950940435[3] = 0;
   out_6314526223950940435[4] = 0;
   out_6314526223950940435[5] = 0;
   out_6314526223950940435[6] = 1;
   out_6314526223950940435[7] = 0;
   out_6314526223950940435[8] = 0;
   out_6314526223950940435[9] = 0;
   out_6314526223950940435[10] = 0;
   out_6314526223950940435[11] = 0;
   out_6314526223950940435[12] = 0;
   out_6314526223950940435[13] = 0;
   out_6314526223950940435[14] = 0;
   out_6314526223950940435[15] = 0;
   out_6314526223950940435[16] = 0;
   out_6314526223950940435[17] = 0;
   out_6314526223950940435[18] = 0;
   out_6314526223950940435[19] = 0;
   out_6314526223950940435[20] = 0;
   out_6314526223950940435[21] = 0;
   out_6314526223950940435[22] = 0;
   out_6314526223950940435[23] = 0;
   out_6314526223950940435[24] = 0;
   out_6314526223950940435[25] = 1;
   out_6314526223950940435[26] = 0;
   out_6314526223950940435[27] = 0;
   out_6314526223950940435[28] = 0;
   out_6314526223950940435[29] = 0;
   out_6314526223950940435[30] = 0;
   out_6314526223950940435[31] = 0;
   out_6314526223950940435[32] = 0;
   out_6314526223950940435[33] = 0;
   out_6314526223950940435[34] = 0;
   out_6314526223950940435[35] = 0;
   out_6314526223950940435[36] = 0;
   out_6314526223950940435[37] = 0;
   out_6314526223950940435[38] = 0;
   out_6314526223950940435[39] = 0;
   out_6314526223950940435[40] = 0;
   out_6314526223950940435[41] = 0;
   out_6314526223950940435[42] = 0;
   out_6314526223950940435[43] = 0;
   out_6314526223950940435[44] = 1;
   out_6314526223950940435[45] = 0;
   out_6314526223950940435[46] = 0;
   out_6314526223950940435[47] = 0;
   out_6314526223950940435[48] = 0;
   out_6314526223950940435[49] = 0;
   out_6314526223950940435[50] = 0;
   out_6314526223950940435[51] = 0;
   out_6314526223950940435[52] = 0;
   out_6314526223950940435[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_8894239327667045058) {
  err_fun(nom_x, delta_x, out_8894239327667045058);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_209033784852755589) {
  inv_err_fun(nom_x, true_x, out_209033784852755589);
}
void pose_H_mod_fun(double *state, double *out_4244796271207231996) {
  H_mod_fun(state, out_4244796271207231996);
}
void pose_f_fun(double *state, double dt, double *out_3181674439865676717) {
  f_fun(state,  dt, out_3181674439865676717);
}
void pose_F_fun(double *state, double dt, double *out_4006367869255590431) {
  F_fun(state,  dt, out_4006367869255590431);
}
void pose_h_4(double *state, double *unused, double *out_9076835210232515653) {
  h_4(state, unused, out_9076835210232515653);
}
void pose_H_4(double *state, double *unused, double *out_2351285367611455906) {
  H_4(state, unused, out_2351285367611455906);
}
void pose_h_10(double *state, double *unused, double *out_9121688699159486496) {
  h_10(state, unused, out_9121688699159486496);
}
void pose_H_10(double *state, double *unused, double *out_8564583453205971163) {
  H_10(state, unused, out_8564583453205971163);
}
void pose_h_13(double *state, double *unused, double *out_4099168786328838370) {
  h_13(state, unused, out_4099168786328838370);
}
void pose_H_13(double *state, double *unused, double *out_5563559192943788707) {
  H_13(state, unused, out_5563559192943788707);
}
void pose_h_14(double *state, double *unused, double *out_5292866037937330696) {
  h_14(state, unused, out_5292866037937330696);
}
void pose_H_14(double *state, double *unused, double *out_6314526223950940435) {
  H_14(state, unused, out_6314526223950940435);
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
