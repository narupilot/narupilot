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
void err_fun(double *nom_x, double *delta_x, double *out_2501099261638894042) {
   out_2501099261638894042[0] = delta_x[0] + nom_x[0];
   out_2501099261638894042[1] = delta_x[1] + nom_x[1];
   out_2501099261638894042[2] = delta_x[2] + nom_x[2];
   out_2501099261638894042[3] = delta_x[3] + nom_x[3];
   out_2501099261638894042[4] = delta_x[4] + nom_x[4];
   out_2501099261638894042[5] = delta_x[5] + nom_x[5];
   out_2501099261638894042[6] = delta_x[6] + nom_x[6];
   out_2501099261638894042[7] = delta_x[7] + nom_x[7];
   out_2501099261638894042[8] = delta_x[8] + nom_x[8];
   out_2501099261638894042[9] = delta_x[9] + nom_x[9];
   out_2501099261638894042[10] = delta_x[10] + nom_x[10];
   out_2501099261638894042[11] = delta_x[11] + nom_x[11];
   out_2501099261638894042[12] = delta_x[12] + nom_x[12];
   out_2501099261638894042[13] = delta_x[13] + nom_x[13];
   out_2501099261638894042[14] = delta_x[14] + nom_x[14];
   out_2501099261638894042[15] = delta_x[15] + nom_x[15];
   out_2501099261638894042[16] = delta_x[16] + nom_x[16];
   out_2501099261638894042[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_3713610157029937745) {
   out_3713610157029937745[0] = -nom_x[0] + true_x[0];
   out_3713610157029937745[1] = -nom_x[1] + true_x[1];
   out_3713610157029937745[2] = -nom_x[2] + true_x[2];
   out_3713610157029937745[3] = -nom_x[3] + true_x[3];
   out_3713610157029937745[4] = -nom_x[4] + true_x[4];
   out_3713610157029937745[5] = -nom_x[5] + true_x[5];
   out_3713610157029937745[6] = -nom_x[6] + true_x[6];
   out_3713610157029937745[7] = -nom_x[7] + true_x[7];
   out_3713610157029937745[8] = -nom_x[8] + true_x[8];
   out_3713610157029937745[9] = -nom_x[9] + true_x[9];
   out_3713610157029937745[10] = -nom_x[10] + true_x[10];
   out_3713610157029937745[11] = -nom_x[11] + true_x[11];
   out_3713610157029937745[12] = -nom_x[12] + true_x[12];
   out_3713610157029937745[13] = -nom_x[13] + true_x[13];
   out_3713610157029937745[14] = -nom_x[14] + true_x[14];
   out_3713610157029937745[15] = -nom_x[15] + true_x[15];
   out_3713610157029937745[16] = -nom_x[16] + true_x[16];
   out_3713610157029937745[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_4652431624155897906) {
   out_4652431624155897906[0] = 1.0;
   out_4652431624155897906[1] = 0.0;
   out_4652431624155897906[2] = 0.0;
   out_4652431624155897906[3] = 0.0;
   out_4652431624155897906[4] = 0.0;
   out_4652431624155897906[5] = 0.0;
   out_4652431624155897906[6] = 0.0;
   out_4652431624155897906[7] = 0.0;
   out_4652431624155897906[8] = 0.0;
   out_4652431624155897906[9] = 0.0;
   out_4652431624155897906[10] = 0.0;
   out_4652431624155897906[11] = 0.0;
   out_4652431624155897906[12] = 0.0;
   out_4652431624155897906[13] = 0.0;
   out_4652431624155897906[14] = 0.0;
   out_4652431624155897906[15] = 0.0;
   out_4652431624155897906[16] = 0.0;
   out_4652431624155897906[17] = 0.0;
   out_4652431624155897906[18] = 0.0;
   out_4652431624155897906[19] = 1.0;
   out_4652431624155897906[20] = 0.0;
   out_4652431624155897906[21] = 0.0;
   out_4652431624155897906[22] = 0.0;
   out_4652431624155897906[23] = 0.0;
   out_4652431624155897906[24] = 0.0;
   out_4652431624155897906[25] = 0.0;
   out_4652431624155897906[26] = 0.0;
   out_4652431624155897906[27] = 0.0;
   out_4652431624155897906[28] = 0.0;
   out_4652431624155897906[29] = 0.0;
   out_4652431624155897906[30] = 0.0;
   out_4652431624155897906[31] = 0.0;
   out_4652431624155897906[32] = 0.0;
   out_4652431624155897906[33] = 0.0;
   out_4652431624155897906[34] = 0.0;
   out_4652431624155897906[35] = 0.0;
   out_4652431624155897906[36] = 0.0;
   out_4652431624155897906[37] = 0.0;
   out_4652431624155897906[38] = 1.0;
   out_4652431624155897906[39] = 0.0;
   out_4652431624155897906[40] = 0.0;
   out_4652431624155897906[41] = 0.0;
   out_4652431624155897906[42] = 0.0;
   out_4652431624155897906[43] = 0.0;
   out_4652431624155897906[44] = 0.0;
   out_4652431624155897906[45] = 0.0;
   out_4652431624155897906[46] = 0.0;
   out_4652431624155897906[47] = 0.0;
   out_4652431624155897906[48] = 0.0;
   out_4652431624155897906[49] = 0.0;
   out_4652431624155897906[50] = 0.0;
   out_4652431624155897906[51] = 0.0;
   out_4652431624155897906[52] = 0.0;
   out_4652431624155897906[53] = 0.0;
   out_4652431624155897906[54] = 0.0;
   out_4652431624155897906[55] = 0.0;
   out_4652431624155897906[56] = 0.0;
   out_4652431624155897906[57] = 1.0;
   out_4652431624155897906[58] = 0.0;
   out_4652431624155897906[59] = 0.0;
   out_4652431624155897906[60] = 0.0;
   out_4652431624155897906[61] = 0.0;
   out_4652431624155897906[62] = 0.0;
   out_4652431624155897906[63] = 0.0;
   out_4652431624155897906[64] = 0.0;
   out_4652431624155897906[65] = 0.0;
   out_4652431624155897906[66] = 0.0;
   out_4652431624155897906[67] = 0.0;
   out_4652431624155897906[68] = 0.0;
   out_4652431624155897906[69] = 0.0;
   out_4652431624155897906[70] = 0.0;
   out_4652431624155897906[71] = 0.0;
   out_4652431624155897906[72] = 0.0;
   out_4652431624155897906[73] = 0.0;
   out_4652431624155897906[74] = 0.0;
   out_4652431624155897906[75] = 0.0;
   out_4652431624155897906[76] = 1.0;
   out_4652431624155897906[77] = 0.0;
   out_4652431624155897906[78] = 0.0;
   out_4652431624155897906[79] = 0.0;
   out_4652431624155897906[80] = 0.0;
   out_4652431624155897906[81] = 0.0;
   out_4652431624155897906[82] = 0.0;
   out_4652431624155897906[83] = 0.0;
   out_4652431624155897906[84] = 0.0;
   out_4652431624155897906[85] = 0.0;
   out_4652431624155897906[86] = 0.0;
   out_4652431624155897906[87] = 0.0;
   out_4652431624155897906[88] = 0.0;
   out_4652431624155897906[89] = 0.0;
   out_4652431624155897906[90] = 0.0;
   out_4652431624155897906[91] = 0.0;
   out_4652431624155897906[92] = 0.0;
   out_4652431624155897906[93] = 0.0;
   out_4652431624155897906[94] = 0.0;
   out_4652431624155897906[95] = 1.0;
   out_4652431624155897906[96] = 0.0;
   out_4652431624155897906[97] = 0.0;
   out_4652431624155897906[98] = 0.0;
   out_4652431624155897906[99] = 0.0;
   out_4652431624155897906[100] = 0.0;
   out_4652431624155897906[101] = 0.0;
   out_4652431624155897906[102] = 0.0;
   out_4652431624155897906[103] = 0.0;
   out_4652431624155897906[104] = 0.0;
   out_4652431624155897906[105] = 0.0;
   out_4652431624155897906[106] = 0.0;
   out_4652431624155897906[107] = 0.0;
   out_4652431624155897906[108] = 0.0;
   out_4652431624155897906[109] = 0.0;
   out_4652431624155897906[110] = 0.0;
   out_4652431624155897906[111] = 0.0;
   out_4652431624155897906[112] = 0.0;
   out_4652431624155897906[113] = 0.0;
   out_4652431624155897906[114] = 1.0;
   out_4652431624155897906[115] = 0.0;
   out_4652431624155897906[116] = 0.0;
   out_4652431624155897906[117] = 0.0;
   out_4652431624155897906[118] = 0.0;
   out_4652431624155897906[119] = 0.0;
   out_4652431624155897906[120] = 0.0;
   out_4652431624155897906[121] = 0.0;
   out_4652431624155897906[122] = 0.0;
   out_4652431624155897906[123] = 0.0;
   out_4652431624155897906[124] = 0.0;
   out_4652431624155897906[125] = 0.0;
   out_4652431624155897906[126] = 0.0;
   out_4652431624155897906[127] = 0.0;
   out_4652431624155897906[128] = 0.0;
   out_4652431624155897906[129] = 0.0;
   out_4652431624155897906[130] = 0.0;
   out_4652431624155897906[131] = 0.0;
   out_4652431624155897906[132] = 0.0;
   out_4652431624155897906[133] = 1.0;
   out_4652431624155897906[134] = 0.0;
   out_4652431624155897906[135] = 0.0;
   out_4652431624155897906[136] = 0.0;
   out_4652431624155897906[137] = 0.0;
   out_4652431624155897906[138] = 0.0;
   out_4652431624155897906[139] = 0.0;
   out_4652431624155897906[140] = 0.0;
   out_4652431624155897906[141] = 0.0;
   out_4652431624155897906[142] = 0.0;
   out_4652431624155897906[143] = 0.0;
   out_4652431624155897906[144] = 0.0;
   out_4652431624155897906[145] = 0.0;
   out_4652431624155897906[146] = 0.0;
   out_4652431624155897906[147] = 0.0;
   out_4652431624155897906[148] = 0.0;
   out_4652431624155897906[149] = 0.0;
   out_4652431624155897906[150] = 0.0;
   out_4652431624155897906[151] = 0.0;
   out_4652431624155897906[152] = 1.0;
   out_4652431624155897906[153] = 0.0;
   out_4652431624155897906[154] = 0.0;
   out_4652431624155897906[155] = 0.0;
   out_4652431624155897906[156] = 0.0;
   out_4652431624155897906[157] = 0.0;
   out_4652431624155897906[158] = 0.0;
   out_4652431624155897906[159] = 0.0;
   out_4652431624155897906[160] = 0.0;
   out_4652431624155897906[161] = 0.0;
   out_4652431624155897906[162] = 0.0;
   out_4652431624155897906[163] = 0.0;
   out_4652431624155897906[164] = 0.0;
   out_4652431624155897906[165] = 0.0;
   out_4652431624155897906[166] = 0.0;
   out_4652431624155897906[167] = 0.0;
   out_4652431624155897906[168] = 0.0;
   out_4652431624155897906[169] = 0.0;
   out_4652431624155897906[170] = 0.0;
   out_4652431624155897906[171] = 1.0;
   out_4652431624155897906[172] = 0.0;
   out_4652431624155897906[173] = 0.0;
   out_4652431624155897906[174] = 0.0;
   out_4652431624155897906[175] = 0.0;
   out_4652431624155897906[176] = 0.0;
   out_4652431624155897906[177] = 0.0;
   out_4652431624155897906[178] = 0.0;
   out_4652431624155897906[179] = 0.0;
   out_4652431624155897906[180] = 0.0;
   out_4652431624155897906[181] = 0.0;
   out_4652431624155897906[182] = 0.0;
   out_4652431624155897906[183] = 0.0;
   out_4652431624155897906[184] = 0.0;
   out_4652431624155897906[185] = 0.0;
   out_4652431624155897906[186] = 0.0;
   out_4652431624155897906[187] = 0.0;
   out_4652431624155897906[188] = 0.0;
   out_4652431624155897906[189] = 0.0;
   out_4652431624155897906[190] = 1.0;
   out_4652431624155897906[191] = 0.0;
   out_4652431624155897906[192] = 0.0;
   out_4652431624155897906[193] = 0.0;
   out_4652431624155897906[194] = 0.0;
   out_4652431624155897906[195] = 0.0;
   out_4652431624155897906[196] = 0.0;
   out_4652431624155897906[197] = 0.0;
   out_4652431624155897906[198] = 0.0;
   out_4652431624155897906[199] = 0.0;
   out_4652431624155897906[200] = 0.0;
   out_4652431624155897906[201] = 0.0;
   out_4652431624155897906[202] = 0.0;
   out_4652431624155897906[203] = 0.0;
   out_4652431624155897906[204] = 0.0;
   out_4652431624155897906[205] = 0.0;
   out_4652431624155897906[206] = 0.0;
   out_4652431624155897906[207] = 0.0;
   out_4652431624155897906[208] = 0.0;
   out_4652431624155897906[209] = 1.0;
   out_4652431624155897906[210] = 0.0;
   out_4652431624155897906[211] = 0.0;
   out_4652431624155897906[212] = 0.0;
   out_4652431624155897906[213] = 0.0;
   out_4652431624155897906[214] = 0.0;
   out_4652431624155897906[215] = 0.0;
   out_4652431624155897906[216] = 0.0;
   out_4652431624155897906[217] = 0.0;
   out_4652431624155897906[218] = 0.0;
   out_4652431624155897906[219] = 0.0;
   out_4652431624155897906[220] = 0.0;
   out_4652431624155897906[221] = 0.0;
   out_4652431624155897906[222] = 0.0;
   out_4652431624155897906[223] = 0.0;
   out_4652431624155897906[224] = 0.0;
   out_4652431624155897906[225] = 0.0;
   out_4652431624155897906[226] = 0.0;
   out_4652431624155897906[227] = 0.0;
   out_4652431624155897906[228] = 1.0;
   out_4652431624155897906[229] = 0.0;
   out_4652431624155897906[230] = 0.0;
   out_4652431624155897906[231] = 0.0;
   out_4652431624155897906[232] = 0.0;
   out_4652431624155897906[233] = 0.0;
   out_4652431624155897906[234] = 0.0;
   out_4652431624155897906[235] = 0.0;
   out_4652431624155897906[236] = 0.0;
   out_4652431624155897906[237] = 0.0;
   out_4652431624155897906[238] = 0.0;
   out_4652431624155897906[239] = 0.0;
   out_4652431624155897906[240] = 0.0;
   out_4652431624155897906[241] = 0.0;
   out_4652431624155897906[242] = 0.0;
   out_4652431624155897906[243] = 0.0;
   out_4652431624155897906[244] = 0.0;
   out_4652431624155897906[245] = 0.0;
   out_4652431624155897906[246] = 0.0;
   out_4652431624155897906[247] = 1.0;
   out_4652431624155897906[248] = 0.0;
   out_4652431624155897906[249] = 0.0;
   out_4652431624155897906[250] = 0.0;
   out_4652431624155897906[251] = 0.0;
   out_4652431624155897906[252] = 0.0;
   out_4652431624155897906[253] = 0.0;
   out_4652431624155897906[254] = 0.0;
   out_4652431624155897906[255] = 0.0;
   out_4652431624155897906[256] = 0.0;
   out_4652431624155897906[257] = 0.0;
   out_4652431624155897906[258] = 0.0;
   out_4652431624155897906[259] = 0.0;
   out_4652431624155897906[260] = 0.0;
   out_4652431624155897906[261] = 0.0;
   out_4652431624155897906[262] = 0.0;
   out_4652431624155897906[263] = 0.0;
   out_4652431624155897906[264] = 0.0;
   out_4652431624155897906[265] = 0.0;
   out_4652431624155897906[266] = 1.0;
   out_4652431624155897906[267] = 0.0;
   out_4652431624155897906[268] = 0.0;
   out_4652431624155897906[269] = 0.0;
   out_4652431624155897906[270] = 0.0;
   out_4652431624155897906[271] = 0.0;
   out_4652431624155897906[272] = 0.0;
   out_4652431624155897906[273] = 0.0;
   out_4652431624155897906[274] = 0.0;
   out_4652431624155897906[275] = 0.0;
   out_4652431624155897906[276] = 0.0;
   out_4652431624155897906[277] = 0.0;
   out_4652431624155897906[278] = 0.0;
   out_4652431624155897906[279] = 0.0;
   out_4652431624155897906[280] = 0.0;
   out_4652431624155897906[281] = 0.0;
   out_4652431624155897906[282] = 0.0;
   out_4652431624155897906[283] = 0.0;
   out_4652431624155897906[284] = 0.0;
   out_4652431624155897906[285] = 1.0;
   out_4652431624155897906[286] = 0.0;
   out_4652431624155897906[287] = 0.0;
   out_4652431624155897906[288] = 0.0;
   out_4652431624155897906[289] = 0.0;
   out_4652431624155897906[290] = 0.0;
   out_4652431624155897906[291] = 0.0;
   out_4652431624155897906[292] = 0.0;
   out_4652431624155897906[293] = 0.0;
   out_4652431624155897906[294] = 0.0;
   out_4652431624155897906[295] = 0.0;
   out_4652431624155897906[296] = 0.0;
   out_4652431624155897906[297] = 0.0;
   out_4652431624155897906[298] = 0.0;
   out_4652431624155897906[299] = 0.0;
   out_4652431624155897906[300] = 0.0;
   out_4652431624155897906[301] = 0.0;
   out_4652431624155897906[302] = 0.0;
   out_4652431624155897906[303] = 0.0;
   out_4652431624155897906[304] = 1.0;
   out_4652431624155897906[305] = 0.0;
   out_4652431624155897906[306] = 0.0;
   out_4652431624155897906[307] = 0.0;
   out_4652431624155897906[308] = 0.0;
   out_4652431624155897906[309] = 0.0;
   out_4652431624155897906[310] = 0.0;
   out_4652431624155897906[311] = 0.0;
   out_4652431624155897906[312] = 0.0;
   out_4652431624155897906[313] = 0.0;
   out_4652431624155897906[314] = 0.0;
   out_4652431624155897906[315] = 0.0;
   out_4652431624155897906[316] = 0.0;
   out_4652431624155897906[317] = 0.0;
   out_4652431624155897906[318] = 0.0;
   out_4652431624155897906[319] = 0.0;
   out_4652431624155897906[320] = 0.0;
   out_4652431624155897906[321] = 0.0;
   out_4652431624155897906[322] = 0.0;
   out_4652431624155897906[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_6357374974627678679) {
   out_6357374974627678679[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_6357374974627678679[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_6357374974627678679[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_6357374974627678679[3] = dt*state[12] + state[3];
   out_6357374974627678679[4] = dt*state[13] + state[4];
   out_6357374974627678679[5] = dt*state[14] + state[5];
   out_6357374974627678679[6] = state[6];
   out_6357374974627678679[7] = state[7];
   out_6357374974627678679[8] = state[8];
   out_6357374974627678679[9] = state[9];
   out_6357374974627678679[10] = state[10];
   out_6357374974627678679[11] = state[11];
   out_6357374974627678679[12] = state[12];
   out_6357374974627678679[13] = state[13];
   out_6357374974627678679[14] = state[14];
   out_6357374974627678679[15] = state[15];
   out_6357374974627678679[16] = state[16];
   out_6357374974627678679[17] = state[17];
}
void F_fun(double *state, double dt, double *out_4675095858530254124) {
   out_4675095858530254124[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4675095858530254124[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4675095858530254124[2] = 0;
   out_4675095858530254124[3] = 0;
   out_4675095858530254124[4] = 0;
   out_4675095858530254124[5] = 0;
   out_4675095858530254124[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4675095858530254124[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4675095858530254124[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4675095858530254124[9] = 0;
   out_4675095858530254124[10] = 0;
   out_4675095858530254124[11] = 0;
   out_4675095858530254124[12] = 0;
   out_4675095858530254124[13] = 0;
   out_4675095858530254124[14] = 0;
   out_4675095858530254124[15] = 0;
   out_4675095858530254124[16] = 0;
   out_4675095858530254124[17] = 0;
   out_4675095858530254124[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4675095858530254124[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4675095858530254124[20] = 0;
   out_4675095858530254124[21] = 0;
   out_4675095858530254124[22] = 0;
   out_4675095858530254124[23] = 0;
   out_4675095858530254124[24] = 0;
   out_4675095858530254124[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4675095858530254124[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4675095858530254124[27] = 0;
   out_4675095858530254124[28] = 0;
   out_4675095858530254124[29] = 0;
   out_4675095858530254124[30] = 0;
   out_4675095858530254124[31] = 0;
   out_4675095858530254124[32] = 0;
   out_4675095858530254124[33] = 0;
   out_4675095858530254124[34] = 0;
   out_4675095858530254124[35] = 0;
   out_4675095858530254124[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4675095858530254124[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4675095858530254124[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4675095858530254124[39] = 0;
   out_4675095858530254124[40] = 0;
   out_4675095858530254124[41] = 0;
   out_4675095858530254124[42] = 0;
   out_4675095858530254124[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4675095858530254124[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4675095858530254124[45] = 0;
   out_4675095858530254124[46] = 0;
   out_4675095858530254124[47] = 0;
   out_4675095858530254124[48] = 0;
   out_4675095858530254124[49] = 0;
   out_4675095858530254124[50] = 0;
   out_4675095858530254124[51] = 0;
   out_4675095858530254124[52] = 0;
   out_4675095858530254124[53] = 0;
   out_4675095858530254124[54] = 0;
   out_4675095858530254124[55] = 0;
   out_4675095858530254124[56] = 0;
   out_4675095858530254124[57] = 1;
   out_4675095858530254124[58] = 0;
   out_4675095858530254124[59] = 0;
   out_4675095858530254124[60] = 0;
   out_4675095858530254124[61] = 0;
   out_4675095858530254124[62] = 0;
   out_4675095858530254124[63] = 0;
   out_4675095858530254124[64] = 0;
   out_4675095858530254124[65] = 0;
   out_4675095858530254124[66] = dt;
   out_4675095858530254124[67] = 0;
   out_4675095858530254124[68] = 0;
   out_4675095858530254124[69] = 0;
   out_4675095858530254124[70] = 0;
   out_4675095858530254124[71] = 0;
   out_4675095858530254124[72] = 0;
   out_4675095858530254124[73] = 0;
   out_4675095858530254124[74] = 0;
   out_4675095858530254124[75] = 0;
   out_4675095858530254124[76] = 1;
   out_4675095858530254124[77] = 0;
   out_4675095858530254124[78] = 0;
   out_4675095858530254124[79] = 0;
   out_4675095858530254124[80] = 0;
   out_4675095858530254124[81] = 0;
   out_4675095858530254124[82] = 0;
   out_4675095858530254124[83] = 0;
   out_4675095858530254124[84] = 0;
   out_4675095858530254124[85] = dt;
   out_4675095858530254124[86] = 0;
   out_4675095858530254124[87] = 0;
   out_4675095858530254124[88] = 0;
   out_4675095858530254124[89] = 0;
   out_4675095858530254124[90] = 0;
   out_4675095858530254124[91] = 0;
   out_4675095858530254124[92] = 0;
   out_4675095858530254124[93] = 0;
   out_4675095858530254124[94] = 0;
   out_4675095858530254124[95] = 1;
   out_4675095858530254124[96] = 0;
   out_4675095858530254124[97] = 0;
   out_4675095858530254124[98] = 0;
   out_4675095858530254124[99] = 0;
   out_4675095858530254124[100] = 0;
   out_4675095858530254124[101] = 0;
   out_4675095858530254124[102] = 0;
   out_4675095858530254124[103] = 0;
   out_4675095858530254124[104] = dt;
   out_4675095858530254124[105] = 0;
   out_4675095858530254124[106] = 0;
   out_4675095858530254124[107] = 0;
   out_4675095858530254124[108] = 0;
   out_4675095858530254124[109] = 0;
   out_4675095858530254124[110] = 0;
   out_4675095858530254124[111] = 0;
   out_4675095858530254124[112] = 0;
   out_4675095858530254124[113] = 0;
   out_4675095858530254124[114] = 1;
   out_4675095858530254124[115] = 0;
   out_4675095858530254124[116] = 0;
   out_4675095858530254124[117] = 0;
   out_4675095858530254124[118] = 0;
   out_4675095858530254124[119] = 0;
   out_4675095858530254124[120] = 0;
   out_4675095858530254124[121] = 0;
   out_4675095858530254124[122] = 0;
   out_4675095858530254124[123] = 0;
   out_4675095858530254124[124] = 0;
   out_4675095858530254124[125] = 0;
   out_4675095858530254124[126] = 0;
   out_4675095858530254124[127] = 0;
   out_4675095858530254124[128] = 0;
   out_4675095858530254124[129] = 0;
   out_4675095858530254124[130] = 0;
   out_4675095858530254124[131] = 0;
   out_4675095858530254124[132] = 0;
   out_4675095858530254124[133] = 1;
   out_4675095858530254124[134] = 0;
   out_4675095858530254124[135] = 0;
   out_4675095858530254124[136] = 0;
   out_4675095858530254124[137] = 0;
   out_4675095858530254124[138] = 0;
   out_4675095858530254124[139] = 0;
   out_4675095858530254124[140] = 0;
   out_4675095858530254124[141] = 0;
   out_4675095858530254124[142] = 0;
   out_4675095858530254124[143] = 0;
   out_4675095858530254124[144] = 0;
   out_4675095858530254124[145] = 0;
   out_4675095858530254124[146] = 0;
   out_4675095858530254124[147] = 0;
   out_4675095858530254124[148] = 0;
   out_4675095858530254124[149] = 0;
   out_4675095858530254124[150] = 0;
   out_4675095858530254124[151] = 0;
   out_4675095858530254124[152] = 1;
   out_4675095858530254124[153] = 0;
   out_4675095858530254124[154] = 0;
   out_4675095858530254124[155] = 0;
   out_4675095858530254124[156] = 0;
   out_4675095858530254124[157] = 0;
   out_4675095858530254124[158] = 0;
   out_4675095858530254124[159] = 0;
   out_4675095858530254124[160] = 0;
   out_4675095858530254124[161] = 0;
   out_4675095858530254124[162] = 0;
   out_4675095858530254124[163] = 0;
   out_4675095858530254124[164] = 0;
   out_4675095858530254124[165] = 0;
   out_4675095858530254124[166] = 0;
   out_4675095858530254124[167] = 0;
   out_4675095858530254124[168] = 0;
   out_4675095858530254124[169] = 0;
   out_4675095858530254124[170] = 0;
   out_4675095858530254124[171] = 1;
   out_4675095858530254124[172] = 0;
   out_4675095858530254124[173] = 0;
   out_4675095858530254124[174] = 0;
   out_4675095858530254124[175] = 0;
   out_4675095858530254124[176] = 0;
   out_4675095858530254124[177] = 0;
   out_4675095858530254124[178] = 0;
   out_4675095858530254124[179] = 0;
   out_4675095858530254124[180] = 0;
   out_4675095858530254124[181] = 0;
   out_4675095858530254124[182] = 0;
   out_4675095858530254124[183] = 0;
   out_4675095858530254124[184] = 0;
   out_4675095858530254124[185] = 0;
   out_4675095858530254124[186] = 0;
   out_4675095858530254124[187] = 0;
   out_4675095858530254124[188] = 0;
   out_4675095858530254124[189] = 0;
   out_4675095858530254124[190] = 1;
   out_4675095858530254124[191] = 0;
   out_4675095858530254124[192] = 0;
   out_4675095858530254124[193] = 0;
   out_4675095858530254124[194] = 0;
   out_4675095858530254124[195] = 0;
   out_4675095858530254124[196] = 0;
   out_4675095858530254124[197] = 0;
   out_4675095858530254124[198] = 0;
   out_4675095858530254124[199] = 0;
   out_4675095858530254124[200] = 0;
   out_4675095858530254124[201] = 0;
   out_4675095858530254124[202] = 0;
   out_4675095858530254124[203] = 0;
   out_4675095858530254124[204] = 0;
   out_4675095858530254124[205] = 0;
   out_4675095858530254124[206] = 0;
   out_4675095858530254124[207] = 0;
   out_4675095858530254124[208] = 0;
   out_4675095858530254124[209] = 1;
   out_4675095858530254124[210] = 0;
   out_4675095858530254124[211] = 0;
   out_4675095858530254124[212] = 0;
   out_4675095858530254124[213] = 0;
   out_4675095858530254124[214] = 0;
   out_4675095858530254124[215] = 0;
   out_4675095858530254124[216] = 0;
   out_4675095858530254124[217] = 0;
   out_4675095858530254124[218] = 0;
   out_4675095858530254124[219] = 0;
   out_4675095858530254124[220] = 0;
   out_4675095858530254124[221] = 0;
   out_4675095858530254124[222] = 0;
   out_4675095858530254124[223] = 0;
   out_4675095858530254124[224] = 0;
   out_4675095858530254124[225] = 0;
   out_4675095858530254124[226] = 0;
   out_4675095858530254124[227] = 0;
   out_4675095858530254124[228] = 1;
   out_4675095858530254124[229] = 0;
   out_4675095858530254124[230] = 0;
   out_4675095858530254124[231] = 0;
   out_4675095858530254124[232] = 0;
   out_4675095858530254124[233] = 0;
   out_4675095858530254124[234] = 0;
   out_4675095858530254124[235] = 0;
   out_4675095858530254124[236] = 0;
   out_4675095858530254124[237] = 0;
   out_4675095858530254124[238] = 0;
   out_4675095858530254124[239] = 0;
   out_4675095858530254124[240] = 0;
   out_4675095858530254124[241] = 0;
   out_4675095858530254124[242] = 0;
   out_4675095858530254124[243] = 0;
   out_4675095858530254124[244] = 0;
   out_4675095858530254124[245] = 0;
   out_4675095858530254124[246] = 0;
   out_4675095858530254124[247] = 1;
   out_4675095858530254124[248] = 0;
   out_4675095858530254124[249] = 0;
   out_4675095858530254124[250] = 0;
   out_4675095858530254124[251] = 0;
   out_4675095858530254124[252] = 0;
   out_4675095858530254124[253] = 0;
   out_4675095858530254124[254] = 0;
   out_4675095858530254124[255] = 0;
   out_4675095858530254124[256] = 0;
   out_4675095858530254124[257] = 0;
   out_4675095858530254124[258] = 0;
   out_4675095858530254124[259] = 0;
   out_4675095858530254124[260] = 0;
   out_4675095858530254124[261] = 0;
   out_4675095858530254124[262] = 0;
   out_4675095858530254124[263] = 0;
   out_4675095858530254124[264] = 0;
   out_4675095858530254124[265] = 0;
   out_4675095858530254124[266] = 1;
   out_4675095858530254124[267] = 0;
   out_4675095858530254124[268] = 0;
   out_4675095858530254124[269] = 0;
   out_4675095858530254124[270] = 0;
   out_4675095858530254124[271] = 0;
   out_4675095858530254124[272] = 0;
   out_4675095858530254124[273] = 0;
   out_4675095858530254124[274] = 0;
   out_4675095858530254124[275] = 0;
   out_4675095858530254124[276] = 0;
   out_4675095858530254124[277] = 0;
   out_4675095858530254124[278] = 0;
   out_4675095858530254124[279] = 0;
   out_4675095858530254124[280] = 0;
   out_4675095858530254124[281] = 0;
   out_4675095858530254124[282] = 0;
   out_4675095858530254124[283] = 0;
   out_4675095858530254124[284] = 0;
   out_4675095858530254124[285] = 1;
   out_4675095858530254124[286] = 0;
   out_4675095858530254124[287] = 0;
   out_4675095858530254124[288] = 0;
   out_4675095858530254124[289] = 0;
   out_4675095858530254124[290] = 0;
   out_4675095858530254124[291] = 0;
   out_4675095858530254124[292] = 0;
   out_4675095858530254124[293] = 0;
   out_4675095858530254124[294] = 0;
   out_4675095858530254124[295] = 0;
   out_4675095858530254124[296] = 0;
   out_4675095858530254124[297] = 0;
   out_4675095858530254124[298] = 0;
   out_4675095858530254124[299] = 0;
   out_4675095858530254124[300] = 0;
   out_4675095858530254124[301] = 0;
   out_4675095858530254124[302] = 0;
   out_4675095858530254124[303] = 0;
   out_4675095858530254124[304] = 1;
   out_4675095858530254124[305] = 0;
   out_4675095858530254124[306] = 0;
   out_4675095858530254124[307] = 0;
   out_4675095858530254124[308] = 0;
   out_4675095858530254124[309] = 0;
   out_4675095858530254124[310] = 0;
   out_4675095858530254124[311] = 0;
   out_4675095858530254124[312] = 0;
   out_4675095858530254124[313] = 0;
   out_4675095858530254124[314] = 0;
   out_4675095858530254124[315] = 0;
   out_4675095858530254124[316] = 0;
   out_4675095858530254124[317] = 0;
   out_4675095858530254124[318] = 0;
   out_4675095858530254124[319] = 0;
   out_4675095858530254124[320] = 0;
   out_4675095858530254124[321] = 0;
   out_4675095858530254124[322] = 0;
   out_4675095858530254124[323] = 1;
}
void h_4(double *state, double *unused, double *out_4901226430866123246) {
   out_4901226430866123246[0] = state[6] + state[9];
   out_4901226430866123246[1] = state[7] + state[10];
   out_4901226430866123246[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_8641794064514572975) {
   out_8641794064514572975[0] = 0;
   out_8641794064514572975[1] = 0;
   out_8641794064514572975[2] = 0;
   out_8641794064514572975[3] = 0;
   out_8641794064514572975[4] = 0;
   out_8641794064514572975[5] = 0;
   out_8641794064514572975[6] = 1;
   out_8641794064514572975[7] = 0;
   out_8641794064514572975[8] = 0;
   out_8641794064514572975[9] = 1;
   out_8641794064514572975[10] = 0;
   out_8641794064514572975[11] = 0;
   out_8641794064514572975[12] = 0;
   out_8641794064514572975[13] = 0;
   out_8641794064514572975[14] = 0;
   out_8641794064514572975[15] = 0;
   out_8641794064514572975[16] = 0;
   out_8641794064514572975[17] = 0;
   out_8641794064514572975[18] = 0;
   out_8641794064514572975[19] = 0;
   out_8641794064514572975[20] = 0;
   out_8641794064514572975[21] = 0;
   out_8641794064514572975[22] = 0;
   out_8641794064514572975[23] = 0;
   out_8641794064514572975[24] = 0;
   out_8641794064514572975[25] = 1;
   out_8641794064514572975[26] = 0;
   out_8641794064514572975[27] = 0;
   out_8641794064514572975[28] = 1;
   out_8641794064514572975[29] = 0;
   out_8641794064514572975[30] = 0;
   out_8641794064514572975[31] = 0;
   out_8641794064514572975[32] = 0;
   out_8641794064514572975[33] = 0;
   out_8641794064514572975[34] = 0;
   out_8641794064514572975[35] = 0;
   out_8641794064514572975[36] = 0;
   out_8641794064514572975[37] = 0;
   out_8641794064514572975[38] = 0;
   out_8641794064514572975[39] = 0;
   out_8641794064514572975[40] = 0;
   out_8641794064514572975[41] = 0;
   out_8641794064514572975[42] = 0;
   out_8641794064514572975[43] = 0;
   out_8641794064514572975[44] = 1;
   out_8641794064514572975[45] = 0;
   out_8641794064514572975[46] = 0;
   out_8641794064514572975[47] = 1;
   out_8641794064514572975[48] = 0;
   out_8641794064514572975[49] = 0;
   out_8641794064514572975[50] = 0;
   out_8641794064514572975[51] = 0;
   out_8641794064514572975[52] = 0;
   out_8641794064514572975[53] = 0;
}
void h_10(double *state, double *unused, double *out_294084899807659839) {
   out_294084899807659839[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_294084899807659839[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_294084899807659839[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_6985333873524200170) {
   out_6985333873524200170[0] = 0;
   out_6985333873524200170[1] = 9.8100000000000005*cos(state[1]);
   out_6985333873524200170[2] = 0;
   out_6985333873524200170[3] = 0;
   out_6985333873524200170[4] = -state[8];
   out_6985333873524200170[5] = state[7];
   out_6985333873524200170[6] = 0;
   out_6985333873524200170[7] = state[5];
   out_6985333873524200170[8] = -state[4];
   out_6985333873524200170[9] = 0;
   out_6985333873524200170[10] = 0;
   out_6985333873524200170[11] = 0;
   out_6985333873524200170[12] = 1;
   out_6985333873524200170[13] = 0;
   out_6985333873524200170[14] = 0;
   out_6985333873524200170[15] = 1;
   out_6985333873524200170[16] = 0;
   out_6985333873524200170[17] = 0;
   out_6985333873524200170[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_6985333873524200170[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_6985333873524200170[20] = 0;
   out_6985333873524200170[21] = state[8];
   out_6985333873524200170[22] = 0;
   out_6985333873524200170[23] = -state[6];
   out_6985333873524200170[24] = -state[5];
   out_6985333873524200170[25] = 0;
   out_6985333873524200170[26] = state[3];
   out_6985333873524200170[27] = 0;
   out_6985333873524200170[28] = 0;
   out_6985333873524200170[29] = 0;
   out_6985333873524200170[30] = 0;
   out_6985333873524200170[31] = 1;
   out_6985333873524200170[32] = 0;
   out_6985333873524200170[33] = 0;
   out_6985333873524200170[34] = 1;
   out_6985333873524200170[35] = 0;
   out_6985333873524200170[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_6985333873524200170[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_6985333873524200170[38] = 0;
   out_6985333873524200170[39] = -state[7];
   out_6985333873524200170[40] = state[6];
   out_6985333873524200170[41] = 0;
   out_6985333873524200170[42] = state[4];
   out_6985333873524200170[43] = -state[3];
   out_6985333873524200170[44] = 0;
   out_6985333873524200170[45] = 0;
   out_6985333873524200170[46] = 0;
   out_6985333873524200170[47] = 0;
   out_6985333873524200170[48] = 0;
   out_6985333873524200170[49] = 0;
   out_6985333873524200170[50] = 1;
   out_6985333873524200170[51] = 0;
   out_6985333873524200170[52] = 0;
   out_6985333873524200170[53] = 1;
}
void h_13(double *state, double *unused, double *out_1907979608778405234) {
   out_1907979608778405234[0] = state[3];
   out_1907979608778405234[1] = state[4];
   out_1907979608778405234[2] = state[5];
}
void H_13(double *state, double *unused, double *out_5429520239182240174) {
   out_5429520239182240174[0] = 0;
   out_5429520239182240174[1] = 0;
   out_5429520239182240174[2] = 0;
   out_5429520239182240174[3] = 1;
   out_5429520239182240174[4] = 0;
   out_5429520239182240174[5] = 0;
   out_5429520239182240174[6] = 0;
   out_5429520239182240174[7] = 0;
   out_5429520239182240174[8] = 0;
   out_5429520239182240174[9] = 0;
   out_5429520239182240174[10] = 0;
   out_5429520239182240174[11] = 0;
   out_5429520239182240174[12] = 0;
   out_5429520239182240174[13] = 0;
   out_5429520239182240174[14] = 0;
   out_5429520239182240174[15] = 0;
   out_5429520239182240174[16] = 0;
   out_5429520239182240174[17] = 0;
   out_5429520239182240174[18] = 0;
   out_5429520239182240174[19] = 0;
   out_5429520239182240174[20] = 0;
   out_5429520239182240174[21] = 0;
   out_5429520239182240174[22] = 1;
   out_5429520239182240174[23] = 0;
   out_5429520239182240174[24] = 0;
   out_5429520239182240174[25] = 0;
   out_5429520239182240174[26] = 0;
   out_5429520239182240174[27] = 0;
   out_5429520239182240174[28] = 0;
   out_5429520239182240174[29] = 0;
   out_5429520239182240174[30] = 0;
   out_5429520239182240174[31] = 0;
   out_5429520239182240174[32] = 0;
   out_5429520239182240174[33] = 0;
   out_5429520239182240174[34] = 0;
   out_5429520239182240174[35] = 0;
   out_5429520239182240174[36] = 0;
   out_5429520239182240174[37] = 0;
   out_5429520239182240174[38] = 0;
   out_5429520239182240174[39] = 0;
   out_5429520239182240174[40] = 0;
   out_5429520239182240174[41] = 1;
   out_5429520239182240174[42] = 0;
   out_5429520239182240174[43] = 0;
   out_5429520239182240174[44] = 0;
   out_5429520239182240174[45] = 0;
   out_5429520239182240174[46] = 0;
   out_5429520239182240174[47] = 0;
   out_5429520239182240174[48] = 0;
   out_5429520239182240174[49] = 0;
   out_5429520239182240174[50] = 0;
   out_5429520239182240174[51] = 0;
   out_5429520239182240174[52] = 0;
   out_5429520239182240174[53] = 0;
}
void h_14(double *state, double *unused, double *out_4361710518698395519) {
   out_4361710518698395519[0] = state[6];
   out_4361710518698395519[1] = state[7];
   out_4361710518698395519[2] = state[8];
}
void H_14(double *state, double *unused, double *out_4678553208175088446) {
   out_4678553208175088446[0] = 0;
   out_4678553208175088446[1] = 0;
   out_4678553208175088446[2] = 0;
   out_4678553208175088446[3] = 0;
   out_4678553208175088446[4] = 0;
   out_4678553208175088446[5] = 0;
   out_4678553208175088446[6] = 1;
   out_4678553208175088446[7] = 0;
   out_4678553208175088446[8] = 0;
   out_4678553208175088446[9] = 0;
   out_4678553208175088446[10] = 0;
   out_4678553208175088446[11] = 0;
   out_4678553208175088446[12] = 0;
   out_4678553208175088446[13] = 0;
   out_4678553208175088446[14] = 0;
   out_4678553208175088446[15] = 0;
   out_4678553208175088446[16] = 0;
   out_4678553208175088446[17] = 0;
   out_4678553208175088446[18] = 0;
   out_4678553208175088446[19] = 0;
   out_4678553208175088446[20] = 0;
   out_4678553208175088446[21] = 0;
   out_4678553208175088446[22] = 0;
   out_4678553208175088446[23] = 0;
   out_4678553208175088446[24] = 0;
   out_4678553208175088446[25] = 1;
   out_4678553208175088446[26] = 0;
   out_4678553208175088446[27] = 0;
   out_4678553208175088446[28] = 0;
   out_4678553208175088446[29] = 0;
   out_4678553208175088446[30] = 0;
   out_4678553208175088446[31] = 0;
   out_4678553208175088446[32] = 0;
   out_4678553208175088446[33] = 0;
   out_4678553208175088446[34] = 0;
   out_4678553208175088446[35] = 0;
   out_4678553208175088446[36] = 0;
   out_4678553208175088446[37] = 0;
   out_4678553208175088446[38] = 0;
   out_4678553208175088446[39] = 0;
   out_4678553208175088446[40] = 0;
   out_4678553208175088446[41] = 0;
   out_4678553208175088446[42] = 0;
   out_4678553208175088446[43] = 0;
   out_4678553208175088446[44] = 1;
   out_4678553208175088446[45] = 0;
   out_4678553208175088446[46] = 0;
   out_4678553208175088446[47] = 0;
   out_4678553208175088446[48] = 0;
   out_4678553208175088446[49] = 0;
   out_4678553208175088446[50] = 0;
   out_4678553208175088446[51] = 0;
   out_4678553208175088446[52] = 0;
   out_4678553208175088446[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_2501099261638894042) {
  err_fun(nom_x, delta_x, out_2501099261638894042);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_3713610157029937745) {
  inv_err_fun(nom_x, true_x, out_3713610157029937745);
}
void pose_H_mod_fun(double *state, double *out_4652431624155897906) {
  H_mod_fun(state, out_4652431624155897906);
}
void pose_f_fun(double *state, double dt, double *out_6357374974627678679) {
  f_fun(state,  dt, out_6357374974627678679);
}
void pose_F_fun(double *state, double dt, double *out_4675095858530254124) {
  F_fun(state,  dt, out_4675095858530254124);
}
void pose_h_4(double *state, double *unused, double *out_4901226430866123246) {
  h_4(state, unused, out_4901226430866123246);
}
void pose_H_4(double *state, double *unused, double *out_8641794064514572975) {
  H_4(state, unused, out_8641794064514572975);
}
void pose_h_10(double *state, double *unused, double *out_294084899807659839) {
  h_10(state, unused, out_294084899807659839);
}
void pose_H_10(double *state, double *unused, double *out_6985333873524200170) {
  H_10(state, unused, out_6985333873524200170);
}
void pose_h_13(double *state, double *unused, double *out_1907979608778405234) {
  h_13(state, unused, out_1907979608778405234);
}
void pose_H_13(double *state, double *unused, double *out_5429520239182240174) {
  H_13(state, unused, out_5429520239182240174);
}
void pose_h_14(double *state, double *unused, double *out_4361710518698395519) {
  h_14(state, unused, out_4361710518698395519);
}
void pose_H_14(double *state, double *unused, double *out_4678553208175088446) {
  H_14(state, unused, out_4678553208175088446);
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
