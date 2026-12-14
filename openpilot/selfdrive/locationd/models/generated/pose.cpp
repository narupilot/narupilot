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
void err_fun(double *nom_x, double *delta_x, double *out_2418858679402390254) {
   out_2418858679402390254[0] = delta_x[0] + nom_x[0];
   out_2418858679402390254[1] = delta_x[1] + nom_x[1];
   out_2418858679402390254[2] = delta_x[2] + nom_x[2];
   out_2418858679402390254[3] = delta_x[3] + nom_x[3];
   out_2418858679402390254[4] = delta_x[4] + nom_x[4];
   out_2418858679402390254[5] = delta_x[5] + nom_x[5];
   out_2418858679402390254[6] = delta_x[6] + nom_x[6];
   out_2418858679402390254[7] = delta_x[7] + nom_x[7];
   out_2418858679402390254[8] = delta_x[8] + nom_x[8];
   out_2418858679402390254[9] = delta_x[9] + nom_x[9];
   out_2418858679402390254[10] = delta_x[10] + nom_x[10];
   out_2418858679402390254[11] = delta_x[11] + nom_x[11];
   out_2418858679402390254[12] = delta_x[12] + nom_x[12];
   out_2418858679402390254[13] = delta_x[13] + nom_x[13];
   out_2418858679402390254[14] = delta_x[14] + nom_x[14];
   out_2418858679402390254[15] = delta_x[15] + nom_x[15];
   out_2418858679402390254[16] = delta_x[16] + nom_x[16];
   out_2418858679402390254[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_4489011675704747967) {
   out_4489011675704747967[0] = -nom_x[0] + true_x[0];
   out_4489011675704747967[1] = -nom_x[1] + true_x[1];
   out_4489011675704747967[2] = -nom_x[2] + true_x[2];
   out_4489011675704747967[3] = -nom_x[3] + true_x[3];
   out_4489011675704747967[4] = -nom_x[4] + true_x[4];
   out_4489011675704747967[5] = -nom_x[5] + true_x[5];
   out_4489011675704747967[6] = -nom_x[6] + true_x[6];
   out_4489011675704747967[7] = -nom_x[7] + true_x[7];
   out_4489011675704747967[8] = -nom_x[8] + true_x[8];
   out_4489011675704747967[9] = -nom_x[9] + true_x[9];
   out_4489011675704747967[10] = -nom_x[10] + true_x[10];
   out_4489011675704747967[11] = -nom_x[11] + true_x[11];
   out_4489011675704747967[12] = -nom_x[12] + true_x[12];
   out_4489011675704747967[13] = -nom_x[13] + true_x[13];
   out_4489011675704747967[14] = -nom_x[14] + true_x[14];
   out_4489011675704747967[15] = -nom_x[15] + true_x[15];
   out_4489011675704747967[16] = -nom_x[16] + true_x[16];
   out_4489011675704747967[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_2801159033030961951) {
   out_2801159033030961951[0] = 1.0;
   out_2801159033030961951[1] = 0.0;
   out_2801159033030961951[2] = 0.0;
   out_2801159033030961951[3] = 0.0;
   out_2801159033030961951[4] = 0.0;
   out_2801159033030961951[5] = 0.0;
   out_2801159033030961951[6] = 0.0;
   out_2801159033030961951[7] = 0.0;
   out_2801159033030961951[8] = 0.0;
   out_2801159033030961951[9] = 0.0;
   out_2801159033030961951[10] = 0.0;
   out_2801159033030961951[11] = 0.0;
   out_2801159033030961951[12] = 0.0;
   out_2801159033030961951[13] = 0.0;
   out_2801159033030961951[14] = 0.0;
   out_2801159033030961951[15] = 0.0;
   out_2801159033030961951[16] = 0.0;
   out_2801159033030961951[17] = 0.0;
   out_2801159033030961951[18] = 0.0;
   out_2801159033030961951[19] = 1.0;
   out_2801159033030961951[20] = 0.0;
   out_2801159033030961951[21] = 0.0;
   out_2801159033030961951[22] = 0.0;
   out_2801159033030961951[23] = 0.0;
   out_2801159033030961951[24] = 0.0;
   out_2801159033030961951[25] = 0.0;
   out_2801159033030961951[26] = 0.0;
   out_2801159033030961951[27] = 0.0;
   out_2801159033030961951[28] = 0.0;
   out_2801159033030961951[29] = 0.0;
   out_2801159033030961951[30] = 0.0;
   out_2801159033030961951[31] = 0.0;
   out_2801159033030961951[32] = 0.0;
   out_2801159033030961951[33] = 0.0;
   out_2801159033030961951[34] = 0.0;
   out_2801159033030961951[35] = 0.0;
   out_2801159033030961951[36] = 0.0;
   out_2801159033030961951[37] = 0.0;
   out_2801159033030961951[38] = 1.0;
   out_2801159033030961951[39] = 0.0;
   out_2801159033030961951[40] = 0.0;
   out_2801159033030961951[41] = 0.0;
   out_2801159033030961951[42] = 0.0;
   out_2801159033030961951[43] = 0.0;
   out_2801159033030961951[44] = 0.0;
   out_2801159033030961951[45] = 0.0;
   out_2801159033030961951[46] = 0.0;
   out_2801159033030961951[47] = 0.0;
   out_2801159033030961951[48] = 0.0;
   out_2801159033030961951[49] = 0.0;
   out_2801159033030961951[50] = 0.0;
   out_2801159033030961951[51] = 0.0;
   out_2801159033030961951[52] = 0.0;
   out_2801159033030961951[53] = 0.0;
   out_2801159033030961951[54] = 0.0;
   out_2801159033030961951[55] = 0.0;
   out_2801159033030961951[56] = 0.0;
   out_2801159033030961951[57] = 1.0;
   out_2801159033030961951[58] = 0.0;
   out_2801159033030961951[59] = 0.0;
   out_2801159033030961951[60] = 0.0;
   out_2801159033030961951[61] = 0.0;
   out_2801159033030961951[62] = 0.0;
   out_2801159033030961951[63] = 0.0;
   out_2801159033030961951[64] = 0.0;
   out_2801159033030961951[65] = 0.0;
   out_2801159033030961951[66] = 0.0;
   out_2801159033030961951[67] = 0.0;
   out_2801159033030961951[68] = 0.0;
   out_2801159033030961951[69] = 0.0;
   out_2801159033030961951[70] = 0.0;
   out_2801159033030961951[71] = 0.0;
   out_2801159033030961951[72] = 0.0;
   out_2801159033030961951[73] = 0.0;
   out_2801159033030961951[74] = 0.0;
   out_2801159033030961951[75] = 0.0;
   out_2801159033030961951[76] = 1.0;
   out_2801159033030961951[77] = 0.0;
   out_2801159033030961951[78] = 0.0;
   out_2801159033030961951[79] = 0.0;
   out_2801159033030961951[80] = 0.0;
   out_2801159033030961951[81] = 0.0;
   out_2801159033030961951[82] = 0.0;
   out_2801159033030961951[83] = 0.0;
   out_2801159033030961951[84] = 0.0;
   out_2801159033030961951[85] = 0.0;
   out_2801159033030961951[86] = 0.0;
   out_2801159033030961951[87] = 0.0;
   out_2801159033030961951[88] = 0.0;
   out_2801159033030961951[89] = 0.0;
   out_2801159033030961951[90] = 0.0;
   out_2801159033030961951[91] = 0.0;
   out_2801159033030961951[92] = 0.0;
   out_2801159033030961951[93] = 0.0;
   out_2801159033030961951[94] = 0.0;
   out_2801159033030961951[95] = 1.0;
   out_2801159033030961951[96] = 0.0;
   out_2801159033030961951[97] = 0.0;
   out_2801159033030961951[98] = 0.0;
   out_2801159033030961951[99] = 0.0;
   out_2801159033030961951[100] = 0.0;
   out_2801159033030961951[101] = 0.0;
   out_2801159033030961951[102] = 0.0;
   out_2801159033030961951[103] = 0.0;
   out_2801159033030961951[104] = 0.0;
   out_2801159033030961951[105] = 0.0;
   out_2801159033030961951[106] = 0.0;
   out_2801159033030961951[107] = 0.0;
   out_2801159033030961951[108] = 0.0;
   out_2801159033030961951[109] = 0.0;
   out_2801159033030961951[110] = 0.0;
   out_2801159033030961951[111] = 0.0;
   out_2801159033030961951[112] = 0.0;
   out_2801159033030961951[113] = 0.0;
   out_2801159033030961951[114] = 1.0;
   out_2801159033030961951[115] = 0.0;
   out_2801159033030961951[116] = 0.0;
   out_2801159033030961951[117] = 0.0;
   out_2801159033030961951[118] = 0.0;
   out_2801159033030961951[119] = 0.0;
   out_2801159033030961951[120] = 0.0;
   out_2801159033030961951[121] = 0.0;
   out_2801159033030961951[122] = 0.0;
   out_2801159033030961951[123] = 0.0;
   out_2801159033030961951[124] = 0.0;
   out_2801159033030961951[125] = 0.0;
   out_2801159033030961951[126] = 0.0;
   out_2801159033030961951[127] = 0.0;
   out_2801159033030961951[128] = 0.0;
   out_2801159033030961951[129] = 0.0;
   out_2801159033030961951[130] = 0.0;
   out_2801159033030961951[131] = 0.0;
   out_2801159033030961951[132] = 0.0;
   out_2801159033030961951[133] = 1.0;
   out_2801159033030961951[134] = 0.0;
   out_2801159033030961951[135] = 0.0;
   out_2801159033030961951[136] = 0.0;
   out_2801159033030961951[137] = 0.0;
   out_2801159033030961951[138] = 0.0;
   out_2801159033030961951[139] = 0.0;
   out_2801159033030961951[140] = 0.0;
   out_2801159033030961951[141] = 0.0;
   out_2801159033030961951[142] = 0.0;
   out_2801159033030961951[143] = 0.0;
   out_2801159033030961951[144] = 0.0;
   out_2801159033030961951[145] = 0.0;
   out_2801159033030961951[146] = 0.0;
   out_2801159033030961951[147] = 0.0;
   out_2801159033030961951[148] = 0.0;
   out_2801159033030961951[149] = 0.0;
   out_2801159033030961951[150] = 0.0;
   out_2801159033030961951[151] = 0.0;
   out_2801159033030961951[152] = 1.0;
   out_2801159033030961951[153] = 0.0;
   out_2801159033030961951[154] = 0.0;
   out_2801159033030961951[155] = 0.0;
   out_2801159033030961951[156] = 0.0;
   out_2801159033030961951[157] = 0.0;
   out_2801159033030961951[158] = 0.0;
   out_2801159033030961951[159] = 0.0;
   out_2801159033030961951[160] = 0.0;
   out_2801159033030961951[161] = 0.0;
   out_2801159033030961951[162] = 0.0;
   out_2801159033030961951[163] = 0.0;
   out_2801159033030961951[164] = 0.0;
   out_2801159033030961951[165] = 0.0;
   out_2801159033030961951[166] = 0.0;
   out_2801159033030961951[167] = 0.0;
   out_2801159033030961951[168] = 0.0;
   out_2801159033030961951[169] = 0.0;
   out_2801159033030961951[170] = 0.0;
   out_2801159033030961951[171] = 1.0;
   out_2801159033030961951[172] = 0.0;
   out_2801159033030961951[173] = 0.0;
   out_2801159033030961951[174] = 0.0;
   out_2801159033030961951[175] = 0.0;
   out_2801159033030961951[176] = 0.0;
   out_2801159033030961951[177] = 0.0;
   out_2801159033030961951[178] = 0.0;
   out_2801159033030961951[179] = 0.0;
   out_2801159033030961951[180] = 0.0;
   out_2801159033030961951[181] = 0.0;
   out_2801159033030961951[182] = 0.0;
   out_2801159033030961951[183] = 0.0;
   out_2801159033030961951[184] = 0.0;
   out_2801159033030961951[185] = 0.0;
   out_2801159033030961951[186] = 0.0;
   out_2801159033030961951[187] = 0.0;
   out_2801159033030961951[188] = 0.0;
   out_2801159033030961951[189] = 0.0;
   out_2801159033030961951[190] = 1.0;
   out_2801159033030961951[191] = 0.0;
   out_2801159033030961951[192] = 0.0;
   out_2801159033030961951[193] = 0.0;
   out_2801159033030961951[194] = 0.0;
   out_2801159033030961951[195] = 0.0;
   out_2801159033030961951[196] = 0.0;
   out_2801159033030961951[197] = 0.0;
   out_2801159033030961951[198] = 0.0;
   out_2801159033030961951[199] = 0.0;
   out_2801159033030961951[200] = 0.0;
   out_2801159033030961951[201] = 0.0;
   out_2801159033030961951[202] = 0.0;
   out_2801159033030961951[203] = 0.0;
   out_2801159033030961951[204] = 0.0;
   out_2801159033030961951[205] = 0.0;
   out_2801159033030961951[206] = 0.0;
   out_2801159033030961951[207] = 0.0;
   out_2801159033030961951[208] = 0.0;
   out_2801159033030961951[209] = 1.0;
   out_2801159033030961951[210] = 0.0;
   out_2801159033030961951[211] = 0.0;
   out_2801159033030961951[212] = 0.0;
   out_2801159033030961951[213] = 0.0;
   out_2801159033030961951[214] = 0.0;
   out_2801159033030961951[215] = 0.0;
   out_2801159033030961951[216] = 0.0;
   out_2801159033030961951[217] = 0.0;
   out_2801159033030961951[218] = 0.0;
   out_2801159033030961951[219] = 0.0;
   out_2801159033030961951[220] = 0.0;
   out_2801159033030961951[221] = 0.0;
   out_2801159033030961951[222] = 0.0;
   out_2801159033030961951[223] = 0.0;
   out_2801159033030961951[224] = 0.0;
   out_2801159033030961951[225] = 0.0;
   out_2801159033030961951[226] = 0.0;
   out_2801159033030961951[227] = 0.0;
   out_2801159033030961951[228] = 1.0;
   out_2801159033030961951[229] = 0.0;
   out_2801159033030961951[230] = 0.0;
   out_2801159033030961951[231] = 0.0;
   out_2801159033030961951[232] = 0.0;
   out_2801159033030961951[233] = 0.0;
   out_2801159033030961951[234] = 0.0;
   out_2801159033030961951[235] = 0.0;
   out_2801159033030961951[236] = 0.0;
   out_2801159033030961951[237] = 0.0;
   out_2801159033030961951[238] = 0.0;
   out_2801159033030961951[239] = 0.0;
   out_2801159033030961951[240] = 0.0;
   out_2801159033030961951[241] = 0.0;
   out_2801159033030961951[242] = 0.0;
   out_2801159033030961951[243] = 0.0;
   out_2801159033030961951[244] = 0.0;
   out_2801159033030961951[245] = 0.0;
   out_2801159033030961951[246] = 0.0;
   out_2801159033030961951[247] = 1.0;
   out_2801159033030961951[248] = 0.0;
   out_2801159033030961951[249] = 0.0;
   out_2801159033030961951[250] = 0.0;
   out_2801159033030961951[251] = 0.0;
   out_2801159033030961951[252] = 0.0;
   out_2801159033030961951[253] = 0.0;
   out_2801159033030961951[254] = 0.0;
   out_2801159033030961951[255] = 0.0;
   out_2801159033030961951[256] = 0.0;
   out_2801159033030961951[257] = 0.0;
   out_2801159033030961951[258] = 0.0;
   out_2801159033030961951[259] = 0.0;
   out_2801159033030961951[260] = 0.0;
   out_2801159033030961951[261] = 0.0;
   out_2801159033030961951[262] = 0.0;
   out_2801159033030961951[263] = 0.0;
   out_2801159033030961951[264] = 0.0;
   out_2801159033030961951[265] = 0.0;
   out_2801159033030961951[266] = 1.0;
   out_2801159033030961951[267] = 0.0;
   out_2801159033030961951[268] = 0.0;
   out_2801159033030961951[269] = 0.0;
   out_2801159033030961951[270] = 0.0;
   out_2801159033030961951[271] = 0.0;
   out_2801159033030961951[272] = 0.0;
   out_2801159033030961951[273] = 0.0;
   out_2801159033030961951[274] = 0.0;
   out_2801159033030961951[275] = 0.0;
   out_2801159033030961951[276] = 0.0;
   out_2801159033030961951[277] = 0.0;
   out_2801159033030961951[278] = 0.0;
   out_2801159033030961951[279] = 0.0;
   out_2801159033030961951[280] = 0.0;
   out_2801159033030961951[281] = 0.0;
   out_2801159033030961951[282] = 0.0;
   out_2801159033030961951[283] = 0.0;
   out_2801159033030961951[284] = 0.0;
   out_2801159033030961951[285] = 1.0;
   out_2801159033030961951[286] = 0.0;
   out_2801159033030961951[287] = 0.0;
   out_2801159033030961951[288] = 0.0;
   out_2801159033030961951[289] = 0.0;
   out_2801159033030961951[290] = 0.0;
   out_2801159033030961951[291] = 0.0;
   out_2801159033030961951[292] = 0.0;
   out_2801159033030961951[293] = 0.0;
   out_2801159033030961951[294] = 0.0;
   out_2801159033030961951[295] = 0.0;
   out_2801159033030961951[296] = 0.0;
   out_2801159033030961951[297] = 0.0;
   out_2801159033030961951[298] = 0.0;
   out_2801159033030961951[299] = 0.0;
   out_2801159033030961951[300] = 0.0;
   out_2801159033030961951[301] = 0.0;
   out_2801159033030961951[302] = 0.0;
   out_2801159033030961951[303] = 0.0;
   out_2801159033030961951[304] = 1.0;
   out_2801159033030961951[305] = 0.0;
   out_2801159033030961951[306] = 0.0;
   out_2801159033030961951[307] = 0.0;
   out_2801159033030961951[308] = 0.0;
   out_2801159033030961951[309] = 0.0;
   out_2801159033030961951[310] = 0.0;
   out_2801159033030961951[311] = 0.0;
   out_2801159033030961951[312] = 0.0;
   out_2801159033030961951[313] = 0.0;
   out_2801159033030961951[314] = 0.0;
   out_2801159033030961951[315] = 0.0;
   out_2801159033030961951[316] = 0.0;
   out_2801159033030961951[317] = 0.0;
   out_2801159033030961951[318] = 0.0;
   out_2801159033030961951[319] = 0.0;
   out_2801159033030961951[320] = 0.0;
   out_2801159033030961951[321] = 0.0;
   out_2801159033030961951[322] = 0.0;
   out_2801159033030961951[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_3818361091335750514) {
   out_3818361091335750514[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_3818361091335750514[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_3818361091335750514[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_3818361091335750514[3] = dt*state[12] + state[3];
   out_3818361091335750514[4] = dt*state[13] + state[4];
   out_3818361091335750514[5] = dt*state[14] + state[5];
   out_3818361091335750514[6] = state[6];
   out_3818361091335750514[7] = state[7];
   out_3818361091335750514[8] = state[8];
   out_3818361091335750514[9] = state[9];
   out_3818361091335750514[10] = state[10];
   out_3818361091335750514[11] = state[11];
   out_3818361091335750514[12] = state[12];
   out_3818361091335750514[13] = state[13];
   out_3818361091335750514[14] = state[14];
   out_3818361091335750514[15] = state[15];
   out_3818361091335750514[16] = state[16];
   out_3818361091335750514[17] = state[17];
}
void F_fun(double *state, double dt, double *out_632396403080427959) {
   out_632396403080427959[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_632396403080427959[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_632396403080427959[2] = 0;
   out_632396403080427959[3] = 0;
   out_632396403080427959[4] = 0;
   out_632396403080427959[5] = 0;
   out_632396403080427959[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_632396403080427959[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_632396403080427959[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_632396403080427959[9] = 0;
   out_632396403080427959[10] = 0;
   out_632396403080427959[11] = 0;
   out_632396403080427959[12] = 0;
   out_632396403080427959[13] = 0;
   out_632396403080427959[14] = 0;
   out_632396403080427959[15] = 0;
   out_632396403080427959[16] = 0;
   out_632396403080427959[17] = 0;
   out_632396403080427959[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_632396403080427959[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_632396403080427959[20] = 0;
   out_632396403080427959[21] = 0;
   out_632396403080427959[22] = 0;
   out_632396403080427959[23] = 0;
   out_632396403080427959[24] = 0;
   out_632396403080427959[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_632396403080427959[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_632396403080427959[27] = 0;
   out_632396403080427959[28] = 0;
   out_632396403080427959[29] = 0;
   out_632396403080427959[30] = 0;
   out_632396403080427959[31] = 0;
   out_632396403080427959[32] = 0;
   out_632396403080427959[33] = 0;
   out_632396403080427959[34] = 0;
   out_632396403080427959[35] = 0;
   out_632396403080427959[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_632396403080427959[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_632396403080427959[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_632396403080427959[39] = 0;
   out_632396403080427959[40] = 0;
   out_632396403080427959[41] = 0;
   out_632396403080427959[42] = 0;
   out_632396403080427959[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_632396403080427959[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_632396403080427959[45] = 0;
   out_632396403080427959[46] = 0;
   out_632396403080427959[47] = 0;
   out_632396403080427959[48] = 0;
   out_632396403080427959[49] = 0;
   out_632396403080427959[50] = 0;
   out_632396403080427959[51] = 0;
   out_632396403080427959[52] = 0;
   out_632396403080427959[53] = 0;
   out_632396403080427959[54] = 0;
   out_632396403080427959[55] = 0;
   out_632396403080427959[56] = 0;
   out_632396403080427959[57] = 1;
   out_632396403080427959[58] = 0;
   out_632396403080427959[59] = 0;
   out_632396403080427959[60] = 0;
   out_632396403080427959[61] = 0;
   out_632396403080427959[62] = 0;
   out_632396403080427959[63] = 0;
   out_632396403080427959[64] = 0;
   out_632396403080427959[65] = 0;
   out_632396403080427959[66] = dt;
   out_632396403080427959[67] = 0;
   out_632396403080427959[68] = 0;
   out_632396403080427959[69] = 0;
   out_632396403080427959[70] = 0;
   out_632396403080427959[71] = 0;
   out_632396403080427959[72] = 0;
   out_632396403080427959[73] = 0;
   out_632396403080427959[74] = 0;
   out_632396403080427959[75] = 0;
   out_632396403080427959[76] = 1;
   out_632396403080427959[77] = 0;
   out_632396403080427959[78] = 0;
   out_632396403080427959[79] = 0;
   out_632396403080427959[80] = 0;
   out_632396403080427959[81] = 0;
   out_632396403080427959[82] = 0;
   out_632396403080427959[83] = 0;
   out_632396403080427959[84] = 0;
   out_632396403080427959[85] = dt;
   out_632396403080427959[86] = 0;
   out_632396403080427959[87] = 0;
   out_632396403080427959[88] = 0;
   out_632396403080427959[89] = 0;
   out_632396403080427959[90] = 0;
   out_632396403080427959[91] = 0;
   out_632396403080427959[92] = 0;
   out_632396403080427959[93] = 0;
   out_632396403080427959[94] = 0;
   out_632396403080427959[95] = 1;
   out_632396403080427959[96] = 0;
   out_632396403080427959[97] = 0;
   out_632396403080427959[98] = 0;
   out_632396403080427959[99] = 0;
   out_632396403080427959[100] = 0;
   out_632396403080427959[101] = 0;
   out_632396403080427959[102] = 0;
   out_632396403080427959[103] = 0;
   out_632396403080427959[104] = dt;
   out_632396403080427959[105] = 0;
   out_632396403080427959[106] = 0;
   out_632396403080427959[107] = 0;
   out_632396403080427959[108] = 0;
   out_632396403080427959[109] = 0;
   out_632396403080427959[110] = 0;
   out_632396403080427959[111] = 0;
   out_632396403080427959[112] = 0;
   out_632396403080427959[113] = 0;
   out_632396403080427959[114] = 1;
   out_632396403080427959[115] = 0;
   out_632396403080427959[116] = 0;
   out_632396403080427959[117] = 0;
   out_632396403080427959[118] = 0;
   out_632396403080427959[119] = 0;
   out_632396403080427959[120] = 0;
   out_632396403080427959[121] = 0;
   out_632396403080427959[122] = 0;
   out_632396403080427959[123] = 0;
   out_632396403080427959[124] = 0;
   out_632396403080427959[125] = 0;
   out_632396403080427959[126] = 0;
   out_632396403080427959[127] = 0;
   out_632396403080427959[128] = 0;
   out_632396403080427959[129] = 0;
   out_632396403080427959[130] = 0;
   out_632396403080427959[131] = 0;
   out_632396403080427959[132] = 0;
   out_632396403080427959[133] = 1;
   out_632396403080427959[134] = 0;
   out_632396403080427959[135] = 0;
   out_632396403080427959[136] = 0;
   out_632396403080427959[137] = 0;
   out_632396403080427959[138] = 0;
   out_632396403080427959[139] = 0;
   out_632396403080427959[140] = 0;
   out_632396403080427959[141] = 0;
   out_632396403080427959[142] = 0;
   out_632396403080427959[143] = 0;
   out_632396403080427959[144] = 0;
   out_632396403080427959[145] = 0;
   out_632396403080427959[146] = 0;
   out_632396403080427959[147] = 0;
   out_632396403080427959[148] = 0;
   out_632396403080427959[149] = 0;
   out_632396403080427959[150] = 0;
   out_632396403080427959[151] = 0;
   out_632396403080427959[152] = 1;
   out_632396403080427959[153] = 0;
   out_632396403080427959[154] = 0;
   out_632396403080427959[155] = 0;
   out_632396403080427959[156] = 0;
   out_632396403080427959[157] = 0;
   out_632396403080427959[158] = 0;
   out_632396403080427959[159] = 0;
   out_632396403080427959[160] = 0;
   out_632396403080427959[161] = 0;
   out_632396403080427959[162] = 0;
   out_632396403080427959[163] = 0;
   out_632396403080427959[164] = 0;
   out_632396403080427959[165] = 0;
   out_632396403080427959[166] = 0;
   out_632396403080427959[167] = 0;
   out_632396403080427959[168] = 0;
   out_632396403080427959[169] = 0;
   out_632396403080427959[170] = 0;
   out_632396403080427959[171] = 1;
   out_632396403080427959[172] = 0;
   out_632396403080427959[173] = 0;
   out_632396403080427959[174] = 0;
   out_632396403080427959[175] = 0;
   out_632396403080427959[176] = 0;
   out_632396403080427959[177] = 0;
   out_632396403080427959[178] = 0;
   out_632396403080427959[179] = 0;
   out_632396403080427959[180] = 0;
   out_632396403080427959[181] = 0;
   out_632396403080427959[182] = 0;
   out_632396403080427959[183] = 0;
   out_632396403080427959[184] = 0;
   out_632396403080427959[185] = 0;
   out_632396403080427959[186] = 0;
   out_632396403080427959[187] = 0;
   out_632396403080427959[188] = 0;
   out_632396403080427959[189] = 0;
   out_632396403080427959[190] = 1;
   out_632396403080427959[191] = 0;
   out_632396403080427959[192] = 0;
   out_632396403080427959[193] = 0;
   out_632396403080427959[194] = 0;
   out_632396403080427959[195] = 0;
   out_632396403080427959[196] = 0;
   out_632396403080427959[197] = 0;
   out_632396403080427959[198] = 0;
   out_632396403080427959[199] = 0;
   out_632396403080427959[200] = 0;
   out_632396403080427959[201] = 0;
   out_632396403080427959[202] = 0;
   out_632396403080427959[203] = 0;
   out_632396403080427959[204] = 0;
   out_632396403080427959[205] = 0;
   out_632396403080427959[206] = 0;
   out_632396403080427959[207] = 0;
   out_632396403080427959[208] = 0;
   out_632396403080427959[209] = 1;
   out_632396403080427959[210] = 0;
   out_632396403080427959[211] = 0;
   out_632396403080427959[212] = 0;
   out_632396403080427959[213] = 0;
   out_632396403080427959[214] = 0;
   out_632396403080427959[215] = 0;
   out_632396403080427959[216] = 0;
   out_632396403080427959[217] = 0;
   out_632396403080427959[218] = 0;
   out_632396403080427959[219] = 0;
   out_632396403080427959[220] = 0;
   out_632396403080427959[221] = 0;
   out_632396403080427959[222] = 0;
   out_632396403080427959[223] = 0;
   out_632396403080427959[224] = 0;
   out_632396403080427959[225] = 0;
   out_632396403080427959[226] = 0;
   out_632396403080427959[227] = 0;
   out_632396403080427959[228] = 1;
   out_632396403080427959[229] = 0;
   out_632396403080427959[230] = 0;
   out_632396403080427959[231] = 0;
   out_632396403080427959[232] = 0;
   out_632396403080427959[233] = 0;
   out_632396403080427959[234] = 0;
   out_632396403080427959[235] = 0;
   out_632396403080427959[236] = 0;
   out_632396403080427959[237] = 0;
   out_632396403080427959[238] = 0;
   out_632396403080427959[239] = 0;
   out_632396403080427959[240] = 0;
   out_632396403080427959[241] = 0;
   out_632396403080427959[242] = 0;
   out_632396403080427959[243] = 0;
   out_632396403080427959[244] = 0;
   out_632396403080427959[245] = 0;
   out_632396403080427959[246] = 0;
   out_632396403080427959[247] = 1;
   out_632396403080427959[248] = 0;
   out_632396403080427959[249] = 0;
   out_632396403080427959[250] = 0;
   out_632396403080427959[251] = 0;
   out_632396403080427959[252] = 0;
   out_632396403080427959[253] = 0;
   out_632396403080427959[254] = 0;
   out_632396403080427959[255] = 0;
   out_632396403080427959[256] = 0;
   out_632396403080427959[257] = 0;
   out_632396403080427959[258] = 0;
   out_632396403080427959[259] = 0;
   out_632396403080427959[260] = 0;
   out_632396403080427959[261] = 0;
   out_632396403080427959[262] = 0;
   out_632396403080427959[263] = 0;
   out_632396403080427959[264] = 0;
   out_632396403080427959[265] = 0;
   out_632396403080427959[266] = 1;
   out_632396403080427959[267] = 0;
   out_632396403080427959[268] = 0;
   out_632396403080427959[269] = 0;
   out_632396403080427959[270] = 0;
   out_632396403080427959[271] = 0;
   out_632396403080427959[272] = 0;
   out_632396403080427959[273] = 0;
   out_632396403080427959[274] = 0;
   out_632396403080427959[275] = 0;
   out_632396403080427959[276] = 0;
   out_632396403080427959[277] = 0;
   out_632396403080427959[278] = 0;
   out_632396403080427959[279] = 0;
   out_632396403080427959[280] = 0;
   out_632396403080427959[281] = 0;
   out_632396403080427959[282] = 0;
   out_632396403080427959[283] = 0;
   out_632396403080427959[284] = 0;
   out_632396403080427959[285] = 1;
   out_632396403080427959[286] = 0;
   out_632396403080427959[287] = 0;
   out_632396403080427959[288] = 0;
   out_632396403080427959[289] = 0;
   out_632396403080427959[290] = 0;
   out_632396403080427959[291] = 0;
   out_632396403080427959[292] = 0;
   out_632396403080427959[293] = 0;
   out_632396403080427959[294] = 0;
   out_632396403080427959[295] = 0;
   out_632396403080427959[296] = 0;
   out_632396403080427959[297] = 0;
   out_632396403080427959[298] = 0;
   out_632396403080427959[299] = 0;
   out_632396403080427959[300] = 0;
   out_632396403080427959[301] = 0;
   out_632396403080427959[302] = 0;
   out_632396403080427959[303] = 0;
   out_632396403080427959[304] = 1;
   out_632396403080427959[305] = 0;
   out_632396403080427959[306] = 0;
   out_632396403080427959[307] = 0;
   out_632396403080427959[308] = 0;
   out_632396403080427959[309] = 0;
   out_632396403080427959[310] = 0;
   out_632396403080427959[311] = 0;
   out_632396403080427959[312] = 0;
   out_632396403080427959[313] = 0;
   out_632396403080427959[314] = 0;
   out_632396403080427959[315] = 0;
   out_632396403080427959[316] = 0;
   out_632396403080427959[317] = 0;
   out_632396403080427959[318] = 0;
   out_632396403080427959[319] = 0;
   out_632396403080427959[320] = 0;
   out_632396403080427959[321] = 0;
   out_632396403080427959[322] = 0;
   out_632396403080427959[323] = 1;
}
void h_4(double *state, double *unused, double *out_4556889594660187584) {
   out_4556889594660187584[0] = state[6] + state[9];
   out_4556889594660187584[1] = state[7] + state[10];
   out_4556889594660187584[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_8649240839782920672) {
   out_8649240839782920672[0] = 0;
   out_8649240839782920672[1] = 0;
   out_8649240839782920672[2] = 0;
   out_8649240839782920672[3] = 0;
   out_8649240839782920672[4] = 0;
   out_8649240839782920672[5] = 0;
   out_8649240839782920672[6] = 1;
   out_8649240839782920672[7] = 0;
   out_8649240839782920672[8] = 0;
   out_8649240839782920672[9] = 1;
   out_8649240839782920672[10] = 0;
   out_8649240839782920672[11] = 0;
   out_8649240839782920672[12] = 0;
   out_8649240839782920672[13] = 0;
   out_8649240839782920672[14] = 0;
   out_8649240839782920672[15] = 0;
   out_8649240839782920672[16] = 0;
   out_8649240839782920672[17] = 0;
   out_8649240839782920672[18] = 0;
   out_8649240839782920672[19] = 0;
   out_8649240839782920672[20] = 0;
   out_8649240839782920672[21] = 0;
   out_8649240839782920672[22] = 0;
   out_8649240839782920672[23] = 0;
   out_8649240839782920672[24] = 0;
   out_8649240839782920672[25] = 1;
   out_8649240839782920672[26] = 0;
   out_8649240839782920672[27] = 0;
   out_8649240839782920672[28] = 1;
   out_8649240839782920672[29] = 0;
   out_8649240839782920672[30] = 0;
   out_8649240839782920672[31] = 0;
   out_8649240839782920672[32] = 0;
   out_8649240839782920672[33] = 0;
   out_8649240839782920672[34] = 0;
   out_8649240839782920672[35] = 0;
   out_8649240839782920672[36] = 0;
   out_8649240839782920672[37] = 0;
   out_8649240839782920672[38] = 0;
   out_8649240839782920672[39] = 0;
   out_8649240839782920672[40] = 0;
   out_8649240839782920672[41] = 0;
   out_8649240839782920672[42] = 0;
   out_8649240839782920672[43] = 0;
   out_8649240839782920672[44] = 1;
   out_8649240839782920672[45] = 0;
   out_8649240839782920672[46] = 0;
   out_8649240839782920672[47] = 1;
   out_8649240839782920672[48] = 0;
   out_8649240839782920672[49] = 0;
   out_8649240839782920672[50] = 0;
   out_8649240839782920672[51] = 0;
   out_8649240839782920672[52] = 0;
   out_8649240839782920672[53] = 0;
}
void h_10(double *state, double *unused, double *out_5236116393342167716) {
   out_5236116393342167716[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_5236116393342167716[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_5236116393342167716[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_8651976508797861293) {
   out_8651976508797861293[0] = 0;
   out_8651976508797861293[1] = 9.8100000000000005*cos(state[1]);
   out_8651976508797861293[2] = 0;
   out_8651976508797861293[3] = 0;
   out_8651976508797861293[4] = -state[8];
   out_8651976508797861293[5] = state[7];
   out_8651976508797861293[6] = 0;
   out_8651976508797861293[7] = state[5];
   out_8651976508797861293[8] = -state[4];
   out_8651976508797861293[9] = 0;
   out_8651976508797861293[10] = 0;
   out_8651976508797861293[11] = 0;
   out_8651976508797861293[12] = 1;
   out_8651976508797861293[13] = 0;
   out_8651976508797861293[14] = 0;
   out_8651976508797861293[15] = 1;
   out_8651976508797861293[16] = 0;
   out_8651976508797861293[17] = 0;
   out_8651976508797861293[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_8651976508797861293[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_8651976508797861293[20] = 0;
   out_8651976508797861293[21] = state[8];
   out_8651976508797861293[22] = 0;
   out_8651976508797861293[23] = -state[6];
   out_8651976508797861293[24] = -state[5];
   out_8651976508797861293[25] = 0;
   out_8651976508797861293[26] = state[3];
   out_8651976508797861293[27] = 0;
   out_8651976508797861293[28] = 0;
   out_8651976508797861293[29] = 0;
   out_8651976508797861293[30] = 0;
   out_8651976508797861293[31] = 1;
   out_8651976508797861293[32] = 0;
   out_8651976508797861293[33] = 0;
   out_8651976508797861293[34] = 1;
   out_8651976508797861293[35] = 0;
   out_8651976508797861293[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_8651976508797861293[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_8651976508797861293[38] = 0;
   out_8651976508797861293[39] = -state[7];
   out_8651976508797861293[40] = state[6];
   out_8651976508797861293[41] = 0;
   out_8651976508797861293[42] = state[4];
   out_8651976508797861293[43] = -state[3];
   out_8651976508797861293[44] = 0;
   out_8651976508797861293[45] = 0;
   out_8651976508797861293[46] = 0;
   out_8651976508797861293[47] = 0;
   out_8651976508797861293[48] = 0;
   out_8651976508797861293[49] = 0;
   out_8651976508797861293[50] = 1;
   out_8651976508797861293[51] = 0;
   out_8651976508797861293[52] = 0;
   out_8651976508797861293[53] = 1;
}
void h_13(double *state, double *unused, double *out_7086272772221719879) {
   out_7086272772221719879[0] = state[3];
   out_7086272772221719879[1] = state[4];
   out_7086272772221719879[2] = state[5];
}
void H_13(double *state, double *unused, double *out_5436967014450587871) {
   out_5436967014450587871[0] = 0;
   out_5436967014450587871[1] = 0;
   out_5436967014450587871[2] = 0;
   out_5436967014450587871[3] = 1;
   out_5436967014450587871[4] = 0;
   out_5436967014450587871[5] = 0;
   out_5436967014450587871[6] = 0;
   out_5436967014450587871[7] = 0;
   out_5436967014450587871[8] = 0;
   out_5436967014450587871[9] = 0;
   out_5436967014450587871[10] = 0;
   out_5436967014450587871[11] = 0;
   out_5436967014450587871[12] = 0;
   out_5436967014450587871[13] = 0;
   out_5436967014450587871[14] = 0;
   out_5436967014450587871[15] = 0;
   out_5436967014450587871[16] = 0;
   out_5436967014450587871[17] = 0;
   out_5436967014450587871[18] = 0;
   out_5436967014450587871[19] = 0;
   out_5436967014450587871[20] = 0;
   out_5436967014450587871[21] = 0;
   out_5436967014450587871[22] = 1;
   out_5436967014450587871[23] = 0;
   out_5436967014450587871[24] = 0;
   out_5436967014450587871[25] = 0;
   out_5436967014450587871[26] = 0;
   out_5436967014450587871[27] = 0;
   out_5436967014450587871[28] = 0;
   out_5436967014450587871[29] = 0;
   out_5436967014450587871[30] = 0;
   out_5436967014450587871[31] = 0;
   out_5436967014450587871[32] = 0;
   out_5436967014450587871[33] = 0;
   out_5436967014450587871[34] = 0;
   out_5436967014450587871[35] = 0;
   out_5436967014450587871[36] = 0;
   out_5436967014450587871[37] = 0;
   out_5436967014450587871[38] = 0;
   out_5436967014450587871[39] = 0;
   out_5436967014450587871[40] = 0;
   out_5436967014450587871[41] = 1;
   out_5436967014450587871[42] = 0;
   out_5436967014450587871[43] = 0;
   out_5436967014450587871[44] = 0;
   out_5436967014450587871[45] = 0;
   out_5436967014450587871[46] = 0;
   out_5436967014450587871[47] = 0;
   out_5436967014450587871[48] = 0;
   out_5436967014450587871[49] = 0;
   out_5436967014450587871[50] = 0;
   out_5436967014450587871[51] = 0;
   out_5436967014450587871[52] = 0;
   out_5436967014450587871[53] = 0;
}
void h_14(double *state, double *unused, double *out_4679548760161401267) {
   out_4679548760161401267[0] = state[6];
   out_4679548760161401267[1] = state[7];
   out_4679548760161401267[2] = state[8];
}
void H_14(double *state, double *unused, double *out_4685999983443436143) {
   out_4685999983443436143[0] = 0;
   out_4685999983443436143[1] = 0;
   out_4685999983443436143[2] = 0;
   out_4685999983443436143[3] = 0;
   out_4685999983443436143[4] = 0;
   out_4685999983443436143[5] = 0;
   out_4685999983443436143[6] = 1;
   out_4685999983443436143[7] = 0;
   out_4685999983443436143[8] = 0;
   out_4685999983443436143[9] = 0;
   out_4685999983443436143[10] = 0;
   out_4685999983443436143[11] = 0;
   out_4685999983443436143[12] = 0;
   out_4685999983443436143[13] = 0;
   out_4685999983443436143[14] = 0;
   out_4685999983443436143[15] = 0;
   out_4685999983443436143[16] = 0;
   out_4685999983443436143[17] = 0;
   out_4685999983443436143[18] = 0;
   out_4685999983443436143[19] = 0;
   out_4685999983443436143[20] = 0;
   out_4685999983443436143[21] = 0;
   out_4685999983443436143[22] = 0;
   out_4685999983443436143[23] = 0;
   out_4685999983443436143[24] = 0;
   out_4685999983443436143[25] = 1;
   out_4685999983443436143[26] = 0;
   out_4685999983443436143[27] = 0;
   out_4685999983443436143[28] = 0;
   out_4685999983443436143[29] = 0;
   out_4685999983443436143[30] = 0;
   out_4685999983443436143[31] = 0;
   out_4685999983443436143[32] = 0;
   out_4685999983443436143[33] = 0;
   out_4685999983443436143[34] = 0;
   out_4685999983443436143[35] = 0;
   out_4685999983443436143[36] = 0;
   out_4685999983443436143[37] = 0;
   out_4685999983443436143[38] = 0;
   out_4685999983443436143[39] = 0;
   out_4685999983443436143[40] = 0;
   out_4685999983443436143[41] = 0;
   out_4685999983443436143[42] = 0;
   out_4685999983443436143[43] = 0;
   out_4685999983443436143[44] = 1;
   out_4685999983443436143[45] = 0;
   out_4685999983443436143[46] = 0;
   out_4685999983443436143[47] = 0;
   out_4685999983443436143[48] = 0;
   out_4685999983443436143[49] = 0;
   out_4685999983443436143[50] = 0;
   out_4685999983443436143[51] = 0;
   out_4685999983443436143[52] = 0;
   out_4685999983443436143[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_2418858679402390254) {
  err_fun(nom_x, delta_x, out_2418858679402390254);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_4489011675704747967) {
  inv_err_fun(nom_x, true_x, out_4489011675704747967);
}
void pose_H_mod_fun(double *state, double *out_2801159033030961951) {
  H_mod_fun(state, out_2801159033030961951);
}
void pose_f_fun(double *state, double dt, double *out_3818361091335750514) {
  f_fun(state,  dt, out_3818361091335750514);
}
void pose_F_fun(double *state, double dt, double *out_632396403080427959) {
  F_fun(state,  dt, out_632396403080427959);
}
void pose_h_4(double *state, double *unused, double *out_4556889594660187584) {
  h_4(state, unused, out_4556889594660187584);
}
void pose_H_4(double *state, double *unused, double *out_8649240839782920672) {
  H_4(state, unused, out_8649240839782920672);
}
void pose_h_10(double *state, double *unused, double *out_5236116393342167716) {
  h_10(state, unused, out_5236116393342167716);
}
void pose_H_10(double *state, double *unused, double *out_8651976508797861293) {
  H_10(state, unused, out_8651976508797861293);
}
void pose_h_13(double *state, double *unused, double *out_7086272772221719879) {
  h_13(state, unused, out_7086272772221719879);
}
void pose_H_13(double *state, double *unused, double *out_5436967014450587871) {
  H_13(state, unused, out_5436967014450587871);
}
void pose_h_14(double *state, double *unused, double *out_4679548760161401267) {
  h_14(state, unused, out_4679548760161401267);
}
void pose_H_14(double *state, double *unused, double *out_4685999983443436143) {
  H_14(state, unused, out_4685999983443436143);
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
