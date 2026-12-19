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
void err_fun(double *nom_x, double *delta_x, double *out_1275247134684248613) {
   out_1275247134684248613[0] = delta_x[0] + nom_x[0];
   out_1275247134684248613[1] = delta_x[1] + nom_x[1];
   out_1275247134684248613[2] = delta_x[2] + nom_x[2];
   out_1275247134684248613[3] = delta_x[3] + nom_x[3];
   out_1275247134684248613[4] = delta_x[4] + nom_x[4];
   out_1275247134684248613[5] = delta_x[5] + nom_x[5];
   out_1275247134684248613[6] = delta_x[6] + nom_x[6];
   out_1275247134684248613[7] = delta_x[7] + nom_x[7];
   out_1275247134684248613[8] = delta_x[8] + nom_x[8];
   out_1275247134684248613[9] = delta_x[9] + nom_x[9];
   out_1275247134684248613[10] = delta_x[10] + nom_x[10];
   out_1275247134684248613[11] = delta_x[11] + nom_x[11];
   out_1275247134684248613[12] = delta_x[12] + nom_x[12];
   out_1275247134684248613[13] = delta_x[13] + nom_x[13];
   out_1275247134684248613[14] = delta_x[14] + nom_x[14];
   out_1275247134684248613[15] = delta_x[15] + nom_x[15];
   out_1275247134684248613[16] = delta_x[16] + nom_x[16];
   out_1275247134684248613[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_4833818178346226065) {
   out_4833818178346226065[0] = -nom_x[0] + true_x[0];
   out_4833818178346226065[1] = -nom_x[1] + true_x[1];
   out_4833818178346226065[2] = -nom_x[2] + true_x[2];
   out_4833818178346226065[3] = -nom_x[3] + true_x[3];
   out_4833818178346226065[4] = -nom_x[4] + true_x[4];
   out_4833818178346226065[5] = -nom_x[5] + true_x[5];
   out_4833818178346226065[6] = -nom_x[6] + true_x[6];
   out_4833818178346226065[7] = -nom_x[7] + true_x[7];
   out_4833818178346226065[8] = -nom_x[8] + true_x[8];
   out_4833818178346226065[9] = -nom_x[9] + true_x[9];
   out_4833818178346226065[10] = -nom_x[10] + true_x[10];
   out_4833818178346226065[11] = -nom_x[11] + true_x[11];
   out_4833818178346226065[12] = -nom_x[12] + true_x[12];
   out_4833818178346226065[13] = -nom_x[13] + true_x[13];
   out_4833818178346226065[14] = -nom_x[14] + true_x[14];
   out_4833818178346226065[15] = -nom_x[15] + true_x[15];
   out_4833818178346226065[16] = -nom_x[16] + true_x[16];
   out_4833818178346226065[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_5788905121898378462) {
   out_5788905121898378462[0] = 1.0;
   out_5788905121898378462[1] = 0.0;
   out_5788905121898378462[2] = 0.0;
   out_5788905121898378462[3] = 0.0;
   out_5788905121898378462[4] = 0.0;
   out_5788905121898378462[5] = 0.0;
   out_5788905121898378462[6] = 0.0;
   out_5788905121898378462[7] = 0.0;
   out_5788905121898378462[8] = 0.0;
   out_5788905121898378462[9] = 0.0;
   out_5788905121898378462[10] = 0.0;
   out_5788905121898378462[11] = 0.0;
   out_5788905121898378462[12] = 0.0;
   out_5788905121898378462[13] = 0.0;
   out_5788905121898378462[14] = 0.0;
   out_5788905121898378462[15] = 0.0;
   out_5788905121898378462[16] = 0.0;
   out_5788905121898378462[17] = 0.0;
   out_5788905121898378462[18] = 0.0;
   out_5788905121898378462[19] = 1.0;
   out_5788905121898378462[20] = 0.0;
   out_5788905121898378462[21] = 0.0;
   out_5788905121898378462[22] = 0.0;
   out_5788905121898378462[23] = 0.0;
   out_5788905121898378462[24] = 0.0;
   out_5788905121898378462[25] = 0.0;
   out_5788905121898378462[26] = 0.0;
   out_5788905121898378462[27] = 0.0;
   out_5788905121898378462[28] = 0.0;
   out_5788905121898378462[29] = 0.0;
   out_5788905121898378462[30] = 0.0;
   out_5788905121898378462[31] = 0.0;
   out_5788905121898378462[32] = 0.0;
   out_5788905121898378462[33] = 0.0;
   out_5788905121898378462[34] = 0.0;
   out_5788905121898378462[35] = 0.0;
   out_5788905121898378462[36] = 0.0;
   out_5788905121898378462[37] = 0.0;
   out_5788905121898378462[38] = 1.0;
   out_5788905121898378462[39] = 0.0;
   out_5788905121898378462[40] = 0.0;
   out_5788905121898378462[41] = 0.0;
   out_5788905121898378462[42] = 0.0;
   out_5788905121898378462[43] = 0.0;
   out_5788905121898378462[44] = 0.0;
   out_5788905121898378462[45] = 0.0;
   out_5788905121898378462[46] = 0.0;
   out_5788905121898378462[47] = 0.0;
   out_5788905121898378462[48] = 0.0;
   out_5788905121898378462[49] = 0.0;
   out_5788905121898378462[50] = 0.0;
   out_5788905121898378462[51] = 0.0;
   out_5788905121898378462[52] = 0.0;
   out_5788905121898378462[53] = 0.0;
   out_5788905121898378462[54] = 0.0;
   out_5788905121898378462[55] = 0.0;
   out_5788905121898378462[56] = 0.0;
   out_5788905121898378462[57] = 1.0;
   out_5788905121898378462[58] = 0.0;
   out_5788905121898378462[59] = 0.0;
   out_5788905121898378462[60] = 0.0;
   out_5788905121898378462[61] = 0.0;
   out_5788905121898378462[62] = 0.0;
   out_5788905121898378462[63] = 0.0;
   out_5788905121898378462[64] = 0.0;
   out_5788905121898378462[65] = 0.0;
   out_5788905121898378462[66] = 0.0;
   out_5788905121898378462[67] = 0.0;
   out_5788905121898378462[68] = 0.0;
   out_5788905121898378462[69] = 0.0;
   out_5788905121898378462[70] = 0.0;
   out_5788905121898378462[71] = 0.0;
   out_5788905121898378462[72] = 0.0;
   out_5788905121898378462[73] = 0.0;
   out_5788905121898378462[74] = 0.0;
   out_5788905121898378462[75] = 0.0;
   out_5788905121898378462[76] = 1.0;
   out_5788905121898378462[77] = 0.0;
   out_5788905121898378462[78] = 0.0;
   out_5788905121898378462[79] = 0.0;
   out_5788905121898378462[80] = 0.0;
   out_5788905121898378462[81] = 0.0;
   out_5788905121898378462[82] = 0.0;
   out_5788905121898378462[83] = 0.0;
   out_5788905121898378462[84] = 0.0;
   out_5788905121898378462[85] = 0.0;
   out_5788905121898378462[86] = 0.0;
   out_5788905121898378462[87] = 0.0;
   out_5788905121898378462[88] = 0.0;
   out_5788905121898378462[89] = 0.0;
   out_5788905121898378462[90] = 0.0;
   out_5788905121898378462[91] = 0.0;
   out_5788905121898378462[92] = 0.0;
   out_5788905121898378462[93] = 0.0;
   out_5788905121898378462[94] = 0.0;
   out_5788905121898378462[95] = 1.0;
   out_5788905121898378462[96] = 0.0;
   out_5788905121898378462[97] = 0.0;
   out_5788905121898378462[98] = 0.0;
   out_5788905121898378462[99] = 0.0;
   out_5788905121898378462[100] = 0.0;
   out_5788905121898378462[101] = 0.0;
   out_5788905121898378462[102] = 0.0;
   out_5788905121898378462[103] = 0.0;
   out_5788905121898378462[104] = 0.0;
   out_5788905121898378462[105] = 0.0;
   out_5788905121898378462[106] = 0.0;
   out_5788905121898378462[107] = 0.0;
   out_5788905121898378462[108] = 0.0;
   out_5788905121898378462[109] = 0.0;
   out_5788905121898378462[110] = 0.0;
   out_5788905121898378462[111] = 0.0;
   out_5788905121898378462[112] = 0.0;
   out_5788905121898378462[113] = 0.0;
   out_5788905121898378462[114] = 1.0;
   out_5788905121898378462[115] = 0.0;
   out_5788905121898378462[116] = 0.0;
   out_5788905121898378462[117] = 0.0;
   out_5788905121898378462[118] = 0.0;
   out_5788905121898378462[119] = 0.0;
   out_5788905121898378462[120] = 0.0;
   out_5788905121898378462[121] = 0.0;
   out_5788905121898378462[122] = 0.0;
   out_5788905121898378462[123] = 0.0;
   out_5788905121898378462[124] = 0.0;
   out_5788905121898378462[125] = 0.0;
   out_5788905121898378462[126] = 0.0;
   out_5788905121898378462[127] = 0.0;
   out_5788905121898378462[128] = 0.0;
   out_5788905121898378462[129] = 0.0;
   out_5788905121898378462[130] = 0.0;
   out_5788905121898378462[131] = 0.0;
   out_5788905121898378462[132] = 0.0;
   out_5788905121898378462[133] = 1.0;
   out_5788905121898378462[134] = 0.0;
   out_5788905121898378462[135] = 0.0;
   out_5788905121898378462[136] = 0.0;
   out_5788905121898378462[137] = 0.0;
   out_5788905121898378462[138] = 0.0;
   out_5788905121898378462[139] = 0.0;
   out_5788905121898378462[140] = 0.0;
   out_5788905121898378462[141] = 0.0;
   out_5788905121898378462[142] = 0.0;
   out_5788905121898378462[143] = 0.0;
   out_5788905121898378462[144] = 0.0;
   out_5788905121898378462[145] = 0.0;
   out_5788905121898378462[146] = 0.0;
   out_5788905121898378462[147] = 0.0;
   out_5788905121898378462[148] = 0.0;
   out_5788905121898378462[149] = 0.0;
   out_5788905121898378462[150] = 0.0;
   out_5788905121898378462[151] = 0.0;
   out_5788905121898378462[152] = 1.0;
   out_5788905121898378462[153] = 0.0;
   out_5788905121898378462[154] = 0.0;
   out_5788905121898378462[155] = 0.0;
   out_5788905121898378462[156] = 0.0;
   out_5788905121898378462[157] = 0.0;
   out_5788905121898378462[158] = 0.0;
   out_5788905121898378462[159] = 0.0;
   out_5788905121898378462[160] = 0.0;
   out_5788905121898378462[161] = 0.0;
   out_5788905121898378462[162] = 0.0;
   out_5788905121898378462[163] = 0.0;
   out_5788905121898378462[164] = 0.0;
   out_5788905121898378462[165] = 0.0;
   out_5788905121898378462[166] = 0.0;
   out_5788905121898378462[167] = 0.0;
   out_5788905121898378462[168] = 0.0;
   out_5788905121898378462[169] = 0.0;
   out_5788905121898378462[170] = 0.0;
   out_5788905121898378462[171] = 1.0;
   out_5788905121898378462[172] = 0.0;
   out_5788905121898378462[173] = 0.0;
   out_5788905121898378462[174] = 0.0;
   out_5788905121898378462[175] = 0.0;
   out_5788905121898378462[176] = 0.0;
   out_5788905121898378462[177] = 0.0;
   out_5788905121898378462[178] = 0.0;
   out_5788905121898378462[179] = 0.0;
   out_5788905121898378462[180] = 0.0;
   out_5788905121898378462[181] = 0.0;
   out_5788905121898378462[182] = 0.0;
   out_5788905121898378462[183] = 0.0;
   out_5788905121898378462[184] = 0.0;
   out_5788905121898378462[185] = 0.0;
   out_5788905121898378462[186] = 0.0;
   out_5788905121898378462[187] = 0.0;
   out_5788905121898378462[188] = 0.0;
   out_5788905121898378462[189] = 0.0;
   out_5788905121898378462[190] = 1.0;
   out_5788905121898378462[191] = 0.0;
   out_5788905121898378462[192] = 0.0;
   out_5788905121898378462[193] = 0.0;
   out_5788905121898378462[194] = 0.0;
   out_5788905121898378462[195] = 0.0;
   out_5788905121898378462[196] = 0.0;
   out_5788905121898378462[197] = 0.0;
   out_5788905121898378462[198] = 0.0;
   out_5788905121898378462[199] = 0.0;
   out_5788905121898378462[200] = 0.0;
   out_5788905121898378462[201] = 0.0;
   out_5788905121898378462[202] = 0.0;
   out_5788905121898378462[203] = 0.0;
   out_5788905121898378462[204] = 0.0;
   out_5788905121898378462[205] = 0.0;
   out_5788905121898378462[206] = 0.0;
   out_5788905121898378462[207] = 0.0;
   out_5788905121898378462[208] = 0.0;
   out_5788905121898378462[209] = 1.0;
   out_5788905121898378462[210] = 0.0;
   out_5788905121898378462[211] = 0.0;
   out_5788905121898378462[212] = 0.0;
   out_5788905121898378462[213] = 0.0;
   out_5788905121898378462[214] = 0.0;
   out_5788905121898378462[215] = 0.0;
   out_5788905121898378462[216] = 0.0;
   out_5788905121898378462[217] = 0.0;
   out_5788905121898378462[218] = 0.0;
   out_5788905121898378462[219] = 0.0;
   out_5788905121898378462[220] = 0.0;
   out_5788905121898378462[221] = 0.0;
   out_5788905121898378462[222] = 0.0;
   out_5788905121898378462[223] = 0.0;
   out_5788905121898378462[224] = 0.0;
   out_5788905121898378462[225] = 0.0;
   out_5788905121898378462[226] = 0.0;
   out_5788905121898378462[227] = 0.0;
   out_5788905121898378462[228] = 1.0;
   out_5788905121898378462[229] = 0.0;
   out_5788905121898378462[230] = 0.0;
   out_5788905121898378462[231] = 0.0;
   out_5788905121898378462[232] = 0.0;
   out_5788905121898378462[233] = 0.0;
   out_5788905121898378462[234] = 0.0;
   out_5788905121898378462[235] = 0.0;
   out_5788905121898378462[236] = 0.0;
   out_5788905121898378462[237] = 0.0;
   out_5788905121898378462[238] = 0.0;
   out_5788905121898378462[239] = 0.0;
   out_5788905121898378462[240] = 0.0;
   out_5788905121898378462[241] = 0.0;
   out_5788905121898378462[242] = 0.0;
   out_5788905121898378462[243] = 0.0;
   out_5788905121898378462[244] = 0.0;
   out_5788905121898378462[245] = 0.0;
   out_5788905121898378462[246] = 0.0;
   out_5788905121898378462[247] = 1.0;
   out_5788905121898378462[248] = 0.0;
   out_5788905121898378462[249] = 0.0;
   out_5788905121898378462[250] = 0.0;
   out_5788905121898378462[251] = 0.0;
   out_5788905121898378462[252] = 0.0;
   out_5788905121898378462[253] = 0.0;
   out_5788905121898378462[254] = 0.0;
   out_5788905121898378462[255] = 0.0;
   out_5788905121898378462[256] = 0.0;
   out_5788905121898378462[257] = 0.0;
   out_5788905121898378462[258] = 0.0;
   out_5788905121898378462[259] = 0.0;
   out_5788905121898378462[260] = 0.0;
   out_5788905121898378462[261] = 0.0;
   out_5788905121898378462[262] = 0.0;
   out_5788905121898378462[263] = 0.0;
   out_5788905121898378462[264] = 0.0;
   out_5788905121898378462[265] = 0.0;
   out_5788905121898378462[266] = 1.0;
   out_5788905121898378462[267] = 0.0;
   out_5788905121898378462[268] = 0.0;
   out_5788905121898378462[269] = 0.0;
   out_5788905121898378462[270] = 0.0;
   out_5788905121898378462[271] = 0.0;
   out_5788905121898378462[272] = 0.0;
   out_5788905121898378462[273] = 0.0;
   out_5788905121898378462[274] = 0.0;
   out_5788905121898378462[275] = 0.0;
   out_5788905121898378462[276] = 0.0;
   out_5788905121898378462[277] = 0.0;
   out_5788905121898378462[278] = 0.0;
   out_5788905121898378462[279] = 0.0;
   out_5788905121898378462[280] = 0.0;
   out_5788905121898378462[281] = 0.0;
   out_5788905121898378462[282] = 0.0;
   out_5788905121898378462[283] = 0.0;
   out_5788905121898378462[284] = 0.0;
   out_5788905121898378462[285] = 1.0;
   out_5788905121898378462[286] = 0.0;
   out_5788905121898378462[287] = 0.0;
   out_5788905121898378462[288] = 0.0;
   out_5788905121898378462[289] = 0.0;
   out_5788905121898378462[290] = 0.0;
   out_5788905121898378462[291] = 0.0;
   out_5788905121898378462[292] = 0.0;
   out_5788905121898378462[293] = 0.0;
   out_5788905121898378462[294] = 0.0;
   out_5788905121898378462[295] = 0.0;
   out_5788905121898378462[296] = 0.0;
   out_5788905121898378462[297] = 0.0;
   out_5788905121898378462[298] = 0.0;
   out_5788905121898378462[299] = 0.0;
   out_5788905121898378462[300] = 0.0;
   out_5788905121898378462[301] = 0.0;
   out_5788905121898378462[302] = 0.0;
   out_5788905121898378462[303] = 0.0;
   out_5788905121898378462[304] = 1.0;
   out_5788905121898378462[305] = 0.0;
   out_5788905121898378462[306] = 0.0;
   out_5788905121898378462[307] = 0.0;
   out_5788905121898378462[308] = 0.0;
   out_5788905121898378462[309] = 0.0;
   out_5788905121898378462[310] = 0.0;
   out_5788905121898378462[311] = 0.0;
   out_5788905121898378462[312] = 0.0;
   out_5788905121898378462[313] = 0.0;
   out_5788905121898378462[314] = 0.0;
   out_5788905121898378462[315] = 0.0;
   out_5788905121898378462[316] = 0.0;
   out_5788905121898378462[317] = 0.0;
   out_5788905121898378462[318] = 0.0;
   out_5788905121898378462[319] = 0.0;
   out_5788905121898378462[320] = 0.0;
   out_5788905121898378462[321] = 0.0;
   out_5788905121898378462[322] = 0.0;
   out_5788905121898378462[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_1273477125474368124) {
   out_1273477125474368124[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_1273477125474368124[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_1273477125474368124[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_1273477125474368124[3] = dt*state[12] + state[3];
   out_1273477125474368124[4] = dt*state[13] + state[4];
   out_1273477125474368124[5] = dt*state[14] + state[5];
   out_1273477125474368124[6] = state[6];
   out_1273477125474368124[7] = state[7];
   out_1273477125474368124[8] = state[8];
   out_1273477125474368124[9] = state[9];
   out_1273477125474368124[10] = state[10];
   out_1273477125474368124[11] = state[11];
   out_1273477125474368124[12] = state[12];
   out_1273477125474368124[13] = state[13];
   out_1273477125474368124[14] = state[14];
   out_1273477125474368124[15] = state[15];
   out_1273477125474368124[16] = state[16];
   out_1273477125474368124[17] = state[17];
}
void F_fun(double *state, double dt, double *out_2456521405459876388) {
   out_2456521405459876388[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_2456521405459876388[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_2456521405459876388[2] = 0;
   out_2456521405459876388[3] = 0;
   out_2456521405459876388[4] = 0;
   out_2456521405459876388[5] = 0;
   out_2456521405459876388[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_2456521405459876388[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_2456521405459876388[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_2456521405459876388[9] = 0;
   out_2456521405459876388[10] = 0;
   out_2456521405459876388[11] = 0;
   out_2456521405459876388[12] = 0;
   out_2456521405459876388[13] = 0;
   out_2456521405459876388[14] = 0;
   out_2456521405459876388[15] = 0;
   out_2456521405459876388[16] = 0;
   out_2456521405459876388[17] = 0;
   out_2456521405459876388[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_2456521405459876388[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_2456521405459876388[20] = 0;
   out_2456521405459876388[21] = 0;
   out_2456521405459876388[22] = 0;
   out_2456521405459876388[23] = 0;
   out_2456521405459876388[24] = 0;
   out_2456521405459876388[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_2456521405459876388[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_2456521405459876388[27] = 0;
   out_2456521405459876388[28] = 0;
   out_2456521405459876388[29] = 0;
   out_2456521405459876388[30] = 0;
   out_2456521405459876388[31] = 0;
   out_2456521405459876388[32] = 0;
   out_2456521405459876388[33] = 0;
   out_2456521405459876388[34] = 0;
   out_2456521405459876388[35] = 0;
   out_2456521405459876388[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_2456521405459876388[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_2456521405459876388[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_2456521405459876388[39] = 0;
   out_2456521405459876388[40] = 0;
   out_2456521405459876388[41] = 0;
   out_2456521405459876388[42] = 0;
   out_2456521405459876388[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_2456521405459876388[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_2456521405459876388[45] = 0;
   out_2456521405459876388[46] = 0;
   out_2456521405459876388[47] = 0;
   out_2456521405459876388[48] = 0;
   out_2456521405459876388[49] = 0;
   out_2456521405459876388[50] = 0;
   out_2456521405459876388[51] = 0;
   out_2456521405459876388[52] = 0;
   out_2456521405459876388[53] = 0;
   out_2456521405459876388[54] = 0;
   out_2456521405459876388[55] = 0;
   out_2456521405459876388[56] = 0;
   out_2456521405459876388[57] = 1;
   out_2456521405459876388[58] = 0;
   out_2456521405459876388[59] = 0;
   out_2456521405459876388[60] = 0;
   out_2456521405459876388[61] = 0;
   out_2456521405459876388[62] = 0;
   out_2456521405459876388[63] = 0;
   out_2456521405459876388[64] = 0;
   out_2456521405459876388[65] = 0;
   out_2456521405459876388[66] = dt;
   out_2456521405459876388[67] = 0;
   out_2456521405459876388[68] = 0;
   out_2456521405459876388[69] = 0;
   out_2456521405459876388[70] = 0;
   out_2456521405459876388[71] = 0;
   out_2456521405459876388[72] = 0;
   out_2456521405459876388[73] = 0;
   out_2456521405459876388[74] = 0;
   out_2456521405459876388[75] = 0;
   out_2456521405459876388[76] = 1;
   out_2456521405459876388[77] = 0;
   out_2456521405459876388[78] = 0;
   out_2456521405459876388[79] = 0;
   out_2456521405459876388[80] = 0;
   out_2456521405459876388[81] = 0;
   out_2456521405459876388[82] = 0;
   out_2456521405459876388[83] = 0;
   out_2456521405459876388[84] = 0;
   out_2456521405459876388[85] = dt;
   out_2456521405459876388[86] = 0;
   out_2456521405459876388[87] = 0;
   out_2456521405459876388[88] = 0;
   out_2456521405459876388[89] = 0;
   out_2456521405459876388[90] = 0;
   out_2456521405459876388[91] = 0;
   out_2456521405459876388[92] = 0;
   out_2456521405459876388[93] = 0;
   out_2456521405459876388[94] = 0;
   out_2456521405459876388[95] = 1;
   out_2456521405459876388[96] = 0;
   out_2456521405459876388[97] = 0;
   out_2456521405459876388[98] = 0;
   out_2456521405459876388[99] = 0;
   out_2456521405459876388[100] = 0;
   out_2456521405459876388[101] = 0;
   out_2456521405459876388[102] = 0;
   out_2456521405459876388[103] = 0;
   out_2456521405459876388[104] = dt;
   out_2456521405459876388[105] = 0;
   out_2456521405459876388[106] = 0;
   out_2456521405459876388[107] = 0;
   out_2456521405459876388[108] = 0;
   out_2456521405459876388[109] = 0;
   out_2456521405459876388[110] = 0;
   out_2456521405459876388[111] = 0;
   out_2456521405459876388[112] = 0;
   out_2456521405459876388[113] = 0;
   out_2456521405459876388[114] = 1;
   out_2456521405459876388[115] = 0;
   out_2456521405459876388[116] = 0;
   out_2456521405459876388[117] = 0;
   out_2456521405459876388[118] = 0;
   out_2456521405459876388[119] = 0;
   out_2456521405459876388[120] = 0;
   out_2456521405459876388[121] = 0;
   out_2456521405459876388[122] = 0;
   out_2456521405459876388[123] = 0;
   out_2456521405459876388[124] = 0;
   out_2456521405459876388[125] = 0;
   out_2456521405459876388[126] = 0;
   out_2456521405459876388[127] = 0;
   out_2456521405459876388[128] = 0;
   out_2456521405459876388[129] = 0;
   out_2456521405459876388[130] = 0;
   out_2456521405459876388[131] = 0;
   out_2456521405459876388[132] = 0;
   out_2456521405459876388[133] = 1;
   out_2456521405459876388[134] = 0;
   out_2456521405459876388[135] = 0;
   out_2456521405459876388[136] = 0;
   out_2456521405459876388[137] = 0;
   out_2456521405459876388[138] = 0;
   out_2456521405459876388[139] = 0;
   out_2456521405459876388[140] = 0;
   out_2456521405459876388[141] = 0;
   out_2456521405459876388[142] = 0;
   out_2456521405459876388[143] = 0;
   out_2456521405459876388[144] = 0;
   out_2456521405459876388[145] = 0;
   out_2456521405459876388[146] = 0;
   out_2456521405459876388[147] = 0;
   out_2456521405459876388[148] = 0;
   out_2456521405459876388[149] = 0;
   out_2456521405459876388[150] = 0;
   out_2456521405459876388[151] = 0;
   out_2456521405459876388[152] = 1;
   out_2456521405459876388[153] = 0;
   out_2456521405459876388[154] = 0;
   out_2456521405459876388[155] = 0;
   out_2456521405459876388[156] = 0;
   out_2456521405459876388[157] = 0;
   out_2456521405459876388[158] = 0;
   out_2456521405459876388[159] = 0;
   out_2456521405459876388[160] = 0;
   out_2456521405459876388[161] = 0;
   out_2456521405459876388[162] = 0;
   out_2456521405459876388[163] = 0;
   out_2456521405459876388[164] = 0;
   out_2456521405459876388[165] = 0;
   out_2456521405459876388[166] = 0;
   out_2456521405459876388[167] = 0;
   out_2456521405459876388[168] = 0;
   out_2456521405459876388[169] = 0;
   out_2456521405459876388[170] = 0;
   out_2456521405459876388[171] = 1;
   out_2456521405459876388[172] = 0;
   out_2456521405459876388[173] = 0;
   out_2456521405459876388[174] = 0;
   out_2456521405459876388[175] = 0;
   out_2456521405459876388[176] = 0;
   out_2456521405459876388[177] = 0;
   out_2456521405459876388[178] = 0;
   out_2456521405459876388[179] = 0;
   out_2456521405459876388[180] = 0;
   out_2456521405459876388[181] = 0;
   out_2456521405459876388[182] = 0;
   out_2456521405459876388[183] = 0;
   out_2456521405459876388[184] = 0;
   out_2456521405459876388[185] = 0;
   out_2456521405459876388[186] = 0;
   out_2456521405459876388[187] = 0;
   out_2456521405459876388[188] = 0;
   out_2456521405459876388[189] = 0;
   out_2456521405459876388[190] = 1;
   out_2456521405459876388[191] = 0;
   out_2456521405459876388[192] = 0;
   out_2456521405459876388[193] = 0;
   out_2456521405459876388[194] = 0;
   out_2456521405459876388[195] = 0;
   out_2456521405459876388[196] = 0;
   out_2456521405459876388[197] = 0;
   out_2456521405459876388[198] = 0;
   out_2456521405459876388[199] = 0;
   out_2456521405459876388[200] = 0;
   out_2456521405459876388[201] = 0;
   out_2456521405459876388[202] = 0;
   out_2456521405459876388[203] = 0;
   out_2456521405459876388[204] = 0;
   out_2456521405459876388[205] = 0;
   out_2456521405459876388[206] = 0;
   out_2456521405459876388[207] = 0;
   out_2456521405459876388[208] = 0;
   out_2456521405459876388[209] = 1;
   out_2456521405459876388[210] = 0;
   out_2456521405459876388[211] = 0;
   out_2456521405459876388[212] = 0;
   out_2456521405459876388[213] = 0;
   out_2456521405459876388[214] = 0;
   out_2456521405459876388[215] = 0;
   out_2456521405459876388[216] = 0;
   out_2456521405459876388[217] = 0;
   out_2456521405459876388[218] = 0;
   out_2456521405459876388[219] = 0;
   out_2456521405459876388[220] = 0;
   out_2456521405459876388[221] = 0;
   out_2456521405459876388[222] = 0;
   out_2456521405459876388[223] = 0;
   out_2456521405459876388[224] = 0;
   out_2456521405459876388[225] = 0;
   out_2456521405459876388[226] = 0;
   out_2456521405459876388[227] = 0;
   out_2456521405459876388[228] = 1;
   out_2456521405459876388[229] = 0;
   out_2456521405459876388[230] = 0;
   out_2456521405459876388[231] = 0;
   out_2456521405459876388[232] = 0;
   out_2456521405459876388[233] = 0;
   out_2456521405459876388[234] = 0;
   out_2456521405459876388[235] = 0;
   out_2456521405459876388[236] = 0;
   out_2456521405459876388[237] = 0;
   out_2456521405459876388[238] = 0;
   out_2456521405459876388[239] = 0;
   out_2456521405459876388[240] = 0;
   out_2456521405459876388[241] = 0;
   out_2456521405459876388[242] = 0;
   out_2456521405459876388[243] = 0;
   out_2456521405459876388[244] = 0;
   out_2456521405459876388[245] = 0;
   out_2456521405459876388[246] = 0;
   out_2456521405459876388[247] = 1;
   out_2456521405459876388[248] = 0;
   out_2456521405459876388[249] = 0;
   out_2456521405459876388[250] = 0;
   out_2456521405459876388[251] = 0;
   out_2456521405459876388[252] = 0;
   out_2456521405459876388[253] = 0;
   out_2456521405459876388[254] = 0;
   out_2456521405459876388[255] = 0;
   out_2456521405459876388[256] = 0;
   out_2456521405459876388[257] = 0;
   out_2456521405459876388[258] = 0;
   out_2456521405459876388[259] = 0;
   out_2456521405459876388[260] = 0;
   out_2456521405459876388[261] = 0;
   out_2456521405459876388[262] = 0;
   out_2456521405459876388[263] = 0;
   out_2456521405459876388[264] = 0;
   out_2456521405459876388[265] = 0;
   out_2456521405459876388[266] = 1;
   out_2456521405459876388[267] = 0;
   out_2456521405459876388[268] = 0;
   out_2456521405459876388[269] = 0;
   out_2456521405459876388[270] = 0;
   out_2456521405459876388[271] = 0;
   out_2456521405459876388[272] = 0;
   out_2456521405459876388[273] = 0;
   out_2456521405459876388[274] = 0;
   out_2456521405459876388[275] = 0;
   out_2456521405459876388[276] = 0;
   out_2456521405459876388[277] = 0;
   out_2456521405459876388[278] = 0;
   out_2456521405459876388[279] = 0;
   out_2456521405459876388[280] = 0;
   out_2456521405459876388[281] = 0;
   out_2456521405459876388[282] = 0;
   out_2456521405459876388[283] = 0;
   out_2456521405459876388[284] = 0;
   out_2456521405459876388[285] = 1;
   out_2456521405459876388[286] = 0;
   out_2456521405459876388[287] = 0;
   out_2456521405459876388[288] = 0;
   out_2456521405459876388[289] = 0;
   out_2456521405459876388[290] = 0;
   out_2456521405459876388[291] = 0;
   out_2456521405459876388[292] = 0;
   out_2456521405459876388[293] = 0;
   out_2456521405459876388[294] = 0;
   out_2456521405459876388[295] = 0;
   out_2456521405459876388[296] = 0;
   out_2456521405459876388[297] = 0;
   out_2456521405459876388[298] = 0;
   out_2456521405459876388[299] = 0;
   out_2456521405459876388[300] = 0;
   out_2456521405459876388[301] = 0;
   out_2456521405459876388[302] = 0;
   out_2456521405459876388[303] = 0;
   out_2456521405459876388[304] = 1;
   out_2456521405459876388[305] = 0;
   out_2456521405459876388[306] = 0;
   out_2456521405459876388[307] = 0;
   out_2456521405459876388[308] = 0;
   out_2456521405459876388[309] = 0;
   out_2456521405459876388[310] = 0;
   out_2456521405459876388[311] = 0;
   out_2456521405459876388[312] = 0;
   out_2456521405459876388[313] = 0;
   out_2456521405459876388[314] = 0;
   out_2456521405459876388[315] = 0;
   out_2456521405459876388[316] = 0;
   out_2456521405459876388[317] = 0;
   out_2456521405459876388[318] = 0;
   out_2456521405459876388[319] = 0;
   out_2456521405459876388[320] = 0;
   out_2456521405459876388[321] = 0;
   out_2456521405459876388[322] = 0;
   out_2456521405459876388[323] = 1;
}
void h_4(double *state, double *unused, double *out_1443871871263512241) {
   out_1443871871263512241[0] = state[6] + state[9];
   out_1443871871263512241[1] = state[7] + state[10];
   out_1443871871263512241[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_5034744119843665855) {
   out_5034744119843665855[0] = 0;
   out_5034744119843665855[1] = 0;
   out_5034744119843665855[2] = 0;
   out_5034744119843665855[3] = 0;
   out_5034744119843665855[4] = 0;
   out_5034744119843665855[5] = 0;
   out_5034744119843665855[6] = 1;
   out_5034744119843665855[7] = 0;
   out_5034744119843665855[8] = 0;
   out_5034744119843665855[9] = 1;
   out_5034744119843665855[10] = 0;
   out_5034744119843665855[11] = 0;
   out_5034744119843665855[12] = 0;
   out_5034744119843665855[13] = 0;
   out_5034744119843665855[14] = 0;
   out_5034744119843665855[15] = 0;
   out_5034744119843665855[16] = 0;
   out_5034744119843665855[17] = 0;
   out_5034744119843665855[18] = 0;
   out_5034744119843665855[19] = 0;
   out_5034744119843665855[20] = 0;
   out_5034744119843665855[21] = 0;
   out_5034744119843665855[22] = 0;
   out_5034744119843665855[23] = 0;
   out_5034744119843665855[24] = 0;
   out_5034744119843665855[25] = 1;
   out_5034744119843665855[26] = 0;
   out_5034744119843665855[27] = 0;
   out_5034744119843665855[28] = 1;
   out_5034744119843665855[29] = 0;
   out_5034744119843665855[30] = 0;
   out_5034744119843665855[31] = 0;
   out_5034744119843665855[32] = 0;
   out_5034744119843665855[33] = 0;
   out_5034744119843665855[34] = 0;
   out_5034744119843665855[35] = 0;
   out_5034744119843665855[36] = 0;
   out_5034744119843665855[37] = 0;
   out_5034744119843665855[38] = 0;
   out_5034744119843665855[39] = 0;
   out_5034744119843665855[40] = 0;
   out_5034744119843665855[41] = 0;
   out_5034744119843665855[42] = 0;
   out_5034744119843665855[43] = 0;
   out_5034744119843665855[44] = 1;
   out_5034744119843665855[45] = 0;
   out_5034744119843665855[46] = 0;
   out_5034744119843665855[47] = 1;
   out_5034744119843665855[48] = 0;
   out_5034744119843665855[49] = 0;
   out_5034744119843665855[50] = 0;
   out_5034744119843665855[51] = 0;
   out_5034744119843665855[52] = 0;
   out_5034744119843665855[53] = 0;
}
void h_10(double *state, double *unused, double *out_4954285993902252844) {
   out_4954285993902252844[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_4954285993902252844[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_4954285993902252844[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_4131724620586597219) {
   out_4131724620586597219[0] = 0;
   out_4131724620586597219[1] = 9.8100000000000005*cos(state[1]);
   out_4131724620586597219[2] = 0;
   out_4131724620586597219[3] = 0;
   out_4131724620586597219[4] = -state[8];
   out_4131724620586597219[5] = state[7];
   out_4131724620586597219[6] = 0;
   out_4131724620586597219[7] = state[5];
   out_4131724620586597219[8] = -state[4];
   out_4131724620586597219[9] = 0;
   out_4131724620586597219[10] = 0;
   out_4131724620586597219[11] = 0;
   out_4131724620586597219[12] = 1;
   out_4131724620586597219[13] = 0;
   out_4131724620586597219[14] = 0;
   out_4131724620586597219[15] = 1;
   out_4131724620586597219[16] = 0;
   out_4131724620586597219[17] = 0;
   out_4131724620586597219[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_4131724620586597219[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_4131724620586597219[20] = 0;
   out_4131724620586597219[21] = state[8];
   out_4131724620586597219[22] = 0;
   out_4131724620586597219[23] = -state[6];
   out_4131724620586597219[24] = -state[5];
   out_4131724620586597219[25] = 0;
   out_4131724620586597219[26] = state[3];
   out_4131724620586597219[27] = 0;
   out_4131724620586597219[28] = 0;
   out_4131724620586597219[29] = 0;
   out_4131724620586597219[30] = 0;
   out_4131724620586597219[31] = 1;
   out_4131724620586597219[32] = 0;
   out_4131724620586597219[33] = 0;
   out_4131724620586597219[34] = 1;
   out_4131724620586597219[35] = 0;
   out_4131724620586597219[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_4131724620586597219[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_4131724620586597219[38] = 0;
   out_4131724620586597219[39] = -state[7];
   out_4131724620586597219[40] = state[6];
   out_4131724620586597219[41] = 0;
   out_4131724620586597219[42] = state[4];
   out_4131724620586597219[43] = -state[3];
   out_4131724620586597219[44] = 0;
   out_4131724620586597219[45] = 0;
   out_4131724620586597219[46] = 0;
   out_4131724620586597219[47] = 0;
   out_4131724620586597219[48] = 0;
   out_4131724620586597219[49] = 0;
   out_4131724620586597219[50] = 1;
   out_4131724620586597219[51] = 0;
   out_4131724620586597219[52] = 0;
   out_4131724620586597219[53] = 1;
}
void h_13(double *state, double *unused, double *out_456194144531048951) {
   out_456194144531048951[0] = state[3];
   out_456194144531048951[1] = state[4];
   out_456194144531048951[2] = state[5];
}
void H_13(double *state, double *unused, double *out_2575887088473035074) {
   out_2575887088473035074[0] = 0;
   out_2575887088473035074[1] = 0;
   out_2575887088473035074[2] = 0;
   out_2575887088473035074[3] = 1;
   out_2575887088473035074[4] = 0;
   out_2575887088473035074[5] = 0;
   out_2575887088473035074[6] = 0;
   out_2575887088473035074[7] = 0;
   out_2575887088473035074[8] = 0;
   out_2575887088473035074[9] = 0;
   out_2575887088473035074[10] = 0;
   out_2575887088473035074[11] = 0;
   out_2575887088473035074[12] = 0;
   out_2575887088473035074[13] = 0;
   out_2575887088473035074[14] = 0;
   out_2575887088473035074[15] = 0;
   out_2575887088473035074[16] = 0;
   out_2575887088473035074[17] = 0;
   out_2575887088473035074[18] = 0;
   out_2575887088473035074[19] = 0;
   out_2575887088473035074[20] = 0;
   out_2575887088473035074[21] = 0;
   out_2575887088473035074[22] = 1;
   out_2575887088473035074[23] = 0;
   out_2575887088473035074[24] = 0;
   out_2575887088473035074[25] = 0;
   out_2575887088473035074[26] = 0;
   out_2575887088473035074[27] = 0;
   out_2575887088473035074[28] = 0;
   out_2575887088473035074[29] = 0;
   out_2575887088473035074[30] = 0;
   out_2575887088473035074[31] = 0;
   out_2575887088473035074[32] = 0;
   out_2575887088473035074[33] = 0;
   out_2575887088473035074[34] = 0;
   out_2575887088473035074[35] = 0;
   out_2575887088473035074[36] = 0;
   out_2575887088473035074[37] = 0;
   out_2575887088473035074[38] = 0;
   out_2575887088473035074[39] = 0;
   out_2575887088473035074[40] = 0;
   out_2575887088473035074[41] = 1;
   out_2575887088473035074[42] = 0;
   out_2575887088473035074[43] = 0;
   out_2575887088473035074[44] = 0;
   out_2575887088473035074[45] = 0;
   out_2575887088473035074[46] = 0;
   out_2575887088473035074[47] = 0;
   out_2575887088473035074[48] = 0;
   out_2575887088473035074[49] = 0;
   out_2575887088473035074[50] = 0;
   out_2575887088473035074[51] = 0;
   out_2575887088473035074[52] = 0;
   out_2575887088473035074[53] = 0;
}
void h_14(double *state, double *unused, double *out_7867934908533828210) {
   out_7867934908533828210[0] = state[6];
   out_7867934908533828210[1] = state[7];
   out_7867934908533828210[2] = state[8];
}
void H_14(double *state, double *unused, double *out_1071503263504181326) {
   out_1071503263504181326[0] = 0;
   out_1071503263504181326[1] = 0;
   out_1071503263504181326[2] = 0;
   out_1071503263504181326[3] = 0;
   out_1071503263504181326[4] = 0;
   out_1071503263504181326[5] = 0;
   out_1071503263504181326[6] = 1;
   out_1071503263504181326[7] = 0;
   out_1071503263504181326[8] = 0;
   out_1071503263504181326[9] = 0;
   out_1071503263504181326[10] = 0;
   out_1071503263504181326[11] = 0;
   out_1071503263504181326[12] = 0;
   out_1071503263504181326[13] = 0;
   out_1071503263504181326[14] = 0;
   out_1071503263504181326[15] = 0;
   out_1071503263504181326[16] = 0;
   out_1071503263504181326[17] = 0;
   out_1071503263504181326[18] = 0;
   out_1071503263504181326[19] = 0;
   out_1071503263504181326[20] = 0;
   out_1071503263504181326[21] = 0;
   out_1071503263504181326[22] = 0;
   out_1071503263504181326[23] = 0;
   out_1071503263504181326[24] = 0;
   out_1071503263504181326[25] = 1;
   out_1071503263504181326[26] = 0;
   out_1071503263504181326[27] = 0;
   out_1071503263504181326[28] = 0;
   out_1071503263504181326[29] = 0;
   out_1071503263504181326[30] = 0;
   out_1071503263504181326[31] = 0;
   out_1071503263504181326[32] = 0;
   out_1071503263504181326[33] = 0;
   out_1071503263504181326[34] = 0;
   out_1071503263504181326[35] = 0;
   out_1071503263504181326[36] = 0;
   out_1071503263504181326[37] = 0;
   out_1071503263504181326[38] = 0;
   out_1071503263504181326[39] = 0;
   out_1071503263504181326[40] = 0;
   out_1071503263504181326[41] = 0;
   out_1071503263504181326[42] = 0;
   out_1071503263504181326[43] = 0;
   out_1071503263504181326[44] = 1;
   out_1071503263504181326[45] = 0;
   out_1071503263504181326[46] = 0;
   out_1071503263504181326[47] = 0;
   out_1071503263504181326[48] = 0;
   out_1071503263504181326[49] = 0;
   out_1071503263504181326[50] = 0;
   out_1071503263504181326[51] = 0;
   out_1071503263504181326[52] = 0;
   out_1071503263504181326[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_1275247134684248613) {
  err_fun(nom_x, delta_x, out_1275247134684248613);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_4833818178346226065) {
  inv_err_fun(nom_x, true_x, out_4833818178346226065);
}
void pose_H_mod_fun(double *state, double *out_5788905121898378462) {
  H_mod_fun(state, out_5788905121898378462);
}
void pose_f_fun(double *state, double dt, double *out_1273477125474368124) {
  f_fun(state,  dt, out_1273477125474368124);
}
void pose_F_fun(double *state, double dt, double *out_2456521405459876388) {
  F_fun(state,  dt, out_2456521405459876388);
}
void pose_h_4(double *state, double *unused, double *out_1443871871263512241) {
  h_4(state, unused, out_1443871871263512241);
}
void pose_H_4(double *state, double *unused, double *out_5034744119843665855) {
  H_4(state, unused, out_5034744119843665855);
}
void pose_h_10(double *state, double *unused, double *out_4954285993902252844) {
  h_10(state, unused, out_4954285993902252844);
}
void pose_H_10(double *state, double *unused, double *out_4131724620586597219) {
  H_10(state, unused, out_4131724620586597219);
}
void pose_h_13(double *state, double *unused, double *out_456194144531048951) {
  h_13(state, unused, out_456194144531048951);
}
void pose_H_13(double *state, double *unused, double *out_2575887088473035074) {
  H_13(state, unused, out_2575887088473035074);
}
void pose_h_14(double *state, double *unused, double *out_7867934908533828210) {
  h_14(state, unused, out_7867934908533828210);
}
void pose_H_14(double *state, double *unused, double *out_1071503263504181326) {
  H_14(state, unused, out_1071503263504181326);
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
