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
void err_fun(double *nom_x, double *delta_x, double *out_5166055530169340855) {
   out_5166055530169340855[0] = delta_x[0] + nom_x[0];
   out_5166055530169340855[1] = delta_x[1] + nom_x[1];
   out_5166055530169340855[2] = delta_x[2] + nom_x[2];
   out_5166055530169340855[3] = delta_x[3] + nom_x[3];
   out_5166055530169340855[4] = delta_x[4] + nom_x[4];
   out_5166055530169340855[5] = delta_x[5] + nom_x[5];
   out_5166055530169340855[6] = delta_x[6] + nom_x[6];
   out_5166055530169340855[7] = delta_x[7] + nom_x[7];
   out_5166055530169340855[8] = delta_x[8] + nom_x[8];
   out_5166055530169340855[9] = delta_x[9] + nom_x[9];
   out_5166055530169340855[10] = delta_x[10] + nom_x[10];
   out_5166055530169340855[11] = delta_x[11] + nom_x[11];
   out_5166055530169340855[12] = delta_x[12] + nom_x[12];
   out_5166055530169340855[13] = delta_x[13] + nom_x[13];
   out_5166055530169340855[14] = delta_x[14] + nom_x[14];
   out_5166055530169340855[15] = delta_x[15] + nom_x[15];
   out_5166055530169340855[16] = delta_x[16] + nom_x[16];
   out_5166055530169340855[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_5941644565655746980) {
   out_5941644565655746980[0] = -nom_x[0] + true_x[0];
   out_5941644565655746980[1] = -nom_x[1] + true_x[1];
   out_5941644565655746980[2] = -nom_x[2] + true_x[2];
   out_5941644565655746980[3] = -nom_x[3] + true_x[3];
   out_5941644565655746980[4] = -nom_x[4] + true_x[4];
   out_5941644565655746980[5] = -nom_x[5] + true_x[5];
   out_5941644565655746980[6] = -nom_x[6] + true_x[6];
   out_5941644565655746980[7] = -nom_x[7] + true_x[7];
   out_5941644565655746980[8] = -nom_x[8] + true_x[8];
   out_5941644565655746980[9] = -nom_x[9] + true_x[9];
   out_5941644565655746980[10] = -nom_x[10] + true_x[10];
   out_5941644565655746980[11] = -nom_x[11] + true_x[11];
   out_5941644565655746980[12] = -nom_x[12] + true_x[12];
   out_5941644565655746980[13] = -nom_x[13] + true_x[13];
   out_5941644565655746980[14] = -nom_x[14] + true_x[14];
   out_5941644565655746980[15] = -nom_x[15] + true_x[15];
   out_5941644565655746980[16] = -nom_x[16] + true_x[16];
   out_5941644565655746980[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_2718791375783431140) {
   out_2718791375783431140[0] = 1.0;
   out_2718791375783431140[1] = 0.0;
   out_2718791375783431140[2] = 0.0;
   out_2718791375783431140[3] = 0.0;
   out_2718791375783431140[4] = 0.0;
   out_2718791375783431140[5] = 0.0;
   out_2718791375783431140[6] = 0.0;
   out_2718791375783431140[7] = 0.0;
   out_2718791375783431140[8] = 0.0;
   out_2718791375783431140[9] = 0.0;
   out_2718791375783431140[10] = 0.0;
   out_2718791375783431140[11] = 0.0;
   out_2718791375783431140[12] = 0.0;
   out_2718791375783431140[13] = 0.0;
   out_2718791375783431140[14] = 0.0;
   out_2718791375783431140[15] = 0.0;
   out_2718791375783431140[16] = 0.0;
   out_2718791375783431140[17] = 0.0;
   out_2718791375783431140[18] = 0.0;
   out_2718791375783431140[19] = 1.0;
   out_2718791375783431140[20] = 0.0;
   out_2718791375783431140[21] = 0.0;
   out_2718791375783431140[22] = 0.0;
   out_2718791375783431140[23] = 0.0;
   out_2718791375783431140[24] = 0.0;
   out_2718791375783431140[25] = 0.0;
   out_2718791375783431140[26] = 0.0;
   out_2718791375783431140[27] = 0.0;
   out_2718791375783431140[28] = 0.0;
   out_2718791375783431140[29] = 0.0;
   out_2718791375783431140[30] = 0.0;
   out_2718791375783431140[31] = 0.0;
   out_2718791375783431140[32] = 0.0;
   out_2718791375783431140[33] = 0.0;
   out_2718791375783431140[34] = 0.0;
   out_2718791375783431140[35] = 0.0;
   out_2718791375783431140[36] = 0.0;
   out_2718791375783431140[37] = 0.0;
   out_2718791375783431140[38] = 1.0;
   out_2718791375783431140[39] = 0.0;
   out_2718791375783431140[40] = 0.0;
   out_2718791375783431140[41] = 0.0;
   out_2718791375783431140[42] = 0.0;
   out_2718791375783431140[43] = 0.0;
   out_2718791375783431140[44] = 0.0;
   out_2718791375783431140[45] = 0.0;
   out_2718791375783431140[46] = 0.0;
   out_2718791375783431140[47] = 0.0;
   out_2718791375783431140[48] = 0.0;
   out_2718791375783431140[49] = 0.0;
   out_2718791375783431140[50] = 0.0;
   out_2718791375783431140[51] = 0.0;
   out_2718791375783431140[52] = 0.0;
   out_2718791375783431140[53] = 0.0;
   out_2718791375783431140[54] = 0.0;
   out_2718791375783431140[55] = 0.0;
   out_2718791375783431140[56] = 0.0;
   out_2718791375783431140[57] = 1.0;
   out_2718791375783431140[58] = 0.0;
   out_2718791375783431140[59] = 0.0;
   out_2718791375783431140[60] = 0.0;
   out_2718791375783431140[61] = 0.0;
   out_2718791375783431140[62] = 0.0;
   out_2718791375783431140[63] = 0.0;
   out_2718791375783431140[64] = 0.0;
   out_2718791375783431140[65] = 0.0;
   out_2718791375783431140[66] = 0.0;
   out_2718791375783431140[67] = 0.0;
   out_2718791375783431140[68] = 0.0;
   out_2718791375783431140[69] = 0.0;
   out_2718791375783431140[70] = 0.0;
   out_2718791375783431140[71] = 0.0;
   out_2718791375783431140[72] = 0.0;
   out_2718791375783431140[73] = 0.0;
   out_2718791375783431140[74] = 0.0;
   out_2718791375783431140[75] = 0.0;
   out_2718791375783431140[76] = 1.0;
   out_2718791375783431140[77] = 0.0;
   out_2718791375783431140[78] = 0.0;
   out_2718791375783431140[79] = 0.0;
   out_2718791375783431140[80] = 0.0;
   out_2718791375783431140[81] = 0.0;
   out_2718791375783431140[82] = 0.0;
   out_2718791375783431140[83] = 0.0;
   out_2718791375783431140[84] = 0.0;
   out_2718791375783431140[85] = 0.0;
   out_2718791375783431140[86] = 0.0;
   out_2718791375783431140[87] = 0.0;
   out_2718791375783431140[88] = 0.0;
   out_2718791375783431140[89] = 0.0;
   out_2718791375783431140[90] = 0.0;
   out_2718791375783431140[91] = 0.0;
   out_2718791375783431140[92] = 0.0;
   out_2718791375783431140[93] = 0.0;
   out_2718791375783431140[94] = 0.0;
   out_2718791375783431140[95] = 1.0;
   out_2718791375783431140[96] = 0.0;
   out_2718791375783431140[97] = 0.0;
   out_2718791375783431140[98] = 0.0;
   out_2718791375783431140[99] = 0.0;
   out_2718791375783431140[100] = 0.0;
   out_2718791375783431140[101] = 0.0;
   out_2718791375783431140[102] = 0.0;
   out_2718791375783431140[103] = 0.0;
   out_2718791375783431140[104] = 0.0;
   out_2718791375783431140[105] = 0.0;
   out_2718791375783431140[106] = 0.0;
   out_2718791375783431140[107] = 0.0;
   out_2718791375783431140[108] = 0.0;
   out_2718791375783431140[109] = 0.0;
   out_2718791375783431140[110] = 0.0;
   out_2718791375783431140[111] = 0.0;
   out_2718791375783431140[112] = 0.0;
   out_2718791375783431140[113] = 0.0;
   out_2718791375783431140[114] = 1.0;
   out_2718791375783431140[115] = 0.0;
   out_2718791375783431140[116] = 0.0;
   out_2718791375783431140[117] = 0.0;
   out_2718791375783431140[118] = 0.0;
   out_2718791375783431140[119] = 0.0;
   out_2718791375783431140[120] = 0.0;
   out_2718791375783431140[121] = 0.0;
   out_2718791375783431140[122] = 0.0;
   out_2718791375783431140[123] = 0.0;
   out_2718791375783431140[124] = 0.0;
   out_2718791375783431140[125] = 0.0;
   out_2718791375783431140[126] = 0.0;
   out_2718791375783431140[127] = 0.0;
   out_2718791375783431140[128] = 0.0;
   out_2718791375783431140[129] = 0.0;
   out_2718791375783431140[130] = 0.0;
   out_2718791375783431140[131] = 0.0;
   out_2718791375783431140[132] = 0.0;
   out_2718791375783431140[133] = 1.0;
   out_2718791375783431140[134] = 0.0;
   out_2718791375783431140[135] = 0.0;
   out_2718791375783431140[136] = 0.0;
   out_2718791375783431140[137] = 0.0;
   out_2718791375783431140[138] = 0.0;
   out_2718791375783431140[139] = 0.0;
   out_2718791375783431140[140] = 0.0;
   out_2718791375783431140[141] = 0.0;
   out_2718791375783431140[142] = 0.0;
   out_2718791375783431140[143] = 0.0;
   out_2718791375783431140[144] = 0.0;
   out_2718791375783431140[145] = 0.0;
   out_2718791375783431140[146] = 0.0;
   out_2718791375783431140[147] = 0.0;
   out_2718791375783431140[148] = 0.0;
   out_2718791375783431140[149] = 0.0;
   out_2718791375783431140[150] = 0.0;
   out_2718791375783431140[151] = 0.0;
   out_2718791375783431140[152] = 1.0;
   out_2718791375783431140[153] = 0.0;
   out_2718791375783431140[154] = 0.0;
   out_2718791375783431140[155] = 0.0;
   out_2718791375783431140[156] = 0.0;
   out_2718791375783431140[157] = 0.0;
   out_2718791375783431140[158] = 0.0;
   out_2718791375783431140[159] = 0.0;
   out_2718791375783431140[160] = 0.0;
   out_2718791375783431140[161] = 0.0;
   out_2718791375783431140[162] = 0.0;
   out_2718791375783431140[163] = 0.0;
   out_2718791375783431140[164] = 0.0;
   out_2718791375783431140[165] = 0.0;
   out_2718791375783431140[166] = 0.0;
   out_2718791375783431140[167] = 0.0;
   out_2718791375783431140[168] = 0.0;
   out_2718791375783431140[169] = 0.0;
   out_2718791375783431140[170] = 0.0;
   out_2718791375783431140[171] = 1.0;
   out_2718791375783431140[172] = 0.0;
   out_2718791375783431140[173] = 0.0;
   out_2718791375783431140[174] = 0.0;
   out_2718791375783431140[175] = 0.0;
   out_2718791375783431140[176] = 0.0;
   out_2718791375783431140[177] = 0.0;
   out_2718791375783431140[178] = 0.0;
   out_2718791375783431140[179] = 0.0;
   out_2718791375783431140[180] = 0.0;
   out_2718791375783431140[181] = 0.0;
   out_2718791375783431140[182] = 0.0;
   out_2718791375783431140[183] = 0.0;
   out_2718791375783431140[184] = 0.0;
   out_2718791375783431140[185] = 0.0;
   out_2718791375783431140[186] = 0.0;
   out_2718791375783431140[187] = 0.0;
   out_2718791375783431140[188] = 0.0;
   out_2718791375783431140[189] = 0.0;
   out_2718791375783431140[190] = 1.0;
   out_2718791375783431140[191] = 0.0;
   out_2718791375783431140[192] = 0.0;
   out_2718791375783431140[193] = 0.0;
   out_2718791375783431140[194] = 0.0;
   out_2718791375783431140[195] = 0.0;
   out_2718791375783431140[196] = 0.0;
   out_2718791375783431140[197] = 0.0;
   out_2718791375783431140[198] = 0.0;
   out_2718791375783431140[199] = 0.0;
   out_2718791375783431140[200] = 0.0;
   out_2718791375783431140[201] = 0.0;
   out_2718791375783431140[202] = 0.0;
   out_2718791375783431140[203] = 0.0;
   out_2718791375783431140[204] = 0.0;
   out_2718791375783431140[205] = 0.0;
   out_2718791375783431140[206] = 0.0;
   out_2718791375783431140[207] = 0.0;
   out_2718791375783431140[208] = 0.0;
   out_2718791375783431140[209] = 1.0;
   out_2718791375783431140[210] = 0.0;
   out_2718791375783431140[211] = 0.0;
   out_2718791375783431140[212] = 0.0;
   out_2718791375783431140[213] = 0.0;
   out_2718791375783431140[214] = 0.0;
   out_2718791375783431140[215] = 0.0;
   out_2718791375783431140[216] = 0.0;
   out_2718791375783431140[217] = 0.0;
   out_2718791375783431140[218] = 0.0;
   out_2718791375783431140[219] = 0.0;
   out_2718791375783431140[220] = 0.0;
   out_2718791375783431140[221] = 0.0;
   out_2718791375783431140[222] = 0.0;
   out_2718791375783431140[223] = 0.0;
   out_2718791375783431140[224] = 0.0;
   out_2718791375783431140[225] = 0.0;
   out_2718791375783431140[226] = 0.0;
   out_2718791375783431140[227] = 0.0;
   out_2718791375783431140[228] = 1.0;
   out_2718791375783431140[229] = 0.0;
   out_2718791375783431140[230] = 0.0;
   out_2718791375783431140[231] = 0.0;
   out_2718791375783431140[232] = 0.0;
   out_2718791375783431140[233] = 0.0;
   out_2718791375783431140[234] = 0.0;
   out_2718791375783431140[235] = 0.0;
   out_2718791375783431140[236] = 0.0;
   out_2718791375783431140[237] = 0.0;
   out_2718791375783431140[238] = 0.0;
   out_2718791375783431140[239] = 0.0;
   out_2718791375783431140[240] = 0.0;
   out_2718791375783431140[241] = 0.0;
   out_2718791375783431140[242] = 0.0;
   out_2718791375783431140[243] = 0.0;
   out_2718791375783431140[244] = 0.0;
   out_2718791375783431140[245] = 0.0;
   out_2718791375783431140[246] = 0.0;
   out_2718791375783431140[247] = 1.0;
   out_2718791375783431140[248] = 0.0;
   out_2718791375783431140[249] = 0.0;
   out_2718791375783431140[250] = 0.0;
   out_2718791375783431140[251] = 0.0;
   out_2718791375783431140[252] = 0.0;
   out_2718791375783431140[253] = 0.0;
   out_2718791375783431140[254] = 0.0;
   out_2718791375783431140[255] = 0.0;
   out_2718791375783431140[256] = 0.0;
   out_2718791375783431140[257] = 0.0;
   out_2718791375783431140[258] = 0.0;
   out_2718791375783431140[259] = 0.0;
   out_2718791375783431140[260] = 0.0;
   out_2718791375783431140[261] = 0.0;
   out_2718791375783431140[262] = 0.0;
   out_2718791375783431140[263] = 0.0;
   out_2718791375783431140[264] = 0.0;
   out_2718791375783431140[265] = 0.0;
   out_2718791375783431140[266] = 1.0;
   out_2718791375783431140[267] = 0.0;
   out_2718791375783431140[268] = 0.0;
   out_2718791375783431140[269] = 0.0;
   out_2718791375783431140[270] = 0.0;
   out_2718791375783431140[271] = 0.0;
   out_2718791375783431140[272] = 0.0;
   out_2718791375783431140[273] = 0.0;
   out_2718791375783431140[274] = 0.0;
   out_2718791375783431140[275] = 0.0;
   out_2718791375783431140[276] = 0.0;
   out_2718791375783431140[277] = 0.0;
   out_2718791375783431140[278] = 0.0;
   out_2718791375783431140[279] = 0.0;
   out_2718791375783431140[280] = 0.0;
   out_2718791375783431140[281] = 0.0;
   out_2718791375783431140[282] = 0.0;
   out_2718791375783431140[283] = 0.0;
   out_2718791375783431140[284] = 0.0;
   out_2718791375783431140[285] = 1.0;
   out_2718791375783431140[286] = 0.0;
   out_2718791375783431140[287] = 0.0;
   out_2718791375783431140[288] = 0.0;
   out_2718791375783431140[289] = 0.0;
   out_2718791375783431140[290] = 0.0;
   out_2718791375783431140[291] = 0.0;
   out_2718791375783431140[292] = 0.0;
   out_2718791375783431140[293] = 0.0;
   out_2718791375783431140[294] = 0.0;
   out_2718791375783431140[295] = 0.0;
   out_2718791375783431140[296] = 0.0;
   out_2718791375783431140[297] = 0.0;
   out_2718791375783431140[298] = 0.0;
   out_2718791375783431140[299] = 0.0;
   out_2718791375783431140[300] = 0.0;
   out_2718791375783431140[301] = 0.0;
   out_2718791375783431140[302] = 0.0;
   out_2718791375783431140[303] = 0.0;
   out_2718791375783431140[304] = 1.0;
   out_2718791375783431140[305] = 0.0;
   out_2718791375783431140[306] = 0.0;
   out_2718791375783431140[307] = 0.0;
   out_2718791375783431140[308] = 0.0;
   out_2718791375783431140[309] = 0.0;
   out_2718791375783431140[310] = 0.0;
   out_2718791375783431140[311] = 0.0;
   out_2718791375783431140[312] = 0.0;
   out_2718791375783431140[313] = 0.0;
   out_2718791375783431140[314] = 0.0;
   out_2718791375783431140[315] = 0.0;
   out_2718791375783431140[316] = 0.0;
   out_2718791375783431140[317] = 0.0;
   out_2718791375783431140[318] = 0.0;
   out_2718791375783431140[319] = 0.0;
   out_2718791375783431140[320] = 0.0;
   out_2718791375783431140[321] = 0.0;
   out_2718791375783431140[322] = 0.0;
   out_2718791375783431140[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_1211815389012508863) {
   out_1211815389012508863[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_1211815389012508863[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_1211815389012508863[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_1211815389012508863[3] = dt*state[12] + state[3];
   out_1211815389012508863[4] = dt*state[13] + state[4];
   out_1211815389012508863[5] = dt*state[14] + state[5];
   out_1211815389012508863[6] = state[6];
   out_1211815389012508863[7] = state[7];
   out_1211815389012508863[8] = state[8];
   out_1211815389012508863[9] = state[9];
   out_1211815389012508863[10] = state[10];
   out_1211815389012508863[11] = state[11];
   out_1211815389012508863[12] = state[12];
   out_1211815389012508863[13] = state[13];
   out_1211815389012508863[14] = state[14];
   out_1211815389012508863[15] = state[15];
   out_1211815389012508863[16] = state[16];
   out_1211815389012508863[17] = state[17];
}
void F_fun(double *state, double dt, double *out_8643315439228149675) {
   out_8643315439228149675[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_8643315439228149675[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_8643315439228149675[2] = 0;
   out_8643315439228149675[3] = 0;
   out_8643315439228149675[4] = 0;
   out_8643315439228149675[5] = 0;
   out_8643315439228149675[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_8643315439228149675[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_8643315439228149675[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_8643315439228149675[9] = 0;
   out_8643315439228149675[10] = 0;
   out_8643315439228149675[11] = 0;
   out_8643315439228149675[12] = 0;
   out_8643315439228149675[13] = 0;
   out_8643315439228149675[14] = 0;
   out_8643315439228149675[15] = 0;
   out_8643315439228149675[16] = 0;
   out_8643315439228149675[17] = 0;
   out_8643315439228149675[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_8643315439228149675[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_8643315439228149675[20] = 0;
   out_8643315439228149675[21] = 0;
   out_8643315439228149675[22] = 0;
   out_8643315439228149675[23] = 0;
   out_8643315439228149675[24] = 0;
   out_8643315439228149675[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_8643315439228149675[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_8643315439228149675[27] = 0;
   out_8643315439228149675[28] = 0;
   out_8643315439228149675[29] = 0;
   out_8643315439228149675[30] = 0;
   out_8643315439228149675[31] = 0;
   out_8643315439228149675[32] = 0;
   out_8643315439228149675[33] = 0;
   out_8643315439228149675[34] = 0;
   out_8643315439228149675[35] = 0;
   out_8643315439228149675[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_8643315439228149675[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_8643315439228149675[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_8643315439228149675[39] = 0;
   out_8643315439228149675[40] = 0;
   out_8643315439228149675[41] = 0;
   out_8643315439228149675[42] = 0;
   out_8643315439228149675[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_8643315439228149675[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_8643315439228149675[45] = 0;
   out_8643315439228149675[46] = 0;
   out_8643315439228149675[47] = 0;
   out_8643315439228149675[48] = 0;
   out_8643315439228149675[49] = 0;
   out_8643315439228149675[50] = 0;
   out_8643315439228149675[51] = 0;
   out_8643315439228149675[52] = 0;
   out_8643315439228149675[53] = 0;
   out_8643315439228149675[54] = 0;
   out_8643315439228149675[55] = 0;
   out_8643315439228149675[56] = 0;
   out_8643315439228149675[57] = 1;
   out_8643315439228149675[58] = 0;
   out_8643315439228149675[59] = 0;
   out_8643315439228149675[60] = 0;
   out_8643315439228149675[61] = 0;
   out_8643315439228149675[62] = 0;
   out_8643315439228149675[63] = 0;
   out_8643315439228149675[64] = 0;
   out_8643315439228149675[65] = 0;
   out_8643315439228149675[66] = dt;
   out_8643315439228149675[67] = 0;
   out_8643315439228149675[68] = 0;
   out_8643315439228149675[69] = 0;
   out_8643315439228149675[70] = 0;
   out_8643315439228149675[71] = 0;
   out_8643315439228149675[72] = 0;
   out_8643315439228149675[73] = 0;
   out_8643315439228149675[74] = 0;
   out_8643315439228149675[75] = 0;
   out_8643315439228149675[76] = 1;
   out_8643315439228149675[77] = 0;
   out_8643315439228149675[78] = 0;
   out_8643315439228149675[79] = 0;
   out_8643315439228149675[80] = 0;
   out_8643315439228149675[81] = 0;
   out_8643315439228149675[82] = 0;
   out_8643315439228149675[83] = 0;
   out_8643315439228149675[84] = 0;
   out_8643315439228149675[85] = dt;
   out_8643315439228149675[86] = 0;
   out_8643315439228149675[87] = 0;
   out_8643315439228149675[88] = 0;
   out_8643315439228149675[89] = 0;
   out_8643315439228149675[90] = 0;
   out_8643315439228149675[91] = 0;
   out_8643315439228149675[92] = 0;
   out_8643315439228149675[93] = 0;
   out_8643315439228149675[94] = 0;
   out_8643315439228149675[95] = 1;
   out_8643315439228149675[96] = 0;
   out_8643315439228149675[97] = 0;
   out_8643315439228149675[98] = 0;
   out_8643315439228149675[99] = 0;
   out_8643315439228149675[100] = 0;
   out_8643315439228149675[101] = 0;
   out_8643315439228149675[102] = 0;
   out_8643315439228149675[103] = 0;
   out_8643315439228149675[104] = dt;
   out_8643315439228149675[105] = 0;
   out_8643315439228149675[106] = 0;
   out_8643315439228149675[107] = 0;
   out_8643315439228149675[108] = 0;
   out_8643315439228149675[109] = 0;
   out_8643315439228149675[110] = 0;
   out_8643315439228149675[111] = 0;
   out_8643315439228149675[112] = 0;
   out_8643315439228149675[113] = 0;
   out_8643315439228149675[114] = 1;
   out_8643315439228149675[115] = 0;
   out_8643315439228149675[116] = 0;
   out_8643315439228149675[117] = 0;
   out_8643315439228149675[118] = 0;
   out_8643315439228149675[119] = 0;
   out_8643315439228149675[120] = 0;
   out_8643315439228149675[121] = 0;
   out_8643315439228149675[122] = 0;
   out_8643315439228149675[123] = 0;
   out_8643315439228149675[124] = 0;
   out_8643315439228149675[125] = 0;
   out_8643315439228149675[126] = 0;
   out_8643315439228149675[127] = 0;
   out_8643315439228149675[128] = 0;
   out_8643315439228149675[129] = 0;
   out_8643315439228149675[130] = 0;
   out_8643315439228149675[131] = 0;
   out_8643315439228149675[132] = 0;
   out_8643315439228149675[133] = 1;
   out_8643315439228149675[134] = 0;
   out_8643315439228149675[135] = 0;
   out_8643315439228149675[136] = 0;
   out_8643315439228149675[137] = 0;
   out_8643315439228149675[138] = 0;
   out_8643315439228149675[139] = 0;
   out_8643315439228149675[140] = 0;
   out_8643315439228149675[141] = 0;
   out_8643315439228149675[142] = 0;
   out_8643315439228149675[143] = 0;
   out_8643315439228149675[144] = 0;
   out_8643315439228149675[145] = 0;
   out_8643315439228149675[146] = 0;
   out_8643315439228149675[147] = 0;
   out_8643315439228149675[148] = 0;
   out_8643315439228149675[149] = 0;
   out_8643315439228149675[150] = 0;
   out_8643315439228149675[151] = 0;
   out_8643315439228149675[152] = 1;
   out_8643315439228149675[153] = 0;
   out_8643315439228149675[154] = 0;
   out_8643315439228149675[155] = 0;
   out_8643315439228149675[156] = 0;
   out_8643315439228149675[157] = 0;
   out_8643315439228149675[158] = 0;
   out_8643315439228149675[159] = 0;
   out_8643315439228149675[160] = 0;
   out_8643315439228149675[161] = 0;
   out_8643315439228149675[162] = 0;
   out_8643315439228149675[163] = 0;
   out_8643315439228149675[164] = 0;
   out_8643315439228149675[165] = 0;
   out_8643315439228149675[166] = 0;
   out_8643315439228149675[167] = 0;
   out_8643315439228149675[168] = 0;
   out_8643315439228149675[169] = 0;
   out_8643315439228149675[170] = 0;
   out_8643315439228149675[171] = 1;
   out_8643315439228149675[172] = 0;
   out_8643315439228149675[173] = 0;
   out_8643315439228149675[174] = 0;
   out_8643315439228149675[175] = 0;
   out_8643315439228149675[176] = 0;
   out_8643315439228149675[177] = 0;
   out_8643315439228149675[178] = 0;
   out_8643315439228149675[179] = 0;
   out_8643315439228149675[180] = 0;
   out_8643315439228149675[181] = 0;
   out_8643315439228149675[182] = 0;
   out_8643315439228149675[183] = 0;
   out_8643315439228149675[184] = 0;
   out_8643315439228149675[185] = 0;
   out_8643315439228149675[186] = 0;
   out_8643315439228149675[187] = 0;
   out_8643315439228149675[188] = 0;
   out_8643315439228149675[189] = 0;
   out_8643315439228149675[190] = 1;
   out_8643315439228149675[191] = 0;
   out_8643315439228149675[192] = 0;
   out_8643315439228149675[193] = 0;
   out_8643315439228149675[194] = 0;
   out_8643315439228149675[195] = 0;
   out_8643315439228149675[196] = 0;
   out_8643315439228149675[197] = 0;
   out_8643315439228149675[198] = 0;
   out_8643315439228149675[199] = 0;
   out_8643315439228149675[200] = 0;
   out_8643315439228149675[201] = 0;
   out_8643315439228149675[202] = 0;
   out_8643315439228149675[203] = 0;
   out_8643315439228149675[204] = 0;
   out_8643315439228149675[205] = 0;
   out_8643315439228149675[206] = 0;
   out_8643315439228149675[207] = 0;
   out_8643315439228149675[208] = 0;
   out_8643315439228149675[209] = 1;
   out_8643315439228149675[210] = 0;
   out_8643315439228149675[211] = 0;
   out_8643315439228149675[212] = 0;
   out_8643315439228149675[213] = 0;
   out_8643315439228149675[214] = 0;
   out_8643315439228149675[215] = 0;
   out_8643315439228149675[216] = 0;
   out_8643315439228149675[217] = 0;
   out_8643315439228149675[218] = 0;
   out_8643315439228149675[219] = 0;
   out_8643315439228149675[220] = 0;
   out_8643315439228149675[221] = 0;
   out_8643315439228149675[222] = 0;
   out_8643315439228149675[223] = 0;
   out_8643315439228149675[224] = 0;
   out_8643315439228149675[225] = 0;
   out_8643315439228149675[226] = 0;
   out_8643315439228149675[227] = 0;
   out_8643315439228149675[228] = 1;
   out_8643315439228149675[229] = 0;
   out_8643315439228149675[230] = 0;
   out_8643315439228149675[231] = 0;
   out_8643315439228149675[232] = 0;
   out_8643315439228149675[233] = 0;
   out_8643315439228149675[234] = 0;
   out_8643315439228149675[235] = 0;
   out_8643315439228149675[236] = 0;
   out_8643315439228149675[237] = 0;
   out_8643315439228149675[238] = 0;
   out_8643315439228149675[239] = 0;
   out_8643315439228149675[240] = 0;
   out_8643315439228149675[241] = 0;
   out_8643315439228149675[242] = 0;
   out_8643315439228149675[243] = 0;
   out_8643315439228149675[244] = 0;
   out_8643315439228149675[245] = 0;
   out_8643315439228149675[246] = 0;
   out_8643315439228149675[247] = 1;
   out_8643315439228149675[248] = 0;
   out_8643315439228149675[249] = 0;
   out_8643315439228149675[250] = 0;
   out_8643315439228149675[251] = 0;
   out_8643315439228149675[252] = 0;
   out_8643315439228149675[253] = 0;
   out_8643315439228149675[254] = 0;
   out_8643315439228149675[255] = 0;
   out_8643315439228149675[256] = 0;
   out_8643315439228149675[257] = 0;
   out_8643315439228149675[258] = 0;
   out_8643315439228149675[259] = 0;
   out_8643315439228149675[260] = 0;
   out_8643315439228149675[261] = 0;
   out_8643315439228149675[262] = 0;
   out_8643315439228149675[263] = 0;
   out_8643315439228149675[264] = 0;
   out_8643315439228149675[265] = 0;
   out_8643315439228149675[266] = 1;
   out_8643315439228149675[267] = 0;
   out_8643315439228149675[268] = 0;
   out_8643315439228149675[269] = 0;
   out_8643315439228149675[270] = 0;
   out_8643315439228149675[271] = 0;
   out_8643315439228149675[272] = 0;
   out_8643315439228149675[273] = 0;
   out_8643315439228149675[274] = 0;
   out_8643315439228149675[275] = 0;
   out_8643315439228149675[276] = 0;
   out_8643315439228149675[277] = 0;
   out_8643315439228149675[278] = 0;
   out_8643315439228149675[279] = 0;
   out_8643315439228149675[280] = 0;
   out_8643315439228149675[281] = 0;
   out_8643315439228149675[282] = 0;
   out_8643315439228149675[283] = 0;
   out_8643315439228149675[284] = 0;
   out_8643315439228149675[285] = 1;
   out_8643315439228149675[286] = 0;
   out_8643315439228149675[287] = 0;
   out_8643315439228149675[288] = 0;
   out_8643315439228149675[289] = 0;
   out_8643315439228149675[290] = 0;
   out_8643315439228149675[291] = 0;
   out_8643315439228149675[292] = 0;
   out_8643315439228149675[293] = 0;
   out_8643315439228149675[294] = 0;
   out_8643315439228149675[295] = 0;
   out_8643315439228149675[296] = 0;
   out_8643315439228149675[297] = 0;
   out_8643315439228149675[298] = 0;
   out_8643315439228149675[299] = 0;
   out_8643315439228149675[300] = 0;
   out_8643315439228149675[301] = 0;
   out_8643315439228149675[302] = 0;
   out_8643315439228149675[303] = 0;
   out_8643315439228149675[304] = 1;
   out_8643315439228149675[305] = 0;
   out_8643315439228149675[306] = 0;
   out_8643315439228149675[307] = 0;
   out_8643315439228149675[308] = 0;
   out_8643315439228149675[309] = 0;
   out_8643315439228149675[310] = 0;
   out_8643315439228149675[311] = 0;
   out_8643315439228149675[312] = 0;
   out_8643315439228149675[313] = 0;
   out_8643315439228149675[314] = 0;
   out_8643315439228149675[315] = 0;
   out_8643315439228149675[316] = 0;
   out_8643315439228149675[317] = 0;
   out_8643315439228149675[318] = 0;
   out_8643315439228149675[319] = 0;
   out_8643315439228149675[320] = 0;
   out_8643315439228149675[321] = 0;
   out_8643315439228149675[322] = 0;
   out_8643315439228149675[323] = 1;
}
void h_4(double *state, double *unused, double *out_7462015641826867957) {
   out_7462015641826867957[0] = state[6] + state[9];
   out_7462015641826867957[1] = state[7] + state[10];
   out_7462015641826867957[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_1895835661145885224) {
   out_1895835661145885224[0] = 0;
   out_1895835661145885224[1] = 0;
   out_1895835661145885224[2] = 0;
   out_1895835661145885224[3] = 0;
   out_1895835661145885224[4] = 0;
   out_1895835661145885224[5] = 0;
   out_1895835661145885224[6] = 1;
   out_1895835661145885224[7] = 0;
   out_1895835661145885224[8] = 0;
   out_1895835661145885224[9] = 1;
   out_1895835661145885224[10] = 0;
   out_1895835661145885224[11] = 0;
   out_1895835661145885224[12] = 0;
   out_1895835661145885224[13] = 0;
   out_1895835661145885224[14] = 0;
   out_1895835661145885224[15] = 0;
   out_1895835661145885224[16] = 0;
   out_1895835661145885224[17] = 0;
   out_1895835661145885224[18] = 0;
   out_1895835661145885224[19] = 0;
   out_1895835661145885224[20] = 0;
   out_1895835661145885224[21] = 0;
   out_1895835661145885224[22] = 0;
   out_1895835661145885224[23] = 0;
   out_1895835661145885224[24] = 0;
   out_1895835661145885224[25] = 1;
   out_1895835661145885224[26] = 0;
   out_1895835661145885224[27] = 0;
   out_1895835661145885224[28] = 1;
   out_1895835661145885224[29] = 0;
   out_1895835661145885224[30] = 0;
   out_1895835661145885224[31] = 0;
   out_1895835661145885224[32] = 0;
   out_1895835661145885224[33] = 0;
   out_1895835661145885224[34] = 0;
   out_1895835661145885224[35] = 0;
   out_1895835661145885224[36] = 0;
   out_1895835661145885224[37] = 0;
   out_1895835661145885224[38] = 0;
   out_1895835661145885224[39] = 0;
   out_1895835661145885224[40] = 0;
   out_1895835661145885224[41] = 0;
   out_1895835661145885224[42] = 0;
   out_1895835661145885224[43] = 0;
   out_1895835661145885224[44] = 1;
   out_1895835661145885224[45] = 0;
   out_1895835661145885224[46] = 0;
   out_1895835661145885224[47] = 1;
   out_1895835661145885224[48] = 0;
   out_1895835661145885224[49] = 0;
   out_1895835661145885224[50] = 0;
   out_1895835661145885224[51] = 0;
   out_1895835661145885224[52] = 0;
   out_1895835661145885224[53] = 0;
}
void h_10(double *state, double *unused, double *out_1696253695475413038) {
   out_1696253695475413038[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_1696253695475413038[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_1696253695475413038[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_529424968241057016) {
   out_529424968241057016[0] = 0;
   out_529424968241057016[1] = 9.8100000000000005*cos(state[1]);
   out_529424968241057016[2] = 0;
   out_529424968241057016[3] = 0;
   out_529424968241057016[4] = -state[8];
   out_529424968241057016[5] = state[7];
   out_529424968241057016[6] = 0;
   out_529424968241057016[7] = state[5];
   out_529424968241057016[8] = -state[4];
   out_529424968241057016[9] = 0;
   out_529424968241057016[10] = 0;
   out_529424968241057016[11] = 0;
   out_529424968241057016[12] = 1;
   out_529424968241057016[13] = 0;
   out_529424968241057016[14] = 0;
   out_529424968241057016[15] = 1;
   out_529424968241057016[16] = 0;
   out_529424968241057016[17] = 0;
   out_529424968241057016[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_529424968241057016[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_529424968241057016[20] = 0;
   out_529424968241057016[21] = state[8];
   out_529424968241057016[22] = 0;
   out_529424968241057016[23] = -state[6];
   out_529424968241057016[24] = -state[5];
   out_529424968241057016[25] = 0;
   out_529424968241057016[26] = state[3];
   out_529424968241057016[27] = 0;
   out_529424968241057016[28] = 0;
   out_529424968241057016[29] = 0;
   out_529424968241057016[30] = 0;
   out_529424968241057016[31] = 1;
   out_529424968241057016[32] = 0;
   out_529424968241057016[33] = 0;
   out_529424968241057016[34] = 1;
   out_529424968241057016[35] = 0;
   out_529424968241057016[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_529424968241057016[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_529424968241057016[38] = 0;
   out_529424968241057016[39] = -state[7];
   out_529424968241057016[40] = state[6];
   out_529424968241057016[41] = 0;
   out_529424968241057016[42] = state[4];
   out_529424968241057016[43] = -state[3];
   out_529424968241057016[44] = 0;
   out_529424968241057016[45] = 0;
   out_529424968241057016[46] = 0;
   out_529424968241057016[47] = 0;
   out_529424968241057016[48] = 0;
   out_529424968241057016[49] = 0;
   out_529424968241057016[50] = 1;
   out_529424968241057016[51] = 0;
   out_529424968241057016[52] = 0;
   out_529424968241057016[53] = 1;
}
void h_13(double *state, double *unused, double *out_200685566485109395) {
   out_200685566485109395[0] = state[3];
   out_200685566485109395[1] = state[4];
   out_200685566485109395[2] = state[5];
}
void H_13(double *state, double *unused, double *out_5108109486478218025) {
   out_5108109486478218025[0] = 0;
   out_5108109486478218025[1] = 0;
   out_5108109486478218025[2] = 0;
   out_5108109486478218025[3] = 1;
   out_5108109486478218025[4] = 0;
   out_5108109486478218025[5] = 0;
   out_5108109486478218025[6] = 0;
   out_5108109486478218025[7] = 0;
   out_5108109486478218025[8] = 0;
   out_5108109486478218025[9] = 0;
   out_5108109486478218025[10] = 0;
   out_5108109486478218025[11] = 0;
   out_5108109486478218025[12] = 0;
   out_5108109486478218025[13] = 0;
   out_5108109486478218025[14] = 0;
   out_5108109486478218025[15] = 0;
   out_5108109486478218025[16] = 0;
   out_5108109486478218025[17] = 0;
   out_5108109486478218025[18] = 0;
   out_5108109486478218025[19] = 0;
   out_5108109486478218025[20] = 0;
   out_5108109486478218025[21] = 0;
   out_5108109486478218025[22] = 1;
   out_5108109486478218025[23] = 0;
   out_5108109486478218025[24] = 0;
   out_5108109486478218025[25] = 0;
   out_5108109486478218025[26] = 0;
   out_5108109486478218025[27] = 0;
   out_5108109486478218025[28] = 0;
   out_5108109486478218025[29] = 0;
   out_5108109486478218025[30] = 0;
   out_5108109486478218025[31] = 0;
   out_5108109486478218025[32] = 0;
   out_5108109486478218025[33] = 0;
   out_5108109486478218025[34] = 0;
   out_5108109486478218025[35] = 0;
   out_5108109486478218025[36] = 0;
   out_5108109486478218025[37] = 0;
   out_5108109486478218025[38] = 0;
   out_5108109486478218025[39] = 0;
   out_5108109486478218025[40] = 0;
   out_5108109486478218025[41] = 1;
   out_5108109486478218025[42] = 0;
   out_5108109486478218025[43] = 0;
   out_5108109486478218025[44] = 0;
   out_5108109486478218025[45] = 0;
   out_5108109486478218025[46] = 0;
   out_5108109486478218025[47] = 0;
   out_5108109486478218025[48] = 0;
   out_5108109486478218025[49] = 0;
   out_5108109486478218025[50] = 0;
   out_5108109486478218025[51] = 0;
   out_5108109486478218025[52] = 0;
   out_5108109486478218025[53] = 0;
}
void h_14(double *state, double *unused, double *out_7219077911193344521) {
   out_7219077911193344521[0] = state[6];
   out_7219077911193344521[1] = state[7];
   out_7219077911193344521[2] = state[8];
}
void H_14(double *state, double *unused, double *out_1186952771149487072) {
   out_1186952771149487072[0] = 0;
   out_1186952771149487072[1] = 0;
   out_1186952771149487072[2] = 0;
   out_1186952771149487072[3] = 0;
   out_1186952771149487072[4] = 0;
   out_1186952771149487072[5] = 0;
   out_1186952771149487072[6] = 1;
   out_1186952771149487072[7] = 0;
   out_1186952771149487072[8] = 0;
   out_1186952771149487072[9] = 0;
   out_1186952771149487072[10] = 0;
   out_1186952771149487072[11] = 0;
   out_1186952771149487072[12] = 0;
   out_1186952771149487072[13] = 0;
   out_1186952771149487072[14] = 0;
   out_1186952771149487072[15] = 0;
   out_1186952771149487072[16] = 0;
   out_1186952771149487072[17] = 0;
   out_1186952771149487072[18] = 0;
   out_1186952771149487072[19] = 0;
   out_1186952771149487072[20] = 0;
   out_1186952771149487072[21] = 0;
   out_1186952771149487072[22] = 0;
   out_1186952771149487072[23] = 0;
   out_1186952771149487072[24] = 0;
   out_1186952771149487072[25] = 1;
   out_1186952771149487072[26] = 0;
   out_1186952771149487072[27] = 0;
   out_1186952771149487072[28] = 0;
   out_1186952771149487072[29] = 0;
   out_1186952771149487072[30] = 0;
   out_1186952771149487072[31] = 0;
   out_1186952771149487072[32] = 0;
   out_1186952771149487072[33] = 0;
   out_1186952771149487072[34] = 0;
   out_1186952771149487072[35] = 0;
   out_1186952771149487072[36] = 0;
   out_1186952771149487072[37] = 0;
   out_1186952771149487072[38] = 0;
   out_1186952771149487072[39] = 0;
   out_1186952771149487072[40] = 0;
   out_1186952771149487072[41] = 0;
   out_1186952771149487072[42] = 0;
   out_1186952771149487072[43] = 0;
   out_1186952771149487072[44] = 1;
   out_1186952771149487072[45] = 0;
   out_1186952771149487072[46] = 0;
   out_1186952771149487072[47] = 0;
   out_1186952771149487072[48] = 0;
   out_1186952771149487072[49] = 0;
   out_1186952771149487072[50] = 0;
   out_1186952771149487072[51] = 0;
   out_1186952771149487072[52] = 0;
   out_1186952771149487072[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_5166055530169340855) {
  err_fun(nom_x, delta_x, out_5166055530169340855);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_5941644565655746980) {
  inv_err_fun(nom_x, true_x, out_5941644565655746980);
}
void pose_H_mod_fun(double *state, double *out_2718791375783431140) {
  H_mod_fun(state, out_2718791375783431140);
}
void pose_f_fun(double *state, double dt, double *out_1211815389012508863) {
  f_fun(state,  dt, out_1211815389012508863);
}
void pose_F_fun(double *state, double dt, double *out_8643315439228149675) {
  F_fun(state,  dt, out_8643315439228149675);
}
void pose_h_4(double *state, double *unused, double *out_7462015641826867957) {
  h_4(state, unused, out_7462015641826867957);
}
void pose_H_4(double *state, double *unused, double *out_1895835661145885224) {
  H_4(state, unused, out_1895835661145885224);
}
void pose_h_10(double *state, double *unused, double *out_1696253695475413038) {
  h_10(state, unused, out_1696253695475413038);
}
void pose_H_10(double *state, double *unused, double *out_529424968241057016) {
  H_10(state, unused, out_529424968241057016);
}
void pose_h_13(double *state, double *unused, double *out_200685566485109395) {
  h_13(state, unused, out_200685566485109395);
}
void pose_H_13(double *state, double *unused, double *out_5108109486478218025) {
  H_13(state, unused, out_5108109486478218025);
}
void pose_h_14(double *state, double *unused, double *out_7219077911193344521) {
  h_14(state, unused, out_7219077911193344521);
}
void pose_H_14(double *state, double *unused, double *out_1186952771149487072) {
  H_14(state, unused, out_1186952771149487072);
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
