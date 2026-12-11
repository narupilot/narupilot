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
void err_fun(double *nom_x, double *delta_x, double *out_6183796699544871779) {
   out_6183796699544871779[0] = delta_x[0] + nom_x[0];
   out_6183796699544871779[1] = delta_x[1] + nom_x[1];
   out_6183796699544871779[2] = delta_x[2] + nom_x[2];
   out_6183796699544871779[3] = delta_x[3] + nom_x[3];
   out_6183796699544871779[4] = delta_x[4] + nom_x[4];
   out_6183796699544871779[5] = delta_x[5] + nom_x[5];
   out_6183796699544871779[6] = delta_x[6] + nom_x[6];
   out_6183796699544871779[7] = delta_x[7] + nom_x[7];
   out_6183796699544871779[8] = delta_x[8] + nom_x[8];
   out_6183796699544871779[9] = delta_x[9] + nom_x[9];
   out_6183796699544871779[10] = delta_x[10] + nom_x[10];
   out_6183796699544871779[11] = delta_x[11] + nom_x[11];
   out_6183796699544871779[12] = delta_x[12] + nom_x[12];
   out_6183796699544871779[13] = delta_x[13] + nom_x[13];
   out_6183796699544871779[14] = delta_x[14] + nom_x[14];
   out_6183796699544871779[15] = delta_x[15] + nom_x[15];
   out_6183796699544871779[16] = delta_x[16] + nom_x[16];
   out_6183796699544871779[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_2133679636927199807) {
   out_2133679636927199807[0] = -nom_x[0] + true_x[0];
   out_2133679636927199807[1] = -nom_x[1] + true_x[1];
   out_2133679636927199807[2] = -nom_x[2] + true_x[2];
   out_2133679636927199807[3] = -nom_x[3] + true_x[3];
   out_2133679636927199807[4] = -nom_x[4] + true_x[4];
   out_2133679636927199807[5] = -nom_x[5] + true_x[5];
   out_2133679636927199807[6] = -nom_x[6] + true_x[6];
   out_2133679636927199807[7] = -nom_x[7] + true_x[7];
   out_2133679636927199807[8] = -nom_x[8] + true_x[8];
   out_2133679636927199807[9] = -nom_x[9] + true_x[9];
   out_2133679636927199807[10] = -nom_x[10] + true_x[10];
   out_2133679636927199807[11] = -nom_x[11] + true_x[11];
   out_2133679636927199807[12] = -nom_x[12] + true_x[12];
   out_2133679636927199807[13] = -nom_x[13] + true_x[13];
   out_2133679636927199807[14] = -nom_x[14] + true_x[14];
   out_2133679636927199807[15] = -nom_x[15] + true_x[15];
   out_2133679636927199807[16] = -nom_x[16] + true_x[16];
   out_2133679636927199807[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_4163772747828227652) {
   out_4163772747828227652[0] = 1.0;
   out_4163772747828227652[1] = 0.0;
   out_4163772747828227652[2] = 0.0;
   out_4163772747828227652[3] = 0.0;
   out_4163772747828227652[4] = 0.0;
   out_4163772747828227652[5] = 0.0;
   out_4163772747828227652[6] = 0.0;
   out_4163772747828227652[7] = 0.0;
   out_4163772747828227652[8] = 0.0;
   out_4163772747828227652[9] = 0.0;
   out_4163772747828227652[10] = 0.0;
   out_4163772747828227652[11] = 0.0;
   out_4163772747828227652[12] = 0.0;
   out_4163772747828227652[13] = 0.0;
   out_4163772747828227652[14] = 0.0;
   out_4163772747828227652[15] = 0.0;
   out_4163772747828227652[16] = 0.0;
   out_4163772747828227652[17] = 0.0;
   out_4163772747828227652[18] = 0.0;
   out_4163772747828227652[19] = 1.0;
   out_4163772747828227652[20] = 0.0;
   out_4163772747828227652[21] = 0.0;
   out_4163772747828227652[22] = 0.0;
   out_4163772747828227652[23] = 0.0;
   out_4163772747828227652[24] = 0.0;
   out_4163772747828227652[25] = 0.0;
   out_4163772747828227652[26] = 0.0;
   out_4163772747828227652[27] = 0.0;
   out_4163772747828227652[28] = 0.0;
   out_4163772747828227652[29] = 0.0;
   out_4163772747828227652[30] = 0.0;
   out_4163772747828227652[31] = 0.0;
   out_4163772747828227652[32] = 0.0;
   out_4163772747828227652[33] = 0.0;
   out_4163772747828227652[34] = 0.0;
   out_4163772747828227652[35] = 0.0;
   out_4163772747828227652[36] = 0.0;
   out_4163772747828227652[37] = 0.0;
   out_4163772747828227652[38] = 1.0;
   out_4163772747828227652[39] = 0.0;
   out_4163772747828227652[40] = 0.0;
   out_4163772747828227652[41] = 0.0;
   out_4163772747828227652[42] = 0.0;
   out_4163772747828227652[43] = 0.0;
   out_4163772747828227652[44] = 0.0;
   out_4163772747828227652[45] = 0.0;
   out_4163772747828227652[46] = 0.0;
   out_4163772747828227652[47] = 0.0;
   out_4163772747828227652[48] = 0.0;
   out_4163772747828227652[49] = 0.0;
   out_4163772747828227652[50] = 0.0;
   out_4163772747828227652[51] = 0.0;
   out_4163772747828227652[52] = 0.0;
   out_4163772747828227652[53] = 0.0;
   out_4163772747828227652[54] = 0.0;
   out_4163772747828227652[55] = 0.0;
   out_4163772747828227652[56] = 0.0;
   out_4163772747828227652[57] = 1.0;
   out_4163772747828227652[58] = 0.0;
   out_4163772747828227652[59] = 0.0;
   out_4163772747828227652[60] = 0.0;
   out_4163772747828227652[61] = 0.0;
   out_4163772747828227652[62] = 0.0;
   out_4163772747828227652[63] = 0.0;
   out_4163772747828227652[64] = 0.0;
   out_4163772747828227652[65] = 0.0;
   out_4163772747828227652[66] = 0.0;
   out_4163772747828227652[67] = 0.0;
   out_4163772747828227652[68] = 0.0;
   out_4163772747828227652[69] = 0.0;
   out_4163772747828227652[70] = 0.0;
   out_4163772747828227652[71] = 0.0;
   out_4163772747828227652[72] = 0.0;
   out_4163772747828227652[73] = 0.0;
   out_4163772747828227652[74] = 0.0;
   out_4163772747828227652[75] = 0.0;
   out_4163772747828227652[76] = 1.0;
   out_4163772747828227652[77] = 0.0;
   out_4163772747828227652[78] = 0.0;
   out_4163772747828227652[79] = 0.0;
   out_4163772747828227652[80] = 0.0;
   out_4163772747828227652[81] = 0.0;
   out_4163772747828227652[82] = 0.0;
   out_4163772747828227652[83] = 0.0;
   out_4163772747828227652[84] = 0.0;
   out_4163772747828227652[85] = 0.0;
   out_4163772747828227652[86] = 0.0;
   out_4163772747828227652[87] = 0.0;
   out_4163772747828227652[88] = 0.0;
   out_4163772747828227652[89] = 0.0;
   out_4163772747828227652[90] = 0.0;
   out_4163772747828227652[91] = 0.0;
   out_4163772747828227652[92] = 0.0;
   out_4163772747828227652[93] = 0.0;
   out_4163772747828227652[94] = 0.0;
   out_4163772747828227652[95] = 1.0;
   out_4163772747828227652[96] = 0.0;
   out_4163772747828227652[97] = 0.0;
   out_4163772747828227652[98] = 0.0;
   out_4163772747828227652[99] = 0.0;
   out_4163772747828227652[100] = 0.0;
   out_4163772747828227652[101] = 0.0;
   out_4163772747828227652[102] = 0.0;
   out_4163772747828227652[103] = 0.0;
   out_4163772747828227652[104] = 0.0;
   out_4163772747828227652[105] = 0.0;
   out_4163772747828227652[106] = 0.0;
   out_4163772747828227652[107] = 0.0;
   out_4163772747828227652[108] = 0.0;
   out_4163772747828227652[109] = 0.0;
   out_4163772747828227652[110] = 0.0;
   out_4163772747828227652[111] = 0.0;
   out_4163772747828227652[112] = 0.0;
   out_4163772747828227652[113] = 0.0;
   out_4163772747828227652[114] = 1.0;
   out_4163772747828227652[115] = 0.0;
   out_4163772747828227652[116] = 0.0;
   out_4163772747828227652[117] = 0.0;
   out_4163772747828227652[118] = 0.0;
   out_4163772747828227652[119] = 0.0;
   out_4163772747828227652[120] = 0.0;
   out_4163772747828227652[121] = 0.0;
   out_4163772747828227652[122] = 0.0;
   out_4163772747828227652[123] = 0.0;
   out_4163772747828227652[124] = 0.0;
   out_4163772747828227652[125] = 0.0;
   out_4163772747828227652[126] = 0.0;
   out_4163772747828227652[127] = 0.0;
   out_4163772747828227652[128] = 0.0;
   out_4163772747828227652[129] = 0.0;
   out_4163772747828227652[130] = 0.0;
   out_4163772747828227652[131] = 0.0;
   out_4163772747828227652[132] = 0.0;
   out_4163772747828227652[133] = 1.0;
   out_4163772747828227652[134] = 0.0;
   out_4163772747828227652[135] = 0.0;
   out_4163772747828227652[136] = 0.0;
   out_4163772747828227652[137] = 0.0;
   out_4163772747828227652[138] = 0.0;
   out_4163772747828227652[139] = 0.0;
   out_4163772747828227652[140] = 0.0;
   out_4163772747828227652[141] = 0.0;
   out_4163772747828227652[142] = 0.0;
   out_4163772747828227652[143] = 0.0;
   out_4163772747828227652[144] = 0.0;
   out_4163772747828227652[145] = 0.0;
   out_4163772747828227652[146] = 0.0;
   out_4163772747828227652[147] = 0.0;
   out_4163772747828227652[148] = 0.0;
   out_4163772747828227652[149] = 0.0;
   out_4163772747828227652[150] = 0.0;
   out_4163772747828227652[151] = 0.0;
   out_4163772747828227652[152] = 1.0;
   out_4163772747828227652[153] = 0.0;
   out_4163772747828227652[154] = 0.0;
   out_4163772747828227652[155] = 0.0;
   out_4163772747828227652[156] = 0.0;
   out_4163772747828227652[157] = 0.0;
   out_4163772747828227652[158] = 0.0;
   out_4163772747828227652[159] = 0.0;
   out_4163772747828227652[160] = 0.0;
   out_4163772747828227652[161] = 0.0;
   out_4163772747828227652[162] = 0.0;
   out_4163772747828227652[163] = 0.0;
   out_4163772747828227652[164] = 0.0;
   out_4163772747828227652[165] = 0.0;
   out_4163772747828227652[166] = 0.0;
   out_4163772747828227652[167] = 0.0;
   out_4163772747828227652[168] = 0.0;
   out_4163772747828227652[169] = 0.0;
   out_4163772747828227652[170] = 0.0;
   out_4163772747828227652[171] = 1.0;
   out_4163772747828227652[172] = 0.0;
   out_4163772747828227652[173] = 0.0;
   out_4163772747828227652[174] = 0.0;
   out_4163772747828227652[175] = 0.0;
   out_4163772747828227652[176] = 0.0;
   out_4163772747828227652[177] = 0.0;
   out_4163772747828227652[178] = 0.0;
   out_4163772747828227652[179] = 0.0;
   out_4163772747828227652[180] = 0.0;
   out_4163772747828227652[181] = 0.0;
   out_4163772747828227652[182] = 0.0;
   out_4163772747828227652[183] = 0.0;
   out_4163772747828227652[184] = 0.0;
   out_4163772747828227652[185] = 0.0;
   out_4163772747828227652[186] = 0.0;
   out_4163772747828227652[187] = 0.0;
   out_4163772747828227652[188] = 0.0;
   out_4163772747828227652[189] = 0.0;
   out_4163772747828227652[190] = 1.0;
   out_4163772747828227652[191] = 0.0;
   out_4163772747828227652[192] = 0.0;
   out_4163772747828227652[193] = 0.0;
   out_4163772747828227652[194] = 0.0;
   out_4163772747828227652[195] = 0.0;
   out_4163772747828227652[196] = 0.0;
   out_4163772747828227652[197] = 0.0;
   out_4163772747828227652[198] = 0.0;
   out_4163772747828227652[199] = 0.0;
   out_4163772747828227652[200] = 0.0;
   out_4163772747828227652[201] = 0.0;
   out_4163772747828227652[202] = 0.0;
   out_4163772747828227652[203] = 0.0;
   out_4163772747828227652[204] = 0.0;
   out_4163772747828227652[205] = 0.0;
   out_4163772747828227652[206] = 0.0;
   out_4163772747828227652[207] = 0.0;
   out_4163772747828227652[208] = 0.0;
   out_4163772747828227652[209] = 1.0;
   out_4163772747828227652[210] = 0.0;
   out_4163772747828227652[211] = 0.0;
   out_4163772747828227652[212] = 0.0;
   out_4163772747828227652[213] = 0.0;
   out_4163772747828227652[214] = 0.0;
   out_4163772747828227652[215] = 0.0;
   out_4163772747828227652[216] = 0.0;
   out_4163772747828227652[217] = 0.0;
   out_4163772747828227652[218] = 0.0;
   out_4163772747828227652[219] = 0.0;
   out_4163772747828227652[220] = 0.0;
   out_4163772747828227652[221] = 0.0;
   out_4163772747828227652[222] = 0.0;
   out_4163772747828227652[223] = 0.0;
   out_4163772747828227652[224] = 0.0;
   out_4163772747828227652[225] = 0.0;
   out_4163772747828227652[226] = 0.0;
   out_4163772747828227652[227] = 0.0;
   out_4163772747828227652[228] = 1.0;
   out_4163772747828227652[229] = 0.0;
   out_4163772747828227652[230] = 0.0;
   out_4163772747828227652[231] = 0.0;
   out_4163772747828227652[232] = 0.0;
   out_4163772747828227652[233] = 0.0;
   out_4163772747828227652[234] = 0.0;
   out_4163772747828227652[235] = 0.0;
   out_4163772747828227652[236] = 0.0;
   out_4163772747828227652[237] = 0.0;
   out_4163772747828227652[238] = 0.0;
   out_4163772747828227652[239] = 0.0;
   out_4163772747828227652[240] = 0.0;
   out_4163772747828227652[241] = 0.0;
   out_4163772747828227652[242] = 0.0;
   out_4163772747828227652[243] = 0.0;
   out_4163772747828227652[244] = 0.0;
   out_4163772747828227652[245] = 0.0;
   out_4163772747828227652[246] = 0.0;
   out_4163772747828227652[247] = 1.0;
   out_4163772747828227652[248] = 0.0;
   out_4163772747828227652[249] = 0.0;
   out_4163772747828227652[250] = 0.0;
   out_4163772747828227652[251] = 0.0;
   out_4163772747828227652[252] = 0.0;
   out_4163772747828227652[253] = 0.0;
   out_4163772747828227652[254] = 0.0;
   out_4163772747828227652[255] = 0.0;
   out_4163772747828227652[256] = 0.0;
   out_4163772747828227652[257] = 0.0;
   out_4163772747828227652[258] = 0.0;
   out_4163772747828227652[259] = 0.0;
   out_4163772747828227652[260] = 0.0;
   out_4163772747828227652[261] = 0.0;
   out_4163772747828227652[262] = 0.0;
   out_4163772747828227652[263] = 0.0;
   out_4163772747828227652[264] = 0.0;
   out_4163772747828227652[265] = 0.0;
   out_4163772747828227652[266] = 1.0;
   out_4163772747828227652[267] = 0.0;
   out_4163772747828227652[268] = 0.0;
   out_4163772747828227652[269] = 0.0;
   out_4163772747828227652[270] = 0.0;
   out_4163772747828227652[271] = 0.0;
   out_4163772747828227652[272] = 0.0;
   out_4163772747828227652[273] = 0.0;
   out_4163772747828227652[274] = 0.0;
   out_4163772747828227652[275] = 0.0;
   out_4163772747828227652[276] = 0.0;
   out_4163772747828227652[277] = 0.0;
   out_4163772747828227652[278] = 0.0;
   out_4163772747828227652[279] = 0.0;
   out_4163772747828227652[280] = 0.0;
   out_4163772747828227652[281] = 0.0;
   out_4163772747828227652[282] = 0.0;
   out_4163772747828227652[283] = 0.0;
   out_4163772747828227652[284] = 0.0;
   out_4163772747828227652[285] = 1.0;
   out_4163772747828227652[286] = 0.0;
   out_4163772747828227652[287] = 0.0;
   out_4163772747828227652[288] = 0.0;
   out_4163772747828227652[289] = 0.0;
   out_4163772747828227652[290] = 0.0;
   out_4163772747828227652[291] = 0.0;
   out_4163772747828227652[292] = 0.0;
   out_4163772747828227652[293] = 0.0;
   out_4163772747828227652[294] = 0.0;
   out_4163772747828227652[295] = 0.0;
   out_4163772747828227652[296] = 0.0;
   out_4163772747828227652[297] = 0.0;
   out_4163772747828227652[298] = 0.0;
   out_4163772747828227652[299] = 0.0;
   out_4163772747828227652[300] = 0.0;
   out_4163772747828227652[301] = 0.0;
   out_4163772747828227652[302] = 0.0;
   out_4163772747828227652[303] = 0.0;
   out_4163772747828227652[304] = 1.0;
   out_4163772747828227652[305] = 0.0;
   out_4163772747828227652[306] = 0.0;
   out_4163772747828227652[307] = 0.0;
   out_4163772747828227652[308] = 0.0;
   out_4163772747828227652[309] = 0.0;
   out_4163772747828227652[310] = 0.0;
   out_4163772747828227652[311] = 0.0;
   out_4163772747828227652[312] = 0.0;
   out_4163772747828227652[313] = 0.0;
   out_4163772747828227652[314] = 0.0;
   out_4163772747828227652[315] = 0.0;
   out_4163772747828227652[316] = 0.0;
   out_4163772747828227652[317] = 0.0;
   out_4163772747828227652[318] = 0.0;
   out_4163772747828227652[319] = 0.0;
   out_4163772747828227652[320] = 0.0;
   out_4163772747828227652[321] = 0.0;
   out_4163772747828227652[322] = 0.0;
   out_4163772747828227652[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_7581982275064585671) {
   out_7581982275064585671[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_7581982275064585671[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_7581982275064585671[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_7581982275064585671[3] = dt*state[12] + state[3];
   out_7581982275064585671[4] = dt*state[13] + state[4];
   out_7581982275064585671[5] = dt*state[14] + state[5];
   out_7581982275064585671[6] = state[6];
   out_7581982275064585671[7] = state[7];
   out_7581982275064585671[8] = state[8];
   out_7581982275064585671[9] = state[9];
   out_7581982275064585671[10] = state[10];
   out_7581982275064585671[11] = state[11];
   out_7581982275064585671[12] = state[12];
   out_7581982275064585671[13] = state[13];
   out_7581982275064585671[14] = state[14];
   out_7581982275064585671[15] = state[15];
   out_7581982275064585671[16] = state[16];
   out_7581982275064585671[17] = state[17];
}
void F_fun(double *state, double dt, double *out_3970097750128812618) {
   out_3970097750128812618[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_3970097750128812618[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_3970097750128812618[2] = 0;
   out_3970097750128812618[3] = 0;
   out_3970097750128812618[4] = 0;
   out_3970097750128812618[5] = 0;
   out_3970097750128812618[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_3970097750128812618[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_3970097750128812618[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_3970097750128812618[9] = 0;
   out_3970097750128812618[10] = 0;
   out_3970097750128812618[11] = 0;
   out_3970097750128812618[12] = 0;
   out_3970097750128812618[13] = 0;
   out_3970097750128812618[14] = 0;
   out_3970097750128812618[15] = 0;
   out_3970097750128812618[16] = 0;
   out_3970097750128812618[17] = 0;
   out_3970097750128812618[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_3970097750128812618[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_3970097750128812618[20] = 0;
   out_3970097750128812618[21] = 0;
   out_3970097750128812618[22] = 0;
   out_3970097750128812618[23] = 0;
   out_3970097750128812618[24] = 0;
   out_3970097750128812618[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_3970097750128812618[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_3970097750128812618[27] = 0;
   out_3970097750128812618[28] = 0;
   out_3970097750128812618[29] = 0;
   out_3970097750128812618[30] = 0;
   out_3970097750128812618[31] = 0;
   out_3970097750128812618[32] = 0;
   out_3970097750128812618[33] = 0;
   out_3970097750128812618[34] = 0;
   out_3970097750128812618[35] = 0;
   out_3970097750128812618[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_3970097750128812618[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_3970097750128812618[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_3970097750128812618[39] = 0;
   out_3970097750128812618[40] = 0;
   out_3970097750128812618[41] = 0;
   out_3970097750128812618[42] = 0;
   out_3970097750128812618[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_3970097750128812618[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_3970097750128812618[45] = 0;
   out_3970097750128812618[46] = 0;
   out_3970097750128812618[47] = 0;
   out_3970097750128812618[48] = 0;
   out_3970097750128812618[49] = 0;
   out_3970097750128812618[50] = 0;
   out_3970097750128812618[51] = 0;
   out_3970097750128812618[52] = 0;
   out_3970097750128812618[53] = 0;
   out_3970097750128812618[54] = 0;
   out_3970097750128812618[55] = 0;
   out_3970097750128812618[56] = 0;
   out_3970097750128812618[57] = 1;
   out_3970097750128812618[58] = 0;
   out_3970097750128812618[59] = 0;
   out_3970097750128812618[60] = 0;
   out_3970097750128812618[61] = 0;
   out_3970097750128812618[62] = 0;
   out_3970097750128812618[63] = 0;
   out_3970097750128812618[64] = 0;
   out_3970097750128812618[65] = 0;
   out_3970097750128812618[66] = dt;
   out_3970097750128812618[67] = 0;
   out_3970097750128812618[68] = 0;
   out_3970097750128812618[69] = 0;
   out_3970097750128812618[70] = 0;
   out_3970097750128812618[71] = 0;
   out_3970097750128812618[72] = 0;
   out_3970097750128812618[73] = 0;
   out_3970097750128812618[74] = 0;
   out_3970097750128812618[75] = 0;
   out_3970097750128812618[76] = 1;
   out_3970097750128812618[77] = 0;
   out_3970097750128812618[78] = 0;
   out_3970097750128812618[79] = 0;
   out_3970097750128812618[80] = 0;
   out_3970097750128812618[81] = 0;
   out_3970097750128812618[82] = 0;
   out_3970097750128812618[83] = 0;
   out_3970097750128812618[84] = 0;
   out_3970097750128812618[85] = dt;
   out_3970097750128812618[86] = 0;
   out_3970097750128812618[87] = 0;
   out_3970097750128812618[88] = 0;
   out_3970097750128812618[89] = 0;
   out_3970097750128812618[90] = 0;
   out_3970097750128812618[91] = 0;
   out_3970097750128812618[92] = 0;
   out_3970097750128812618[93] = 0;
   out_3970097750128812618[94] = 0;
   out_3970097750128812618[95] = 1;
   out_3970097750128812618[96] = 0;
   out_3970097750128812618[97] = 0;
   out_3970097750128812618[98] = 0;
   out_3970097750128812618[99] = 0;
   out_3970097750128812618[100] = 0;
   out_3970097750128812618[101] = 0;
   out_3970097750128812618[102] = 0;
   out_3970097750128812618[103] = 0;
   out_3970097750128812618[104] = dt;
   out_3970097750128812618[105] = 0;
   out_3970097750128812618[106] = 0;
   out_3970097750128812618[107] = 0;
   out_3970097750128812618[108] = 0;
   out_3970097750128812618[109] = 0;
   out_3970097750128812618[110] = 0;
   out_3970097750128812618[111] = 0;
   out_3970097750128812618[112] = 0;
   out_3970097750128812618[113] = 0;
   out_3970097750128812618[114] = 1;
   out_3970097750128812618[115] = 0;
   out_3970097750128812618[116] = 0;
   out_3970097750128812618[117] = 0;
   out_3970097750128812618[118] = 0;
   out_3970097750128812618[119] = 0;
   out_3970097750128812618[120] = 0;
   out_3970097750128812618[121] = 0;
   out_3970097750128812618[122] = 0;
   out_3970097750128812618[123] = 0;
   out_3970097750128812618[124] = 0;
   out_3970097750128812618[125] = 0;
   out_3970097750128812618[126] = 0;
   out_3970097750128812618[127] = 0;
   out_3970097750128812618[128] = 0;
   out_3970097750128812618[129] = 0;
   out_3970097750128812618[130] = 0;
   out_3970097750128812618[131] = 0;
   out_3970097750128812618[132] = 0;
   out_3970097750128812618[133] = 1;
   out_3970097750128812618[134] = 0;
   out_3970097750128812618[135] = 0;
   out_3970097750128812618[136] = 0;
   out_3970097750128812618[137] = 0;
   out_3970097750128812618[138] = 0;
   out_3970097750128812618[139] = 0;
   out_3970097750128812618[140] = 0;
   out_3970097750128812618[141] = 0;
   out_3970097750128812618[142] = 0;
   out_3970097750128812618[143] = 0;
   out_3970097750128812618[144] = 0;
   out_3970097750128812618[145] = 0;
   out_3970097750128812618[146] = 0;
   out_3970097750128812618[147] = 0;
   out_3970097750128812618[148] = 0;
   out_3970097750128812618[149] = 0;
   out_3970097750128812618[150] = 0;
   out_3970097750128812618[151] = 0;
   out_3970097750128812618[152] = 1;
   out_3970097750128812618[153] = 0;
   out_3970097750128812618[154] = 0;
   out_3970097750128812618[155] = 0;
   out_3970097750128812618[156] = 0;
   out_3970097750128812618[157] = 0;
   out_3970097750128812618[158] = 0;
   out_3970097750128812618[159] = 0;
   out_3970097750128812618[160] = 0;
   out_3970097750128812618[161] = 0;
   out_3970097750128812618[162] = 0;
   out_3970097750128812618[163] = 0;
   out_3970097750128812618[164] = 0;
   out_3970097750128812618[165] = 0;
   out_3970097750128812618[166] = 0;
   out_3970097750128812618[167] = 0;
   out_3970097750128812618[168] = 0;
   out_3970097750128812618[169] = 0;
   out_3970097750128812618[170] = 0;
   out_3970097750128812618[171] = 1;
   out_3970097750128812618[172] = 0;
   out_3970097750128812618[173] = 0;
   out_3970097750128812618[174] = 0;
   out_3970097750128812618[175] = 0;
   out_3970097750128812618[176] = 0;
   out_3970097750128812618[177] = 0;
   out_3970097750128812618[178] = 0;
   out_3970097750128812618[179] = 0;
   out_3970097750128812618[180] = 0;
   out_3970097750128812618[181] = 0;
   out_3970097750128812618[182] = 0;
   out_3970097750128812618[183] = 0;
   out_3970097750128812618[184] = 0;
   out_3970097750128812618[185] = 0;
   out_3970097750128812618[186] = 0;
   out_3970097750128812618[187] = 0;
   out_3970097750128812618[188] = 0;
   out_3970097750128812618[189] = 0;
   out_3970097750128812618[190] = 1;
   out_3970097750128812618[191] = 0;
   out_3970097750128812618[192] = 0;
   out_3970097750128812618[193] = 0;
   out_3970097750128812618[194] = 0;
   out_3970097750128812618[195] = 0;
   out_3970097750128812618[196] = 0;
   out_3970097750128812618[197] = 0;
   out_3970097750128812618[198] = 0;
   out_3970097750128812618[199] = 0;
   out_3970097750128812618[200] = 0;
   out_3970097750128812618[201] = 0;
   out_3970097750128812618[202] = 0;
   out_3970097750128812618[203] = 0;
   out_3970097750128812618[204] = 0;
   out_3970097750128812618[205] = 0;
   out_3970097750128812618[206] = 0;
   out_3970097750128812618[207] = 0;
   out_3970097750128812618[208] = 0;
   out_3970097750128812618[209] = 1;
   out_3970097750128812618[210] = 0;
   out_3970097750128812618[211] = 0;
   out_3970097750128812618[212] = 0;
   out_3970097750128812618[213] = 0;
   out_3970097750128812618[214] = 0;
   out_3970097750128812618[215] = 0;
   out_3970097750128812618[216] = 0;
   out_3970097750128812618[217] = 0;
   out_3970097750128812618[218] = 0;
   out_3970097750128812618[219] = 0;
   out_3970097750128812618[220] = 0;
   out_3970097750128812618[221] = 0;
   out_3970097750128812618[222] = 0;
   out_3970097750128812618[223] = 0;
   out_3970097750128812618[224] = 0;
   out_3970097750128812618[225] = 0;
   out_3970097750128812618[226] = 0;
   out_3970097750128812618[227] = 0;
   out_3970097750128812618[228] = 1;
   out_3970097750128812618[229] = 0;
   out_3970097750128812618[230] = 0;
   out_3970097750128812618[231] = 0;
   out_3970097750128812618[232] = 0;
   out_3970097750128812618[233] = 0;
   out_3970097750128812618[234] = 0;
   out_3970097750128812618[235] = 0;
   out_3970097750128812618[236] = 0;
   out_3970097750128812618[237] = 0;
   out_3970097750128812618[238] = 0;
   out_3970097750128812618[239] = 0;
   out_3970097750128812618[240] = 0;
   out_3970097750128812618[241] = 0;
   out_3970097750128812618[242] = 0;
   out_3970097750128812618[243] = 0;
   out_3970097750128812618[244] = 0;
   out_3970097750128812618[245] = 0;
   out_3970097750128812618[246] = 0;
   out_3970097750128812618[247] = 1;
   out_3970097750128812618[248] = 0;
   out_3970097750128812618[249] = 0;
   out_3970097750128812618[250] = 0;
   out_3970097750128812618[251] = 0;
   out_3970097750128812618[252] = 0;
   out_3970097750128812618[253] = 0;
   out_3970097750128812618[254] = 0;
   out_3970097750128812618[255] = 0;
   out_3970097750128812618[256] = 0;
   out_3970097750128812618[257] = 0;
   out_3970097750128812618[258] = 0;
   out_3970097750128812618[259] = 0;
   out_3970097750128812618[260] = 0;
   out_3970097750128812618[261] = 0;
   out_3970097750128812618[262] = 0;
   out_3970097750128812618[263] = 0;
   out_3970097750128812618[264] = 0;
   out_3970097750128812618[265] = 0;
   out_3970097750128812618[266] = 1;
   out_3970097750128812618[267] = 0;
   out_3970097750128812618[268] = 0;
   out_3970097750128812618[269] = 0;
   out_3970097750128812618[270] = 0;
   out_3970097750128812618[271] = 0;
   out_3970097750128812618[272] = 0;
   out_3970097750128812618[273] = 0;
   out_3970097750128812618[274] = 0;
   out_3970097750128812618[275] = 0;
   out_3970097750128812618[276] = 0;
   out_3970097750128812618[277] = 0;
   out_3970097750128812618[278] = 0;
   out_3970097750128812618[279] = 0;
   out_3970097750128812618[280] = 0;
   out_3970097750128812618[281] = 0;
   out_3970097750128812618[282] = 0;
   out_3970097750128812618[283] = 0;
   out_3970097750128812618[284] = 0;
   out_3970097750128812618[285] = 1;
   out_3970097750128812618[286] = 0;
   out_3970097750128812618[287] = 0;
   out_3970097750128812618[288] = 0;
   out_3970097750128812618[289] = 0;
   out_3970097750128812618[290] = 0;
   out_3970097750128812618[291] = 0;
   out_3970097750128812618[292] = 0;
   out_3970097750128812618[293] = 0;
   out_3970097750128812618[294] = 0;
   out_3970097750128812618[295] = 0;
   out_3970097750128812618[296] = 0;
   out_3970097750128812618[297] = 0;
   out_3970097750128812618[298] = 0;
   out_3970097750128812618[299] = 0;
   out_3970097750128812618[300] = 0;
   out_3970097750128812618[301] = 0;
   out_3970097750128812618[302] = 0;
   out_3970097750128812618[303] = 0;
   out_3970097750128812618[304] = 1;
   out_3970097750128812618[305] = 0;
   out_3970097750128812618[306] = 0;
   out_3970097750128812618[307] = 0;
   out_3970097750128812618[308] = 0;
   out_3970097750128812618[309] = 0;
   out_3970097750128812618[310] = 0;
   out_3970097750128812618[311] = 0;
   out_3970097750128812618[312] = 0;
   out_3970097750128812618[313] = 0;
   out_3970097750128812618[314] = 0;
   out_3970097750128812618[315] = 0;
   out_3970097750128812618[316] = 0;
   out_3970097750128812618[317] = 0;
   out_3970097750128812618[318] = 0;
   out_3970097750128812618[319] = 0;
   out_3970097750128812618[320] = 0;
   out_3970097750128812618[321] = 0;
   out_3970097750128812618[322] = 0;
   out_3970097750128812618[323] = 1;
}
void h_4(double *state, double *unused, double *out_6076762688764814902) {
   out_6076762688764814902[0] = state[6] + state[9];
   out_6076762688764814902[1] = state[7] + state[10];
   out_6076762688764814902[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_5338609659823502622) {
   out_5338609659823502622[0] = 0;
   out_5338609659823502622[1] = 0;
   out_5338609659823502622[2] = 0;
   out_5338609659823502622[3] = 0;
   out_5338609659823502622[4] = 0;
   out_5338609659823502622[5] = 0;
   out_5338609659823502622[6] = 1;
   out_5338609659823502622[7] = 0;
   out_5338609659823502622[8] = 0;
   out_5338609659823502622[9] = 1;
   out_5338609659823502622[10] = 0;
   out_5338609659823502622[11] = 0;
   out_5338609659823502622[12] = 0;
   out_5338609659823502622[13] = 0;
   out_5338609659823502622[14] = 0;
   out_5338609659823502622[15] = 0;
   out_5338609659823502622[16] = 0;
   out_5338609659823502622[17] = 0;
   out_5338609659823502622[18] = 0;
   out_5338609659823502622[19] = 0;
   out_5338609659823502622[20] = 0;
   out_5338609659823502622[21] = 0;
   out_5338609659823502622[22] = 0;
   out_5338609659823502622[23] = 0;
   out_5338609659823502622[24] = 0;
   out_5338609659823502622[25] = 1;
   out_5338609659823502622[26] = 0;
   out_5338609659823502622[27] = 0;
   out_5338609659823502622[28] = 1;
   out_5338609659823502622[29] = 0;
   out_5338609659823502622[30] = 0;
   out_5338609659823502622[31] = 0;
   out_5338609659823502622[32] = 0;
   out_5338609659823502622[33] = 0;
   out_5338609659823502622[34] = 0;
   out_5338609659823502622[35] = 0;
   out_5338609659823502622[36] = 0;
   out_5338609659823502622[37] = 0;
   out_5338609659823502622[38] = 0;
   out_5338609659823502622[39] = 0;
   out_5338609659823502622[40] = 0;
   out_5338609659823502622[41] = 0;
   out_5338609659823502622[42] = 0;
   out_5338609659823502622[43] = 0;
   out_5338609659823502622[44] = 1;
   out_5338609659823502622[45] = 0;
   out_5338609659823502622[46] = 0;
   out_5338609659823502622[47] = 1;
   out_5338609659823502622[48] = 0;
   out_5338609659823502622[49] = 0;
   out_5338609659823502622[50] = 0;
   out_5338609659823502622[51] = 0;
   out_5338609659823502622[52] = 0;
   out_5338609659823502622[53] = 0;
}
void h_10(double *state, double *unused, double *out_5614349297616994424) {
   out_5614349297616994424[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_5614349297616994424[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_5614349297616994424[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_9053819756427383878) {
   out_9053819756427383878[0] = 0;
   out_9053819756427383878[1] = 9.8100000000000005*cos(state[1]);
   out_9053819756427383878[2] = 0;
   out_9053819756427383878[3] = 0;
   out_9053819756427383878[4] = -state[8];
   out_9053819756427383878[5] = state[7];
   out_9053819756427383878[6] = 0;
   out_9053819756427383878[7] = state[5];
   out_9053819756427383878[8] = -state[4];
   out_9053819756427383878[9] = 0;
   out_9053819756427383878[10] = 0;
   out_9053819756427383878[11] = 0;
   out_9053819756427383878[12] = 1;
   out_9053819756427383878[13] = 0;
   out_9053819756427383878[14] = 0;
   out_9053819756427383878[15] = 1;
   out_9053819756427383878[16] = 0;
   out_9053819756427383878[17] = 0;
   out_9053819756427383878[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_9053819756427383878[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_9053819756427383878[20] = 0;
   out_9053819756427383878[21] = state[8];
   out_9053819756427383878[22] = 0;
   out_9053819756427383878[23] = -state[6];
   out_9053819756427383878[24] = -state[5];
   out_9053819756427383878[25] = 0;
   out_9053819756427383878[26] = state[3];
   out_9053819756427383878[27] = 0;
   out_9053819756427383878[28] = 0;
   out_9053819756427383878[29] = 0;
   out_9053819756427383878[30] = 0;
   out_9053819756427383878[31] = 1;
   out_9053819756427383878[32] = 0;
   out_9053819756427383878[33] = 0;
   out_9053819756427383878[34] = 1;
   out_9053819756427383878[35] = 0;
   out_9053819756427383878[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_9053819756427383878[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_9053819756427383878[38] = 0;
   out_9053819756427383878[39] = -state[7];
   out_9053819756427383878[40] = state[6];
   out_9053819756427383878[41] = 0;
   out_9053819756427383878[42] = state[4];
   out_9053819756427383878[43] = -state[3];
   out_9053819756427383878[44] = 0;
   out_9053819756427383878[45] = 0;
   out_9053819756427383878[46] = 0;
   out_9053819756427383878[47] = 0;
   out_9053819756427383878[48] = 0;
   out_9053819756427383878[49] = 0;
   out_9053819756427383878[50] = 1;
   out_9053819756427383878[51] = 0;
   out_9053819756427383878[52] = 0;
   out_9053819756427383878[53] = 1;
}
void h_13(double *state, double *unused, double *out_825797254032903095) {
   out_825797254032903095[0] = state[3];
   out_825797254032903095[1] = state[4];
   out_825797254032903095[2] = state[5];
}
void H_13(double *state, double *unused, double *out_8550883485155835423) {
   out_8550883485155835423[0] = 0;
   out_8550883485155835423[1] = 0;
   out_8550883485155835423[2] = 0;
   out_8550883485155835423[3] = 1;
   out_8550883485155835423[4] = 0;
   out_8550883485155835423[5] = 0;
   out_8550883485155835423[6] = 0;
   out_8550883485155835423[7] = 0;
   out_8550883485155835423[8] = 0;
   out_8550883485155835423[9] = 0;
   out_8550883485155835423[10] = 0;
   out_8550883485155835423[11] = 0;
   out_8550883485155835423[12] = 0;
   out_8550883485155835423[13] = 0;
   out_8550883485155835423[14] = 0;
   out_8550883485155835423[15] = 0;
   out_8550883485155835423[16] = 0;
   out_8550883485155835423[17] = 0;
   out_8550883485155835423[18] = 0;
   out_8550883485155835423[19] = 0;
   out_8550883485155835423[20] = 0;
   out_8550883485155835423[21] = 0;
   out_8550883485155835423[22] = 1;
   out_8550883485155835423[23] = 0;
   out_8550883485155835423[24] = 0;
   out_8550883485155835423[25] = 0;
   out_8550883485155835423[26] = 0;
   out_8550883485155835423[27] = 0;
   out_8550883485155835423[28] = 0;
   out_8550883485155835423[29] = 0;
   out_8550883485155835423[30] = 0;
   out_8550883485155835423[31] = 0;
   out_8550883485155835423[32] = 0;
   out_8550883485155835423[33] = 0;
   out_8550883485155835423[34] = 0;
   out_8550883485155835423[35] = 0;
   out_8550883485155835423[36] = 0;
   out_8550883485155835423[37] = 0;
   out_8550883485155835423[38] = 0;
   out_8550883485155835423[39] = 0;
   out_8550883485155835423[40] = 0;
   out_8550883485155835423[41] = 1;
   out_8550883485155835423[42] = 0;
   out_8550883485155835423[43] = 0;
   out_8550883485155835423[44] = 0;
   out_8550883485155835423[45] = 0;
   out_8550883485155835423[46] = 0;
   out_8550883485155835423[47] = 0;
   out_8550883485155835423[48] = 0;
   out_8550883485155835423[49] = 0;
   out_8550883485155835423[50] = 0;
   out_8550883485155835423[51] = 0;
   out_8550883485155835423[52] = 0;
   out_8550883485155835423[53] = 0;
}
void h_14(double *state, double *unused, double *out_8018826241392629137) {
   out_8018826241392629137[0] = state[6];
   out_8018826241392629137[1] = state[7];
   out_8018826241392629137[2] = state[8];
}
void H_14(double *state, double *unused, double *out_9144893557546564465) {
   out_9144893557546564465[0] = 0;
   out_9144893557546564465[1] = 0;
   out_9144893557546564465[2] = 0;
   out_9144893557546564465[3] = 0;
   out_9144893557546564465[4] = 0;
   out_9144893557546564465[5] = 0;
   out_9144893557546564465[6] = 1;
   out_9144893557546564465[7] = 0;
   out_9144893557546564465[8] = 0;
   out_9144893557546564465[9] = 0;
   out_9144893557546564465[10] = 0;
   out_9144893557546564465[11] = 0;
   out_9144893557546564465[12] = 0;
   out_9144893557546564465[13] = 0;
   out_9144893557546564465[14] = 0;
   out_9144893557546564465[15] = 0;
   out_9144893557546564465[16] = 0;
   out_9144893557546564465[17] = 0;
   out_9144893557546564465[18] = 0;
   out_9144893557546564465[19] = 0;
   out_9144893557546564465[20] = 0;
   out_9144893557546564465[21] = 0;
   out_9144893557546564465[22] = 0;
   out_9144893557546564465[23] = 0;
   out_9144893557546564465[24] = 0;
   out_9144893557546564465[25] = 1;
   out_9144893557546564465[26] = 0;
   out_9144893557546564465[27] = 0;
   out_9144893557546564465[28] = 0;
   out_9144893557546564465[29] = 0;
   out_9144893557546564465[30] = 0;
   out_9144893557546564465[31] = 0;
   out_9144893557546564465[32] = 0;
   out_9144893557546564465[33] = 0;
   out_9144893557546564465[34] = 0;
   out_9144893557546564465[35] = 0;
   out_9144893557546564465[36] = 0;
   out_9144893557546564465[37] = 0;
   out_9144893557546564465[38] = 0;
   out_9144893557546564465[39] = 0;
   out_9144893557546564465[40] = 0;
   out_9144893557546564465[41] = 0;
   out_9144893557546564465[42] = 0;
   out_9144893557546564465[43] = 0;
   out_9144893557546564465[44] = 1;
   out_9144893557546564465[45] = 0;
   out_9144893557546564465[46] = 0;
   out_9144893557546564465[47] = 0;
   out_9144893557546564465[48] = 0;
   out_9144893557546564465[49] = 0;
   out_9144893557546564465[50] = 0;
   out_9144893557546564465[51] = 0;
   out_9144893557546564465[52] = 0;
   out_9144893557546564465[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_6183796699544871779) {
  err_fun(nom_x, delta_x, out_6183796699544871779);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_2133679636927199807) {
  inv_err_fun(nom_x, true_x, out_2133679636927199807);
}
void pose_H_mod_fun(double *state, double *out_4163772747828227652) {
  H_mod_fun(state, out_4163772747828227652);
}
void pose_f_fun(double *state, double dt, double *out_7581982275064585671) {
  f_fun(state,  dt, out_7581982275064585671);
}
void pose_F_fun(double *state, double dt, double *out_3970097750128812618) {
  F_fun(state,  dt, out_3970097750128812618);
}
void pose_h_4(double *state, double *unused, double *out_6076762688764814902) {
  h_4(state, unused, out_6076762688764814902);
}
void pose_H_4(double *state, double *unused, double *out_5338609659823502622) {
  H_4(state, unused, out_5338609659823502622);
}
void pose_h_10(double *state, double *unused, double *out_5614349297616994424) {
  h_10(state, unused, out_5614349297616994424);
}
void pose_H_10(double *state, double *unused, double *out_9053819756427383878) {
  H_10(state, unused, out_9053819756427383878);
}
void pose_h_13(double *state, double *unused, double *out_825797254032903095) {
  h_13(state, unused, out_825797254032903095);
}
void pose_H_13(double *state, double *unused, double *out_8550883485155835423) {
  H_13(state, unused, out_8550883485155835423);
}
void pose_h_14(double *state, double *unused, double *out_8018826241392629137) {
  h_14(state, unused, out_8018826241392629137);
}
void pose_H_14(double *state, double *unused, double *out_9144893557546564465) {
  H_14(state, unused, out_9144893557546564465);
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
