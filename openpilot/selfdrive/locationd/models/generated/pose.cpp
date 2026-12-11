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
void err_fun(double *nom_x, double *delta_x, double *out_5518538032065638623) {
   out_5518538032065638623[0] = delta_x[0] + nom_x[0];
   out_5518538032065638623[1] = delta_x[1] + nom_x[1];
   out_5518538032065638623[2] = delta_x[2] + nom_x[2];
   out_5518538032065638623[3] = delta_x[3] + nom_x[3];
   out_5518538032065638623[4] = delta_x[4] + nom_x[4];
   out_5518538032065638623[5] = delta_x[5] + nom_x[5];
   out_5518538032065638623[6] = delta_x[6] + nom_x[6];
   out_5518538032065638623[7] = delta_x[7] + nom_x[7];
   out_5518538032065638623[8] = delta_x[8] + nom_x[8];
   out_5518538032065638623[9] = delta_x[9] + nom_x[9];
   out_5518538032065638623[10] = delta_x[10] + nom_x[10];
   out_5518538032065638623[11] = delta_x[11] + nom_x[11];
   out_5518538032065638623[12] = delta_x[12] + nom_x[12];
   out_5518538032065638623[13] = delta_x[13] + nom_x[13];
   out_5518538032065638623[14] = delta_x[14] + nom_x[14];
   out_5518538032065638623[15] = delta_x[15] + nom_x[15];
   out_5518538032065638623[16] = delta_x[16] + nom_x[16];
   out_5518538032065638623[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_5590958098246989244) {
   out_5590958098246989244[0] = -nom_x[0] + true_x[0];
   out_5590958098246989244[1] = -nom_x[1] + true_x[1];
   out_5590958098246989244[2] = -nom_x[2] + true_x[2];
   out_5590958098246989244[3] = -nom_x[3] + true_x[3];
   out_5590958098246989244[4] = -nom_x[4] + true_x[4];
   out_5590958098246989244[5] = -nom_x[5] + true_x[5];
   out_5590958098246989244[6] = -nom_x[6] + true_x[6];
   out_5590958098246989244[7] = -nom_x[7] + true_x[7];
   out_5590958098246989244[8] = -nom_x[8] + true_x[8];
   out_5590958098246989244[9] = -nom_x[9] + true_x[9];
   out_5590958098246989244[10] = -nom_x[10] + true_x[10];
   out_5590958098246989244[11] = -nom_x[11] + true_x[11];
   out_5590958098246989244[12] = -nom_x[12] + true_x[12];
   out_5590958098246989244[13] = -nom_x[13] + true_x[13];
   out_5590958098246989244[14] = -nom_x[14] + true_x[14];
   out_5590958098246989244[15] = -nom_x[15] + true_x[15];
   out_5590958098246989244[16] = -nom_x[16] + true_x[16];
   out_5590958098246989244[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_4480435651531968892) {
   out_4480435651531968892[0] = 1.0;
   out_4480435651531968892[1] = 0.0;
   out_4480435651531968892[2] = 0.0;
   out_4480435651531968892[3] = 0.0;
   out_4480435651531968892[4] = 0.0;
   out_4480435651531968892[5] = 0.0;
   out_4480435651531968892[6] = 0.0;
   out_4480435651531968892[7] = 0.0;
   out_4480435651531968892[8] = 0.0;
   out_4480435651531968892[9] = 0.0;
   out_4480435651531968892[10] = 0.0;
   out_4480435651531968892[11] = 0.0;
   out_4480435651531968892[12] = 0.0;
   out_4480435651531968892[13] = 0.0;
   out_4480435651531968892[14] = 0.0;
   out_4480435651531968892[15] = 0.0;
   out_4480435651531968892[16] = 0.0;
   out_4480435651531968892[17] = 0.0;
   out_4480435651531968892[18] = 0.0;
   out_4480435651531968892[19] = 1.0;
   out_4480435651531968892[20] = 0.0;
   out_4480435651531968892[21] = 0.0;
   out_4480435651531968892[22] = 0.0;
   out_4480435651531968892[23] = 0.0;
   out_4480435651531968892[24] = 0.0;
   out_4480435651531968892[25] = 0.0;
   out_4480435651531968892[26] = 0.0;
   out_4480435651531968892[27] = 0.0;
   out_4480435651531968892[28] = 0.0;
   out_4480435651531968892[29] = 0.0;
   out_4480435651531968892[30] = 0.0;
   out_4480435651531968892[31] = 0.0;
   out_4480435651531968892[32] = 0.0;
   out_4480435651531968892[33] = 0.0;
   out_4480435651531968892[34] = 0.0;
   out_4480435651531968892[35] = 0.0;
   out_4480435651531968892[36] = 0.0;
   out_4480435651531968892[37] = 0.0;
   out_4480435651531968892[38] = 1.0;
   out_4480435651531968892[39] = 0.0;
   out_4480435651531968892[40] = 0.0;
   out_4480435651531968892[41] = 0.0;
   out_4480435651531968892[42] = 0.0;
   out_4480435651531968892[43] = 0.0;
   out_4480435651531968892[44] = 0.0;
   out_4480435651531968892[45] = 0.0;
   out_4480435651531968892[46] = 0.0;
   out_4480435651531968892[47] = 0.0;
   out_4480435651531968892[48] = 0.0;
   out_4480435651531968892[49] = 0.0;
   out_4480435651531968892[50] = 0.0;
   out_4480435651531968892[51] = 0.0;
   out_4480435651531968892[52] = 0.0;
   out_4480435651531968892[53] = 0.0;
   out_4480435651531968892[54] = 0.0;
   out_4480435651531968892[55] = 0.0;
   out_4480435651531968892[56] = 0.0;
   out_4480435651531968892[57] = 1.0;
   out_4480435651531968892[58] = 0.0;
   out_4480435651531968892[59] = 0.0;
   out_4480435651531968892[60] = 0.0;
   out_4480435651531968892[61] = 0.0;
   out_4480435651531968892[62] = 0.0;
   out_4480435651531968892[63] = 0.0;
   out_4480435651531968892[64] = 0.0;
   out_4480435651531968892[65] = 0.0;
   out_4480435651531968892[66] = 0.0;
   out_4480435651531968892[67] = 0.0;
   out_4480435651531968892[68] = 0.0;
   out_4480435651531968892[69] = 0.0;
   out_4480435651531968892[70] = 0.0;
   out_4480435651531968892[71] = 0.0;
   out_4480435651531968892[72] = 0.0;
   out_4480435651531968892[73] = 0.0;
   out_4480435651531968892[74] = 0.0;
   out_4480435651531968892[75] = 0.0;
   out_4480435651531968892[76] = 1.0;
   out_4480435651531968892[77] = 0.0;
   out_4480435651531968892[78] = 0.0;
   out_4480435651531968892[79] = 0.0;
   out_4480435651531968892[80] = 0.0;
   out_4480435651531968892[81] = 0.0;
   out_4480435651531968892[82] = 0.0;
   out_4480435651531968892[83] = 0.0;
   out_4480435651531968892[84] = 0.0;
   out_4480435651531968892[85] = 0.0;
   out_4480435651531968892[86] = 0.0;
   out_4480435651531968892[87] = 0.0;
   out_4480435651531968892[88] = 0.0;
   out_4480435651531968892[89] = 0.0;
   out_4480435651531968892[90] = 0.0;
   out_4480435651531968892[91] = 0.0;
   out_4480435651531968892[92] = 0.0;
   out_4480435651531968892[93] = 0.0;
   out_4480435651531968892[94] = 0.0;
   out_4480435651531968892[95] = 1.0;
   out_4480435651531968892[96] = 0.0;
   out_4480435651531968892[97] = 0.0;
   out_4480435651531968892[98] = 0.0;
   out_4480435651531968892[99] = 0.0;
   out_4480435651531968892[100] = 0.0;
   out_4480435651531968892[101] = 0.0;
   out_4480435651531968892[102] = 0.0;
   out_4480435651531968892[103] = 0.0;
   out_4480435651531968892[104] = 0.0;
   out_4480435651531968892[105] = 0.0;
   out_4480435651531968892[106] = 0.0;
   out_4480435651531968892[107] = 0.0;
   out_4480435651531968892[108] = 0.0;
   out_4480435651531968892[109] = 0.0;
   out_4480435651531968892[110] = 0.0;
   out_4480435651531968892[111] = 0.0;
   out_4480435651531968892[112] = 0.0;
   out_4480435651531968892[113] = 0.0;
   out_4480435651531968892[114] = 1.0;
   out_4480435651531968892[115] = 0.0;
   out_4480435651531968892[116] = 0.0;
   out_4480435651531968892[117] = 0.0;
   out_4480435651531968892[118] = 0.0;
   out_4480435651531968892[119] = 0.0;
   out_4480435651531968892[120] = 0.0;
   out_4480435651531968892[121] = 0.0;
   out_4480435651531968892[122] = 0.0;
   out_4480435651531968892[123] = 0.0;
   out_4480435651531968892[124] = 0.0;
   out_4480435651531968892[125] = 0.0;
   out_4480435651531968892[126] = 0.0;
   out_4480435651531968892[127] = 0.0;
   out_4480435651531968892[128] = 0.0;
   out_4480435651531968892[129] = 0.0;
   out_4480435651531968892[130] = 0.0;
   out_4480435651531968892[131] = 0.0;
   out_4480435651531968892[132] = 0.0;
   out_4480435651531968892[133] = 1.0;
   out_4480435651531968892[134] = 0.0;
   out_4480435651531968892[135] = 0.0;
   out_4480435651531968892[136] = 0.0;
   out_4480435651531968892[137] = 0.0;
   out_4480435651531968892[138] = 0.0;
   out_4480435651531968892[139] = 0.0;
   out_4480435651531968892[140] = 0.0;
   out_4480435651531968892[141] = 0.0;
   out_4480435651531968892[142] = 0.0;
   out_4480435651531968892[143] = 0.0;
   out_4480435651531968892[144] = 0.0;
   out_4480435651531968892[145] = 0.0;
   out_4480435651531968892[146] = 0.0;
   out_4480435651531968892[147] = 0.0;
   out_4480435651531968892[148] = 0.0;
   out_4480435651531968892[149] = 0.0;
   out_4480435651531968892[150] = 0.0;
   out_4480435651531968892[151] = 0.0;
   out_4480435651531968892[152] = 1.0;
   out_4480435651531968892[153] = 0.0;
   out_4480435651531968892[154] = 0.0;
   out_4480435651531968892[155] = 0.0;
   out_4480435651531968892[156] = 0.0;
   out_4480435651531968892[157] = 0.0;
   out_4480435651531968892[158] = 0.0;
   out_4480435651531968892[159] = 0.0;
   out_4480435651531968892[160] = 0.0;
   out_4480435651531968892[161] = 0.0;
   out_4480435651531968892[162] = 0.0;
   out_4480435651531968892[163] = 0.0;
   out_4480435651531968892[164] = 0.0;
   out_4480435651531968892[165] = 0.0;
   out_4480435651531968892[166] = 0.0;
   out_4480435651531968892[167] = 0.0;
   out_4480435651531968892[168] = 0.0;
   out_4480435651531968892[169] = 0.0;
   out_4480435651531968892[170] = 0.0;
   out_4480435651531968892[171] = 1.0;
   out_4480435651531968892[172] = 0.0;
   out_4480435651531968892[173] = 0.0;
   out_4480435651531968892[174] = 0.0;
   out_4480435651531968892[175] = 0.0;
   out_4480435651531968892[176] = 0.0;
   out_4480435651531968892[177] = 0.0;
   out_4480435651531968892[178] = 0.0;
   out_4480435651531968892[179] = 0.0;
   out_4480435651531968892[180] = 0.0;
   out_4480435651531968892[181] = 0.0;
   out_4480435651531968892[182] = 0.0;
   out_4480435651531968892[183] = 0.0;
   out_4480435651531968892[184] = 0.0;
   out_4480435651531968892[185] = 0.0;
   out_4480435651531968892[186] = 0.0;
   out_4480435651531968892[187] = 0.0;
   out_4480435651531968892[188] = 0.0;
   out_4480435651531968892[189] = 0.0;
   out_4480435651531968892[190] = 1.0;
   out_4480435651531968892[191] = 0.0;
   out_4480435651531968892[192] = 0.0;
   out_4480435651531968892[193] = 0.0;
   out_4480435651531968892[194] = 0.0;
   out_4480435651531968892[195] = 0.0;
   out_4480435651531968892[196] = 0.0;
   out_4480435651531968892[197] = 0.0;
   out_4480435651531968892[198] = 0.0;
   out_4480435651531968892[199] = 0.0;
   out_4480435651531968892[200] = 0.0;
   out_4480435651531968892[201] = 0.0;
   out_4480435651531968892[202] = 0.0;
   out_4480435651531968892[203] = 0.0;
   out_4480435651531968892[204] = 0.0;
   out_4480435651531968892[205] = 0.0;
   out_4480435651531968892[206] = 0.0;
   out_4480435651531968892[207] = 0.0;
   out_4480435651531968892[208] = 0.0;
   out_4480435651531968892[209] = 1.0;
   out_4480435651531968892[210] = 0.0;
   out_4480435651531968892[211] = 0.0;
   out_4480435651531968892[212] = 0.0;
   out_4480435651531968892[213] = 0.0;
   out_4480435651531968892[214] = 0.0;
   out_4480435651531968892[215] = 0.0;
   out_4480435651531968892[216] = 0.0;
   out_4480435651531968892[217] = 0.0;
   out_4480435651531968892[218] = 0.0;
   out_4480435651531968892[219] = 0.0;
   out_4480435651531968892[220] = 0.0;
   out_4480435651531968892[221] = 0.0;
   out_4480435651531968892[222] = 0.0;
   out_4480435651531968892[223] = 0.0;
   out_4480435651531968892[224] = 0.0;
   out_4480435651531968892[225] = 0.0;
   out_4480435651531968892[226] = 0.0;
   out_4480435651531968892[227] = 0.0;
   out_4480435651531968892[228] = 1.0;
   out_4480435651531968892[229] = 0.0;
   out_4480435651531968892[230] = 0.0;
   out_4480435651531968892[231] = 0.0;
   out_4480435651531968892[232] = 0.0;
   out_4480435651531968892[233] = 0.0;
   out_4480435651531968892[234] = 0.0;
   out_4480435651531968892[235] = 0.0;
   out_4480435651531968892[236] = 0.0;
   out_4480435651531968892[237] = 0.0;
   out_4480435651531968892[238] = 0.0;
   out_4480435651531968892[239] = 0.0;
   out_4480435651531968892[240] = 0.0;
   out_4480435651531968892[241] = 0.0;
   out_4480435651531968892[242] = 0.0;
   out_4480435651531968892[243] = 0.0;
   out_4480435651531968892[244] = 0.0;
   out_4480435651531968892[245] = 0.0;
   out_4480435651531968892[246] = 0.0;
   out_4480435651531968892[247] = 1.0;
   out_4480435651531968892[248] = 0.0;
   out_4480435651531968892[249] = 0.0;
   out_4480435651531968892[250] = 0.0;
   out_4480435651531968892[251] = 0.0;
   out_4480435651531968892[252] = 0.0;
   out_4480435651531968892[253] = 0.0;
   out_4480435651531968892[254] = 0.0;
   out_4480435651531968892[255] = 0.0;
   out_4480435651531968892[256] = 0.0;
   out_4480435651531968892[257] = 0.0;
   out_4480435651531968892[258] = 0.0;
   out_4480435651531968892[259] = 0.0;
   out_4480435651531968892[260] = 0.0;
   out_4480435651531968892[261] = 0.0;
   out_4480435651531968892[262] = 0.0;
   out_4480435651531968892[263] = 0.0;
   out_4480435651531968892[264] = 0.0;
   out_4480435651531968892[265] = 0.0;
   out_4480435651531968892[266] = 1.0;
   out_4480435651531968892[267] = 0.0;
   out_4480435651531968892[268] = 0.0;
   out_4480435651531968892[269] = 0.0;
   out_4480435651531968892[270] = 0.0;
   out_4480435651531968892[271] = 0.0;
   out_4480435651531968892[272] = 0.0;
   out_4480435651531968892[273] = 0.0;
   out_4480435651531968892[274] = 0.0;
   out_4480435651531968892[275] = 0.0;
   out_4480435651531968892[276] = 0.0;
   out_4480435651531968892[277] = 0.0;
   out_4480435651531968892[278] = 0.0;
   out_4480435651531968892[279] = 0.0;
   out_4480435651531968892[280] = 0.0;
   out_4480435651531968892[281] = 0.0;
   out_4480435651531968892[282] = 0.0;
   out_4480435651531968892[283] = 0.0;
   out_4480435651531968892[284] = 0.0;
   out_4480435651531968892[285] = 1.0;
   out_4480435651531968892[286] = 0.0;
   out_4480435651531968892[287] = 0.0;
   out_4480435651531968892[288] = 0.0;
   out_4480435651531968892[289] = 0.0;
   out_4480435651531968892[290] = 0.0;
   out_4480435651531968892[291] = 0.0;
   out_4480435651531968892[292] = 0.0;
   out_4480435651531968892[293] = 0.0;
   out_4480435651531968892[294] = 0.0;
   out_4480435651531968892[295] = 0.0;
   out_4480435651531968892[296] = 0.0;
   out_4480435651531968892[297] = 0.0;
   out_4480435651531968892[298] = 0.0;
   out_4480435651531968892[299] = 0.0;
   out_4480435651531968892[300] = 0.0;
   out_4480435651531968892[301] = 0.0;
   out_4480435651531968892[302] = 0.0;
   out_4480435651531968892[303] = 0.0;
   out_4480435651531968892[304] = 1.0;
   out_4480435651531968892[305] = 0.0;
   out_4480435651531968892[306] = 0.0;
   out_4480435651531968892[307] = 0.0;
   out_4480435651531968892[308] = 0.0;
   out_4480435651531968892[309] = 0.0;
   out_4480435651531968892[310] = 0.0;
   out_4480435651531968892[311] = 0.0;
   out_4480435651531968892[312] = 0.0;
   out_4480435651531968892[313] = 0.0;
   out_4480435651531968892[314] = 0.0;
   out_4480435651531968892[315] = 0.0;
   out_4480435651531968892[316] = 0.0;
   out_4480435651531968892[317] = 0.0;
   out_4480435651531968892[318] = 0.0;
   out_4480435651531968892[319] = 0.0;
   out_4480435651531968892[320] = 0.0;
   out_4480435651531968892[321] = 0.0;
   out_4480435651531968892[322] = 0.0;
   out_4480435651531968892[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_3567735282031439414) {
   out_3567735282031439414[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_3567735282031439414[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_3567735282031439414[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_3567735282031439414[3] = dt*state[12] + state[3];
   out_3567735282031439414[4] = dt*state[13] + state[4];
   out_3567735282031439414[5] = dt*state[14] + state[5];
   out_3567735282031439414[6] = state[6];
   out_3567735282031439414[7] = state[7];
   out_3567735282031439414[8] = state[8];
   out_3567735282031439414[9] = state[9];
   out_3567735282031439414[10] = state[10];
   out_3567735282031439414[11] = state[11];
   out_3567735282031439414[12] = state[12];
   out_3567735282031439414[13] = state[13];
   out_3567735282031439414[14] = state[14];
   out_3567735282031439414[15] = state[15];
   out_3567735282031439414[16] = state[16];
   out_3567735282031439414[17] = state[17];
}
void F_fun(double *state, double dt, double *out_6259850957698167674) {
   out_6259850957698167674[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6259850957698167674[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6259850957698167674[2] = 0;
   out_6259850957698167674[3] = 0;
   out_6259850957698167674[4] = 0;
   out_6259850957698167674[5] = 0;
   out_6259850957698167674[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6259850957698167674[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6259850957698167674[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6259850957698167674[9] = 0;
   out_6259850957698167674[10] = 0;
   out_6259850957698167674[11] = 0;
   out_6259850957698167674[12] = 0;
   out_6259850957698167674[13] = 0;
   out_6259850957698167674[14] = 0;
   out_6259850957698167674[15] = 0;
   out_6259850957698167674[16] = 0;
   out_6259850957698167674[17] = 0;
   out_6259850957698167674[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_6259850957698167674[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_6259850957698167674[20] = 0;
   out_6259850957698167674[21] = 0;
   out_6259850957698167674[22] = 0;
   out_6259850957698167674[23] = 0;
   out_6259850957698167674[24] = 0;
   out_6259850957698167674[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_6259850957698167674[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_6259850957698167674[27] = 0;
   out_6259850957698167674[28] = 0;
   out_6259850957698167674[29] = 0;
   out_6259850957698167674[30] = 0;
   out_6259850957698167674[31] = 0;
   out_6259850957698167674[32] = 0;
   out_6259850957698167674[33] = 0;
   out_6259850957698167674[34] = 0;
   out_6259850957698167674[35] = 0;
   out_6259850957698167674[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6259850957698167674[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6259850957698167674[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6259850957698167674[39] = 0;
   out_6259850957698167674[40] = 0;
   out_6259850957698167674[41] = 0;
   out_6259850957698167674[42] = 0;
   out_6259850957698167674[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6259850957698167674[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6259850957698167674[45] = 0;
   out_6259850957698167674[46] = 0;
   out_6259850957698167674[47] = 0;
   out_6259850957698167674[48] = 0;
   out_6259850957698167674[49] = 0;
   out_6259850957698167674[50] = 0;
   out_6259850957698167674[51] = 0;
   out_6259850957698167674[52] = 0;
   out_6259850957698167674[53] = 0;
   out_6259850957698167674[54] = 0;
   out_6259850957698167674[55] = 0;
   out_6259850957698167674[56] = 0;
   out_6259850957698167674[57] = 1;
   out_6259850957698167674[58] = 0;
   out_6259850957698167674[59] = 0;
   out_6259850957698167674[60] = 0;
   out_6259850957698167674[61] = 0;
   out_6259850957698167674[62] = 0;
   out_6259850957698167674[63] = 0;
   out_6259850957698167674[64] = 0;
   out_6259850957698167674[65] = 0;
   out_6259850957698167674[66] = dt;
   out_6259850957698167674[67] = 0;
   out_6259850957698167674[68] = 0;
   out_6259850957698167674[69] = 0;
   out_6259850957698167674[70] = 0;
   out_6259850957698167674[71] = 0;
   out_6259850957698167674[72] = 0;
   out_6259850957698167674[73] = 0;
   out_6259850957698167674[74] = 0;
   out_6259850957698167674[75] = 0;
   out_6259850957698167674[76] = 1;
   out_6259850957698167674[77] = 0;
   out_6259850957698167674[78] = 0;
   out_6259850957698167674[79] = 0;
   out_6259850957698167674[80] = 0;
   out_6259850957698167674[81] = 0;
   out_6259850957698167674[82] = 0;
   out_6259850957698167674[83] = 0;
   out_6259850957698167674[84] = 0;
   out_6259850957698167674[85] = dt;
   out_6259850957698167674[86] = 0;
   out_6259850957698167674[87] = 0;
   out_6259850957698167674[88] = 0;
   out_6259850957698167674[89] = 0;
   out_6259850957698167674[90] = 0;
   out_6259850957698167674[91] = 0;
   out_6259850957698167674[92] = 0;
   out_6259850957698167674[93] = 0;
   out_6259850957698167674[94] = 0;
   out_6259850957698167674[95] = 1;
   out_6259850957698167674[96] = 0;
   out_6259850957698167674[97] = 0;
   out_6259850957698167674[98] = 0;
   out_6259850957698167674[99] = 0;
   out_6259850957698167674[100] = 0;
   out_6259850957698167674[101] = 0;
   out_6259850957698167674[102] = 0;
   out_6259850957698167674[103] = 0;
   out_6259850957698167674[104] = dt;
   out_6259850957698167674[105] = 0;
   out_6259850957698167674[106] = 0;
   out_6259850957698167674[107] = 0;
   out_6259850957698167674[108] = 0;
   out_6259850957698167674[109] = 0;
   out_6259850957698167674[110] = 0;
   out_6259850957698167674[111] = 0;
   out_6259850957698167674[112] = 0;
   out_6259850957698167674[113] = 0;
   out_6259850957698167674[114] = 1;
   out_6259850957698167674[115] = 0;
   out_6259850957698167674[116] = 0;
   out_6259850957698167674[117] = 0;
   out_6259850957698167674[118] = 0;
   out_6259850957698167674[119] = 0;
   out_6259850957698167674[120] = 0;
   out_6259850957698167674[121] = 0;
   out_6259850957698167674[122] = 0;
   out_6259850957698167674[123] = 0;
   out_6259850957698167674[124] = 0;
   out_6259850957698167674[125] = 0;
   out_6259850957698167674[126] = 0;
   out_6259850957698167674[127] = 0;
   out_6259850957698167674[128] = 0;
   out_6259850957698167674[129] = 0;
   out_6259850957698167674[130] = 0;
   out_6259850957698167674[131] = 0;
   out_6259850957698167674[132] = 0;
   out_6259850957698167674[133] = 1;
   out_6259850957698167674[134] = 0;
   out_6259850957698167674[135] = 0;
   out_6259850957698167674[136] = 0;
   out_6259850957698167674[137] = 0;
   out_6259850957698167674[138] = 0;
   out_6259850957698167674[139] = 0;
   out_6259850957698167674[140] = 0;
   out_6259850957698167674[141] = 0;
   out_6259850957698167674[142] = 0;
   out_6259850957698167674[143] = 0;
   out_6259850957698167674[144] = 0;
   out_6259850957698167674[145] = 0;
   out_6259850957698167674[146] = 0;
   out_6259850957698167674[147] = 0;
   out_6259850957698167674[148] = 0;
   out_6259850957698167674[149] = 0;
   out_6259850957698167674[150] = 0;
   out_6259850957698167674[151] = 0;
   out_6259850957698167674[152] = 1;
   out_6259850957698167674[153] = 0;
   out_6259850957698167674[154] = 0;
   out_6259850957698167674[155] = 0;
   out_6259850957698167674[156] = 0;
   out_6259850957698167674[157] = 0;
   out_6259850957698167674[158] = 0;
   out_6259850957698167674[159] = 0;
   out_6259850957698167674[160] = 0;
   out_6259850957698167674[161] = 0;
   out_6259850957698167674[162] = 0;
   out_6259850957698167674[163] = 0;
   out_6259850957698167674[164] = 0;
   out_6259850957698167674[165] = 0;
   out_6259850957698167674[166] = 0;
   out_6259850957698167674[167] = 0;
   out_6259850957698167674[168] = 0;
   out_6259850957698167674[169] = 0;
   out_6259850957698167674[170] = 0;
   out_6259850957698167674[171] = 1;
   out_6259850957698167674[172] = 0;
   out_6259850957698167674[173] = 0;
   out_6259850957698167674[174] = 0;
   out_6259850957698167674[175] = 0;
   out_6259850957698167674[176] = 0;
   out_6259850957698167674[177] = 0;
   out_6259850957698167674[178] = 0;
   out_6259850957698167674[179] = 0;
   out_6259850957698167674[180] = 0;
   out_6259850957698167674[181] = 0;
   out_6259850957698167674[182] = 0;
   out_6259850957698167674[183] = 0;
   out_6259850957698167674[184] = 0;
   out_6259850957698167674[185] = 0;
   out_6259850957698167674[186] = 0;
   out_6259850957698167674[187] = 0;
   out_6259850957698167674[188] = 0;
   out_6259850957698167674[189] = 0;
   out_6259850957698167674[190] = 1;
   out_6259850957698167674[191] = 0;
   out_6259850957698167674[192] = 0;
   out_6259850957698167674[193] = 0;
   out_6259850957698167674[194] = 0;
   out_6259850957698167674[195] = 0;
   out_6259850957698167674[196] = 0;
   out_6259850957698167674[197] = 0;
   out_6259850957698167674[198] = 0;
   out_6259850957698167674[199] = 0;
   out_6259850957698167674[200] = 0;
   out_6259850957698167674[201] = 0;
   out_6259850957698167674[202] = 0;
   out_6259850957698167674[203] = 0;
   out_6259850957698167674[204] = 0;
   out_6259850957698167674[205] = 0;
   out_6259850957698167674[206] = 0;
   out_6259850957698167674[207] = 0;
   out_6259850957698167674[208] = 0;
   out_6259850957698167674[209] = 1;
   out_6259850957698167674[210] = 0;
   out_6259850957698167674[211] = 0;
   out_6259850957698167674[212] = 0;
   out_6259850957698167674[213] = 0;
   out_6259850957698167674[214] = 0;
   out_6259850957698167674[215] = 0;
   out_6259850957698167674[216] = 0;
   out_6259850957698167674[217] = 0;
   out_6259850957698167674[218] = 0;
   out_6259850957698167674[219] = 0;
   out_6259850957698167674[220] = 0;
   out_6259850957698167674[221] = 0;
   out_6259850957698167674[222] = 0;
   out_6259850957698167674[223] = 0;
   out_6259850957698167674[224] = 0;
   out_6259850957698167674[225] = 0;
   out_6259850957698167674[226] = 0;
   out_6259850957698167674[227] = 0;
   out_6259850957698167674[228] = 1;
   out_6259850957698167674[229] = 0;
   out_6259850957698167674[230] = 0;
   out_6259850957698167674[231] = 0;
   out_6259850957698167674[232] = 0;
   out_6259850957698167674[233] = 0;
   out_6259850957698167674[234] = 0;
   out_6259850957698167674[235] = 0;
   out_6259850957698167674[236] = 0;
   out_6259850957698167674[237] = 0;
   out_6259850957698167674[238] = 0;
   out_6259850957698167674[239] = 0;
   out_6259850957698167674[240] = 0;
   out_6259850957698167674[241] = 0;
   out_6259850957698167674[242] = 0;
   out_6259850957698167674[243] = 0;
   out_6259850957698167674[244] = 0;
   out_6259850957698167674[245] = 0;
   out_6259850957698167674[246] = 0;
   out_6259850957698167674[247] = 1;
   out_6259850957698167674[248] = 0;
   out_6259850957698167674[249] = 0;
   out_6259850957698167674[250] = 0;
   out_6259850957698167674[251] = 0;
   out_6259850957698167674[252] = 0;
   out_6259850957698167674[253] = 0;
   out_6259850957698167674[254] = 0;
   out_6259850957698167674[255] = 0;
   out_6259850957698167674[256] = 0;
   out_6259850957698167674[257] = 0;
   out_6259850957698167674[258] = 0;
   out_6259850957698167674[259] = 0;
   out_6259850957698167674[260] = 0;
   out_6259850957698167674[261] = 0;
   out_6259850957698167674[262] = 0;
   out_6259850957698167674[263] = 0;
   out_6259850957698167674[264] = 0;
   out_6259850957698167674[265] = 0;
   out_6259850957698167674[266] = 1;
   out_6259850957698167674[267] = 0;
   out_6259850957698167674[268] = 0;
   out_6259850957698167674[269] = 0;
   out_6259850957698167674[270] = 0;
   out_6259850957698167674[271] = 0;
   out_6259850957698167674[272] = 0;
   out_6259850957698167674[273] = 0;
   out_6259850957698167674[274] = 0;
   out_6259850957698167674[275] = 0;
   out_6259850957698167674[276] = 0;
   out_6259850957698167674[277] = 0;
   out_6259850957698167674[278] = 0;
   out_6259850957698167674[279] = 0;
   out_6259850957698167674[280] = 0;
   out_6259850957698167674[281] = 0;
   out_6259850957698167674[282] = 0;
   out_6259850957698167674[283] = 0;
   out_6259850957698167674[284] = 0;
   out_6259850957698167674[285] = 1;
   out_6259850957698167674[286] = 0;
   out_6259850957698167674[287] = 0;
   out_6259850957698167674[288] = 0;
   out_6259850957698167674[289] = 0;
   out_6259850957698167674[290] = 0;
   out_6259850957698167674[291] = 0;
   out_6259850957698167674[292] = 0;
   out_6259850957698167674[293] = 0;
   out_6259850957698167674[294] = 0;
   out_6259850957698167674[295] = 0;
   out_6259850957698167674[296] = 0;
   out_6259850957698167674[297] = 0;
   out_6259850957698167674[298] = 0;
   out_6259850957698167674[299] = 0;
   out_6259850957698167674[300] = 0;
   out_6259850957698167674[301] = 0;
   out_6259850957698167674[302] = 0;
   out_6259850957698167674[303] = 0;
   out_6259850957698167674[304] = 1;
   out_6259850957698167674[305] = 0;
   out_6259850957698167674[306] = 0;
   out_6259850957698167674[307] = 0;
   out_6259850957698167674[308] = 0;
   out_6259850957698167674[309] = 0;
   out_6259850957698167674[310] = 0;
   out_6259850957698167674[311] = 0;
   out_6259850957698167674[312] = 0;
   out_6259850957698167674[313] = 0;
   out_6259850957698167674[314] = 0;
   out_6259850957698167674[315] = 0;
   out_6259850957698167674[316] = 0;
   out_6259850957698167674[317] = 0;
   out_6259850957698167674[318] = 0;
   out_6259850957698167674[319] = 0;
   out_6259850957698167674[320] = 0;
   out_6259850957698167674[321] = 0;
   out_6259850957698167674[322] = 0;
   out_6259850957698167674[323] = 1;
}
void h_4(double *state, double *unused, double *out_3098303766082148897) {
   out_3098303766082148897[0] = state[6] + state[9];
   out_3098303766082148897[1] = state[7] + state[10];
   out_3098303766082148897[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_7754657730322918145) {
   out_7754657730322918145[0] = 0;
   out_7754657730322918145[1] = 0;
   out_7754657730322918145[2] = 0;
   out_7754657730322918145[3] = 0;
   out_7754657730322918145[4] = 0;
   out_7754657730322918145[5] = 0;
   out_7754657730322918145[6] = 1;
   out_7754657730322918145[7] = 0;
   out_7754657730322918145[8] = 0;
   out_7754657730322918145[9] = 1;
   out_7754657730322918145[10] = 0;
   out_7754657730322918145[11] = 0;
   out_7754657730322918145[12] = 0;
   out_7754657730322918145[13] = 0;
   out_7754657730322918145[14] = 0;
   out_7754657730322918145[15] = 0;
   out_7754657730322918145[16] = 0;
   out_7754657730322918145[17] = 0;
   out_7754657730322918145[18] = 0;
   out_7754657730322918145[19] = 0;
   out_7754657730322918145[20] = 0;
   out_7754657730322918145[21] = 0;
   out_7754657730322918145[22] = 0;
   out_7754657730322918145[23] = 0;
   out_7754657730322918145[24] = 0;
   out_7754657730322918145[25] = 1;
   out_7754657730322918145[26] = 0;
   out_7754657730322918145[27] = 0;
   out_7754657730322918145[28] = 1;
   out_7754657730322918145[29] = 0;
   out_7754657730322918145[30] = 0;
   out_7754657730322918145[31] = 0;
   out_7754657730322918145[32] = 0;
   out_7754657730322918145[33] = 0;
   out_7754657730322918145[34] = 0;
   out_7754657730322918145[35] = 0;
   out_7754657730322918145[36] = 0;
   out_7754657730322918145[37] = 0;
   out_7754657730322918145[38] = 0;
   out_7754657730322918145[39] = 0;
   out_7754657730322918145[40] = 0;
   out_7754657730322918145[41] = 0;
   out_7754657730322918145[42] = 0;
   out_7754657730322918145[43] = 0;
   out_7754657730322918145[44] = 1;
   out_7754657730322918145[45] = 0;
   out_7754657730322918145[46] = 0;
   out_7754657730322918145[47] = 1;
   out_7754657730322918145[48] = 0;
   out_7754657730322918145[49] = 0;
   out_7754657730322918145[50] = 0;
   out_7754657730322918145[51] = 0;
   out_7754657730322918145[52] = 0;
   out_7754657730322918145[53] = 0;
}
void h_10(double *state, double *unused, double *out_3780954263502320191) {
   out_3780954263502320191[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_3780954263502320191[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_3780954263502320191[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_9201799201373393849) {
   out_9201799201373393849[0] = 0;
   out_9201799201373393849[1] = 9.8100000000000005*cos(state[1]);
   out_9201799201373393849[2] = 0;
   out_9201799201373393849[3] = 0;
   out_9201799201373393849[4] = -state[8];
   out_9201799201373393849[5] = state[7];
   out_9201799201373393849[6] = 0;
   out_9201799201373393849[7] = state[5];
   out_9201799201373393849[8] = -state[4];
   out_9201799201373393849[9] = 0;
   out_9201799201373393849[10] = 0;
   out_9201799201373393849[11] = 0;
   out_9201799201373393849[12] = 1;
   out_9201799201373393849[13] = 0;
   out_9201799201373393849[14] = 0;
   out_9201799201373393849[15] = 1;
   out_9201799201373393849[16] = 0;
   out_9201799201373393849[17] = 0;
   out_9201799201373393849[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_9201799201373393849[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_9201799201373393849[20] = 0;
   out_9201799201373393849[21] = state[8];
   out_9201799201373393849[22] = 0;
   out_9201799201373393849[23] = -state[6];
   out_9201799201373393849[24] = -state[5];
   out_9201799201373393849[25] = 0;
   out_9201799201373393849[26] = state[3];
   out_9201799201373393849[27] = 0;
   out_9201799201373393849[28] = 0;
   out_9201799201373393849[29] = 0;
   out_9201799201373393849[30] = 0;
   out_9201799201373393849[31] = 1;
   out_9201799201373393849[32] = 0;
   out_9201799201373393849[33] = 0;
   out_9201799201373393849[34] = 1;
   out_9201799201373393849[35] = 0;
   out_9201799201373393849[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_9201799201373393849[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_9201799201373393849[38] = 0;
   out_9201799201373393849[39] = -state[7];
   out_9201799201373393849[40] = state[6];
   out_9201799201373393849[41] = 0;
   out_9201799201373393849[42] = state[4];
   out_9201799201373393849[43] = -state[3];
   out_9201799201373393849[44] = 0;
   out_9201799201373393849[45] = 0;
   out_9201799201373393849[46] = 0;
   out_9201799201373393849[47] = 0;
   out_9201799201373393849[48] = 0;
   out_9201799201373393849[49] = 0;
   out_9201799201373393849[50] = 1;
   out_9201799201373393849[51] = 0;
   out_9201799201373393849[52] = 0;
   out_9201799201373393849[53] = 1;
}
void h_13(double *state, double *unused, double *out_1458698517197332862) {
   out_1458698517197332862[0] = state[3];
   out_1458698517197332862[1] = state[4];
   out_1458698517197332862[2] = state[5];
}
void H_13(double *state, double *unused, double *out_4542383904990585344) {
   out_4542383904990585344[0] = 0;
   out_4542383904990585344[1] = 0;
   out_4542383904990585344[2] = 0;
   out_4542383904990585344[3] = 1;
   out_4542383904990585344[4] = 0;
   out_4542383904990585344[5] = 0;
   out_4542383904990585344[6] = 0;
   out_4542383904990585344[7] = 0;
   out_4542383904990585344[8] = 0;
   out_4542383904990585344[9] = 0;
   out_4542383904990585344[10] = 0;
   out_4542383904990585344[11] = 0;
   out_4542383904990585344[12] = 0;
   out_4542383904990585344[13] = 0;
   out_4542383904990585344[14] = 0;
   out_4542383904990585344[15] = 0;
   out_4542383904990585344[16] = 0;
   out_4542383904990585344[17] = 0;
   out_4542383904990585344[18] = 0;
   out_4542383904990585344[19] = 0;
   out_4542383904990585344[20] = 0;
   out_4542383904990585344[21] = 0;
   out_4542383904990585344[22] = 1;
   out_4542383904990585344[23] = 0;
   out_4542383904990585344[24] = 0;
   out_4542383904990585344[25] = 0;
   out_4542383904990585344[26] = 0;
   out_4542383904990585344[27] = 0;
   out_4542383904990585344[28] = 0;
   out_4542383904990585344[29] = 0;
   out_4542383904990585344[30] = 0;
   out_4542383904990585344[31] = 0;
   out_4542383904990585344[32] = 0;
   out_4542383904990585344[33] = 0;
   out_4542383904990585344[34] = 0;
   out_4542383904990585344[35] = 0;
   out_4542383904990585344[36] = 0;
   out_4542383904990585344[37] = 0;
   out_4542383904990585344[38] = 0;
   out_4542383904990585344[39] = 0;
   out_4542383904990585344[40] = 0;
   out_4542383904990585344[41] = 1;
   out_4542383904990585344[42] = 0;
   out_4542383904990585344[43] = 0;
   out_4542383904990585344[44] = 0;
   out_4542383904990585344[45] = 0;
   out_4542383904990585344[46] = 0;
   out_4542383904990585344[47] = 0;
   out_4542383904990585344[48] = 0;
   out_4542383904990585344[49] = 0;
   out_4542383904990585344[50] = 0;
   out_4542383904990585344[51] = 0;
   out_4542383904990585344[52] = 0;
   out_4542383904990585344[53] = 0;
}
void h_14(double *state, double *unused, double *out_5569052534086359543) {
   out_5569052534086359543[0] = state[6];
   out_5569052534086359543[1] = state[7];
   out_5569052534086359543[2] = state[8];
}
void H_14(double *state, double *unused, double *out_3791416873983433616) {
   out_3791416873983433616[0] = 0;
   out_3791416873983433616[1] = 0;
   out_3791416873983433616[2] = 0;
   out_3791416873983433616[3] = 0;
   out_3791416873983433616[4] = 0;
   out_3791416873983433616[5] = 0;
   out_3791416873983433616[6] = 1;
   out_3791416873983433616[7] = 0;
   out_3791416873983433616[8] = 0;
   out_3791416873983433616[9] = 0;
   out_3791416873983433616[10] = 0;
   out_3791416873983433616[11] = 0;
   out_3791416873983433616[12] = 0;
   out_3791416873983433616[13] = 0;
   out_3791416873983433616[14] = 0;
   out_3791416873983433616[15] = 0;
   out_3791416873983433616[16] = 0;
   out_3791416873983433616[17] = 0;
   out_3791416873983433616[18] = 0;
   out_3791416873983433616[19] = 0;
   out_3791416873983433616[20] = 0;
   out_3791416873983433616[21] = 0;
   out_3791416873983433616[22] = 0;
   out_3791416873983433616[23] = 0;
   out_3791416873983433616[24] = 0;
   out_3791416873983433616[25] = 1;
   out_3791416873983433616[26] = 0;
   out_3791416873983433616[27] = 0;
   out_3791416873983433616[28] = 0;
   out_3791416873983433616[29] = 0;
   out_3791416873983433616[30] = 0;
   out_3791416873983433616[31] = 0;
   out_3791416873983433616[32] = 0;
   out_3791416873983433616[33] = 0;
   out_3791416873983433616[34] = 0;
   out_3791416873983433616[35] = 0;
   out_3791416873983433616[36] = 0;
   out_3791416873983433616[37] = 0;
   out_3791416873983433616[38] = 0;
   out_3791416873983433616[39] = 0;
   out_3791416873983433616[40] = 0;
   out_3791416873983433616[41] = 0;
   out_3791416873983433616[42] = 0;
   out_3791416873983433616[43] = 0;
   out_3791416873983433616[44] = 1;
   out_3791416873983433616[45] = 0;
   out_3791416873983433616[46] = 0;
   out_3791416873983433616[47] = 0;
   out_3791416873983433616[48] = 0;
   out_3791416873983433616[49] = 0;
   out_3791416873983433616[50] = 0;
   out_3791416873983433616[51] = 0;
   out_3791416873983433616[52] = 0;
   out_3791416873983433616[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_5518538032065638623) {
  err_fun(nom_x, delta_x, out_5518538032065638623);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_5590958098246989244) {
  inv_err_fun(nom_x, true_x, out_5590958098246989244);
}
void pose_H_mod_fun(double *state, double *out_4480435651531968892) {
  H_mod_fun(state, out_4480435651531968892);
}
void pose_f_fun(double *state, double dt, double *out_3567735282031439414) {
  f_fun(state,  dt, out_3567735282031439414);
}
void pose_F_fun(double *state, double dt, double *out_6259850957698167674) {
  F_fun(state,  dt, out_6259850957698167674);
}
void pose_h_4(double *state, double *unused, double *out_3098303766082148897) {
  h_4(state, unused, out_3098303766082148897);
}
void pose_H_4(double *state, double *unused, double *out_7754657730322918145) {
  H_4(state, unused, out_7754657730322918145);
}
void pose_h_10(double *state, double *unused, double *out_3780954263502320191) {
  h_10(state, unused, out_3780954263502320191);
}
void pose_H_10(double *state, double *unused, double *out_9201799201373393849) {
  H_10(state, unused, out_9201799201373393849);
}
void pose_h_13(double *state, double *unused, double *out_1458698517197332862) {
  h_13(state, unused, out_1458698517197332862);
}
void pose_H_13(double *state, double *unused, double *out_4542383904990585344) {
  H_13(state, unused, out_4542383904990585344);
}
void pose_h_14(double *state, double *unused, double *out_5569052534086359543) {
  h_14(state, unused, out_5569052534086359543);
}
void pose_H_14(double *state, double *unused, double *out_3791416873983433616) {
  H_14(state, unused, out_3791416873983433616);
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
