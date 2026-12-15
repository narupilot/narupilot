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
void err_fun(double *nom_x, double *delta_x, double *out_5739773789850553586) {
   out_5739773789850553586[0] = delta_x[0] + nom_x[0];
   out_5739773789850553586[1] = delta_x[1] + nom_x[1];
   out_5739773789850553586[2] = delta_x[2] + nom_x[2];
   out_5739773789850553586[3] = delta_x[3] + nom_x[3];
   out_5739773789850553586[4] = delta_x[4] + nom_x[4];
   out_5739773789850553586[5] = delta_x[5] + nom_x[5];
   out_5739773789850553586[6] = delta_x[6] + nom_x[6];
   out_5739773789850553586[7] = delta_x[7] + nom_x[7];
   out_5739773789850553586[8] = delta_x[8] + nom_x[8];
   out_5739773789850553586[9] = delta_x[9] + nom_x[9];
   out_5739773789850553586[10] = delta_x[10] + nom_x[10];
   out_5739773789850553586[11] = delta_x[11] + nom_x[11];
   out_5739773789850553586[12] = delta_x[12] + nom_x[12];
   out_5739773789850553586[13] = delta_x[13] + nom_x[13];
   out_5739773789850553586[14] = delta_x[14] + nom_x[14];
   out_5739773789850553586[15] = delta_x[15] + nom_x[15];
   out_5739773789850553586[16] = delta_x[16] + nom_x[16];
   out_5739773789850553586[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_7952521156971530901) {
   out_7952521156971530901[0] = -nom_x[0] + true_x[0];
   out_7952521156971530901[1] = -nom_x[1] + true_x[1];
   out_7952521156971530901[2] = -nom_x[2] + true_x[2];
   out_7952521156971530901[3] = -nom_x[3] + true_x[3];
   out_7952521156971530901[4] = -nom_x[4] + true_x[4];
   out_7952521156971530901[5] = -nom_x[5] + true_x[5];
   out_7952521156971530901[6] = -nom_x[6] + true_x[6];
   out_7952521156971530901[7] = -nom_x[7] + true_x[7];
   out_7952521156971530901[8] = -nom_x[8] + true_x[8];
   out_7952521156971530901[9] = -nom_x[9] + true_x[9];
   out_7952521156971530901[10] = -nom_x[10] + true_x[10];
   out_7952521156971530901[11] = -nom_x[11] + true_x[11];
   out_7952521156971530901[12] = -nom_x[12] + true_x[12];
   out_7952521156971530901[13] = -nom_x[13] + true_x[13];
   out_7952521156971530901[14] = -nom_x[14] + true_x[14];
   out_7952521156971530901[15] = -nom_x[15] + true_x[15];
   out_7952521156971530901[16] = -nom_x[16] + true_x[16];
   out_7952521156971530901[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_4157267903049661859) {
   out_4157267903049661859[0] = 1.0;
   out_4157267903049661859[1] = 0.0;
   out_4157267903049661859[2] = 0.0;
   out_4157267903049661859[3] = 0.0;
   out_4157267903049661859[4] = 0.0;
   out_4157267903049661859[5] = 0.0;
   out_4157267903049661859[6] = 0.0;
   out_4157267903049661859[7] = 0.0;
   out_4157267903049661859[8] = 0.0;
   out_4157267903049661859[9] = 0.0;
   out_4157267903049661859[10] = 0.0;
   out_4157267903049661859[11] = 0.0;
   out_4157267903049661859[12] = 0.0;
   out_4157267903049661859[13] = 0.0;
   out_4157267903049661859[14] = 0.0;
   out_4157267903049661859[15] = 0.0;
   out_4157267903049661859[16] = 0.0;
   out_4157267903049661859[17] = 0.0;
   out_4157267903049661859[18] = 0.0;
   out_4157267903049661859[19] = 1.0;
   out_4157267903049661859[20] = 0.0;
   out_4157267903049661859[21] = 0.0;
   out_4157267903049661859[22] = 0.0;
   out_4157267903049661859[23] = 0.0;
   out_4157267903049661859[24] = 0.0;
   out_4157267903049661859[25] = 0.0;
   out_4157267903049661859[26] = 0.0;
   out_4157267903049661859[27] = 0.0;
   out_4157267903049661859[28] = 0.0;
   out_4157267903049661859[29] = 0.0;
   out_4157267903049661859[30] = 0.0;
   out_4157267903049661859[31] = 0.0;
   out_4157267903049661859[32] = 0.0;
   out_4157267903049661859[33] = 0.0;
   out_4157267903049661859[34] = 0.0;
   out_4157267903049661859[35] = 0.0;
   out_4157267903049661859[36] = 0.0;
   out_4157267903049661859[37] = 0.0;
   out_4157267903049661859[38] = 1.0;
   out_4157267903049661859[39] = 0.0;
   out_4157267903049661859[40] = 0.0;
   out_4157267903049661859[41] = 0.0;
   out_4157267903049661859[42] = 0.0;
   out_4157267903049661859[43] = 0.0;
   out_4157267903049661859[44] = 0.0;
   out_4157267903049661859[45] = 0.0;
   out_4157267903049661859[46] = 0.0;
   out_4157267903049661859[47] = 0.0;
   out_4157267903049661859[48] = 0.0;
   out_4157267903049661859[49] = 0.0;
   out_4157267903049661859[50] = 0.0;
   out_4157267903049661859[51] = 0.0;
   out_4157267903049661859[52] = 0.0;
   out_4157267903049661859[53] = 0.0;
   out_4157267903049661859[54] = 0.0;
   out_4157267903049661859[55] = 0.0;
   out_4157267903049661859[56] = 0.0;
   out_4157267903049661859[57] = 1.0;
   out_4157267903049661859[58] = 0.0;
   out_4157267903049661859[59] = 0.0;
   out_4157267903049661859[60] = 0.0;
   out_4157267903049661859[61] = 0.0;
   out_4157267903049661859[62] = 0.0;
   out_4157267903049661859[63] = 0.0;
   out_4157267903049661859[64] = 0.0;
   out_4157267903049661859[65] = 0.0;
   out_4157267903049661859[66] = 0.0;
   out_4157267903049661859[67] = 0.0;
   out_4157267903049661859[68] = 0.0;
   out_4157267903049661859[69] = 0.0;
   out_4157267903049661859[70] = 0.0;
   out_4157267903049661859[71] = 0.0;
   out_4157267903049661859[72] = 0.0;
   out_4157267903049661859[73] = 0.0;
   out_4157267903049661859[74] = 0.0;
   out_4157267903049661859[75] = 0.0;
   out_4157267903049661859[76] = 1.0;
   out_4157267903049661859[77] = 0.0;
   out_4157267903049661859[78] = 0.0;
   out_4157267903049661859[79] = 0.0;
   out_4157267903049661859[80] = 0.0;
   out_4157267903049661859[81] = 0.0;
   out_4157267903049661859[82] = 0.0;
   out_4157267903049661859[83] = 0.0;
   out_4157267903049661859[84] = 0.0;
   out_4157267903049661859[85] = 0.0;
   out_4157267903049661859[86] = 0.0;
   out_4157267903049661859[87] = 0.0;
   out_4157267903049661859[88] = 0.0;
   out_4157267903049661859[89] = 0.0;
   out_4157267903049661859[90] = 0.0;
   out_4157267903049661859[91] = 0.0;
   out_4157267903049661859[92] = 0.0;
   out_4157267903049661859[93] = 0.0;
   out_4157267903049661859[94] = 0.0;
   out_4157267903049661859[95] = 1.0;
   out_4157267903049661859[96] = 0.0;
   out_4157267903049661859[97] = 0.0;
   out_4157267903049661859[98] = 0.0;
   out_4157267903049661859[99] = 0.0;
   out_4157267903049661859[100] = 0.0;
   out_4157267903049661859[101] = 0.0;
   out_4157267903049661859[102] = 0.0;
   out_4157267903049661859[103] = 0.0;
   out_4157267903049661859[104] = 0.0;
   out_4157267903049661859[105] = 0.0;
   out_4157267903049661859[106] = 0.0;
   out_4157267903049661859[107] = 0.0;
   out_4157267903049661859[108] = 0.0;
   out_4157267903049661859[109] = 0.0;
   out_4157267903049661859[110] = 0.0;
   out_4157267903049661859[111] = 0.0;
   out_4157267903049661859[112] = 0.0;
   out_4157267903049661859[113] = 0.0;
   out_4157267903049661859[114] = 1.0;
   out_4157267903049661859[115] = 0.0;
   out_4157267903049661859[116] = 0.0;
   out_4157267903049661859[117] = 0.0;
   out_4157267903049661859[118] = 0.0;
   out_4157267903049661859[119] = 0.0;
   out_4157267903049661859[120] = 0.0;
   out_4157267903049661859[121] = 0.0;
   out_4157267903049661859[122] = 0.0;
   out_4157267903049661859[123] = 0.0;
   out_4157267903049661859[124] = 0.0;
   out_4157267903049661859[125] = 0.0;
   out_4157267903049661859[126] = 0.0;
   out_4157267903049661859[127] = 0.0;
   out_4157267903049661859[128] = 0.0;
   out_4157267903049661859[129] = 0.0;
   out_4157267903049661859[130] = 0.0;
   out_4157267903049661859[131] = 0.0;
   out_4157267903049661859[132] = 0.0;
   out_4157267903049661859[133] = 1.0;
   out_4157267903049661859[134] = 0.0;
   out_4157267903049661859[135] = 0.0;
   out_4157267903049661859[136] = 0.0;
   out_4157267903049661859[137] = 0.0;
   out_4157267903049661859[138] = 0.0;
   out_4157267903049661859[139] = 0.0;
   out_4157267903049661859[140] = 0.0;
   out_4157267903049661859[141] = 0.0;
   out_4157267903049661859[142] = 0.0;
   out_4157267903049661859[143] = 0.0;
   out_4157267903049661859[144] = 0.0;
   out_4157267903049661859[145] = 0.0;
   out_4157267903049661859[146] = 0.0;
   out_4157267903049661859[147] = 0.0;
   out_4157267903049661859[148] = 0.0;
   out_4157267903049661859[149] = 0.0;
   out_4157267903049661859[150] = 0.0;
   out_4157267903049661859[151] = 0.0;
   out_4157267903049661859[152] = 1.0;
   out_4157267903049661859[153] = 0.0;
   out_4157267903049661859[154] = 0.0;
   out_4157267903049661859[155] = 0.0;
   out_4157267903049661859[156] = 0.0;
   out_4157267903049661859[157] = 0.0;
   out_4157267903049661859[158] = 0.0;
   out_4157267903049661859[159] = 0.0;
   out_4157267903049661859[160] = 0.0;
   out_4157267903049661859[161] = 0.0;
   out_4157267903049661859[162] = 0.0;
   out_4157267903049661859[163] = 0.0;
   out_4157267903049661859[164] = 0.0;
   out_4157267903049661859[165] = 0.0;
   out_4157267903049661859[166] = 0.0;
   out_4157267903049661859[167] = 0.0;
   out_4157267903049661859[168] = 0.0;
   out_4157267903049661859[169] = 0.0;
   out_4157267903049661859[170] = 0.0;
   out_4157267903049661859[171] = 1.0;
   out_4157267903049661859[172] = 0.0;
   out_4157267903049661859[173] = 0.0;
   out_4157267903049661859[174] = 0.0;
   out_4157267903049661859[175] = 0.0;
   out_4157267903049661859[176] = 0.0;
   out_4157267903049661859[177] = 0.0;
   out_4157267903049661859[178] = 0.0;
   out_4157267903049661859[179] = 0.0;
   out_4157267903049661859[180] = 0.0;
   out_4157267903049661859[181] = 0.0;
   out_4157267903049661859[182] = 0.0;
   out_4157267903049661859[183] = 0.0;
   out_4157267903049661859[184] = 0.0;
   out_4157267903049661859[185] = 0.0;
   out_4157267903049661859[186] = 0.0;
   out_4157267903049661859[187] = 0.0;
   out_4157267903049661859[188] = 0.0;
   out_4157267903049661859[189] = 0.0;
   out_4157267903049661859[190] = 1.0;
   out_4157267903049661859[191] = 0.0;
   out_4157267903049661859[192] = 0.0;
   out_4157267903049661859[193] = 0.0;
   out_4157267903049661859[194] = 0.0;
   out_4157267903049661859[195] = 0.0;
   out_4157267903049661859[196] = 0.0;
   out_4157267903049661859[197] = 0.0;
   out_4157267903049661859[198] = 0.0;
   out_4157267903049661859[199] = 0.0;
   out_4157267903049661859[200] = 0.0;
   out_4157267903049661859[201] = 0.0;
   out_4157267903049661859[202] = 0.0;
   out_4157267903049661859[203] = 0.0;
   out_4157267903049661859[204] = 0.0;
   out_4157267903049661859[205] = 0.0;
   out_4157267903049661859[206] = 0.0;
   out_4157267903049661859[207] = 0.0;
   out_4157267903049661859[208] = 0.0;
   out_4157267903049661859[209] = 1.0;
   out_4157267903049661859[210] = 0.0;
   out_4157267903049661859[211] = 0.0;
   out_4157267903049661859[212] = 0.0;
   out_4157267903049661859[213] = 0.0;
   out_4157267903049661859[214] = 0.0;
   out_4157267903049661859[215] = 0.0;
   out_4157267903049661859[216] = 0.0;
   out_4157267903049661859[217] = 0.0;
   out_4157267903049661859[218] = 0.0;
   out_4157267903049661859[219] = 0.0;
   out_4157267903049661859[220] = 0.0;
   out_4157267903049661859[221] = 0.0;
   out_4157267903049661859[222] = 0.0;
   out_4157267903049661859[223] = 0.0;
   out_4157267903049661859[224] = 0.0;
   out_4157267903049661859[225] = 0.0;
   out_4157267903049661859[226] = 0.0;
   out_4157267903049661859[227] = 0.0;
   out_4157267903049661859[228] = 1.0;
   out_4157267903049661859[229] = 0.0;
   out_4157267903049661859[230] = 0.0;
   out_4157267903049661859[231] = 0.0;
   out_4157267903049661859[232] = 0.0;
   out_4157267903049661859[233] = 0.0;
   out_4157267903049661859[234] = 0.0;
   out_4157267903049661859[235] = 0.0;
   out_4157267903049661859[236] = 0.0;
   out_4157267903049661859[237] = 0.0;
   out_4157267903049661859[238] = 0.0;
   out_4157267903049661859[239] = 0.0;
   out_4157267903049661859[240] = 0.0;
   out_4157267903049661859[241] = 0.0;
   out_4157267903049661859[242] = 0.0;
   out_4157267903049661859[243] = 0.0;
   out_4157267903049661859[244] = 0.0;
   out_4157267903049661859[245] = 0.0;
   out_4157267903049661859[246] = 0.0;
   out_4157267903049661859[247] = 1.0;
   out_4157267903049661859[248] = 0.0;
   out_4157267903049661859[249] = 0.0;
   out_4157267903049661859[250] = 0.0;
   out_4157267903049661859[251] = 0.0;
   out_4157267903049661859[252] = 0.0;
   out_4157267903049661859[253] = 0.0;
   out_4157267903049661859[254] = 0.0;
   out_4157267903049661859[255] = 0.0;
   out_4157267903049661859[256] = 0.0;
   out_4157267903049661859[257] = 0.0;
   out_4157267903049661859[258] = 0.0;
   out_4157267903049661859[259] = 0.0;
   out_4157267903049661859[260] = 0.0;
   out_4157267903049661859[261] = 0.0;
   out_4157267903049661859[262] = 0.0;
   out_4157267903049661859[263] = 0.0;
   out_4157267903049661859[264] = 0.0;
   out_4157267903049661859[265] = 0.0;
   out_4157267903049661859[266] = 1.0;
   out_4157267903049661859[267] = 0.0;
   out_4157267903049661859[268] = 0.0;
   out_4157267903049661859[269] = 0.0;
   out_4157267903049661859[270] = 0.0;
   out_4157267903049661859[271] = 0.0;
   out_4157267903049661859[272] = 0.0;
   out_4157267903049661859[273] = 0.0;
   out_4157267903049661859[274] = 0.0;
   out_4157267903049661859[275] = 0.0;
   out_4157267903049661859[276] = 0.0;
   out_4157267903049661859[277] = 0.0;
   out_4157267903049661859[278] = 0.0;
   out_4157267903049661859[279] = 0.0;
   out_4157267903049661859[280] = 0.0;
   out_4157267903049661859[281] = 0.0;
   out_4157267903049661859[282] = 0.0;
   out_4157267903049661859[283] = 0.0;
   out_4157267903049661859[284] = 0.0;
   out_4157267903049661859[285] = 1.0;
   out_4157267903049661859[286] = 0.0;
   out_4157267903049661859[287] = 0.0;
   out_4157267903049661859[288] = 0.0;
   out_4157267903049661859[289] = 0.0;
   out_4157267903049661859[290] = 0.0;
   out_4157267903049661859[291] = 0.0;
   out_4157267903049661859[292] = 0.0;
   out_4157267903049661859[293] = 0.0;
   out_4157267903049661859[294] = 0.0;
   out_4157267903049661859[295] = 0.0;
   out_4157267903049661859[296] = 0.0;
   out_4157267903049661859[297] = 0.0;
   out_4157267903049661859[298] = 0.0;
   out_4157267903049661859[299] = 0.0;
   out_4157267903049661859[300] = 0.0;
   out_4157267903049661859[301] = 0.0;
   out_4157267903049661859[302] = 0.0;
   out_4157267903049661859[303] = 0.0;
   out_4157267903049661859[304] = 1.0;
   out_4157267903049661859[305] = 0.0;
   out_4157267903049661859[306] = 0.0;
   out_4157267903049661859[307] = 0.0;
   out_4157267903049661859[308] = 0.0;
   out_4157267903049661859[309] = 0.0;
   out_4157267903049661859[310] = 0.0;
   out_4157267903049661859[311] = 0.0;
   out_4157267903049661859[312] = 0.0;
   out_4157267903049661859[313] = 0.0;
   out_4157267903049661859[314] = 0.0;
   out_4157267903049661859[315] = 0.0;
   out_4157267903049661859[316] = 0.0;
   out_4157267903049661859[317] = 0.0;
   out_4157267903049661859[318] = 0.0;
   out_4157267903049661859[319] = 0.0;
   out_4157267903049661859[320] = 0.0;
   out_4157267903049661859[321] = 0.0;
   out_4157267903049661859[322] = 0.0;
   out_4157267903049661859[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_134056387165890825) {
   out_134056387165890825[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_134056387165890825[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_134056387165890825[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_134056387165890825[3] = dt*state[12] + state[3];
   out_134056387165890825[4] = dt*state[13] + state[4];
   out_134056387165890825[5] = dt*state[14] + state[5];
   out_134056387165890825[6] = state[6];
   out_134056387165890825[7] = state[7];
   out_134056387165890825[8] = state[8];
   out_134056387165890825[9] = state[9];
   out_134056387165890825[10] = state[10];
   out_134056387165890825[11] = state[11];
   out_134056387165890825[12] = state[12];
   out_134056387165890825[13] = state[13];
   out_134056387165890825[14] = state[14];
   out_134056387165890825[15] = state[15];
   out_134056387165890825[16] = state[16];
   out_134056387165890825[17] = state[17];
}
void F_fun(double *state, double dt, double *out_4412463880987151555) {
   out_4412463880987151555[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4412463880987151555[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4412463880987151555[2] = 0;
   out_4412463880987151555[3] = 0;
   out_4412463880987151555[4] = 0;
   out_4412463880987151555[5] = 0;
   out_4412463880987151555[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4412463880987151555[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4412463880987151555[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4412463880987151555[9] = 0;
   out_4412463880987151555[10] = 0;
   out_4412463880987151555[11] = 0;
   out_4412463880987151555[12] = 0;
   out_4412463880987151555[13] = 0;
   out_4412463880987151555[14] = 0;
   out_4412463880987151555[15] = 0;
   out_4412463880987151555[16] = 0;
   out_4412463880987151555[17] = 0;
   out_4412463880987151555[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4412463880987151555[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4412463880987151555[20] = 0;
   out_4412463880987151555[21] = 0;
   out_4412463880987151555[22] = 0;
   out_4412463880987151555[23] = 0;
   out_4412463880987151555[24] = 0;
   out_4412463880987151555[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4412463880987151555[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4412463880987151555[27] = 0;
   out_4412463880987151555[28] = 0;
   out_4412463880987151555[29] = 0;
   out_4412463880987151555[30] = 0;
   out_4412463880987151555[31] = 0;
   out_4412463880987151555[32] = 0;
   out_4412463880987151555[33] = 0;
   out_4412463880987151555[34] = 0;
   out_4412463880987151555[35] = 0;
   out_4412463880987151555[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4412463880987151555[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4412463880987151555[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4412463880987151555[39] = 0;
   out_4412463880987151555[40] = 0;
   out_4412463880987151555[41] = 0;
   out_4412463880987151555[42] = 0;
   out_4412463880987151555[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4412463880987151555[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4412463880987151555[45] = 0;
   out_4412463880987151555[46] = 0;
   out_4412463880987151555[47] = 0;
   out_4412463880987151555[48] = 0;
   out_4412463880987151555[49] = 0;
   out_4412463880987151555[50] = 0;
   out_4412463880987151555[51] = 0;
   out_4412463880987151555[52] = 0;
   out_4412463880987151555[53] = 0;
   out_4412463880987151555[54] = 0;
   out_4412463880987151555[55] = 0;
   out_4412463880987151555[56] = 0;
   out_4412463880987151555[57] = 1;
   out_4412463880987151555[58] = 0;
   out_4412463880987151555[59] = 0;
   out_4412463880987151555[60] = 0;
   out_4412463880987151555[61] = 0;
   out_4412463880987151555[62] = 0;
   out_4412463880987151555[63] = 0;
   out_4412463880987151555[64] = 0;
   out_4412463880987151555[65] = 0;
   out_4412463880987151555[66] = dt;
   out_4412463880987151555[67] = 0;
   out_4412463880987151555[68] = 0;
   out_4412463880987151555[69] = 0;
   out_4412463880987151555[70] = 0;
   out_4412463880987151555[71] = 0;
   out_4412463880987151555[72] = 0;
   out_4412463880987151555[73] = 0;
   out_4412463880987151555[74] = 0;
   out_4412463880987151555[75] = 0;
   out_4412463880987151555[76] = 1;
   out_4412463880987151555[77] = 0;
   out_4412463880987151555[78] = 0;
   out_4412463880987151555[79] = 0;
   out_4412463880987151555[80] = 0;
   out_4412463880987151555[81] = 0;
   out_4412463880987151555[82] = 0;
   out_4412463880987151555[83] = 0;
   out_4412463880987151555[84] = 0;
   out_4412463880987151555[85] = dt;
   out_4412463880987151555[86] = 0;
   out_4412463880987151555[87] = 0;
   out_4412463880987151555[88] = 0;
   out_4412463880987151555[89] = 0;
   out_4412463880987151555[90] = 0;
   out_4412463880987151555[91] = 0;
   out_4412463880987151555[92] = 0;
   out_4412463880987151555[93] = 0;
   out_4412463880987151555[94] = 0;
   out_4412463880987151555[95] = 1;
   out_4412463880987151555[96] = 0;
   out_4412463880987151555[97] = 0;
   out_4412463880987151555[98] = 0;
   out_4412463880987151555[99] = 0;
   out_4412463880987151555[100] = 0;
   out_4412463880987151555[101] = 0;
   out_4412463880987151555[102] = 0;
   out_4412463880987151555[103] = 0;
   out_4412463880987151555[104] = dt;
   out_4412463880987151555[105] = 0;
   out_4412463880987151555[106] = 0;
   out_4412463880987151555[107] = 0;
   out_4412463880987151555[108] = 0;
   out_4412463880987151555[109] = 0;
   out_4412463880987151555[110] = 0;
   out_4412463880987151555[111] = 0;
   out_4412463880987151555[112] = 0;
   out_4412463880987151555[113] = 0;
   out_4412463880987151555[114] = 1;
   out_4412463880987151555[115] = 0;
   out_4412463880987151555[116] = 0;
   out_4412463880987151555[117] = 0;
   out_4412463880987151555[118] = 0;
   out_4412463880987151555[119] = 0;
   out_4412463880987151555[120] = 0;
   out_4412463880987151555[121] = 0;
   out_4412463880987151555[122] = 0;
   out_4412463880987151555[123] = 0;
   out_4412463880987151555[124] = 0;
   out_4412463880987151555[125] = 0;
   out_4412463880987151555[126] = 0;
   out_4412463880987151555[127] = 0;
   out_4412463880987151555[128] = 0;
   out_4412463880987151555[129] = 0;
   out_4412463880987151555[130] = 0;
   out_4412463880987151555[131] = 0;
   out_4412463880987151555[132] = 0;
   out_4412463880987151555[133] = 1;
   out_4412463880987151555[134] = 0;
   out_4412463880987151555[135] = 0;
   out_4412463880987151555[136] = 0;
   out_4412463880987151555[137] = 0;
   out_4412463880987151555[138] = 0;
   out_4412463880987151555[139] = 0;
   out_4412463880987151555[140] = 0;
   out_4412463880987151555[141] = 0;
   out_4412463880987151555[142] = 0;
   out_4412463880987151555[143] = 0;
   out_4412463880987151555[144] = 0;
   out_4412463880987151555[145] = 0;
   out_4412463880987151555[146] = 0;
   out_4412463880987151555[147] = 0;
   out_4412463880987151555[148] = 0;
   out_4412463880987151555[149] = 0;
   out_4412463880987151555[150] = 0;
   out_4412463880987151555[151] = 0;
   out_4412463880987151555[152] = 1;
   out_4412463880987151555[153] = 0;
   out_4412463880987151555[154] = 0;
   out_4412463880987151555[155] = 0;
   out_4412463880987151555[156] = 0;
   out_4412463880987151555[157] = 0;
   out_4412463880987151555[158] = 0;
   out_4412463880987151555[159] = 0;
   out_4412463880987151555[160] = 0;
   out_4412463880987151555[161] = 0;
   out_4412463880987151555[162] = 0;
   out_4412463880987151555[163] = 0;
   out_4412463880987151555[164] = 0;
   out_4412463880987151555[165] = 0;
   out_4412463880987151555[166] = 0;
   out_4412463880987151555[167] = 0;
   out_4412463880987151555[168] = 0;
   out_4412463880987151555[169] = 0;
   out_4412463880987151555[170] = 0;
   out_4412463880987151555[171] = 1;
   out_4412463880987151555[172] = 0;
   out_4412463880987151555[173] = 0;
   out_4412463880987151555[174] = 0;
   out_4412463880987151555[175] = 0;
   out_4412463880987151555[176] = 0;
   out_4412463880987151555[177] = 0;
   out_4412463880987151555[178] = 0;
   out_4412463880987151555[179] = 0;
   out_4412463880987151555[180] = 0;
   out_4412463880987151555[181] = 0;
   out_4412463880987151555[182] = 0;
   out_4412463880987151555[183] = 0;
   out_4412463880987151555[184] = 0;
   out_4412463880987151555[185] = 0;
   out_4412463880987151555[186] = 0;
   out_4412463880987151555[187] = 0;
   out_4412463880987151555[188] = 0;
   out_4412463880987151555[189] = 0;
   out_4412463880987151555[190] = 1;
   out_4412463880987151555[191] = 0;
   out_4412463880987151555[192] = 0;
   out_4412463880987151555[193] = 0;
   out_4412463880987151555[194] = 0;
   out_4412463880987151555[195] = 0;
   out_4412463880987151555[196] = 0;
   out_4412463880987151555[197] = 0;
   out_4412463880987151555[198] = 0;
   out_4412463880987151555[199] = 0;
   out_4412463880987151555[200] = 0;
   out_4412463880987151555[201] = 0;
   out_4412463880987151555[202] = 0;
   out_4412463880987151555[203] = 0;
   out_4412463880987151555[204] = 0;
   out_4412463880987151555[205] = 0;
   out_4412463880987151555[206] = 0;
   out_4412463880987151555[207] = 0;
   out_4412463880987151555[208] = 0;
   out_4412463880987151555[209] = 1;
   out_4412463880987151555[210] = 0;
   out_4412463880987151555[211] = 0;
   out_4412463880987151555[212] = 0;
   out_4412463880987151555[213] = 0;
   out_4412463880987151555[214] = 0;
   out_4412463880987151555[215] = 0;
   out_4412463880987151555[216] = 0;
   out_4412463880987151555[217] = 0;
   out_4412463880987151555[218] = 0;
   out_4412463880987151555[219] = 0;
   out_4412463880987151555[220] = 0;
   out_4412463880987151555[221] = 0;
   out_4412463880987151555[222] = 0;
   out_4412463880987151555[223] = 0;
   out_4412463880987151555[224] = 0;
   out_4412463880987151555[225] = 0;
   out_4412463880987151555[226] = 0;
   out_4412463880987151555[227] = 0;
   out_4412463880987151555[228] = 1;
   out_4412463880987151555[229] = 0;
   out_4412463880987151555[230] = 0;
   out_4412463880987151555[231] = 0;
   out_4412463880987151555[232] = 0;
   out_4412463880987151555[233] = 0;
   out_4412463880987151555[234] = 0;
   out_4412463880987151555[235] = 0;
   out_4412463880987151555[236] = 0;
   out_4412463880987151555[237] = 0;
   out_4412463880987151555[238] = 0;
   out_4412463880987151555[239] = 0;
   out_4412463880987151555[240] = 0;
   out_4412463880987151555[241] = 0;
   out_4412463880987151555[242] = 0;
   out_4412463880987151555[243] = 0;
   out_4412463880987151555[244] = 0;
   out_4412463880987151555[245] = 0;
   out_4412463880987151555[246] = 0;
   out_4412463880987151555[247] = 1;
   out_4412463880987151555[248] = 0;
   out_4412463880987151555[249] = 0;
   out_4412463880987151555[250] = 0;
   out_4412463880987151555[251] = 0;
   out_4412463880987151555[252] = 0;
   out_4412463880987151555[253] = 0;
   out_4412463880987151555[254] = 0;
   out_4412463880987151555[255] = 0;
   out_4412463880987151555[256] = 0;
   out_4412463880987151555[257] = 0;
   out_4412463880987151555[258] = 0;
   out_4412463880987151555[259] = 0;
   out_4412463880987151555[260] = 0;
   out_4412463880987151555[261] = 0;
   out_4412463880987151555[262] = 0;
   out_4412463880987151555[263] = 0;
   out_4412463880987151555[264] = 0;
   out_4412463880987151555[265] = 0;
   out_4412463880987151555[266] = 1;
   out_4412463880987151555[267] = 0;
   out_4412463880987151555[268] = 0;
   out_4412463880987151555[269] = 0;
   out_4412463880987151555[270] = 0;
   out_4412463880987151555[271] = 0;
   out_4412463880987151555[272] = 0;
   out_4412463880987151555[273] = 0;
   out_4412463880987151555[274] = 0;
   out_4412463880987151555[275] = 0;
   out_4412463880987151555[276] = 0;
   out_4412463880987151555[277] = 0;
   out_4412463880987151555[278] = 0;
   out_4412463880987151555[279] = 0;
   out_4412463880987151555[280] = 0;
   out_4412463880987151555[281] = 0;
   out_4412463880987151555[282] = 0;
   out_4412463880987151555[283] = 0;
   out_4412463880987151555[284] = 0;
   out_4412463880987151555[285] = 1;
   out_4412463880987151555[286] = 0;
   out_4412463880987151555[287] = 0;
   out_4412463880987151555[288] = 0;
   out_4412463880987151555[289] = 0;
   out_4412463880987151555[290] = 0;
   out_4412463880987151555[291] = 0;
   out_4412463880987151555[292] = 0;
   out_4412463880987151555[293] = 0;
   out_4412463880987151555[294] = 0;
   out_4412463880987151555[295] = 0;
   out_4412463880987151555[296] = 0;
   out_4412463880987151555[297] = 0;
   out_4412463880987151555[298] = 0;
   out_4412463880987151555[299] = 0;
   out_4412463880987151555[300] = 0;
   out_4412463880987151555[301] = 0;
   out_4412463880987151555[302] = 0;
   out_4412463880987151555[303] = 0;
   out_4412463880987151555[304] = 1;
   out_4412463880987151555[305] = 0;
   out_4412463880987151555[306] = 0;
   out_4412463880987151555[307] = 0;
   out_4412463880987151555[308] = 0;
   out_4412463880987151555[309] = 0;
   out_4412463880987151555[310] = 0;
   out_4412463880987151555[311] = 0;
   out_4412463880987151555[312] = 0;
   out_4412463880987151555[313] = 0;
   out_4412463880987151555[314] = 0;
   out_4412463880987151555[315] = 0;
   out_4412463880987151555[316] = 0;
   out_4412463880987151555[317] = 0;
   out_4412463880987151555[318] = 0;
   out_4412463880987151555[319] = 0;
   out_4412463880987151555[320] = 0;
   out_4412463880987151555[321] = 0;
   out_4412463880987151555[322] = 0;
   out_4412463880987151555[323] = 1;
}
void h_4(double *state, double *unused, double *out_3683975828565439346) {
   out_3683975828565439346[0] = state[6] + state[9];
   out_3683975828565439346[1] = state[7] + state[10];
   out_3683975828565439346[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_3944273935922750691) {
   out_3944273935922750691[0] = 0;
   out_3944273935922750691[1] = 0;
   out_3944273935922750691[2] = 0;
   out_3944273935922750691[3] = 0;
   out_3944273935922750691[4] = 0;
   out_3944273935922750691[5] = 0;
   out_3944273935922750691[6] = 1;
   out_3944273935922750691[7] = 0;
   out_3944273935922750691[8] = 0;
   out_3944273935922750691[9] = 1;
   out_3944273935922750691[10] = 0;
   out_3944273935922750691[11] = 0;
   out_3944273935922750691[12] = 0;
   out_3944273935922750691[13] = 0;
   out_3944273935922750691[14] = 0;
   out_3944273935922750691[15] = 0;
   out_3944273935922750691[16] = 0;
   out_3944273935922750691[17] = 0;
   out_3944273935922750691[18] = 0;
   out_3944273935922750691[19] = 0;
   out_3944273935922750691[20] = 0;
   out_3944273935922750691[21] = 0;
   out_3944273935922750691[22] = 0;
   out_3944273935922750691[23] = 0;
   out_3944273935922750691[24] = 0;
   out_3944273935922750691[25] = 1;
   out_3944273935922750691[26] = 0;
   out_3944273935922750691[27] = 0;
   out_3944273935922750691[28] = 1;
   out_3944273935922750691[29] = 0;
   out_3944273935922750691[30] = 0;
   out_3944273935922750691[31] = 0;
   out_3944273935922750691[32] = 0;
   out_3944273935922750691[33] = 0;
   out_3944273935922750691[34] = 0;
   out_3944273935922750691[35] = 0;
   out_3944273935922750691[36] = 0;
   out_3944273935922750691[37] = 0;
   out_3944273935922750691[38] = 0;
   out_3944273935922750691[39] = 0;
   out_3944273935922750691[40] = 0;
   out_3944273935922750691[41] = 0;
   out_3944273935922750691[42] = 0;
   out_3944273935922750691[43] = 0;
   out_3944273935922750691[44] = 1;
   out_3944273935922750691[45] = 0;
   out_3944273935922750691[46] = 0;
   out_3944273935922750691[47] = 1;
   out_3944273935922750691[48] = 0;
   out_3944273935922750691[49] = 0;
   out_3944273935922750691[50] = 0;
   out_3944273935922750691[51] = 0;
   out_3944273935922750691[52] = 0;
   out_3944273935922750691[53] = 0;
}
void h_10(double *state, double *unused, double *out_6947736293403550602) {
   out_6947736293403550602[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_6947736293403550602[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_6947736293403550602[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_1879751171382999424) {
   out_1879751171382999424[0] = 0;
   out_1879751171382999424[1] = 9.8100000000000005*cos(state[1]);
   out_1879751171382999424[2] = 0;
   out_1879751171382999424[3] = 0;
   out_1879751171382999424[4] = -state[8];
   out_1879751171382999424[5] = state[7];
   out_1879751171382999424[6] = 0;
   out_1879751171382999424[7] = state[5];
   out_1879751171382999424[8] = -state[4];
   out_1879751171382999424[9] = 0;
   out_1879751171382999424[10] = 0;
   out_1879751171382999424[11] = 0;
   out_1879751171382999424[12] = 1;
   out_1879751171382999424[13] = 0;
   out_1879751171382999424[14] = 0;
   out_1879751171382999424[15] = 1;
   out_1879751171382999424[16] = 0;
   out_1879751171382999424[17] = 0;
   out_1879751171382999424[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_1879751171382999424[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_1879751171382999424[20] = 0;
   out_1879751171382999424[21] = state[8];
   out_1879751171382999424[22] = 0;
   out_1879751171382999424[23] = -state[6];
   out_1879751171382999424[24] = -state[5];
   out_1879751171382999424[25] = 0;
   out_1879751171382999424[26] = state[3];
   out_1879751171382999424[27] = 0;
   out_1879751171382999424[28] = 0;
   out_1879751171382999424[29] = 0;
   out_1879751171382999424[30] = 0;
   out_1879751171382999424[31] = 1;
   out_1879751171382999424[32] = 0;
   out_1879751171382999424[33] = 0;
   out_1879751171382999424[34] = 1;
   out_1879751171382999424[35] = 0;
   out_1879751171382999424[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_1879751171382999424[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_1879751171382999424[38] = 0;
   out_1879751171382999424[39] = -state[7];
   out_1879751171382999424[40] = state[6];
   out_1879751171382999424[41] = 0;
   out_1879751171382999424[42] = state[4];
   out_1879751171382999424[43] = -state[3];
   out_1879751171382999424[44] = 0;
   out_1879751171382999424[45] = 0;
   out_1879751171382999424[46] = 0;
   out_1879751171382999424[47] = 0;
   out_1879751171382999424[48] = 0;
   out_1879751171382999424[49] = 0;
   out_1879751171382999424[50] = 1;
   out_1879751171382999424[51] = 0;
   out_1879751171382999424[52] = 0;
   out_1879751171382999424[53] = 1;
}
void h_13(double *state, double *unused, double *out_8671982276493529351) {
   out_8671982276493529351[0] = state[3];
   out_8671982276493529351[1] = state[4];
   out_8671982276493529351[2] = state[5];
}
void H_13(double *state, double *unused, double *out_732000110590417890) {
   out_732000110590417890[0] = 0;
   out_732000110590417890[1] = 0;
   out_732000110590417890[2] = 0;
   out_732000110590417890[3] = 1;
   out_732000110590417890[4] = 0;
   out_732000110590417890[5] = 0;
   out_732000110590417890[6] = 0;
   out_732000110590417890[7] = 0;
   out_732000110590417890[8] = 0;
   out_732000110590417890[9] = 0;
   out_732000110590417890[10] = 0;
   out_732000110590417890[11] = 0;
   out_732000110590417890[12] = 0;
   out_732000110590417890[13] = 0;
   out_732000110590417890[14] = 0;
   out_732000110590417890[15] = 0;
   out_732000110590417890[16] = 0;
   out_732000110590417890[17] = 0;
   out_732000110590417890[18] = 0;
   out_732000110590417890[19] = 0;
   out_732000110590417890[20] = 0;
   out_732000110590417890[21] = 0;
   out_732000110590417890[22] = 1;
   out_732000110590417890[23] = 0;
   out_732000110590417890[24] = 0;
   out_732000110590417890[25] = 0;
   out_732000110590417890[26] = 0;
   out_732000110590417890[27] = 0;
   out_732000110590417890[28] = 0;
   out_732000110590417890[29] = 0;
   out_732000110590417890[30] = 0;
   out_732000110590417890[31] = 0;
   out_732000110590417890[32] = 0;
   out_732000110590417890[33] = 0;
   out_732000110590417890[34] = 0;
   out_732000110590417890[35] = 0;
   out_732000110590417890[36] = 0;
   out_732000110590417890[37] = 0;
   out_732000110590417890[38] = 0;
   out_732000110590417890[39] = 0;
   out_732000110590417890[40] = 0;
   out_732000110590417890[41] = 1;
   out_732000110590417890[42] = 0;
   out_732000110590417890[43] = 0;
   out_732000110590417890[44] = 0;
   out_732000110590417890[45] = 0;
   out_732000110590417890[46] = 0;
   out_732000110590417890[47] = 0;
   out_732000110590417890[48] = 0;
   out_732000110590417890[49] = 0;
   out_732000110590417890[50] = 0;
   out_732000110590417890[51] = 0;
   out_732000110590417890[52] = 0;
   out_732000110590417890[53] = 0;
}
void h_14(double *state, double *unused, double *out_6023294985553620560) {
   out_6023294985553620560[0] = state[6];
   out_6023294985553620560[1] = state[7];
   out_6023294985553620560[2] = state[8];
}
void H_14(double *state, double *unused, double *out_18966920416733838) {
   out_18966920416733838[0] = 0;
   out_18966920416733838[1] = 0;
   out_18966920416733838[2] = 0;
   out_18966920416733838[3] = 0;
   out_18966920416733838[4] = 0;
   out_18966920416733838[5] = 0;
   out_18966920416733838[6] = 1;
   out_18966920416733838[7] = 0;
   out_18966920416733838[8] = 0;
   out_18966920416733838[9] = 0;
   out_18966920416733838[10] = 0;
   out_18966920416733838[11] = 0;
   out_18966920416733838[12] = 0;
   out_18966920416733838[13] = 0;
   out_18966920416733838[14] = 0;
   out_18966920416733838[15] = 0;
   out_18966920416733838[16] = 0;
   out_18966920416733838[17] = 0;
   out_18966920416733838[18] = 0;
   out_18966920416733838[19] = 0;
   out_18966920416733838[20] = 0;
   out_18966920416733838[21] = 0;
   out_18966920416733838[22] = 0;
   out_18966920416733838[23] = 0;
   out_18966920416733838[24] = 0;
   out_18966920416733838[25] = 1;
   out_18966920416733838[26] = 0;
   out_18966920416733838[27] = 0;
   out_18966920416733838[28] = 0;
   out_18966920416733838[29] = 0;
   out_18966920416733838[30] = 0;
   out_18966920416733838[31] = 0;
   out_18966920416733838[32] = 0;
   out_18966920416733838[33] = 0;
   out_18966920416733838[34] = 0;
   out_18966920416733838[35] = 0;
   out_18966920416733838[36] = 0;
   out_18966920416733838[37] = 0;
   out_18966920416733838[38] = 0;
   out_18966920416733838[39] = 0;
   out_18966920416733838[40] = 0;
   out_18966920416733838[41] = 0;
   out_18966920416733838[42] = 0;
   out_18966920416733838[43] = 0;
   out_18966920416733838[44] = 1;
   out_18966920416733838[45] = 0;
   out_18966920416733838[46] = 0;
   out_18966920416733838[47] = 0;
   out_18966920416733838[48] = 0;
   out_18966920416733838[49] = 0;
   out_18966920416733838[50] = 0;
   out_18966920416733838[51] = 0;
   out_18966920416733838[52] = 0;
   out_18966920416733838[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_5739773789850553586) {
  err_fun(nom_x, delta_x, out_5739773789850553586);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_7952521156971530901) {
  inv_err_fun(nom_x, true_x, out_7952521156971530901);
}
void pose_H_mod_fun(double *state, double *out_4157267903049661859) {
  H_mod_fun(state, out_4157267903049661859);
}
void pose_f_fun(double *state, double dt, double *out_134056387165890825) {
  f_fun(state,  dt, out_134056387165890825);
}
void pose_F_fun(double *state, double dt, double *out_4412463880987151555) {
  F_fun(state,  dt, out_4412463880987151555);
}
void pose_h_4(double *state, double *unused, double *out_3683975828565439346) {
  h_4(state, unused, out_3683975828565439346);
}
void pose_H_4(double *state, double *unused, double *out_3944273935922750691) {
  H_4(state, unused, out_3944273935922750691);
}
void pose_h_10(double *state, double *unused, double *out_6947736293403550602) {
  h_10(state, unused, out_6947736293403550602);
}
void pose_H_10(double *state, double *unused, double *out_1879751171382999424) {
  H_10(state, unused, out_1879751171382999424);
}
void pose_h_13(double *state, double *unused, double *out_8671982276493529351) {
  h_13(state, unused, out_8671982276493529351);
}
void pose_H_13(double *state, double *unused, double *out_732000110590417890) {
  H_13(state, unused, out_732000110590417890);
}
void pose_h_14(double *state, double *unused, double *out_6023294985553620560) {
  h_14(state, unused, out_6023294985553620560);
}
void pose_H_14(double *state, double *unused, double *out_18966920416733838) {
  H_14(state, unused, out_18966920416733838);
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
