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
void err_fun(double *nom_x, double *delta_x, double *out_8921514170479155055) {
   out_8921514170479155055[0] = delta_x[0] + nom_x[0];
   out_8921514170479155055[1] = delta_x[1] + nom_x[1];
   out_8921514170479155055[2] = delta_x[2] + nom_x[2];
   out_8921514170479155055[3] = delta_x[3] + nom_x[3];
   out_8921514170479155055[4] = delta_x[4] + nom_x[4];
   out_8921514170479155055[5] = delta_x[5] + nom_x[5];
   out_8921514170479155055[6] = delta_x[6] + nom_x[6];
   out_8921514170479155055[7] = delta_x[7] + nom_x[7];
   out_8921514170479155055[8] = delta_x[8] + nom_x[8];
   out_8921514170479155055[9] = delta_x[9] + nom_x[9];
   out_8921514170479155055[10] = delta_x[10] + nom_x[10];
   out_8921514170479155055[11] = delta_x[11] + nom_x[11];
   out_8921514170479155055[12] = delta_x[12] + nom_x[12];
   out_8921514170479155055[13] = delta_x[13] + nom_x[13];
   out_8921514170479155055[14] = delta_x[14] + nom_x[14];
   out_8921514170479155055[15] = delta_x[15] + nom_x[15];
   out_8921514170479155055[16] = delta_x[16] + nom_x[16];
   out_8921514170479155055[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_7911547645367653120) {
   out_7911547645367653120[0] = -nom_x[0] + true_x[0];
   out_7911547645367653120[1] = -nom_x[1] + true_x[1];
   out_7911547645367653120[2] = -nom_x[2] + true_x[2];
   out_7911547645367653120[3] = -nom_x[3] + true_x[3];
   out_7911547645367653120[4] = -nom_x[4] + true_x[4];
   out_7911547645367653120[5] = -nom_x[5] + true_x[5];
   out_7911547645367653120[6] = -nom_x[6] + true_x[6];
   out_7911547645367653120[7] = -nom_x[7] + true_x[7];
   out_7911547645367653120[8] = -nom_x[8] + true_x[8];
   out_7911547645367653120[9] = -nom_x[9] + true_x[9];
   out_7911547645367653120[10] = -nom_x[10] + true_x[10];
   out_7911547645367653120[11] = -nom_x[11] + true_x[11];
   out_7911547645367653120[12] = -nom_x[12] + true_x[12];
   out_7911547645367653120[13] = -nom_x[13] + true_x[13];
   out_7911547645367653120[14] = -nom_x[14] + true_x[14];
   out_7911547645367653120[15] = -nom_x[15] + true_x[15];
   out_7911547645367653120[16] = -nom_x[16] + true_x[16];
   out_7911547645367653120[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_3135318078644988717) {
   out_3135318078644988717[0] = 1.0;
   out_3135318078644988717[1] = 0.0;
   out_3135318078644988717[2] = 0.0;
   out_3135318078644988717[3] = 0.0;
   out_3135318078644988717[4] = 0.0;
   out_3135318078644988717[5] = 0.0;
   out_3135318078644988717[6] = 0.0;
   out_3135318078644988717[7] = 0.0;
   out_3135318078644988717[8] = 0.0;
   out_3135318078644988717[9] = 0.0;
   out_3135318078644988717[10] = 0.0;
   out_3135318078644988717[11] = 0.0;
   out_3135318078644988717[12] = 0.0;
   out_3135318078644988717[13] = 0.0;
   out_3135318078644988717[14] = 0.0;
   out_3135318078644988717[15] = 0.0;
   out_3135318078644988717[16] = 0.0;
   out_3135318078644988717[17] = 0.0;
   out_3135318078644988717[18] = 0.0;
   out_3135318078644988717[19] = 1.0;
   out_3135318078644988717[20] = 0.0;
   out_3135318078644988717[21] = 0.0;
   out_3135318078644988717[22] = 0.0;
   out_3135318078644988717[23] = 0.0;
   out_3135318078644988717[24] = 0.0;
   out_3135318078644988717[25] = 0.0;
   out_3135318078644988717[26] = 0.0;
   out_3135318078644988717[27] = 0.0;
   out_3135318078644988717[28] = 0.0;
   out_3135318078644988717[29] = 0.0;
   out_3135318078644988717[30] = 0.0;
   out_3135318078644988717[31] = 0.0;
   out_3135318078644988717[32] = 0.0;
   out_3135318078644988717[33] = 0.0;
   out_3135318078644988717[34] = 0.0;
   out_3135318078644988717[35] = 0.0;
   out_3135318078644988717[36] = 0.0;
   out_3135318078644988717[37] = 0.0;
   out_3135318078644988717[38] = 1.0;
   out_3135318078644988717[39] = 0.0;
   out_3135318078644988717[40] = 0.0;
   out_3135318078644988717[41] = 0.0;
   out_3135318078644988717[42] = 0.0;
   out_3135318078644988717[43] = 0.0;
   out_3135318078644988717[44] = 0.0;
   out_3135318078644988717[45] = 0.0;
   out_3135318078644988717[46] = 0.0;
   out_3135318078644988717[47] = 0.0;
   out_3135318078644988717[48] = 0.0;
   out_3135318078644988717[49] = 0.0;
   out_3135318078644988717[50] = 0.0;
   out_3135318078644988717[51] = 0.0;
   out_3135318078644988717[52] = 0.0;
   out_3135318078644988717[53] = 0.0;
   out_3135318078644988717[54] = 0.0;
   out_3135318078644988717[55] = 0.0;
   out_3135318078644988717[56] = 0.0;
   out_3135318078644988717[57] = 1.0;
   out_3135318078644988717[58] = 0.0;
   out_3135318078644988717[59] = 0.0;
   out_3135318078644988717[60] = 0.0;
   out_3135318078644988717[61] = 0.0;
   out_3135318078644988717[62] = 0.0;
   out_3135318078644988717[63] = 0.0;
   out_3135318078644988717[64] = 0.0;
   out_3135318078644988717[65] = 0.0;
   out_3135318078644988717[66] = 0.0;
   out_3135318078644988717[67] = 0.0;
   out_3135318078644988717[68] = 0.0;
   out_3135318078644988717[69] = 0.0;
   out_3135318078644988717[70] = 0.0;
   out_3135318078644988717[71] = 0.0;
   out_3135318078644988717[72] = 0.0;
   out_3135318078644988717[73] = 0.0;
   out_3135318078644988717[74] = 0.0;
   out_3135318078644988717[75] = 0.0;
   out_3135318078644988717[76] = 1.0;
   out_3135318078644988717[77] = 0.0;
   out_3135318078644988717[78] = 0.0;
   out_3135318078644988717[79] = 0.0;
   out_3135318078644988717[80] = 0.0;
   out_3135318078644988717[81] = 0.0;
   out_3135318078644988717[82] = 0.0;
   out_3135318078644988717[83] = 0.0;
   out_3135318078644988717[84] = 0.0;
   out_3135318078644988717[85] = 0.0;
   out_3135318078644988717[86] = 0.0;
   out_3135318078644988717[87] = 0.0;
   out_3135318078644988717[88] = 0.0;
   out_3135318078644988717[89] = 0.0;
   out_3135318078644988717[90] = 0.0;
   out_3135318078644988717[91] = 0.0;
   out_3135318078644988717[92] = 0.0;
   out_3135318078644988717[93] = 0.0;
   out_3135318078644988717[94] = 0.0;
   out_3135318078644988717[95] = 1.0;
   out_3135318078644988717[96] = 0.0;
   out_3135318078644988717[97] = 0.0;
   out_3135318078644988717[98] = 0.0;
   out_3135318078644988717[99] = 0.0;
   out_3135318078644988717[100] = 0.0;
   out_3135318078644988717[101] = 0.0;
   out_3135318078644988717[102] = 0.0;
   out_3135318078644988717[103] = 0.0;
   out_3135318078644988717[104] = 0.0;
   out_3135318078644988717[105] = 0.0;
   out_3135318078644988717[106] = 0.0;
   out_3135318078644988717[107] = 0.0;
   out_3135318078644988717[108] = 0.0;
   out_3135318078644988717[109] = 0.0;
   out_3135318078644988717[110] = 0.0;
   out_3135318078644988717[111] = 0.0;
   out_3135318078644988717[112] = 0.0;
   out_3135318078644988717[113] = 0.0;
   out_3135318078644988717[114] = 1.0;
   out_3135318078644988717[115] = 0.0;
   out_3135318078644988717[116] = 0.0;
   out_3135318078644988717[117] = 0.0;
   out_3135318078644988717[118] = 0.0;
   out_3135318078644988717[119] = 0.0;
   out_3135318078644988717[120] = 0.0;
   out_3135318078644988717[121] = 0.0;
   out_3135318078644988717[122] = 0.0;
   out_3135318078644988717[123] = 0.0;
   out_3135318078644988717[124] = 0.0;
   out_3135318078644988717[125] = 0.0;
   out_3135318078644988717[126] = 0.0;
   out_3135318078644988717[127] = 0.0;
   out_3135318078644988717[128] = 0.0;
   out_3135318078644988717[129] = 0.0;
   out_3135318078644988717[130] = 0.0;
   out_3135318078644988717[131] = 0.0;
   out_3135318078644988717[132] = 0.0;
   out_3135318078644988717[133] = 1.0;
   out_3135318078644988717[134] = 0.0;
   out_3135318078644988717[135] = 0.0;
   out_3135318078644988717[136] = 0.0;
   out_3135318078644988717[137] = 0.0;
   out_3135318078644988717[138] = 0.0;
   out_3135318078644988717[139] = 0.0;
   out_3135318078644988717[140] = 0.0;
   out_3135318078644988717[141] = 0.0;
   out_3135318078644988717[142] = 0.0;
   out_3135318078644988717[143] = 0.0;
   out_3135318078644988717[144] = 0.0;
   out_3135318078644988717[145] = 0.0;
   out_3135318078644988717[146] = 0.0;
   out_3135318078644988717[147] = 0.0;
   out_3135318078644988717[148] = 0.0;
   out_3135318078644988717[149] = 0.0;
   out_3135318078644988717[150] = 0.0;
   out_3135318078644988717[151] = 0.0;
   out_3135318078644988717[152] = 1.0;
   out_3135318078644988717[153] = 0.0;
   out_3135318078644988717[154] = 0.0;
   out_3135318078644988717[155] = 0.0;
   out_3135318078644988717[156] = 0.0;
   out_3135318078644988717[157] = 0.0;
   out_3135318078644988717[158] = 0.0;
   out_3135318078644988717[159] = 0.0;
   out_3135318078644988717[160] = 0.0;
   out_3135318078644988717[161] = 0.0;
   out_3135318078644988717[162] = 0.0;
   out_3135318078644988717[163] = 0.0;
   out_3135318078644988717[164] = 0.0;
   out_3135318078644988717[165] = 0.0;
   out_3135318078644988717[166] = 0.0;
   out_3135318078644988717[167] = 0.0;
   out_3135318078644988717[168] = 0.0;
   out_3135318078644988717[169] = 0.0;
   out_3135318078644988717[170] = 0.0;
   out_3135318078644988717[171] = 1.0;
   out_3135318078644988717[172] = 0.0;
   out_3135318078644988717[173] = 0.0;
   out_3135318078644988717[174] = 0.0;
   out_3135318078644988717[175] = 0.0;
   out_3135318078644988717[176] = 0.0;
   out_3135318078644988717[177] = 0.0;
   out_3135318078644988717[178] = 0.0;
   out_3135318078644988717[179] = 0.0;
   out_3135318078644988717[180] = 0.0;
   out_3135318078644988717[181] = 0.0;
   out_3135318078644988717[182] = 0.0;
   out_3135318078644988717[183] = 0.0;
   out_3135318078644988717[184] = 0.0;
   out_3135318078644988717[185] = 0.0;
   out_3135318078644988717[186] = 0.0;
   out_3135318078644988717[187] = 0.0;
   out_3135318078644988717[188] = 0.0;
   out_3135318078644988717[189] = 0.0;
   out_3135318078644988717[190] = 1.0;
   out_3135318078644988717[191] = 0.0;
   out_3135318078644988717[192] = 0.0;
   out_3135318078644988717[193] = 0.0;
   out_3135318078644988717[194] = 0.0;
   out_3135318078644988717[195] = 0.0;
   out_3135318078644988717[196] = 0.0;
   out_3135318078644988717[197] = 0.0;
   out_3135318078644988717[198] = 0.0;
   out_3135318078644988717[199] = 0.0;
   out_3135318078644988717[200] = 0.0;
   out_3135318078644988717[201] = 0.0;
   out_3135318078644988717[202] = 0.0;
   out_3135318078644988717[203] = 0.0;
   out_3135318078644988717[204] = 0.0;
   out_3135318078644988717[205] = 0.0;
   out_3135318078644988717[206] = 0.0;
   out_3135318078644988717[207] = 0.0;
   out_3135318078644988717[208] = 0.0;
   out_3135318078644988717[209] = 1.0;
   out_3135318078644988717[210] = 0.0;
   out_3135318078644988717[211] = 0.0;
   out_3135318078644988717[212] = 0.0;
   out_3135318078644988717[213] = 0.0;
   out_3135318078644988717[214] = 0.0;
   out_3135318078644988717[215] = 0.0;
   out_3135318078644988717[216] = 0.0;
   out_3135318078644988717[217] = 0.0;
   out_3135318078644988717[218] = 0.0;
   out_3135318078644988717[219] = 0.0;
   out_3135318078644988717[220] = 0.0;
   out_3135318078644988717[221] = 0.0;
   out_3135318078644988717[222] = 0.0;
   out_3135318078644988717[223] = 0.0;
   out_3135318078644988717[224] = 0.0;
   out_3135318078644988717[225] = 0.0;
   out_3135318078644988717[226] = 0.0;
   out_3135318078644988717[227] = 0.0;
   out_3135318078644988717[228] = 1.0;
   out_3135318078644988717[229] = 0.0;
   out_3135318078644988717[230] = 0.0;
   out_3135318078644988717[231] = 0.0;
   out_3135318078644988717[232] = 0.0;
   out_3135318078644988717[233] = 0.0;
   out_3135318078644988717[234] = 0.0;
   out_3135318078644988717[235] = 0.0;
   out_3135318078644988717[236] = 0.0;
   out_3135318078644988717[237] = 0.0;
   out_3135318078644988717[238] = 0.0;
   out_3135318078644988717[239] = 0.0;
   out_3135318078644988717[240] = 0.0;
   out_3135318078644988717[241] = 0.0;
   out_3135318078644988717[242] = 0.0;
   out_3135318078644988717[243] = 0.0;
   out_3135318078644988717[244] = 0.0;
   out_3135318078644988717[245] = 0.0;
   out_3135318078644988717[246] = 0.0;
   out_3135318078644988717[247] = 1.0;
   out_3135318078644988717[248] = 0.0;
   out_3135318078644988717[249] = 0.0;
   out_3135318078644988717[250] = 0.0;
   out_3135318078644988717[251] = 0.0;
   out_3135318078644988717[252] = 0.0;
   out_3135318078644988717[253] = 0.0;
   out_3135318078644988717[254] = 0.0;
   out_3135318078644988717[255] = 0.0;
   out_3135318078644988717[256] = 0.0;
   out_3135318078644988717[257] = 0.0;
   out_3135318078644988717[258] = 0.0;
   out_3135318078644988717[259] = 0.0;
   out_3135318078644988717[260] = 0.0;
   out_3135318078644988717[261] = 0.0;
   out_3135318078644988717[262] = 0.0;
   out_3135318078644988717[263] = 0.0;
   out_3135318078644988717[264] = 0.0;
   out_3135318078644988717[265] = 0.0;
   out_3135318078644988717[266] = 1.0;
   out_3135318078644988717[267] = 0.0;
   out_3135318078644988717[268] = 0.0;
   out_3135318078644988717[269] = 0.0;
   out_3135318078644988717[270] = 0.0;
   out_3135318078644988717[271] = 0.0;
   out_3135318078644988717[272] = 0.0;
   out_3135318078644988717[273] = 0.0;
   out_3135318078644988717[274] = 0.0;
   out_3135318078644988717[275] = 0.0;
   out_3135318078644988717[276] = 0.0;
   out_3135318078644988717[277] = 0.0;
   out_3135318078644988717[278] = 0.0;
   out_3135318078644988717[279] = 0.0;
   out_3135318078644988717[280] = 0.0;
   out_3135318078644988717[281] = 0.0;
   out_3135318078644988717[282] = 0.0;
   out_3135318078644988717[283] = 0.0;
   out_3135318078644988717[284] = 0.0;
   out_3135318078644988717[285] = 1.0;
   out_3135318078644988717[286] = 0.0;
   out_3135318078644988717[287] = 0.0;
   out_3135318078644988717[288] = 0.0;
   out_3135318078644988717[289] = 0.0;
   out_3135318078644988717[290] = 0.0;
   out_3135318078644988717[291] = 0.0;
   out_3135318078644988717[292] = 0.0;
   out_3135318078644988717[293] = 0.0;
   out_3135318078644988717[294] = 0.0;
   out_3135318078644988717[295] = 0.0;
   out_3135318078644988717[296] = 0.0;
   out_3135318078644988717[297] = 0.0;
   out_3135318078644988717[298] = 0.0;
   out_3135318078644988717[299] = 0.0;
   out_3135318078644988717[300] = 0.0;
   out_3135318078644988717[301] = 0.0;
   out_3135318078644988717[302] = 0.0;
   out_3135318078644988717[303] = 0.0;
   out_3135318078644988717[304] = 1.0;
   out_3135318078644988717[305] = 0.0;
   out_3135318078644988717[306] = 0.0;
   out_3135318078644988717[307] = 0.0;
   out_3135318078644988717[308] = 0.0;
   out_3135318078644988717[309] = 0.0;
   out_3135318078644988717[310] = 0.0;
   out_3135318078644988717[311] = 0.0;
   out_3135318078644988717[312] = 0.0;
   out_3135318078644988717[313] = 0.0;
   out_3135318078644988717[314] = 0.0;
   out_3135318078644988717[315] = 0.0;
   out_3135318078644988717[316] = 0.0;
   out_3135318078644988717[317] = 0.0;
   out_3135318078644988717[318] = 0.0;
   out_3135318078644988717[319] = 0.0;
   out_3135318078644988717[320] = 0.0;
   out_3135318078644988717[321] = 0.0;
   out_3135318078644988717[322] = 0.0;
   out_3135318078644988717[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_9007615071942906172) {
   out_9007615071942906172[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_9007615071942906172[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_9007615071942906172[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_9007615071942906172[3] = dt*state[12] + state[3];
   out_9007615071942906172[4] = dt*state[13] + state[4];
   out_9007615071942906172[5] = dt*state[14] + state[5];
   out_9007615071942906172[6] = state[6];
   out_9007615071942906172[7] = state[7];
   out_9007615071942906172[8] = state[8];
   out_9007615071942906172[9] = state[9];
   out_9007615071942906172[10] = state[10];
   out_9007615071942906172[11] = state[11];
   out_9007615071942906172[12] = state[12];
   out_9007615071942906172[13] = state[13];
   out_9007615071942906172[14] = state[14];
   out_9007615071942906172[15] = state[15];
   out_9007615071942906172[16] = state[16];
   out_9007615071942906172[17] = state[17];
}
void F_fun(double *state, double dt, double *out_3874482977025685510) {
   out_3874482977025685510[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_3874482977025685510[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_3874482977025685510[2] = 0;
   out_3874482977025685510[3] = 0;
   out_3874482977025685510[4] = 0;
   out_3874482977025685510[5] = 0;
   out_3874482977025685510[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_3874482977025685510[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_3874482977025685510[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_3874482977025685510[9] = 0;
   out_3874482977025685510[10] = 0;
   out_3874482977025685510[11] = 0;
   out_3874482977025685510[12] = 0;
   out_3874482977025685510[13] = 0;
   out_3874482977025685510[14] = 0;
   out_3874482977025685510[15] = 0;
   out_3874482977025685510[16] = 0;
   out_3874482977025685510[17] = 0;
   out_3874482977025685510[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_3874482977025685510[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_3874482977025685510[20] = 0;
   out_3874482977025685510[21] = 0;
   out_3874482977025685510[22] = 0;
   out_3874482977025685510[23] = 0;
   out_3874482977025685510[24] = 0;
   out_3874482977025685510[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_3874482977025685510[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_3874482977025685510[27] = 0;
   out_3874482977025685510[28] = 0;
   out_3874482977025685510[29] = 0;
   out_3874482977025685510[30] = 0;
   out_3874482977025685510[31] = 0;
   out_3874482977025685510[32] = 0;
   out_3874482977025685510[33] = 0;
   out_3874482977025685510[34] = 0;
   out_3874482977025685510[35] = 0;
   out_3874482977025685510[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_3874482977025685510[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_3874482977025685510[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_3874482977025685510[39] = 0;
   out_3874482977025685510[40] = 0;
   out_3874482977025685510[41] = 0;
   out_3874482977025685510[42] = 0;
   out_3874482977025685510[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_3874482977025685510[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_3874482977025685510[45] = 0;
   out_3874482977025685510[46] = 0;
   out_3874482977025685510[47] = 0;
   out_3874482977025685510[48] = 0;
   out_3874482977025685510[49] = 0;
   out_3874482977025685510[50] = 0;
   out_3874482977025685510[51] = 0;
   out_3874482977025685510[52] = 0;
   out_3874482977025685510[53] = 0;
   out_3874482977025685510[54] = 0;
   out_3874482977025685510[55] = 0;
   out_3874482977025685510[56] = 0;
   out_3874482977025685510[57] = 1;
   out_3874482977025685510[58] = 0;
   out_3874482977025685510[59] = 0;
   out_3874482977025685510[60] = 0;
   out_3874482977025685510[61] = 0;
   out_3874482977025685510[62] = 0;
   out_3874482977025685510[63] = 0;
   out_3874482977025685510[64] = 0;
   out_3874482977025685510[65] = 0;
   out_3874482977025685510[66] = dt;
   out_3874482977025685510[67] = 0;
   out_3874482977025685510[68] = 0;
   out_3874482977025685510[69] = 0;
   out_3874482977025685510[70] = 0;
   out_3874482977025685510[71] = 0;
   out_3874482977025685510[72] = 0;
   out_3874482977025685510[73] = 0;
   out_3874482977025685510[74] = 0;
   out_3874482977025685510[75] = 0;
   out_3874482977025685510[76] = 1;
   out_3874482977025685510[77] = 0;
   out_3874482977025685510[78] = 0;
   out_3874482977025685510[79] = 0;
   out_3874482977025685510[80] = 0;
   out_3874482977025685510[81] = 0;
   out_3874482977025685510[82] = 0;
   out_3874482977025685510[83] = 0;
   out_3874482977025685510[84] = 0;
   out_3874482977025685510[85] = dt;
   out_3874482977025685510[86] = 0;
   out_3874482977025685510[87] = 0;
   out_3874482977025685510[88] = 0;
   out_3874482977025685510[89] = 0;
   out_3874482977025685510[90] = 0;
   out_3874482977025685510[91] = 0;
   out_3874482977025685510[92] = 0;
   out_3874482977025685510[93] = 0;
   out_3874482977025685510[94] = 0;
   out_3874482977025685510[95] = 1;
   out_3874482977025685510[96] = 0;
   out_3874482977025685510[97] = 0;
   out_3874482977025685510[98] = 0;
   out_3874482977025685510[99] = 0;
   out_3874482977025685510[100] = 0;
   out_3874482977025685510[101] = 0;
   out_3874482977025685510[102] = 0;
   out_3874482977025685510[103] = 0;
   out_3874482977025685510[104] = dt;
   out_3874482977025685510[105] = 0;
   out_3874482977025685510[106] = 0;
   out_3874482977025685510[107] = 0;
   out_3874482977025685510[108] = 0;
   out_3874482977025685510[109] = 0;
   out_3874482977025685510[110] = 0;
   out_3874482977025685510[111] = 0;
   out_3874482977025685510[112] = 0;
   out_3874482977025685510[113] = 0;
   out_3874482977025685510[114] = 1;
   out_3874482977025685510[115] = 0;
   out_3874482977025685510[116] = 0;
   out_3874482977025685510[117] = 0;
   out_3874482977025685510[118] = 0;
   out_3874482977025685510[119] = 0;
   out_3874482977025685510[120] = 0;
   out_3874482977025685510[121] = 0;
   out_3874482977025685510[122] = 0;
   out_3874482977025685510[123] = 0;
   out_3874482977025685510[124] = 0;
   out_3874482977025685510[125] = 0;
   out_3874482977025685510[126] = 0;
   out_3874482977025685510[127] = 0;
   out_3874482977025685510[128] = 0;
   out_3874482977025685510[129] = 0;
   out_3874482977025685510[130] = 0;
   out_3874482977025685510[131] = 0;
   out_3874482977025685510[132] = 0;
   out_3874482977025685510[133] = 1;
   out_3874482977025685510[134] = 0;
   out_3874482977025685510[135] = 0;
   out_3874482977025685510[136] = 0;
   out_3874482977025685510[137] = 0;
   out_3874482977025685510[138] = 0;
   out_3874482977025685510[139] = 0;
   out_3874482977025685510[140] = 0;
   out_3874482977025685510[141] = 0;
   out_3874482977025685510[142] = 0;
   out_3874482977025685510[143] = 0;
   out_3874482977025685510[144] = 0;
   out_3874482977025685510[145] = 0;
   out_3874482977025685510[146] = 0;
   out_3874482977025685510[147] = 0;
   out_3874482977025685510[148] = 0;
   out_3874482977025685510[149] = 0;
   out_3874482977025685510[150] = 0;
   out_3874482977025685510[151] = 0;
   out_3874482977025685510[152] = 1;
   out_3874482977025685510[153] = 0;
   out_3874482977025685510[154] = 0;
   out_3874482977025685510[155] = 0;
   out_3874482977025685510[156] = 0;
   out_3874482977025685510[157] = 0;
   out_3874482977025685510[158] = 0;
   out_3874482977025685510[159] = 0;
   out_3874482977025685510[160] = 0;
   out_3874482977025685510[161] = 0;
   out_3874482977025685510[162] = 0;
   out_3874482977025685510[163] = 0;
   out_3874482977025685510[164] = 0;
   out_3874482977025685510[165] = 0;
   out_3874482977025685510[166] = 0;
   out_3874482977025685510[167] = 0;
   out_3874482977025685510[168] = 0;
   out_3874482977025685510[169] = 0;
   out_3874482977025685510[170] = 0;
   out_3874482977025685510[171] = 1;
   out_3874482977025685510[172] = 0;
   out_3874482977025685510[173] = 0;
   out_3874482977025685510[174] = 0;
   out_3874482977025685510[175] = 0;
   out_3874482977025685510[176] = 0;
   out_3874482977025685510[177] = 0;
   out_3874482977025685510[178] = 0;
   out_3874482977025685510[179] = 0;
   out_3874482977025685510[180] = 0;
   out_3874482977025685510[181] = 0;
   out_3874482977025685510[182] = 0;
   out_3874482977025685510[183] = 0;
   out_3874482977025685510[184] = 0;
   out_3874482977025685510[185] = 0;
   out_3874482977025685510[186] = 0;
   out_3874482977025685510[187] = 0;
   out_3874482977025685510[188] = 0;
   out_3874482977025685510[189] = 0;
   out_3874482977025685510[190] = 1;
   out_3874482977025685510[191] = 0;
   out_3874482977025685510[192] = 0;
   out_3874482977025685510[193] = 0;
   out_3874482977025685510[194] = 0;
   out_3874482977025685510[195] = 0;
   out_3874482977025685510[196] = 0;
   out_3874482977025685510[197] = 0;
   out_3874482977025685510[198] = 0;
   out_3874482977025685510[199] = 0;
   out_3874482977025685510[200] = 0;
   out_3874482977025685510[201] = 0;
   out_3874482977025685510[202] = 0;
   out_3874482977025685510[203] = 0;
   out_3874482977025685510[204] = 0;
   out_3874482977025685510[205] = 0;
   out_3874482977025685510[206] = 0;
   out_3874482977025685510[207] = 0;
   out_3874482977025685510[208] = 0;
   out_3874482977025685510[209] = 1;
   out_3874482977025685510[210] = 0;
   out_3874482977025685510[211] = 0;
   out_3874482977025685510[212] = 0;
   out_3874482977025685510[213] = 0;
   out_3874482977025685510[214] = 0;
   out_3874482977025685510[215] = 0;
   out_3874482977025685510[216] = 0;
   out_3874482977025685510[217] = 0;
   out_3874482977025685510[218] = 0;
   out_3874482977025685510[219] = 0;
   out_3874482977025685510[220] = 0;
   out_3874482977025685510[221] = 0;
   out_3874482977025685510[222] = 0;
   out_3874482977025685510[223] = 0;
   out_3874482977025685510[224] = 0;
   out_3874482977025685510[225] = 0;
   out_3874482977025685510[226] = 0;
   out_3874482977025685510[227] = 0;
   out_3874482977025685510[228] = 1;
   out_3874482977025685510[229] = 0;
   out_3874482977025685510[230] = 0;
   out_3874482977025685510[231] = 0;
   out_3874482977025685510[232] = 0;
   out_3874482977025685510[233] = 0;
   out_3874482977025685510[234] = 0;
   out_3874482977025685510[235] = 0;
   out_3874482977025685510[236] = 0;
   out_3874482977025685510[237] = 0;
   out_3874482977025685510[238] = 0;
   out_3874482977025685510[239] = 0;
   out_3874482977025685510[240] = 0;
   out_3874482977025685510[241] = 0;
   out_3874482977025685510[242] = 0;
   out_3874482977025685510[243] = 0;
   out_3874482977025685510[244] = 0;
   out_3874482977025685510[245] = 0;
   out_3874482977025685510[246] = 0;
   out_3874482977025685510[247] = 1;
   out_3874482977025685510[248] = 0;
   out_3874482977025685510[249] = 0;
   out_3874482977025685510[250] = 0;
   out_3874482977025685510[251] = 0;
   out_3874482977025685510[252] = 0;
   out_3874482977025685510[253] = 0;
   out_3874482977025685510[254] = 0;
   out_3874482977025685510[255] = 0;
   out_3874482977025685510[256] = 0;
   out_3874482977025685510[257] = 0;
   out_3874482977025685510[258] = 0;
   out_3874482977025685510[259] = 0;
   out_3874482977025685510[260] = 0;
   out_3874482977025685510[261] = 0;
   out_3874482977025685510[262] = 0;
   out_3874482977025685510[263] = 0;
   out_3874482977025685510[264] = 0;
   out_3874482977025685510[265] = 0;
   out_3874482977025685510[266] = 1;
   out_3874482977025685510[267] = 0;
   out_3874482977025685510[268] = 0;
   out_3874482977025685510[269] = 0;
   out_3874482977025685510[270] = 0;
   out_3874482977025685510[271] = 0;
   out_3874482977025685510[272] = 0;
   out_3874482977025685510[273] = 0;
   out_3874482977025685510[274] = 0;
   out_3874482977025685510[275] = 0;
   out_3874482977025685510[276] = 0;
   out_3874482977025685510[277] = 0;
   out_3874482977025685510[278] = 0;
   out_3874482977025685510[279] = 0;
   out_3874482977025685510[280] = 0;
   out_3874482977025685510[281] = 0;
   out_3874482977025685510[282] = 0;
   out_3874482977025685510[283] = 0;
   out_3874482977025685510[284] = 0;
   out_3874482977025685510[285] = 1;
   out_3874482977025685510[286] = 0;
   out_3874482977025685510[287] = 0;
   out_3874482977025685510[288] = 0;
   out_3874482977025685510[289] = 0;
   out_3874482977025685510[290] = 0;
   out_3874482977025685510[291] = 0;
   out_3874482977025685510[292] = 0;
   out_3874482977025685510[293] = 0;
   out_3874482977025685510[294] = 0;
   out_3874482977025685510[295] = 0;
   out_3874482977025685510[296] = 0;
   out_3874482977025685510[297] = 0;
   out_3874482977025685510[298] = 0;
   out_3874482977025685510[299] = 0;
   out_3874482977025685510[300] = 0;
   out_3874482977025685510[301] = 0;
   out_3874482977025685510[302] = 0;
   out_3874482977025685510[303] = 0;
   out_3874482977025685510[304] = 1;
   out_3874482977025685510[305] = 0;
   out_3874482977025685510[306] = 0;
   out_3874482977025685510[307] = 0;
   out_3874482977025685510[308] = 0;
   out_3874482977025685510[309] = 0;
   out_3874482977025685510[310] = 0;
   out_3874482977025685510[311] = 0;
   out_3874482977025685510[312] = 0;
   out_3874482977025685510[313] = 0;
   out_3874482977025685510[314] = 0;
   out_3874482977025685510[315] = 0;
   out_3874482977025685510[316] = 0;
   out_3874482977025685510[317] = 0;
   out_3874482977025685510[318] = 0;
   out_3874482977025685510[319] = 0;
   out_3874482977025685510[320] = 0;
   out_3874482977025685510[321] = 0;
   out_3874482977025685510[322] = 0;
   out_3874482977025685510[323] = 1;
}
void h_4(double *state, double *unused, double *out_1333804363009811473) {
   out_1333804363009811473[0] = state[6] + state[9];
   out_1333804363009811473[1] = state[7] + state[10];
   out_1333804363009811473[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_4955016804551285578) {
   out_4955016804551285578[0] = 0;
   out_4955016804551285578[1] = 0;
   out_4955016804551285578[2] = 0;
   out_4955016804551285578[3] = 0;
   out_4955016804551285578[4] = 0;
   out_4955016804551285578[5] = 0;
   out_4955016804551285578[6] = 1;
   out_4955016804551285578[7] = 0;
   out_4955016804551285578[8] = 0;
   out_4955016804551285578[9] = 1;
   out_4955016804551285578[10] = 0;
   out_4955016804551285578[11] = 0;
   out_4955016804551285578[12] = 0;
   out_4955016804551285578[13] = 0;
   out_4955016804551285578[14] = 0;
   out_4955016804551285578[15] = 0;
   out_4955016804551285578[16] = 0;
   out_4955016804551285578[17] = 0;
   out_4955016804551285578[18] = 0;
   out_4955016804551285578[19] = 0;
   out_4955016804551285578[20] = 0;
   out_4955016804551285578[21] = 0;
   out_4955016804551285578[22] = 0;
   out_4955016804551285578[23] = 0;
   out_4955016804551285578[24] = 0;
   out_4955016804551285578[25] = 1;
   out_4955016804551285578[26] = 0;
   out_4955016804551285578[27] = 0;
   out_4955016804551285578[28] = 1;
   out_4955016804551285578[29] = 0;
   out_4955016804551285578[30] = 0;
   out_4955016804551285578[31] = 0;
   out_4955016804551285578[32] = 0;
   out_4955016804551285578[33] = 0;
   out_4955016804551285578[34] = 0;
   out_4955016804551285578[35] = 0;
   out_4955016804551285578[36] = 0;
   out_4955016804551285578[37] = 0;
   out_4955016804551285578[38] = 0;
   out_4955016804551285578[39] = 0;
   out_4955016804551285578[40] = 0;
   out_4955016804551285578[41] = 0;
   out_4955016804551285578[42] = 0;
   out_4955016804551285578[43] = 0;
   out_4955016804551285578[44] = 1;
   out_4955016804551285578[45] = 0;
   out_4955016804551285578[46] = 0;
   out_4955016804551285578[47] = 1;
   out_4955016804551285578[48] = 0;
   out_4955016804551285578[49] = 0;
   out_4955016804551285578[50] = 0;
   out_4955016804551285578[51] = 0;
   out_4955016804551285578[52] = 0;
   out_4955016804551285578[53] = 0;
}
void h_10(double *state, double *unused, double *out_5196582197889394339) {
   out_5196582197889394339[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_5196582197889394339[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_5196582197889394339[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_9134759620814573652) {
   out_9134759620814573652[0] = 0;
   out_9134759620814573652[1] = 9.8100000000000005*cos(state[1]);
   out_9134759620814573652[2] = 0;
   out_9134759620814573652[3] = 0;
   out_9134759620814573652[4] = -state[8];
   out_9134759620814573652[5] = state[7];
   out_9134759620814573652[6] = 0;
   out_9134759620814573652[7] = state[5];
   out_9134759620814573652[8] = -state[4];
   out_9134759620814573652[9] = 0;
   out_9134759620814573652[10] = 0;
   out_9134759620814573652[11] = 0;
   out_9134759620814573652[12] = 1;
   out_9134759620814573652[13] = 0;
   out_9134759620814573652[14] = 0;
   out_9134759620814573652[15] = 1;
   out_9134759620814573652[16] = 0;
   out_9134759620814573652[17] = 0;
   out_9134759620814573652[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_9134759620814573652[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_9134759620814573652[20] = 0;
   out_9134759620814573652[21] = state[8];
   out_9134759620814573652[22] = 0;
   out_9134759620814573652[23] = -state[6];
   out_9134759620814573652[24] = -state[5];
   out_9134759620814573652[25] = 0;
   out_9134759620814573652[26] = state[3];
   out_9134759620814573652[27] = 0;
   out_9134759620814573652[28] = 0;
   out_9134759620814573652[29] = 0;
   out_9134759620814573652[30] = 0;
   out_9134759620814573652[31] = 1;
   out_9134759620814573652[32] = 0;
   out_9134759620814573652[33] = 0;
   out_9134759620814573652[34] = 1;
   out_9134759620814573652[35] = 0;
   out_9134759620814573652[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_9134759620814573652[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_9134759620814573652[38] = 0;
   out_9134759620814573652[39] = -state[7];
   out_9134759620814573652[40] = state[6];
   out_9134759620814573652[41] = 0;
   out_9134759620814573652[42] = state[4];
   out_9134759620814573652[43] = -state[3];
   out_9134759620814573652[44] = 0;
   out_9134759620814573652[45] = 0;
   out_9134759620814573652[46] = 0;
   out_9134759620814573652[47] = 0;
   out_9134759620814573652[48] = 0;
   out_9134759620814573652[49] = 0;
   out_9134759620814573652[50] = 1;
   out_9134759620814573652[51] = 0;
   out_9134759620814573652[52] = 0;
   out_9134759620814573652[53] = 1;
}
void h_13(double *state, double *unused, double *out_3202212757983882531) {
   out_3202212757983882531[0] = state[3];
   out_3202212757983882531[1] = state[4];
   out_3202212757983882531[2] = state[5];
}
void H_13(double *state, double *unused, double *out_1742742979218952777) {
   out_1742742979218952777[0] = 0;
   out_1742742979218952777[1] = 0;
   out_1742742979218952777[2] = 0;
   out_1742742979218952777[3] = 1;
   out_1742742979218952777[4] = 0;
   out_1742742979218952777[5] = 0;
   out_1742742979218952777[6] = 0;
   out_1742742979218952777[7] = 0;
   out_1742742979218952777[8] = 0;
   out_1742742979218952777[9] = 0;
   out_1742742979218952777[10] = 0;
   out_1742742979218952777[11] = 0;
   out_1742742979218952777[12] = 0;
   out_1742742979218952777[13] = 0;
   out_1742742979218952777[14] = 0;
   out_1742742979218952777[15] = 0;
   out_1742742979218952777[16] = 0;
   out_1742742979218952777[17] = 0;
   out_1742742979218952777[18] = 0;
   out_1742742979218952777[19] = 0;
   out_1742742979218952777[20] = 0;
   out_1742742979218952777[21] = 0;
   out_1742742979218952777[22] = 1;
   out_1742742979218952777[23] = 0;
   out_1742742979218952777[24] = 0;
   out_1742742979218952777[25] = 0;
   out_1742742979218952777[26] = 0;
   out_1742742979218952777[27] = 0;
   out_1742742979218952777[28] = 0;
   out_1742742979218952777[29] = 0;
   out_1742742979218952777[30] = 0;
   out_1742742979218952777[31] = 0;
   out_1742742979218952777[32] = 0;
   out_1742742979218952777[33] = 0;
   out_1742742979218952777[34] = 0;
   out_1742742979218952777[35] = 0;
   out_1742742979218952777[36] = 0;
   out_1742742979218952777[37] = 0;
   out_1742742979218952777[38] = 0;
   out_1742742979218952777[39] = 0;
   out_1742742979218952777[40] = 0;
   out_1742742979218952777[41] = 1;
   out_1742742979218952777[42] = 0;
   out_1742742979218952777[43] = 0;
   out_1742742979218952777[44] = 0;
   out_1742742979218952777[45] = 0;
   out_1742742979218952777[46] = 0;
   out_1742742979218952777[47] = 0;
   out_1742742979218952777[48] = 0;
   out_1742742979218952777[49] = 0;
   out_1742742979218952777[50] = 0;
   out_1742742979218952777[51] = 0;
   out_1742742979218952777[52] = 0;
   out_1742742979218952777[53] = 0;
}
void h_14(double *state, double *unused, double *out_7733083646342493289) {
   out_7733083646342493289[0] = state[6];
   out_7733083646342493289[1] = state[7];
   out_7733083646342493289[2] = state[8];
}
void H_14(double *state, double *unused, double *out_991775948211801049) {
   out_991775948211801049[0] = 0;
   out_991775948211801049[1] = 0;
   out_991775948211801049[2] = 0;
   out_991775948211801049[3] = 0;
   out_991775948211801049[4] = 0;
   out_991775948211801049[5] = 0;
   out_991775948211801049[6] = 1;
   out_991775948211801049[7] = 0;
   out_991775948211801049[8] = 0;
   out_991775948211801049[9] = 0;
   out_991775948211801049[10] = 0;
   out_991775948211801049[11] = 0;
   out_991775948211801049[12] = 0;
   out_991775948211801049[13] = 0;
   out_991775948211801049[14] = 0;
   out_991775948211801049[15] = 0;
   out_991775948211801049[16] = 0;
   out_991775948211801049[17] = 0;
   out_991775948211801049[18] = 0;
   out_991775948211801049[19] = 0;
   out_991775948211801049[20] = 0;
   out_991775948211801049[21] = 0;
   out_991775948211801049[22] = 0;
   out_991775948211801049[23] = 0;
   out_991775948211801049[24] = 0;
   out_991775948211801049[25] = 1;
   out_991775948211801049[26] = 0;
   out_991775948211801049[27] = 0;
   out_991775948211801049[28] = 0;
   out_991775948211801049[29] = 0;
   out_991775948211801049[30] = 0;
   out_991775948211801049[31] = 0;
   out_991775948211801049[32] = 0;
   out_991775948211801049[33] = 0;
   out_991775948211801049[34] = 0;
   out_991775948211801049[35] = 0;
   out_991775948211801049[36] = 0;
   out_991775948211801049[37] = 0;
   out_991775948211801049[38] = 0;
   out_991775948211801049[39] = 0;
   out_991775948211801049[40] = 0;
   out_991775948211801049[41] = 0;
   out_991775948211801049[42] = 0;
   out_991775948211801049[43] = 0;
   out_991775948211801049[44] = 1;
   out_991775948211801049[45] = 0;
   out_991775948211801049[46] = 0;
   out_991775948211801049[47] = 0;
   out_991775948211801049[48] = 0;
   out_991775948211801049[49] = 0;
   out_991775948211801049[50] = 0;
   out_991775948211801049[51] = 0;
   out_991775948211801049[52] = 0;
   out_991775948211801049[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_8921514170479155055) {
  err_fun(nom_x, delta_x, out_8921514170479155055);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_7911547645367653120) {
  inv_err_fun(nom_x, true_x, out_7911547645367653120);
}
void pose_H_mod_fun(double *state, double *out_3135318078644988717) {
  H_mod_fun(state, out_3135318078644988717);
}
void pose_f_fun(double *state, double dt, double *out_9007615071942906172) {
  f_fun(state,  dt, out_9007615071942906172);
}
void pose_F_fun(double *state, double dt, double *out_3874482977025685510) {
  F_fun(state,  dt, out_3874482977025685510);
}
void pose_h_4(double *state, double *unused, double *out_1333804363009811473) {
  h_4(state, unused, out_1333804363009811473);
}
void pose_H_4(double *state, double *unused, double *out_4955016804551285578) {
  H_4(state, unused, out_4955016804551285578);
}
void pose_h_10(double *state, double *unused, double *out_5196582197889394339) {
  h_10(state, unused, out_5196582197889394339);
}
void pose_H_10(double *state, double *unused, double *out_9134759620814573652) {
  H_10(state, unused, out_9134759620814573652);
}
void pose_h_13(double *state, double *unused, double *out_3202212757983882531) {
  h_13(state, unused, out_3202212757983882531);
}
void pose_H_13(double *state, double *unused, double *out_1742742979218952777) {
  H_13(state, unused, out_1742742979218952777);
}
void pose_h_14(double *state, double *unused, double *out_7733083646342493289) {
  h_14(state, unused, out_7733083646342493289);
}
void pose_H_14(double *state, double *unused, double *out_991775948211801049) {
  H_14(state, unused, out_991775948211801049);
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
