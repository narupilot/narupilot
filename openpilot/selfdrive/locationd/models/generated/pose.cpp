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
void err_fun(double *nom_x, double *delta_x, double *out_7236967904243192221) {
   out_7236967904243192221[0] = delta_x[0] + nom_x[0];
   out_7236967904243192221[1] = delta_x[1] + nom_x[1];
   out_7236967904243192221[2] = delta_x[2] + nom_x[2];
   out_7236967904243192221[3] = delta_x[3] + nom_x[3];
   out_7236967904243192221[4] = delta_x[4] + nom_x[4];
   out_7236967904243192221[5] = delta_x[5] + nom_x[5];
   out_7236967904243192221[6] = delta_x[6] + nom_x[6];
   out_7236967904243192221[7] = delta_x[7] + nom_x[7];
   out_7236967904243192221[8] = delta_x[8] + nom_x[8];
   out_7236967904243192221[9] = delta_x[9] + nom_x[9];
   out_7236967904243192221[10] = delta_x[10] + nom_x[10];
   out_7236967904243192221[11] = delta_x[11] + nom_x[11];
   out_7236967904243192221[12] = delta_x[12] + nom_x[12];
   out_7236967904243192221[13] = delta_x[13] + nom_x[13];
   out_7236967904243192221[14] = delta_x[14] + nom_x[14];
   out_7236967904243192221[15] = delta_x[15] + nom_x[15];
   out_7236967904243192221[16] = delta_x[16] + nom_x[16];
   out_7236967904243192221[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_9222999015402735206) {
   out_9222999015402735206[0] = -nom_x[0] + true_x[0];
   out_9222999015402735206[1] = -nom_x[1] + true_x[1];
   out_9222999015402735206[2] = -nom_x[2] + true_x[2];
   out_9222999015402735206[3] = -nom_x[3] + true_x[3];
   out_9222999015402735206[4] = -nom_x[4] + true_x[4];
   out_9222999015402735206[5] = -nom_x[5] + true_x[5];
   out_9222999015402735206[6] = -nom_x[6] + true_x[6];
   out_9222999015402735206[7] = -nom_x[7] + true_x[7];
   out_9222999015402735206[8] = -nom_x[8] + true_x[8];
   out_9222999015402735206[9] = -nom_x[9] + true_x[9];
   out_9222999015402735206[10] = -nom_x[10] + true_x[10];
   out_9222999015402735206[11] = -nom_x[11] + true_x[11];
   out_9222999015402735206[12] = -nom_x[12] + true_x[12];
   out_9222999015402735206[13] = -nom_x[13] + true_x[13];
   out_9222999015402735206[14] = -nom_x[14] + true_x[14];
   out_9222999015402735206[15] = -nom_x[15] + true_x[15];
   out_9222999015402735206[16] = -nom_x[16] + true_x[16];
   out_9222999015402735206[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_7742197686374262343) {
   out_7742197686374262343[0] = 1.0;
   out_7742197686374262343[1] = 0.0;
   out_7742197686374262343[2] = 0.0;
   out_7742197686374262343[3] = 0.0;
   out_7742197686374262343[4] = 0.0;
   out_7742197686374262343[5] = 0.0;
   out_7742197686374262343[6] = 0.0;
   out_7742197686374262343[7] = 0.0;
   out_7742197686374262343[8] = 0.0;
   out_7742197686374262343[9] = 0.0;
   out_7742197686374262343[10] = 0.0;
   out_7742197686374262343[11] = 0.0;
   out_7742197686374262343[12] = 0.0;
   out_7742197686374262343[13] = 0.0;
   out_7742197686374262343[14] = 0.0;
   out_7742197686374262343[15] = 0.0;
   out_7742197686374262343[16] = 0.0;
   out_7742197686374262343[17] = 0.0;
   out_7742197686374262343[18] = 0.0;
   out_7742197686374262343[19] = 1.0;
   out_7742197686374262343[20] = 0.0;
   out_7742197686374262343[21] = 0.0;
   out_7742197686374262343[22] = 0.0;
   out_7742197686374262343[23] = 0.0;
   out_7742197686374262343[24] = 0.0;
   out_7742197686374262343[25] = 0.0;
   out_7742197686374262343[26] = 0.0;
   out_7742197686374262343[27] = 0.0;
   out_7742197686374262343[28] = 0.0;
   out_7742197686374262343[29] = 0.0;
   out_7742197686374262343[30] = 0.0;
   out_7742197686374262343[31] = 0.0;
   out_7742197686374262343[32] = 0.0;
   out_7742197686374262343[33] = 0.0;
   out_7742197686374262343[34] = 0.0;
   out_7742197686374262343[35] = 0.0;
   out_7742197686374262343[36] = 0.0;
   out_7742197686374262343[37] = 0.0;
   out_7742197686374262343[38] = 1.0;
   out_7742197686374262343[39] = 0.0;
   out_7742197686374262343[40] = 0.0;
   out_7742197686374262343[41] = 0.0;
   out_7742197686374262343[42] = 0.0;
   out_7742197686374262343[43] = 0.0;
   out_7742197686374262343[44] = 0.0;
   out_7742197686374262343[45] = 0.0;
   out_7742197686374262343[46] = 0.0;
   out_7742197686374262343[47] = 0.0;
   out_7742197686374262343[48] = 0.0;
   out_7742197686374262343[49] = 0.0;
   out_7742197686374262343[50] = 0.0;
   out_7742197686374262343[51] = 0.0;
   out_7742197686374262343[52] = 0.0;
   out_7742197686374262343[53] = 0.0;
   out_7742197686374262343[54] = 0.0;
   out_7742197686374262343[55] = 0.0;
   out_7742197686374262343[56] = 0.0;
   out_7742197686374262343[57] = 1.0;
   out_7742197686374262343[58] = 0.0;
   out_7742197686374262343[59] = 0.0;
   out_7742197686374262343[60] = 0.0;
   out_7742197686374262343[61] = 0.0;
   out_7742197686374262343[62] = 0.0;
   out_7742197686374262343[63] = 0.0;
   out_7742197686374262343[64] = 0.0;
   out_7742197686374262343[65] = 0.0;
   out_7742197686374262343[66] = 0.0;
   out_7742197686374262343[67] = 0.0;
   out_7742197686374262343[68] = 0.0;
   out_7742197686374262343[69] = 0.0;
   out_7742197686374262343[70] = 0.0;
   out_7742197686374262343[71] = 0.0;
   out_7742197686374262343[72] = 0.0;
   out_7742197686374262343[73] = 0.0;
   out_7742197686374262343[74] = 0.0;
   out_7742197686374262343[75] = 0.0;
   out_7742197686374262343[76] = 1.0;
   out_7742197686374262343[77] = 0.0;
   out_7742197686374262343[78] = 0.0;
   out_7742197686374262343[79] = 0.0;
   out_7742197686374262343[80] = 0.0;
   out_7742197686374262343[81] = 0.0;
   out_7742197686374262343[82] = 0.0;
   out_7742197686374262343[83] = 0.0;
   out_7742197686374262343[84] = 0.0;
   out_7742197686374262343[85] = 0.0;
   out_7742197686374262343[86] = 0.0;
   out_7742197686374262343[87] = 0.0;
   out_7742197686374262343[88] = 0.0;
   out_7742197686374262343[89] = 0.0;
   out_7742197686374262343[90] = 0.0;
   out_7742197686374262343[91] = 0.0;
   out_7742197686374262343[92] = 0.0;
   out_7742197686374262343[93] = 0.0;
   out_7742197686374262343[94] = 0.0;
   out_7742197686374262343[95] = 1.0;
   out_7742197686374262343[96] = 0.0;
   out_7742197686374262343[97] = 0.0;
   out_7742197686374262343[98] = 0.0;
   out_7742197686374262343[99] = 0.0;
   out_7742197686374262343[100] = 0.0;
   out_7742197686374262343[101] = 0.0;
   out_7742197686374262343[102] = 0.0;
   out_7742197686374262343[103] = 0.0;
   out_7742197686374262343[104] = 0.0;
   out_7742197686374262343[105] = 0.0;
   out_7742197686374262343[106] = 0.0;
   out_7742197686374262343[107] = 0.0;
   out_7742197686374262343[108] = 0.0;
   out_7742197686374262343[109] = 0.0;
   out_7742197686374262343[110] = 0.0;
   out_7742197686374262343[111] = 0.0;
   out_7742197686374262343[112] = 0.0;
   out_7742197686374262343[113] = 0.0;
   out_7742197686374262343[114] = 1.0;
   out_7742197686374262343[115] = 0.0;
   out_7742197686374262343[116] = 0.0;
   out_7742197686374262343[117] = 0.0;
   out_7742197686374262343[118] = 0.0;
   out_7742197686374262343[119] = 0.0;
   out_7742197686374262343[120] = 0.0;
   out_7742197686374262343[121] = 0.0;
   out_7742197686374262343[122] = 0.0;
   out_7742197686374262343[123] = 0.0;
   out_7742197686374262343[124] = 0.0;
   out_7742197686374262343[125] = 0.0;
   out_7742197686374262343[126] = 0.0;
   out_7742197686374262343[127] = 0.0;
   out_7742197686374262343[128] = 0.0;
   out_7742197686374262343[129] = 0.0;
   out_7742197686374262343[130] = 0.0;
   out_7742197686374262343[131] = 0.0;
   out_7742197686374262343[132] = 0.0;
   out_7742197686374262343[133] = 1.0;
   out_7742197686374262343[134] = 0.0;
   out_7742197686374262343[135] = 0.0;
   out_7742197686374262343[136] = 0.0;
   out_7742197686374262343[137] = 0.0;
   out_7742197686374262343[138] = 0.0;
   out_7742197686374262343[139] = 0.0;
   out_7742197686374262343[140] = 0.0;
   out_7742197686374262343[141] = 0.0;
   out_7742197686374262343[142] = 0.0;
   out_7742197686374262343[143] = 0.0;
   out_7742197686374262343[144] = 0.0;
   out_7742197686374262343[145] = 0.0;
   out_7742197686374262343[146] = 0.0;
   out_7742197686374262343[147] = 0.0;
   out_7742197686374262343[148] = 0.0;
   out_7742197686374262343[149] = 0.0;
   out_7742197686374262343[150] = 0.0;
   out_7742197686374262343[151] = 0.0;
   out_7742197686374262343[152] = 1.0;
   out_7742197686374262343[153] = 0.0;
   out_7742197686374262343[154] = 0.0;
   out_7742197686374262343[155] = 0.0;
   out_7742197686374262343[156] = 0.0;
   out_7742197686374262343[157] = 0.0;
   out_7742197686374262343[158] = 0.0;
   out_7742197686374262343[159] = 0.0;
   out_7742197686374262343[160] = 0.0;
   out_7742197686374262343[161] = 0.0;
   out_7742197686374262343[162] = 0.0;
   out_7742197686374262343[163] = 0.0;
   out_7742197686374262343[164] = 0.0;
   out_7742197686374262343[165] = 0.0;
   out_7742197686374262343[166] = 0.0;
   out_7742197686374262343[167] = 0.0;
   out_7742197686374262343[168] = 0.0;
   out_7742197686374262343[169] = 0.0;
   out_7742197686374262343[170] = 0.0;
   out_7742197686374262343[171] = 1.0;
   out_7742197686374262343[172] = 0.0;
   out_7742197686374262343[173] = 0.0;
   out_7742197686374262343[174] = 0.0;
   out_7742197686374262343[175] = 0.0;
   out_7742197686374262343[176] = 0.0;
   out_7742197686374262343[177] = 0.0;
   out_7742197686374262343[178] = 0.0;
   out_7742197686374262343[179] = 0.0;
   out_7742197686374262343[180] = 0.0;
   out_7742197686374262343[181] = 0.0;
   out_7742197686374262343[182] = 0.0;
   out_7742197686374262343[183] = 0.0;
   out_7742197686374262343[184] = 0.0;
   out_7742197686374262343[185] = 0.0;
   out_7742197686374262343[186] = 0.0;
   out_7742197686374262343[187] = 0.0;
   out_7742197686374262343[188] = 0.0;
   out_7742197686374262343[189] = 0.0;
   out_7742197686374262343[190] = 1.0;
   out_7742197686374262343[191] = 0.0;
   out_7742197686374262343[192] = 0.0;
   out_7742197686374262343[193] = 0.0;
   out_7742197686374262343[194] = 0.0;
   out_7742197686374262343[195] = 0.0;
   out_7742197686374262343[196] = 0.0;
   out_7742197686374262343[197] = 0.0;
   out_7742197686374262343[198] = 0.0;
   out_7742197686374262343[199] = 0.0;
   out_7742197686374262343[200] = 0.0;
   out_7742197686374262343[201] = 0.0;
   out_7742197686374262343[202] = 0.0;
   out_7742197686374262343[203] = 0.0;
   out_7742197686374262343[204] = 0.0;
   out_7742197686374262343[205] = 0.0;
   out_7742197686374262343[206] = 0.0;
   out_7742197686374262343[207] = 0.0;
   out_7742197686374262343[208] = 0.0;
   out_7742197686374262343[209] = 1.0;
   out_7742197686374262343[210] = 0.0;
   out_7742197686374262343[211] = 0.0;
   out_7742197686374262343[212] = 0.0;
   out_7742197686374262343[213] = 0.0;
   out_7742197686374262343[214] = 0.0;
   out_7742197686374262343[215] = 0.0;
   out_7742197686374262343[216] = 0.0;
   out_7742197686374262343[217] = 0.0;
   out_7742197686374262343[218] = 0.0;
   out_7742197686374262343[219] = 0.0;
   out_7742197686374262343[220] = 0.0;
   out_7742197686374262343[221] = 0.0;
   out_7742197686374262343[222] = 0.0;
   out_7742197686374262343[223] = 0.0;
   out_7742197686374262343[224] = 0.0;
   out_7742197686374262343[225] = 0.0;
   out_7742197686374262343[226] = 0.0;
   out_7742197686374262343[227] = 0.0;
   out_7742197686374262343[228] = 1.0;
   out_7742197686374262343[229] = 0.0;
   out_7742197686374262343[230] = 0.0;
   out_7742197686374262343[231] = 0.0;
   out_7742197686374262343[232] = 0.0;
   out_7742197686374262343[233] = 0.0;
   out_7742197686374262343[234] = 0.0;
   out_7742197686374262343[235] = 0.0;
   out_7742197686374262343[236] = 0.0;
   out_7742197686374262343[237] = 0.0;
   out_7742197686374262343[238] = 0.0;
   out_7742197686374262343[239] = 0.0;
   out_7742197686374262343[240] = 0.0;
   out_7742197686374262343[241] = 0.0;
   out_7742197686374262343[242] = 0.0;
   out_7742197686374262343[243] = 0.0;
   out_7742197686374262343[244] = 0.0;
   out_7742197686374262343[245] = 0.0;
   out_7742197686374262343[246] = 0.0;
   out_7742197686374262343[247] = 1.0;
   out_7742197686374262343[248] = 0.0;
   out_7742197686374262343[249] = 0.0;
   out_7742197686374262343[250] = 0.0;
   out_7742197686374262343[251] = 0.0;
   out_7742197686374262343[252] = 0.0;
   out_7742197686374262343[253] = 0.0;
   out_7742197686374262343[254] = 0.0;
   out_7742197686374262343[255] = 0.0;
   out_7742197686374262343[256] = 0.0;
   out_7742197686374262343[257] = 0.0;
   out_7742197686374262343[258] = 0.0;
   out_7742197686374262343[259] = 0.0;
   out_7742197686374262343[260] = 0.0;
   out_7742197686374262343[261] = 0.0;
   out_7742197686374262343[262] = 0.0;
   out_7742197686374262343[263] = 0.0;
   out_7742197686374262343[264] = 0.0;
   out_7742197686374262343[265] = 0.0;
   out_7742197686374262343[266] = 1.0;
   out_7742197686374262343[267] = 0.0;
   out_7742197686374262343[268] = 0.0;
   out_7742197686374262343[269] = 0.0;
   out_7742197686374262343[270] = 0.0;
   out_7742197686374262343[271] = 0.0;
   out_7742197686374262343[272] = 0.0;
   out_7742197686374262343[273] = 0.0;
   out_7742197686374262343[274] = 0.0;
   out_7742197686374262343[275] = 0.0;
   out_7742197686374262343[276] = 0.0;
   out_7742197686374262343[277] = 0.0;
   out_7742197686374262343[278] = 0.0;
   out_7742197686374262343[279] = 0.0;
   out_7742197686374262343[280] = 0.0;
   out_7742197686374262343[281] = 0.0;
   out_7742197686374262343[282] = 0.0;
   out_7742197686374262343[283] = 0.0;
   out_7742197686374262343[284] = 0.0;
   out_7742197686374262343[285] = 1.0;
   out_7742197686374262343[286] = 0.0;
   out_7742197686374262343[287] = 0.0;
   out_7742197686374262343[288] = 0.0;
   out_7742197686374262343[289] = 0.0;
   out_7742197686374262343[290] = 0.0;
   out_7742197686374262343[291] = 0.0;
   out_7742197686374262343[292] = 0.0;
   out_7742197686374262343[293] = 0.0;
   out_7742197686374262343[294] = 0.0;
   out_7742197686374262343[295] = 0.0;
   out_7742197686374262343[296] = 0.0;
   out_7742197686374262343[297] = 0.0;
   out_7742197686374262343[298] = 0.0;
   out_7742197686374262343[299] = 0.0;
   out_7742197686374262343[300] = 0.0;
   out_7742197686374262343[301] = 0.0;
   out_7742197686374262343[302] = 0.0;
   out_7742197686374262343[303] = 0.0;
   out_7742197686374262343[304] = 1.0;
   out_7742197686374262343[305] = 0.0;
   out_7742197686374262343[306] = 0.0;
   out_7742197686374262343[307] = 0.0;
   out_7742197686374262343[308] = 0.0;
   out_7742197686374262343[309] = 0.0;
   out_7742197686374262343[310] = 0.0;
   out_7742197686374262343[311] = 0.0;
   out_7742197686374262343[312] = 0.0;
   out_7742197686374262343[313] = 0.0;
   out_7742197686374262343[314] = 0.0;
   out_7742197686374262343[315] = 0.0;
   out_7742197686374262343[316] = 0.0;
   out_7742197686374262343[317] = 0.0;
   out_7742197686374262343[318] = 0.0;
   out_7742197686374262343[319] = 0.0;
   out_7742197686374262343[320] = 0.0;
   out_7742197686374262343[321] = 0.0;
   out_7742197686374262343[322] = 0.0;
   out_7742197686374262343[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_2614093972001040279) {
   out_2614093972001040279[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_2614093972001040279[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_2614093972001040279[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_2614093972001040279[3] = dt*state[12] + state[3];
   out_2614093972001040279[4] = dt*state[13] + state[4];
   out_2614093972001040279[5] = dt*state[14] + state[5];
   out_2614093972001040279[6] = state[6];
   out_2614093972001040279[7] = state[7];
   out_2614093972001040279[8] = state[8];
   out_2614093972001040279[9] = state[9];
   out_2614093972001040279[10] = state[10];
   out_2614093972001040279[11] = state[11];
   out_2614093972001040279[12] = state[12];
   out_2614093972001040279[13] = state[13];
   out_2614093972001040279[14] = state[14];
   out_2614093972001040279[15] = state[15];
   out_2614093972001040279[16] = state[16];
   out_2614093972001040279[17] = state[17];
}
void F_fun(double *state, double dt, double *out_3214632900700400864) {
   out_3214632900700400864[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_3214632900700400864[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_3214632900700400864[2] = 0;
   out_3214632900700400864[3] = 0;
   out_3214632900700400864[4] = 0;
   out_3214632900700400864[5] = 0;
   out_3214632900700400864[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_3214632900700400864[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_3214632900700400864[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_3214632900700400864[9] = 0;
   out_3214632900700400864[10] = 0;
   out_3214632900700400864[11] = 0;
   out_3214632900700400864[12] = 0;
   out_3214632900700400864[13] = 0;
   out_3214632900700400864[14] = 0;
   out_3214632900700400864[15] = 0;
   out_3214632900700400864[16] = 0;
   out_3214632900700400864[17] = 0;
   out_3214632900700400864[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_3214632900700400864[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_3214632900700400864[20] = 0;
   out_3214632900700400864[21] = 0;
   out_3214632900700400864[22] = 0;
   out_3214632900700400864[23] = 0;
   out_3214632900700400864[24] = 0;
   out_3214632900700400864[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_3214632900700400864[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_3214632900700400864[27] = 0;
   out_3214632900700400864[28] = 0;
   out_3214632900700400864[29] = 0;
   out_3214632900700400864[30] = 0;
   out_3214632900700400864[31] = 0;
   out_3214632900700400864[32] = 0;
   out_3214632900700400864[33] = 0;
   out_3214632900700400864[34] = 0;
   out_3214632900700400864[35] = 0;
   out_3214632900700400864[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_3214632900700400864[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_3214632900700400864[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_3214632900700400864[39] = 0;
   out_3214632900700400864[40] = 0;
   out_3214632900700400864[41] = 0;
   out_3214632900700400864[42] = 0;
   out_3214632900700400864[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_3214632900700400864[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_3214632900700400864[45] = 0;
   out_3214632900700400864[46] = 0;
   out_3214632900700400864[47] = 0;
   out_3214632900700400864[48] = 0;
   out_3214632900700400864[49] = 0;
   out_3214632900700400864[50] = 0;
   out_3214632900700400864[51] = 0;
   out_3214632900700400864[52] = 0;
   out_3214632900700400864[53] = 0;
   out_3214632900700400864[54] = 0;
   out_3214632900700400864[55] = 0;
   out_3214632900700400864[56] = 0;
   out_3214632900700400864[57] = 1;
   out_3214632900700400864[58] = 0;
   out_3214632900700400864[59] = 0;
   out_3214632900700400864[60] = 0;
   out_3214632900700400864[61] = 0;
   out_3214632900700400864[62] = 0;
   out_3214632900700400864[63] = 0;
   out_3214632900700400864[64] = 0;
   out_3214632900700400864[65] = 0;
   out_3214632900700400864[66] = dt;
   out_3214632900700400864[67] = 0;
   out_3214632900700400864[68] = 0;
   out_3214632900700400864[69] = 0;
   out_3214632900700400864[70] = 0;
   out_3214632900700400864[71] = 0;
   out_3214632900700400864[72] = 0;
   out_3214632900700400864[73] = 0;
   out_3214632900700400864[74] = 0;
   out_3214632900700400864[75] = 0;
   out_3214632900700400864[76] = 1;
   out_3214632900700400864[77] = 0;
   out_3214632900700400864[78] = 0;
   out_3214632900700400864[79] = 0;
   out_3214632900700400864[80] = 0;
   out_3214632900700400864[81] = 0;
   out_3214632900700400864[82] = 0;
   out_3214632900700400864[83] = 0;
   out_3214632900700400864[84] = 0;
   out_3214632900700400864[85] = dt;
   out_3214632900700400864[86] = 0;
   out_3214632900700400864[87] = 0;
   out_3214632900700400864[88] = 0;
   out_3214632900700400864[89] = 0;
   out_3214632900700400864[90] = 0;
   out_3214632900700400864[91] = 0;
   out_3214632900700400864[92] = 0;
   out_3214632900700400864[93] = 0;
   out_3214632900700400864[94] = 0;
   out_3214632900700400864[95] = 1;
   out_3214632900700400864[96] = 0;
   out_3214632900700400864[97] = 0;
   out_3214632900700400864[98] = 0;
   out_3214632900700400864[99] = 0;
   out_3214632900700400864[100] = 0;
   out_3214632900700400864[101] = 0;
   out_3214632900700400864[102] = 0;
   out_3214632900700400864[103] = 0;
   out_3214632900700400864[104] = dt;
   out_3214632900700400864[105] = 0;
   out_3214632900700400864[106] = 0;
   out_3214632900700400864[107] = 0;
   out_3214632900700400864[108] = 0;
   out_3214632900700400864[109] = 0;
   out_3214632900700400864[110] = 0;
   out_3214632900700400864[111] = 0;
   out_3214632900700400864[112] = 0;
   out_3214632900700400864[113] = 0;
   out_3214632900700400864[114] = 1;
   out_3214632900700400864[115] = 0;
   out_3214632900700400864[116] = 0;
   out_3214632900700400864[117] = 0;
   out_3214632900700400864[118] = 0;
   out_3214632900700400864[119] = 0;
   out_3214632900700400864[120] = 0;
   out_3214632900700400864[121] = 0;
   out_3214632900700400864[122] = 0;
   out_3214632900700400864[123] = 0;
   out_3214632900700400864[124] = 0;
   out_3214632900700400864[125] = 0;
   out_3214632900700400864[126] = 0;
   out_3214632900700400864[127] = 0;
   out_3214632900700400864[128] = 0;
   out_3214632900700400864[129] = 0;
   out_3214632900700400864[130] = 0;
   out_3214632900700400864[131] = 0;
   out_3214632900700400864[132] = 0;
   out_3214632900700400864[133] = 1;
   out_3214632900700400864[134] = 0;
   out_3214632900700400864[135] = 0;
   out_3214632900700400864[136] = 0;
   out_3214632900700400864[137] = 0;
   out_3214632900700400864[138] = 0;
   out_3214632900700400864[139] = 0;
   out_3214632900700400864[140] = 0;
   out_3214632900700400864[141] = 0;
   out_3214632900700400864[142] = 0;
   out_3214632900700400864[143] = 0;
   out_3214632900700400864[144] = 0;
   out_3214632900700400864[145] = 0;
   out_3214632900700400864[146] = 0;
   out_3214632900700400864[147] = 0;
   out_3214632900700400864[148] = 0;
   out_3214632900700400864[149] = 0;
   out_3214632900700400864[150] = 0;
   out_3214632900700400864[151] = 0;
   out_3214632900700400864[152] = 1;
   out_3214632900700400864[153] = 0;
   out_3214632900700400864[154] = 0;
   out_3214632900700400864[155] = 0;
   out_3214632900700400864[156] = 0;
   out_3214632900700400864[157] = 0;
   out_3214632900700400864[158] = 0;
   out_3214632900700400864[159] = 0;
   out_3214632900700400864[160] = 0;
   out_3214632900700400864[161] = 0;
   out_3214632900700400864[162] = 0;
   out_3214632900700400864[163] = 0;
   out_3214632900700400864[164] = 0;
   out_3214632900700400864[165] = 0;
   out_3214632900700400864[166] = 0;
   out_3214632900700400864[167] = 0;
   out_3214632900700400864[168] = 0;
   out_3214632900700400864[169] = 0;
   out_3214632900700400864[170] = 0;
   out_3214632900700400864[171] = 1;
   out_3214632900700400864[172] = 0;
   out_3214632900700400864[173] = 0;
   out_3214632900700400864[174] = 0;
   out_3214632900700400864[175] = 0;
   out_3214632900700400864[176] = 0;
   out_3214632900700400864[177] = 0;
   out_3214632900700400864[178] = 0;
   out_3214632900700400864[179] = 0;
   out_3214632900700400864[180] = 0;
   out_3214632900700400864[181] = 0;
   out_3214632900700400864[182] = 0;
   out_3214632900700400864[183] = 0;
   out_3214632900700400864[184] = 0;
   out_3214632900700400864[185] = 0;
   out_3214632900700400864[186] = 0;
   out_3214632900700400864[187] = 0;
   out_3214632900700400864[188] = 0;
   out_3214632900700400864[189] = 0;
   out_3214632900700400864[190] = 1;
   out_3214632900700400864[191] = 0;
   out_3214632900700400864[192] = 0;
   out_3214632900700400864[193] = 0;
   out_3214632900700400864[194] = 0;
   out_3214632900700400864[195] = 0;
   out_3214632900700400864[196] = 0;
   out_3214632900700400864[197] = 0;
   out_3214632900700400864[198] = 0;
   out_3214632900700400864[199] = 0;
   out_3214632900700400864[200] = 0;
   out_3214632900700400864[201] = 0;
   out_3214632900700400864[202] = 0;
   out_3214632900700400864[203] = 0;
   out_3214632900700400864[204] = 0;
   out_3214632900700400864[205] = 0;
   out_3214632900700400864[206] = 0;
   out_3214632900700400864[207] = 0;
   out_3214632900700400864[208] = 0;
   out_3214632900700400864[209] = 1;
   out_3214632900700400864[210] = 0;
   out_3214632900700400864[211] = 0;
   out_3214632900700400864[212] = 0;
   out_3214632900700400864[213] = 0;
   out_3214632900700400864[214] = 0;
   out_3214632900700400864[215] = 0;
   out_3214632900700400864[216] = 0;
   out_3214632900700400864[217] = 0;
   out_3214632900700400864[218] = 0;
   out_3214632900700400864[219] = 0;
   out_3214632900700400864[220] = 0;
   out_3214632900700400864[221] = 0;
   out_3214632900700400864[222] = 0;
   out_3214632900700400864[223] = 0;
   out_3214632900700400864[224] = 0;
   out_3214632900700400864[225] = 0;
   out_3214632900700400864[226] = 0;
   out_3214632900700400864[227] = 0;
   out_3214632900700400864[228] = 1;
   out_3214632900700400864[229] = 0;
   out_3214632900700400864[230] = 0;
   out_3214632900700400864[231] = 0;
   out_3214632900700400864[232] = 0;
   out_3214632900700400864[233] = 0;
   out_3214632900700400864[234] = 0;
   out_3214632900700400864[235] = 0;
   out_3214632900700400864[236] = 0;
   out_3214632900700400864[237] = 0;
   out_3214632900700400864[238] = 0;
   out_3214632900700400864[239] = 0;
   out_3214632900700400864[240] = 0;
   out_3214632900700400864[241] = 0;
   out_3214632900700400864[242] = 0;
   out_3214632900700400864[243] = 0;
   out_3214632900700400864[244] = 0;
   out_3214632900700400864[245] = 0;
   out_3214632900700400864[246] = 0;
   out_3214632900700400864[247] = 1;
   out_3214632900700400864[248] = 0;
   out_3214632900700400864[249] = 0;
   out_3214632900700400864[250] = 0;
   out_3214632900700400864[251] = 0;
   out_3214632900700400864[252] = 0;
   out_3214632900700400864[253] = 0;
   out_3214632900700400864[254] = 0;
   out_3214632900700400864[255] = 0;
   out_3214632900700400864[256] = 0;
   out_3214632900700400864[257] = 0;
   out_3214632900700400864[258] = 0;
   out_3214632900700400864[259] = 0;
   out_3214632900700400864[260] = 0;
   out_3214632900700400864[261] = 0;
   out_3214632900700400864[262] = 0;
   out_3214632900700400864[263] = 0;
   out_3214632900700400864[264] = 0;
   out_3214632900700400864[265] = 0;
   out_3214632900700400864[266] = 1;
   out_3214632900700400864[267] = 0;
   out_3214632900700400864[268] = 0;
   out_3214632900700400864[269] = 0;
   out_3214632900700400864[270] = 0;
   out_3214632900700400864[271] = 0;
   out_3214632900700400864[272] = 0;
   out_3214632900700400864[273] = 0;
   out_3214632900700400864[274] = 0;
   out_3214632900700400864[275] = 0;
   out_3214632900700400864[276] = 0;
   out_3214632900700400864[277] = 0;
   out_3214632900700400864[278] = 0;
   out_3214632900700400864[279] = 0;
   out_3214632900700400864[280] = 0;
   out_3214632900700400864[281] = 0;
   out_3214632900700400864[282] = 0;
   out_3214632900700400864[283] = 0;
   out_3214632900700400864[284] = 0;
   out_3214632900700400864[285] = 1;
   out_3214632900700400864[286] = 0;
   out_3214632900700400864[287] = 0;
   out_3214632900700400864[288] = 0;
   out_3214632900700400864[289] = 0;
   out_3214632900700400864[290] = 0;
   out_3214632900700400864[291] = 0;
   out_3214632900700400864[292] = 0;
   out_3214632900700400864[293] = 0;
   out_3214632900700400864[294] = 0;
   out_3214632900700400864[295] = 0;
   out_3214632900700400864[296] = 0;
   out_3214632900700400864[297] = 0;
   out_3214632900700400864[298] = 0;
   out_3214632900700400864[299] = 0;
   out_3214632900700400864[300] = 0;
   out_3214632900700400864[301] = 0;
   out_3214632900700400864[302] = 0;
   out_3214632900700400864[303] = 0;
   out_3214632900700400864[304] = 1;
   out_3214632900700400864[305] = 0;
   out_3214632900700400864[306] = 0;
   out_3214632900700400864[307] = 0;
   out_3214632900700400864[308] = 0;
   out_3214632900700400864[309] = 0;
   out_3214632900700400864[310] = 0;
   out_3214632900700400864[311] = 0;
   out_3214632900700400864[312] = 0;
   out_3214632900700400864[313] = 0;
   out_3214632900700400864[314] = 0;
   out_3214632900700400864[315] = 0;
   out_3214632900700400864[316] = 0;
   out_3214632900700400864[317] = 0;
   out_3214632900700400864[318] = 0;
   out_3214632900700400864[319] = 0;
   out_3214632900700400864[320] = 0;
   out_3214632900700400864[321] = 0;
   out_3214632900700400864[322] = 0;
   out_3214632900700400864[323] = 1;
}
void h_4(double *state, double *unused, double *out_685101237073851099) {
   out_685101237073851099[0] = state[6] + state[9];
   out_685101237073851099[1] = state[7] + state[10];
   out_685101237073851099[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_2589679301335181608) {
   out_2589679301335181608[0] = 0;
   out_2589679301335181608[1] = 0;
   out_2589679301335181608[2] = 0;
   out_2589679301335181608[3] = 0;
   out_2589679301335181608[4] = 0;
   out_2589679301335181608[5] = 0;
   out_2589679301335181608[6] = 1;
   out_2589679301335181608[7] = 0;
   out_2589679301335181608[8] = 0;
   out_2589679301335181608[9] = 1;
   out_2589679301335181608[10] = 0;
   out_2589679301335181608[11] = 0;
   out_2589679301335181608[12] = 0;
   out_2589679301335181608[13] = 0;
   out_2589679301335181608[14] = 0;
   out_2589679301335181608[15] = 0;
   out_2589679301335181608[16] = 0;
   out_2589679301335181608[17] = 0;
   out_2589679301335181608[18] = 0;
   out_2589679301335181608[19] = 0;
   out_2589679301335181608[20] = 0;
   out_2589679301335181608[21] = 0;
   out_2589679301335181608[22] = 0;
   out_2589679301335181608[23] = 0;
   out_2589679301335181608[24] = 0;
   out_2589679301335181608[25] = 1;
   out_2589679301335181608[26] = 0;
   out_2589679301335181608[27] = 0;
   out_2589679301335181608[28] = 1;
   out_2589679301335181608[29] = 0;
   out_2589679301335181608[30] = 0;
   out_2589679301335181608[31] = 0;
   out_2589679301335181608[32] = 0;
   out_2589679301335181608[33] = 0;
   out_2589679301335181608[34] = 0;
   out_2589679301335181608[35] = 0;
   out_2589679301335181608[36] = 0;
   out_2589679301335181608[37] = 0;
   out_2589679301335181608[38] = 0;
   out_2589679301335181608[39] = 0;
   out_2589679301335181608[40] = 0;
   out_2589679301335181608[41] = 0;
   out_2589679301335181608[42] = 0;
   out_2589679301335181608[43] = 0;
   out_2589679301335181608[44] = 1;
   out_2589679301335181608[45] = 0;
   out_2589679301335181608[46] = 0;
   out_2589679301335181608[47] = 1;
   out_2589679301335181608[48] = 0;
   out_2589679301335181608[49] = 0;
   out_2589679301335181608[50] = 0;
   out_2589679301335181608[51] = 0;
   out_2589679301335181608[52] = 0;
   out_2589679301335181608[53] = 0;
}
void h_10(double *state, double *unused, double *out_935185416193354525) {
   out_935185416193354525[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_935185416193354525[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_935185416193354525[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_2672792037235231643) {
   out_2672792037235231643[0] = 0;
   out_2672792037235231643[1] = 9.8100000000000005*cos(state[1]);
   out_2672792037235231643[2] = 0;
   out_2672792037235231643[3] = 0;
   out_2672792037235231643[4] = -state[8];
   out_2672792037235231643[5] = state[7];
   out_2672792037235231643[6] = 0;
   out_2672792037235231643[7] = state[5];
   out_2672792037235231643[8] = -state[4];
   out_2672792037235231643[9] = 0;
   out_2672792037235231643[10] = 0;
   out_2672792037235231643[11] = 0;
   out_2672792037235231643[12] = 1;
   out_2672792037235231643[13] = 0;
   out_2672792037235231643[14] = 0;
   out_2672792037235231643[15] = 1;
   out_2672792037235231643[16] = 0;
   out_2672792037235231643[17] = 0;
   out_2672792037235231643[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_2672792037235231643[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_2672792037235231643[20] = 0;
   out_2672792037235231643[21] = state[8];
   out_2672792037235231643[22] = 0;
   out_2672792037235231643[23] = -state[6];
   out_2672792037235231643[24] = -state[5];
   out_2672792037235231643[25] = 0;
   out_2672792037235231643[26] = state[3];
   out_2672792037235231643[27] = 0;
   out_2672792037235231643[28] = 0;
   out_2672792037235231643[29] = 0;
   out_2672792037235231643[30] = 0;
   out_2672792037235231643[31] = 1;
   out_2672792037235231643[32] = 0;
   out_2672792037235231643[33] = 0;
   out_2672792037235231643[34] = 1;
   out_2672792037235231643[35] = 0;
   out_2672792037235231643[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_2672792037235231643[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_2672792037235231643[38] = 0;
   out_2672792037235231643[39] = -state[7];
   out_2672792037235231643[40] = state[6];
   out_2672792037235231643[41] = 0;
   out_2672792037235231643[42] = state[4];
   out_2672792037235231643[43] = -state[3];
   out_2672792037235231643[44] = 0;
   out_2672792037235231643[45] = 0;
   out_2672792037235231643[46] = 0;
   out_2672792037235231643[47] = 0;
   out_2672792037235231643[48] = 0;
   out_2672792037235231643[49] = 0;
   out_2672792037235231643[50] = 1;
   out_2672792037235231643[51] = 0;
   out_2672792037235231643[52] = 0;
   out_2672792037235231643[53] = 1;
}
void h_13(double *state, double *unused, double *out_3706234674744712966) {
   out_3706234674744712966[0] = state[3];
   out_3706234674744712966[1] = state[4];
   out_3706234674744712966[2] = state[5];
}
void H_13(double *state, double *unused, double *out_622594523997151193) {
   out_622594523997151193[0] = 0;
   out_622594523997151193[1] = 0;
   out_622594523997151193[2] = 0;
   out_622594523997151193[3] = 1;
   out_622594523997151193[4] = 0;
   out_622594523997151193[5] = 0;
   out_622594523997151193[6] = 0;
   out_622594523997151193[7] = 0;
   out_622594523997151193[8] = 0;
   out_622594523997151193[9] = 0;
   out_622594523997151193[10] = 0;
   out_622594523997151193[11] = 0;
   out_622594523997151193[12] = 0;
   out_622594523997151193[13] = 0;
   out_622594523997151193[14] = 0;
   out_622594523997151193[15] = 0;
   out_622594523997151193[16] = 0;
   out_622594523997151193[17] = 0;
   out_622594523997151193[18] = 0;
   out_622594523997151193[19] = 0;
   out_622594523997151193[20] = 0;
   out_622594523997151193[21] = 0;
   out_622594523997151193[22] = 1;
   out_622594523997151193[23] = 0;
   out_622594523997151193[24] = 0;
   out_622594523997151193[25] = 0;
   out_622594523997151193[26] = 0;
   out_622594523997151193[27] = 0;
   out_622594523997151193[28] = 0;
   out_622594523997151193[29] = 0;
   out_622594523997151193[30] = 0;
   out_622594523997151193[31] = 0;
   out_622594523997151193[32] = 0;
   out_622594523997151193[33] = 0;
   out_622594523997151193[34] = 0;
   out_622594523997151193[35] = 0;
   out_622594523997151193[36] = 0;
   out_622594523997151193[37] = 0;
   out_622594523997151193[38] = 0;
   out_622594523997151193[39] = 0;
   out_622594523997151193[40] = 0;
   out_622594523997151193[41] = 1;
   out_622594523997151193[42] = 0;
   out_622594523997151193[43] = 0;
   out_622594523997151193[44] = 0;
   out_622594523997151193[45] = 0;
   out_622594523997151193[46] = 0;
   out_622594523997151193[47] = 0;
   out_622594523997151193[48] = 0;
   out_622594523997151193[49] = 0;
   out_622594523997151193[50] = 0;
   out_622594523997151193[51] = 0;
   out_622594523997151193[52] = 0;
   out_622594523997151193[53] = 0;
}
void h_14(double *state, double *unused, double *out_4466074311757982578) {
   out_4466074311757982578[0] = state[6];
   out_4466074311757982578[1] = state[7];
   out_4466074311757982578[2] = state[8];
}
void H_14(double *state, double *unused, double *out_1373561555004302921) {
   out_1373561555004302921[0] = 0;
   out_1373561555004302921[1] = 0;
   out_1373561555004302921[2] = 0;
   out_1373561555004302921[3] = 0;
   out_1373561555004302921[4] = 0;
   out_1373561555004302921[5] = 0;
   out_1373561555004302921[6] = 1;
   out_1373561555004302921[7] = 0;
   out_1373561555004302921[8] = 0;
   out_1373561555004302921[9] = 0;
   out_1373561555004302921[10] = 0;
   out_1373561555004302921[11] = 0;
   out_1373561555004302921[12] = 0;
   out_1373561555004302921[13] = 0;
   out_1373561555004302921[14] = 0;
   out_1373561555004302921[15] = 0;
   out_1373561555004302921[16] = 0;
   out_1373561555004302921[17] = 0;
   out_1373561555004302921[18] = 0;
   out_1373561555004302921[19] = 0;
   out_1373561555004302921[20] = 0;
   out_1373561555004302921[21] = 0;
   out_1373561555004302921[22] = 0;
   out_1373561555004302921[23] = 0;
   out_1373561555004302921[24] = 0;
   out_1373561555004302921[25] = 1;
   out_1373561555004302921[26] = 0;
   out_1373561555004302921[27] = 0;
   out_1373561555004302921[28] = 0;
   out_1373561555004302921[29] = 0;
   out_1373561555004302921[30] = 0;
   out_1373561555004302921[31] = 0;
   out_1373561555004302921[32] = 0;
   out_1373561555004302921[33] = 0;
   out_1373561555004302921[34] = 0;
   out_1373561555004302921[35] = 0;
   out_1373561555004302921[36] = 0;
   out_1373561555004302921[37] = 0;
   out_1373561555004302921[38] = 0;
   out_1373561555004302921[39] = 0;
   out_1373561555004302921[40] = 0;
   out_1373561555004302921[41] = 0;
   out_1373561555004302921[42] = 0;
   out_1373561555004302921[43] = 0;
   out_1373561555004302921[44] = 1;
   out_1373561555004302921[45] = 0;
   out_1373561555004302921[46] = 0;
   out_1373561555004302921[47] = 0;
   out_1373561555004302921[48] = 0;
   out_1373561555004302921[49] = 0;
   out_1373561555004302921[50] = 0;
   out_1373561555004302921[51] = 0;
   out_1373561555004302921[52] = 0;
   out_1373561555004302921[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_7236967904243192221) {
  err_fun(nom_x, delta_x, out_7236967904243192221);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_9222999015402735206) {
  inv_err_fun(nom_x, true_x, out_9222999015402735206);
}
void pose_H_mod_fun(double *state, double *out_7742197686374262343) {
  H_mod_fun(state, out_7742197686374262343);
}
void pose_f_fun(double *state, double dt, double *out_2614093972001040279) {
  f_fun(state,  dt, out_2614093972001040279);
}
void pose_F_fun(double *state, double dt, double *out_3214632900700400864) {
  F_fun(state,  dt, out_3214632900700400864);
}
void pose_h_4(double *state, double *unused, double *out_685101237073851099) {
  h_4(state, unused, out_685101237073851099);
}
void pose_H_4(double *state, double *unused, double *out_2589679301335181608) {
  H_4(state, unused, out_2589679301335181608);
}
void pose_h_10(double *state, double *unused, double *out_935185416193354525) {
  h_10(state, unused, out_935185416193354525);
}
void pose_H_10(double *state, double *unused, double *out_2672792037235231643) {
  H_10(state, unused, out_2672792037235231643);
}
void pose_h_13(double *state, double *unused, double *out_3706234674744712966) {
  h_13(state, unused, out_3706234674744712966);
}
void pose_H_13(double *state, double *unused, double *out_622594523997151193) {
  H_13(state, unused, out_622594523997151193);
}
void pose_h_14(double *state, double *unused, double *out_4466074311757982578) {
  h_14(state, unused, out_4466074311757982578);
}
void pose_H_14(double *state, double *unused, double *out_1373561555004302921) {
  H_14(state, unused, out_1373561555004302921);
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
