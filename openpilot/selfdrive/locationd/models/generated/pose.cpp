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
void err_fun(double *nom_x, double *delta_x, double *out_3237550773111334520) {
   out_3237550773111334520[0] = delta_x[0] + nom_x[0];
   out_3237550773111334520[1] = delta_x[1] + nom_x[1];
   out_3237550773111334520[2] = delta_x[2] + nom_x[2];
   out_3237550773111334520[3] = delta_x[3] + nom_x[3];
   out_3237550773111334520[4] = delta_x[4] + nom_x[4];
   out_3237550773111334520[5] = delta_x[5] + nom_x[5];
   out_3237550773111334520[6] = delta_x[6] + nom_x[6];
   out_3237550773111334520[7] = delta_x[7] + nom_x[7];
   out_3237550773111334520[8] = delta_x[8] + nom_x[8];
   out_3237550773111334520[9] = delta_x[9] + nom_x[9];
   out_3237550773111334520[10] = delta_x[10] + nom_x[10];
   out_3237550773111334520[11] = delta_x[11] + nom_x[11];
   out_3237550773111334520[12] = delta_x[12] + nom_x[12];
   out_3237550773111334520[13] = delta_x[13] + nom_x[13];
   out_3237550773111334520[14] = delta_x[14] + nom_x[14];
   out_3237550773111334520[15] = delta_x[15] + nom_x[15];
   out_3237550773111334520[16] = delta_x[16] + nom_x[16];
   out_3237550773111334520[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_3063973759008196969) {
   out_3063973759008196969[0] = -nom_x[0] + true_x[0];
   out_3063973759008196969[1] = -nom_x[1] + true_x[1];
   out_3063973759008196969[2] = -nom_x[2] + true_x[2];
   out_3063973759008196969[3] = -nom_x[3] + true_x[3];
   out_3063973759008196969[4] = -nom_x[4] + true_x[4];
   out_3063973759008196969[5] = -nom_x[5] + true_x[5];
   out_3063973759008196969[6] = -nom_x[6] + true_x[6];
   out_3063973759008196969[7] = -nom_x[7] + true_x[7];
   out_3063973759008196969[8] = -nom_x[8] + true_x[8];
   out_3063973759008196969[9] = -nom_x[9] + true_x[9];
   out_3063973759008196969[10] = -nom_x[10] + true_x[10];
   out_3063973759008196969[11] = -nom_x[11] + true_x[11];
   out_3063973759008196969[12] = -nom_x[12] + true_x[12];
   out_3063973759008196969[13] = -nom_x[13] + true_x[13];
   out_3063973759008196969[14] = -nom_x[14] + true_x[14];
   out_3063973759008196969[15] = -nom_x[15] + true_x[15];
   out_3063973759008196969[16] = -nom_x[16] + true_x[16];
   out_3063973759008196969[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_6750804425115130763) {
   out_6750804425115130763[0] = 1.0;
   out_6750804425115130763[1] = 0.0;
   out_6750804425115130763[2] = 0.0;
   out_6750804425115130763[3] = 0.0;
   out_6750804425115130763[4] = 0.0;
   out_6750804425115130763[5] = 0.0;
   out_6750804425115130763[6] = 0.0;
   out_6750804425115130763[7] = 0.0;
   out_6750804425115130763[8] = 0.0;
   out_6750804425115130763[9] = 0.0;
   out_6750804425115130763[10] = 0.0;
   out_6750804425115130763[11] = 0.0;
   out_6750804425115130763[12] = 0.0;
   out_6750804425115130763[13] = 0.0;
   out_6750804425115130763[14] = 0.0;
   out_6750804425115130763[15] = 0.0;
   out_6750804425115130763[16] = 0.0;
   out_6750804425115130763[17] = 0.0;
   out_6750804425115130763[18] = 0.0;
   out_6750804425115130763[19] = 1.0;
   out_6750804425115130763[20] = 0.0;
   out_6750804425115130763[21] = 0.0;
   out_6750804425115130763[22] = 0.0;
   out_6750804425115130763[23] = 0.0;
   out_6750804425115130763[24] = 0.0;
   out_6750804425115130763[25] = 0.0;
   out_6750804425115130763[26] = 0.0;
   out_6750804425115130763[27] = 0.0;
   out_6750804425115130763[28] = 0.0;
   out_6750804425115130763[29] = 0.0;
   out_6750804425115130763[30] = 0.0;
   out_6750804425115130763[31] = 0.0;
   out_6750804425115130763[32] = 0.0;
   out_6750804425115130763[33] = 0.0;
   out_6750804425115130763[34] = 0.0;
   out_6750804425115130763[35] = 0.0;
   out_6750804425115130763[36] = 0.0;
   out_6750804425115130763[37] = 0.0;
   out_6750804425115130763[38] = 1.0;
   out_6750804425115130763[39] = 0.0;
   out_6750804425115130763[40] = 0.0;
   out_6750804425115130763[41] = 0.0;
   out_6750804425115130763[42] = 0.0;
   out_6750804425115130763[43] = 0.0;
   out_6750804425115130763[44] = 0.0;
   out_6750804425115130763[45] = 0.0;
   out_6750804425115130763[46] = 0.0;
   out_6750804425115130763[47] = 0.0;
   out_6750804425115130763[48] = 0.0;
   out_6750804425115130763[49] = 0.0;
   out_6750804425115130763[50] = 0.0;
   out_6750804425115130763[51] = 0.0;
   out_6750804425115130763[52] = 0.0;
   out_6750804425115130763[53] = 0.0;
   out_6750804425115130763[54] = 0.0;
   out_6750804425115130763[55] = 0.0;
   out_6750804425115130763[56] = 0.0;
   out_6750804425115130763[57] = 1.0;
   out_6750804425115130763[58] = 0.0;
   out_6750804425115130763[59] = 0.0;
   out_6750804425115130763[60] = 0.0;
   out_6750804425115130763[61] = 0.0;
   out_6750804425115130763[62] = 0.0;
   out_6750804425115130763[63] = 0.0;
   out_6750804425115130763[64] = 0.0;
   out_6750804425115130763[65] = 0.0;
   out_6750804425115130763[66] = 0.0;
   out_6750804425115130763[67] = 0.0;
   out_6750804425115130763[68] = 0.0;
   out_6750804425115130763[69] = 0.0;
   out_6750804425115130763[70] = 0.0;
   out_6750804425115130763[71] = 0.0;
   out_6750804425115130763[72] = 0.0;
   out_6750804425115130763[73] = 0.0;
   out_6750804425115130763[74] = 0.0;
   out_6750804425115130763[75] = 0.0;
   out_6750804425115130763[76] = 1.0;
   out_6750804425115130763[77] = 0.0;
   out_6750804425115130763[78] = 0.0;
   out_6750804425115130763[79] = 0.0;
   out_6750804425115130763[80] = 0.0;
   out_6750804425115130763[81] = 0.0;
   out_6750804425115130763[82] = 0.0;
   out_6750804425115130763[83] = 0.0;
   out_6750804425115130763[84] = 0.0;
   out_6750804425115130763[85] = 0.0;
   out_6750804425115130763[86] = 0.0;
   out_6750804425115130763[87] = 0.0;
   out_6750804425115130763[88] = 0.0;
   out_6750804425115130763[89] = 0.0;
   out_6750804425115130763[90] = 0.0;
   out_6750804425115130763[91] = 0.0;
   out_6750804425115130763[92] = 0.0;
   out_6750804425115130763[93] = 0.0;
   out_6750804425115130763[94] = 0.0;
   out_6750804425115130763[95] = 1.0;
   out_6750804425115130763[96] = 0.0;
   out_6750804425115130763[97] = 0.0;
   out_6750804425115130763[98] = 0.0;
   out_6750804425115130763[99] = 0.0;
   out_6750804425115130763[100] = 0.0;
   out_6750804425115130763[101] = 0.0;
   out_6750804425115130763[102] = 0.0;
   out_6750804425115130763[103] = 0.0;
   out_6750804425115130763[104] = 0.0;
   out_6750804425115130763[105] = 0.0;
   out_6750804425115130763[106] = 0.0;
   out_6750804425115130763[107] = 0.0;
   out_6750804425115130763[108] = 0.0;
   out_6750804425115130763[109] = 0.0;
   out_6750804425115130763[110] = 0.0;
   out_6750804425115130763[111] = 0.0;
   out_6750804425115130763[112] = 0.0;
   out_6750804425115130763[113] = 0.0;
   out_6750804425115130763[114] = 1.0;
   out_6750804425115130763[115] = 0.0;
   out_6750804425115130763[116] = 0.0;
   out_6750804425115130763[117] = 0.0;
   out_6750804425115130763[118] = 0.0;
   out_6750804425115130763[119] = 0.0;
   out_6750804425115130763[120] = 0.0;
   out_6750804425115130763[121] = 0.0;
   out_6750804425115130763[122] = 0.0;
   out_6750804425115130763[123] = 0.0;
   out_6750804425115130763[124] = 0.0;
   out_6750804425115130763[125] = 0.0;
   out_6750804425115130763[126] = 0.0;
   out_6750804425115130763[127] = 0.0;
   out_6750804425115130763[128] = 0.0;
   out_6750804425115130763[129] = 0.0;
   out_6750804425115130763[130] = 0.0;
   out_6750804425115130763[131] = 0.0;
   out_6750804425115130763[132] = 0.0;
   out_6750804425115130763[133] = 1.0;
   out_6750804425115130763[134] = 0.0;
   out_6750804425115130763[135] = 0.0;
   out_6750804425115130763[136] = 0.0;
   out_6750804425115130763[137] = 0.0;
   out_6750804425115130763[138] = 0.0;
   out_6750804425115130763[139] = 0.0;
   out_6750804425115130763[140] = 0.0;
   out_6750804425115130763[141] = 0.0;
   out_6750804425115130763[142] = 0.0;
   out_6750804425115130763[143] = 0.0;
   out_6750804425115130763[144] = 0.0;
   out_6750804425115130763[145] = 0.0;
   out_6750804425115130763[146] = 0.0;
   out_6750804425115130763[147] = 0.0;
   out_6750804425115130763[148] = 0.0;
   out_6750804425115130763[149] = 0.0;
   out_6750804425115130763[150] = 0.0;
   out_6750804425115130763[151] = 0.0;
   out_6750804425115130763[152] = 1.0;
   out_6750804425115130763[153] = 0.0;
   out_6750804425115130763[154] = 0.0;
   out_6750804425115130763[155] = 0.0;
   out_6750804425115130763[156] = 0.0;
   out_6750804425115130763[157] = 0.0;
   out_6750804425115130763[158] = 0.0;
   out_6750804425115130763[159] = 0.0;
   out_6750804425115130763[160] = 0.0;
   out_6750804425115130763[161] = 0.0;
   out_6750804425115130763[162] = 0.0;
   out_6750804425115130763[163] = 0.0;
   out_6750804425115130763[164] = 0.0;
   out_6750804425115130763[165] = 0.0;
   out_6750804425115130763[166] = 0.0;
   out_6750804425115130763[167] = 0.0;
   out_6750804425115130763[168] = 0.0;
   out_6750804425115130763[169] = 0.0;
   out_6750804425115130763[170] = 0.0;
   out_6750804425115130763[171] = 1.0;
   out_6750804425115130763[172] = 0.0;
   out_6750804425115130763[173] = 0.0;
   out_6750804425115130763[174] = 0.0;
   out_6750804425115130763[175] = 0.0;
   out_6750804425115130763[176] = 0.0;
   out_6750804425115130763[177] = 0.0;
   out_6750804425115130763[178] = 0.0;
   out_6750804425115130763[179] = 0.0;
   out_6750804425115130763[180] = 0.0;
   out_6750804425115130763[181] = 0.0;
   out_6750804425115130763[182] = 0.0;
   out_6750804425115130763[183] = 0.0;
   out_6750804425115130763[184] = 0.0;
   out_6750804425115130763[185] = 0.0;
   out_6750804425115130763[186] = 0.0;
   out_6750804425115130763[187] = 0.0;
   out_6750804425115130763[188] = 0.0;
   out_6750804425115130763[189] = 0.0;
   out_6750804425115130763[190] = 1.0;
   out_6750804425115130763[191] = 0.0;
   out_6750804425115130763[192] = 0.0;
   out_6750804425115130763[193] = 0.0;
   out_6750804425115130763[194] = 0.0;
   out_6750804425115130763[195] = 0.0;
   out_6750804425115130763[196] = 0.0;
   out_6750804425115130763[197] = 0.0;
   out_6750804425115130763[198] = 0.0;
   out_6750804425115130763[199] = 0.0;
   out_6750804425115130763[200] = 0.0;
   out_6750804425115130763[201] = 0.0;
   out_6750804425115130763[202] = 0.0;
   out_6750804425115130763[203] = 0.0;
   out_6750804425115130763[204] = 0.0;
   out_6750804425115130763[205] = 0.0;
   out_6750804425115130763[206] = 0.0;
   out_6750804425115130763[207] = 0.0;
   out_6750804425115130763[208] = 0.0;
   out_6750804425115130763[209] = 1.0;
   out_6750804425115130763[210] = 0.0;
   out_6750804425115130763[211] = 0.0;
   out_6750804425115130763[212] = 0.0;
   out_6750804425115130763[213] = 0.0;
   out_6750804425115130763[214] = 0.0;
   out_6750804425115130763[215] = 0.0;
   out_6750804425115130763[216] = 0.0;
   out_6750804425115130763[217] = 0.0;
   out_6750804425115130763[218] = 0.0;
   out_6750804425115130763[219] = 0.0;
   out_6750804425115130763[220] = 0.0;
   out_6750804425115130763[221] = 0.0;
   out_6750804425115130763[222] = 0.0;
   out_6750804425115130763[223] = 0.0;
   out_6750804425115130763[224] = 0.0;
   out_6750804425115130763[225] = 0.0;
   out_6750804425115130763[226] = 0.0;
   out_6750804425115130763[227] = 0.0;
   out_6750804425115130763[228] = 1.0;
   out_6750804425115130763[229] = 0.0;
   out_6750804425115130763[230] = 0.0;
   out_6750804425115130763[231] = 0.0;
   out_6750804425115130763[232] = 0.0;
   out_6750804425115130763[233] = 0.0;
   out_6750804425115130763[234] = 0.0;
   out_6750804425115130763[235] = 0.0;
   out_6750804425115130763[236] = 0.0;
   out_6750804425115130763[237] = 0.0;
   out_6750804425115130763[238] = 0.0;
   out_6750804425115130763[239] = 0.0;
   out_6750804425115130763[240] = 0.0;
   out_6750804425115130763[241] = 0.0;
   out_6750804425115130763[242] = 0.0;
   out_6750804425115130763[243] = 0.0;
   out_6750804425115130763[244] = 0.0;
   out_6750804425115130763[245] = 0.0;
   out_6750804425115130763[246] = 0.0;
   out_6750804425115130763[247] = 1.0;
   out_6750804425115130763[248] = 0.0;
   out_6750804425115130763[249] = 0.0;
   out_6750804425115130763[250] = 0.0;
   out_6750804425115130763[251] = 0.0;
   out_6750804425115130763[252] = 0.0;
   out_6750804425115130763[253] = 0.0;
   out_6750804425115130763[254] = 0.0;
   out_6750804425115130763[255] = 0.0;
   out_6750804425115130763[256] = 0.0;
   out_6750804425115130763[257] = 0.0;
   out_6750804425115130763[258] = 0.0;
   out_6750804425115130763[259] = 0.0;
   out_6750804425115130763[260] = 0.0;
   out_6750804425115130763[261] = 0.0;
   out_6750804425115130763[262] = 0.0;
   out_6750804425115130763[263] = 0.0;
   out_6750804425115130763[264] = 0.0;
   out_6750804425115130763[265] = 0.0;
   out_6750804425115130763[266] = 1.0;
   out_6750804425115130763[267] = 0.0;
   out_6750804425115130763[268] = 0.0;
   out_6750804425115130763[269] = 0.0;
   out_6750804425115130763[270] = 0.0;
   out_6750804425115130763[271] = 0.0;
   out_6750804425115130763[272] = 0.0;
   out_6750804425115130763[273] = 0.0;
   out_6750804425115130763[274] = 0.0;
   out_6750804425115130763[275] = 0.0;
   out_6750804425115130763[276] = 0.0;
   out_6750804425115130763[277] = 0.0;
   out_6750804425115130763[278] = 0.0;
   out_6750804425115130763[279] = 0.0;
   out_6750804425115130763[280] = 0.0;
   out_6750804425115130763[281] = 0.0;
   out_6750804425115130763[282] = 0.0;
   out_6750804425115130763[283] = 0.0;
   out_6750804425115130763[284] = 0.0;
   out_6750804425115130763[285] = 1.0;
   out_6750804425115130763[286] = 0.0;
   out_6750804425115130763[287] = 0.0;
   out_6750804425115130763[288] = 0.0;
   out_6750804425115130763[289] = 0.0;
   out_6750804425115130763[290] = 0.0;
   out_6750804425115130763[291] = 0.0;
   out_6750804425115130763[292] = 0.0;
   out_6750804425115130763[293] = 0.0;
   out_6750804425115130763[294] = 0.0;
   out_6750804425115130763[295] = 0.0;
   out_6750804425115130763[296] = 0.0;
   out_6750804425115130763[297] = 0.0;
   out_6750804425115130763[298] = 0.0;
   out_6750804425115130763[299] = 0.0;
   out_6750804425115130763[300] = 0.0;
   out_6750804425115130763[301] = 0.0;
   out_6750804425115130763[302] = 0.0;
   out_6750804425115130763[303] = 0.0;
   out_6750804425115130763[304] = 1.0;
   out_6750804425115130763[305] = 0.0;
   out_6750804425115130763[306] = 0.0;
   out_6750804425115130763[307] = 0.0;
   out_6750804425115130763[308] = 0.0;
   out_6750804425115130763[309] = 0.0;
   out_6750804425115130763[310] = 0.0;
   out_6750804425115130763[311] = 0.0;
   out_6750804425115130763[312] = 0.0;
   out_6750804425115130763[313] = 0.0;
   out_6750804425115130763[314] = 0.0;
   out_6750804425115130763[315] = 0.0;
   out_6750804425115130763[316] = 0.0;
   out_6750804425115130763[317] = 0.0;
   out_6750804425115130763[318] = 0.0;
   out_6750804425115130763[319] = 0.0;
   out_6750804425115130763[320] = 0.0;
   out_6750804425115130763[321] = 0.0;
   out_6750804425115130763[322] = 0.0;
   out_6750804425115130763[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_6512684348627369644) {
   out_6512684348627369644[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_6512684348627369644[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_6512684348627369644[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_6512684348627369644[3] = dt*state[12] + state[3];
   out_6512684348627369644[4] = dt*state[13] + state[4];
   out_6512684348627369644[5] = dt*state[14] + state[5];
   out_6512684348627369644[6] = state[6];
   out_6512684348627369644[7] = state[7];
   out_6512684348627369644[8] = state[8];
   out_6512684348627369644[9] = state[9];
   out_6512684348627369644[10] = state[10];
   out_6512684348627369644[11] = state[11];
   out_6512684348627369644[12] = state[12];
   out_6512684348627369644[13] = state[13];
   out_6512684348627369644[14] = state[14];
   out_6512684348627369644[15] = state[15];
   out_6512684348627369644[16] = state[16];
   out_6512684348627369644[17] = state[17];
}
void F_fun(double *state, double dt, double *out_284419392202089544) {
   out_284419392202089544[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_284419392202089544[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_284419392202089544[2] = 0;
   out_284419392202089544[3] = 0;
   out_284419392202089544[4] = 0;
   out_284419392202089544[5] = 0;
   out_284419392202089544[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_284419392202089544[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_284419392202089544[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_284419392202089544[9] = 0;
   out_284419392202089544[10] = 0;
   out_284419392202089544[11] = 0;
   out_284419392202089544[12] = 0;
   out_284419392202089544[13] = 0;
   out_284419392202089544[14] = 0;
   out_284419392202089544[15] = 0;
   out_284419392202089544[16] = 0;
   out_284419392202089544[17] = 0;
   out_284419392202089544[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_284419392202089544[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_284419392202089544[20] = 0;
   out_284419392202089544[21] = 0;
   out_284419392202089544[22] = 0;
   out_284419392202089544[23] = 0;
   out_284419392202089544[24] = 0;
   out_284419392202089544[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_284419392202089544[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_284419392202089544[27] = 0;
   out_284419392202089544[28] = 0;
   out_284419392202089544[29] = 0;
   out_284419392202089544[30] = 0;
   out_284419392202089544[31] = 0;
   out_284419392202089544[32] = 0;
   out_284419392202089544[33] = 0;
   out_284419392202089544[34] = 0;
   out_284419392202089544[35] = 0;
   out_284419392202089544[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_284419392202089544[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_284419392202089544[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_284419392202089544[39] = 0;
   out_284419392202089544[40] = 0;
   out_284419392202089544[41] = 0;
   out_284419392202089544[42] = 0;
   out_284419392202089544[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_284419392202089544[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_284419392202089544[45] = 0;
   out_284419392202089544[46] = 0;
   out_284419392202089544[47] = 0;
   out_284419392202089544[48] = 0;
   out_284419392202089544[49] = 0;
   out_284419392202089544[50] = 0;
   out_284419392202089544[51] = 0;
   out_284419392202089544[52] = 0;
   out_284419392202089544[53] = 0;
   out_284419392202089544[54] = 0;
   out_284419392202089544[55] = 0;
   out_284419392202089544[56] = 0;
   out_284419392202089544[57] = 1;
   out_284419392202089544[58] = 0;
   out_284419392202089544[59] = 0;
   out_284419392202089544[60] = 0;
   out_284419392202089544[61] = 0;
   out_284419392202089544[62] = 0;
   out_284419392202089544[63] = 0;
   out_284419392202089544[64] = 0;
   out_284419392202089544[65] = 0;
   out_284419392202089544[66] = dt;
   out_284419392202089544[67] = 0;
   out_284419392202089544[68] = 0;
   out_284419392202089544[69] = 0;
   out_284419392202089544[70] = 0;
   out_284419392202089544[71] = 0;
   out_284419392202089544[72] = 0;
   out_284419392202089544[73] = 0;
   out_284419392202089544[74] = 0;
   out_284419392202089544[75] = 0;
   out_284419392202089544[76] = 1;
   out_284419392202089544[77] = 0;
   out_284419392202089544[78] = 0;
   out_284419392202089544[79] = 0;
   out_284419392202089544[80] = 0;
   out_284419392202089544[81] = 0;
   out_284419392202089544[82] = 0;
   out_284419392202089544[83] = 0;
   out_284419392202089544[84] = 0;
   out_284419392202089544[85] = dt;
   out_284419392202089544[86] = 0;
   out_284419392202089544[87] = 0;
   out_284419392202089544[88] = 0;
   out_284419392202089544[89] = 0;
   out_284419392202089544[90] = 0;
   out_284419392202089544[91] = 0;
   out_284419392202089544[92] = 0;
   out_284419392202089544[93] = 0;
   out_284419392202089544[94] = 0;
   out_284419392202089544[95] = 1;
   out_284419392202089544[96] = 0;
   out_284419392202089544[97] = 0;
   out_284419392202089544[98] = 0;
   out_284419392202089544[99] = 0;
   out_284419392202089544[100] = 0;
   out_284419392202089544[101] = 0;
   out_284419392202089544[102] = 0;
   out_284419392202089544[103] = 0;
   out_284419392202089544[104] = dt;
   out_284419392202089544[105] = 0;
   out_284419392202089544[106] = 0;
   out_284419392202089544[107] = 0;
   out_284419392202089544[108] = 0;
   out_284419392202089544[109] = 0;
   out_284419392202089544[110] = 0;
   out_284419392202089544[111] = 0;
   out_284419392202089544[112] = 0;
   out_284419392202089544[113] = 0;
   out_284419392202089544[114] = 1;
   out_284419392202089544[115] = 0;
   out_284419392202089544[116] = 0;
   out_284419392202089544[117] = 0;
   out_284419392202089544[118] = 0;
   out_284419392202089544[119] = 0;
   out_284419392202089544[120] = 0;
   out_284419392202089544[121] = 0;
   out_284419392202089544[122] = 0;
   out_284419392202089544[123] = 0;
   out_284419392202089544[124] = 0;
   out_284419392202089544[125] = 0;
   out_284419392202089544[126] = 0;
   out_284419392202089544[127] = 0;
   out_284419392202089544[128] = 0;
   out_284419392202089544[129] = 0;
   out_284419392202089544[130] = 0;
   out_284419392202089544[131] = 0;
   out_284419392202089544[132] = 0;
   out_284419392202089544[133] = 1;
   out_284419392202089544[134] = 0;
   out_284419392202089544[135] = 0;
   out_284419392202089544[136] = 0;
   out_284419392202089544[137] = 0;
   out_284419392202089544[138] = 0;
   out_284419392202089544[139] = 0;
   out_284419392202089544[140] = 0;
   out_284419392202089544[141] = 0;
   out_284419392202089544[142] = 0;
   out_284419392202089544[143] = 0;
   out_284419392202089544[144] = 0;
   out_284419392202089544[145] = 0;
   out_284419392202089544[146] = 0;
   out_284419392202089544[147] = 0;
   out_284419392202089544[148] = 0;
   out_284419392202089544[149] = 0;
   out_284419392202089544[150] = 0;
   out_284419392202089544[151] = 0;
   out_284419392202089544[152] = 1;
   out_284419392202089544[153] = 0;
   out_284419392202089544[154] = 0;
   out_284419392202089544[155] = 0;
   out_284419392202089544[156] = 0;
   out_284419392202089544[157] = 0;
   out_284419392202089544[158] = 0;
   out_284419392202089544[159] = 0;
   out_284419392202089544[160] = 0;
   out_284419392202089544[161] = 0;
   out_284419392202089544[162] = 0;
   out_284419392202089544[163] = 0;
   out_284419392202089544[164] = 0;
   out_284419392202089544[165] = 0;
   out_284419392202089544[166] = 0;
   out_284419392202089544[167] = 0;
   out_284419392202089544[168] = 0;
   out_284419392202089544[169] = 0;
   out_284419392202089544[170] = 0;
   out_284419392202089544[171] = 1;
   out_284419392202089544[172] = 0;
   out_284419392202089544[173] = 0;
   out_284419392202089544[174] = 0;
   out_284419392202089544[175] = 0;
   out_284419392202089544[176] = 0;
   out_284419392202089544[177] = 0;
   out_284419392202089544[178] = 0;
   out_284419392202089544[179] = 0;
   out_284419392202089544[180] = 0;
   out_284419392202089544[181] = 0;
   out_284419392202089544[182] = 0;
   out_284419392202089544[183] = 0;
   out_284419392202089544[184] = 0;
   out_284419392202089544[185] = 0;
   out_284419392202089544[186] = 0;
   out_284419392202089544[187] = 0;
   out_284419392202089544[188] = 0;
   out_284419392202089544[189] = 0;
   out_284419392202089544[190] = 1;
   out_284419392202089544[191] = 0;
   out_284419392202089544[192] = 0;
   out_284419392202089544[193] = 0;
   out_284419392202089544[194] = 0;
   out_284419392202089544[195] = 0;
   out_284419392202089544[196] = 0;
   out_284419392202089544[197] = 0;
   out_284419392202089544[198] = 0;
   out_284419392202089544[199] = 0;
   out_284419392202089544[200] = 0;
   out_284419392202089544[201] = 0;
   out_284419392202089544[202] = 0;
   out_284419392202089544[203] = 0;
   out_284419392202089544[204] = 0;
   out_284419392202089544[205] = 0;
   out_284419392202089544[206] = 0;
   out_284419392202089544[207] = 0;
   out_284419392202089544[208] = 0;
   out_284419392202089544[209] = 1;
   out_284419392202089544[210] = 0;
   out_284419392202089544[211] = 0;
   out_284419392202089544[212] = 0;
   out_284419392202089544[213] = 0;
   out_284419392202089544[214] = 0;
   out_284419392202089544[215] = 0;
   out_284419392202089544[216] = 0;
   out_284419392202089544[217] = 0;
   out_284419392202089544[218] = 0;
   out_284419392202089544[219] = 0;
   out_284419392202089544[220] = 0;
   out_284419392202089544[221] = 0;
   out_284419392202089544[222] = 0;
   out_284419392202089544[223] = 0;
   out_284419392202089544[224] = 0;
   out_284419392202089544[225] = 0;
   out_284419392202089544[226] = 0;
   out_284419392202089544[227] = 0;
   out_284419392202089544[228] = 1;
   out_284419392202089544[229] = 0;
   out_284419392202089544[230] = 0;
   out_284419392202089544[231] = 0;
   out_284419392202089544[232] = 0;
   out_284419392202089544[233] = 0;
   out_284419392202089544[234] = 0;
   out_284419392202089544[235] = 0;
   out_284419392202089544[236] = 0;
   out_284419392202089544[237] = 0;
   out_284419392202089544[238] = 0;
   out_284419392202089544[239] = 0;
   out_284419392202089544[240] = 0;
   out_284419392202089544[241] = 0;
   out_284419392202089544[242] = 0;
   out_284419392202089544[243] = 0;
   out_284419392202089544[244] = 0;
   out_284419392202089544[245] = 0;
   out_284419392202089544[246] = 0;
   out_284419392202089544[247] = 1;
   out_284419392202089544[248] = 0;
   out_284419392202089544[249] = 0;
   out_284419392202089544[250] = 0;
   out_284419392202089544[251] = 0;
   out_284419392202089544[252] = 0;
   out_284419392202089544[253] = 0;
   out_284419392202089544[254] = 0;
   out_284419392202089544[255] = 0;
   out_284419392202089544[256] = 0;
   out_284419392202089544[257] = 0;
   out_284419392202089544[258] = 0;
   out_284419392202089544[259] = 0;
   out_284419392202089544[260] = 0;
   out_284419392202089544[261] = 0;
   out_284419392202089544[262] = 0;
   out_284419392202089544[263] = 0;
   out_284419392202089544[264] = 0;
   out_284419392202089544[265] = 0;
   out_284419392202089544[266] = 1;
   out_284419392202089544[267] = 0;
   out_284419392202089544[268] = 0;
   out_284419392202089544[269] = 0;
   out_284419392202089544[270] = 0;
   out_284419392202089544[271] = 0;
   out_284419392202089544[272] = 0;
   out_284419392202089544[273] = 0;
   out_284419392202089544[274] = 0;
   out_284419392202089544[275] = 0;
   out_284419392202089544[276] = 0;
   out_284419392202089544[277] = 0;
   out_284419392202089544[278] = 0;
   out_284419392202089544[279] = 0;
   out_284419392202089544[280] = 0;
   out_284419392202089544[281] = 0;
   out_284419392202089544[282] = 0;
   out_284419392202089544[283] = 0;
   out_284419392202089544[284] = 0;
   out_284419392202089544[285] = 1;
   out_284419392202089544[286] = 0;
   out_284419392202089544[287] = 0;
   out_284419392202089544[288] = 0;
   out_284419392202089544[289] = 0;
   out_284419392202089544[290] = 0;
   out_284419392202089544[291] = 0;
   out_284419392202089544[292] = 0;
   out_284419392202089544[293] = 0;
   out_284419392202089544[294] = 0;
   out_284419392202089544[295] = 0;
   out_284419392202089544[296] = 0;
   out_284419392202089544[297] = 0;
   out_284419392202089544[298] = 0;
   out_284419392202089544[299] = 0;
   out_284419392202089544[300] = 0;
   out_284419392202089544[301] = 0;
   out_284419392202089544[302] = 0;
   out_284419392202089544[303] = 0;
   out_284419392202089544[304] = 1;
   out_284419392202089544[305] = 0;
   out_284419392202089544[306] = 0;
   out_284419392202089544[307] = 0;
   out_284419392202089544[308] = 0;
   out_284419392202089544[309] = 0;
   out_284419392202089544[310] = 0;
   out_284419392202089544[311] = 0;
   out_284419392202089544[312] = 0;
   out_284419392202089544[313] = 0;
   out_284419392202089544[314] = 0;
   out_284419392202089544[315] = 0;
   out_284419392202089544[316] = 0;
   out_284419392202089544[317] = 0;
   out_284419392202089544[318] = 0;
   out_284419392202089544[319] = 0;
   out_284419392202089544[320] = 0;
   out_284419392202089544[321] = 0;
   out_284419392202089544[322] = 0;
   out_284419392202089544[323] = 1;
}
void h_4(double *state, double *unused, double *out_3919461643364784045) {
   out_3919461643364784045[0] = state[6] + state[9];
   out_3919461643364784045[1] = state[7] + state[10];
   out_3919461643364784045[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_2751577982536599511) {
   out_2751577982536599511[0] = 0;
   out_2751577982536599511[1] = 0;
   out_2751577982536599511[2] = 0;
   out_2751577982536599511[3] = 0;
   out_2751577982536599511[4] = 0;
   out_2751577982536599511[5] = 0;
   out_2751577982536599511[6] = 1;
   out_2751577982536599511[7] = 0;
   out_2751577982536599511[8] = 0;
   out_2751577982536599511[9] = 1;
   out_2751577982536599511[10] = 0;
   out_2751577982536599511[11] = 0;
   out_2751577982536599511[12] = 0;
   out_2751577982536599511[13] = 0;
   out_2751577982536599511[14] = 0;
   out_2751577982536599511[15] = 0;
   out_2751577982536599511[16] = 0;
   out_2751577982536599511[17] = 0;
   out_2751577982536599511[18] = 0;
   out_2751577982536599511[19] = 0;
   out_2751577982536599511[20] = 0;
   out_2751577982536599511[21] = 0;
   out_2751577982536599511[22] = 0;
   out_2751577982536599511[23] = 0;
   out_2751577982536599511[24] = 0;
   out_2751577982536599511[25] = 1;
   out_2751577982536599511[26] = 0;
   out_2751577982536599511[27] = 0;
   out_2751577982536599511[28] = 1;
   out_2751577982536599511[29] = 0;
   out_2751577982536599511[30] = 0;
   out_2751577982536599511[31] = 0;
   out_2751577982536599511[32] = 0;
   out_2751577982536599511[33] = 0;
   out_2751577982536599511[34] = 0;
   out_2751577982536599511[35] = 0;
   out_2751577982536599511[36] = 0;
   out_2751577982536599511[37] = 0;
   out_2751577982536599511[38] = 0;
   out_2751577982536599511[39] = 0;
   out_2751577982536599511[40] = 0;
   out_2751577982536599511[41] = 0;
   out_2751577982536599511[42] = 0;
   out_2751577982536599511[43] = 0;
   out_2751577982536599511[44] = 1;
   out_2751577982536599511[45] = 0;
   out_2751577982536599511[46] = 0;
   out_2751577982536599511[47] = 1;
   out_2751577982536599511[48] = 0;
   out_2751577982536599511[49] = 0;
   out_2751577982536599511[50] = 0;
   out_2751577982536599511[51] = 0;
   out_2751577982536599511[52] = 0;
   out_2751577982536599511[53] = 0;
}
void h_10(double *state, double *unused, double *out_5937450005415768379) {
   out_5937450005415768379[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_5937450005415768379[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_5937450005415768379[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_9169829939804023644) {
   out_9169829939804023644[0] = 0;
   out_9169829939804023644[1] = 9.8100000000000005*cos(state[1]);
   out_9169829939804023644[2] = 0;
   out_9169829939804023644[3] = 0;
   out_9169829939804023644[4] = -state[8];
   out_9169829939804023644[5] = state[7];
   out_9169829939804023644[6] = 0;
   out_9169829939804023644[7] = state[5];
   out_9169829939804023644[8] = -state[4];
   out_9169829939804023644[9] = 0;
   out_9169829939804023644[10] = 0;
   out_9169829939804023644[11] = 0;
   out_9169829939804023644[12] = 1;
   out_9169829939804023644[13] = 0;
   out_9169829939804023644[14] = 0;
   out_9169829939804023644[15] = 1;
   out_9169829939804023644[16] = 0;
   out_9169829939804023644[17] = 0;
   out_9169829939804023644[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_9169829939804023644[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_9169829939804023644[20] = 0;
   out_9169829939804023644[21] = state[8];
   out_9169829939804023644[22] = 0;
   out_9169829939804023644[23] = -state[6];
   out_9169829939804023644[24] = -state[5];
   out_9169829939804023644[25] = 0;
   out_9169829939804023644[26] = state[3];
   out_9169829939804023644[27] = 0;
   out_9169829939804023644[28] = 0;
   out_9169829939804023644[29] = 0;
   out_9169829939804023644[30] = 0;
   out_9169829939804023644[31] = 1;
   out_9169829939804023644[32] = 0;
   out_9169829939804023644[33] = 0;
   out_9169829939804023644[34] = 1;
   out_9169829939804023644[35] = 0;
   out_9169829939804023644[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_9169829939804023644[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_9169829939804023644[38] = 0;
   out_9169829939804023644[39] = -state[7];
   out_9169829939804023644[40] = state[6];
   out_9169829939804023644[41] = 0;
   out_9169829939804023644[42] = state[4];
   out_9169829939804023644[43] = -state[3];
   out_9169829939804023644[44] = 0;
   out_9169829939804023644[45] = 0;
   out_9169829939804023644[46] = 0;
   out_9169829939804023644[47] = 0;
   out_9169829939804023644[48] = 0;
   out_9169829939804023644[49] = 0;
   out_9169829939804023644[50] = 1;
   out_9169829939804023644[51] = 0;
   out_9169829939804023644[52] = 0;
   out_9169829939804023644[53] = 1;
}
void h_13(double *state, double *unused, double *out_1237041105437169656) {
   out_1237041105437169656[0] = state[3];
   out_1237041105437169656[1] = state[4];
   out_1237041105437169656[2] = state[5];
}
void H_13(double *state, double *unused, double *out_5963851807868932312) {
   out_5963851807868932312[0] = 0;
   out_5963851807868932312[1] = 0;
   out_5963851807868932312[2] = 0;
   out_5963851807868932312[3] = 1;
   out_5963851807868932312[4] = 0;
   out_5963851807868932312[5] = 0;
   out_5963851807868932312[6] = 0;
   out_5963851807868932312[7] = 0;
   out_5963851807868932312[8] = 0;
   out_5963851807868932312[9] = 0;
   out_5963851807868932312[10] = 0;
   out_5963851807868932312[11] = 0;
   out_5963851807868932312[12] = 0;
   out_5963851807868932312[13] = 0;
   out_5963851807868932312[14] = 0;
   out_5963851807868932312[15] = 0;
   out_5963851807868932312[16] = 0;
   out_5963851807868932312[17] = 0;
   out_5963851807868932312[18] = 0;
   out_5963851807868932312[19] = 0;
   out_5963851807868932312[20] = 0;
   out_5963851807868932312[21] = 0;
   out_5963851807868932312[22] = 1;
   out_5963851807868932312[23] = 0;
   out_5963851807868932312[24] = 0;
   out_5963851807868932312[25] = 0;
   out_5963851807868932312[26] = 0;
   out_5963851807868932312[27] = 0;
   out_5963851807868932312[28] = 0;
   out_5963851807868932312[29] = 0;
   out_5963851807868932312[30] = 0;
   out_5963851807868932312[31] = 0;
   out_5963851807868932312[32] = 0;
   out_5963851807868932312[33] = 0;
   out_5963851807868932312[34] = 0;
   out_5963851807868932312[35] = 0;
   out_5963851807868932312[36] = 0;
   out_5963851807868932312[37] = 0;
   out_5963851807868932312[38] = 0;
   out_5963851807868932312[39] = 0;
   out_5963851807868932312[40] = 0;
   out_5963851807868932312[41] = 1;
   out_5963851807868932312[42] = 0;
   out_5963851807868932312[43] = 0;
   out_5963851807868932312[44] = 0;
   out_5963851807868932312[45] = 0;
   out_5963851807868932312[46] = 0;
   out_5963851807868932312[47] = 0;
   out_5963851807868932312[48] = 0;
   out_5963851807868932312[49] = 0;
   out_5963851807868932312[50] = 0;
   out_5963851807868932312[51] = 0;
   out_5963851807868932312[52] = 0;
   out_5963851807868932312[53] = 0;
}
void h_14(double *state, double *unused, double *out_5217098553752413804) {
   out_5217098553752413804[0] = state[6];
   out_5217098553752413804[1] = state[7];
   out_5217098553752413804[2] = state[8];
}
void H_14(double *state, double *unused, double *out_6714818838876084040) {
   out_6714818838876084040[0] = 0;
   out_6714818838876084040[1] = 0;
   out_6714818838876084040[2] = 0;
   out_6714818838876084040[3] = 0;
   out_6714818838876084040[4] = 0;
   out_6714818838876084040[5] = 0;
   out_6714818838876084040[6] = 1;
   out_6714818838876084040[7] = 0;
   out_6714818838876084040[8] = 0;
   out_6714818838876084040[9] = 0;
   out_6714818838876084040[10] = 0;
   out_6714818838876084040[11] = 0;
   out_6714818838876084040[12] = 0;
   out_6714818838876084040[13] = 0;
   out_6714818838876084040[14] = 0;
   out_6714818838876084040[15] = 0;
   out_6714818838876084040[16] = 0;
   out_6714818838876084040[17] = 0;
   out_6714818838876084040[18] = 0;
   out_6714818838876084040[19] = 0;
   out_6714818838876084040[20] = 0;
   out_6714818838876084040[21] = 0;
   out_6714818838876084040[22] = 0;
   out_6714818838876084040[23] = 0;
   out_6714818838876084040[24] = 0;
   out_6714818838876084040[25] = 1;
   out_6714818838876084040[26] = 0;
   out_6714818838876084040[27] = 0;
   out_6714818838876084040[28] = 0;
   out_6714818838876084040[29] = 0;
   out_6714818838876084040[30] = 0;
   out_6714818838876084040[31] = 0;
   out_6714818838876084040[32] = 0;
   out_6714818838876084040[33] = 0;
   out_6714818838876084040[34] = 0;
   out_6714818838876084040[35] = 0;
   out_6714818838876084040[36] = 0;
   out_6714818838876084040[37] = 0;
   out_6714818838876084040[38] = 0;
   out_6714818838876084040[39] = 0;
   out_6714818838876084040[40] = 0;
   out_6714818838876084040[41] = 0;
   out_6714818838876084040[42] = 0;
   out_6714818838876084040[43] = 0;
   out_6714818838876084040[44] = 1;
   out_6714818838876084040[45] = 0;
   out_6714818838876084040[46] = 0;
   out_6714818838876084040[47] = 0;
   out_6714818838876084040[48] = 0;
   out_6714818838876084040[49] = 0;
   out_6714818838876084040[50] = 0;
   out_6714818838876084040[51] = 0;
   out_6714818838876084040[52] = 0;
   out_6714818838876084040[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_3237550773111334520) {
  err_fun(nom_x, delta_x, out_3237550773111334520);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_3063973759008196969) {
  inv_err_fun(nom_x, true_x, out_3063973759008196969);
}
void pose_H_mod_fun(double *state, double *out_6750804425115130763) {
  H_mod_fun(state, out_6750804425115130763);
}
void pose_f_fun(double *state, double dt, double *out_6512684348627369644) {
  f_fun(state,  dt, out_6512684348627369644);
}
void pose_F_fun(double *state, double dt, double *out_284419392202089544) {
  F_fun(state,  dt, out_284419392202089544);
}
void pose_h_4(double *state, double *unused, double *out_3919461643364784045) {
  h_4(state, unused, out_3919461643364784045);
}
void pose_H_4(double *state, double *unused, double *out_2751577982536599511) {
  H_4(state, unused, out_2751577982536599511);
}
void pose_h_10(double *state, double *unused, double *out_5937450005415768379) {
  h_10(state, unused, out_5937450005415768379);
}
void pose_H_10(double *state, double *unused, double *out_9169829939804023644) {
  H_10(state, unused, out_9169829939804023644);
}
void pose_h_13(double *state, double *unused, double *out_1237041105437169656) {
  h_13(state, unused, out_1237041105437169656);
}
void pose_H_13(double *state, double *unused, double *out_5963851807868932312) {
  H_13(state, unused, out_5963851807868932312);
}
void pose_h_14(double *state, double *unused, double *out_5217098553752413804) {
  h_14(state, unused, out_5217098553752413804);
}
void pose_H_14(double *state, double *unused, double *out_6714818838876084040) {
  H_14(state, unused, out_6714818838876084040);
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
