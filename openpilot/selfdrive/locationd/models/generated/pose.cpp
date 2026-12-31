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
void err_fun(double *nom_x, double *delta_x, double *out_5769582245341091425) {
   out_5769582245341091425[0] = delta_x[0] + nom_x[0];
   out_5769582245341091425[1] = delta_x[1] + nom_x[1];
   out_5769582245341091425[2] = delta_x[2] + nom_x[2];
   out_5769582245341091425[3] = delta_x[3] + nom_x[3];
   out_5769582245341091425[4] = delta_x[4] + nom_x[4];
   out_5769582245341091425[5] = delta_x[5] + nom_x[5];
   out_5769582245341091425[6] = delta_x[6] + nom_x[6];
   out_5769582245341091425[7] = delta_x[7] + nom_x[7];
   out_5769582245341091425[8] = delta_x[8] + nom_x[8];
   out_5769582245341091425[9] = delta_x[9] + nom_x[9];
   out_5769582245341091425[10] = delta_x[10] + nom_x[10];
   out_5769582245341091425[11] = delta_x[11] + nom_x[11];
   out_5769582245341091425[12] = delta_x[12] + nom_x[12];
   out_5769582245341091425[13] = delta_x[13] + nom_x[13];
   out_5769582245341091425[14] = delta_x[14] + nom_x[14];
   out_5769582245341091425[15] = delta_x[15] + nom_x[15];
   out_5769582245341091425[16] = delta_x[16] + nom_x[16];
   out_5769582245341091425[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_6511930123792082588) {
   out_6511930123792082588[0] = -nom_x[0] + true_x[0];
   out_6511930123792082588[1] = -nom_x[1] + true_x[1];
   out_6511930123792082588[2] = -nom_x[2] + true_x[2];
   out_6511930123792082588[3] = -nom_x[3] + true_x[3];
   out_6511930123792082588[4] = -nom_x[4] + true_x[4];
   out_6511930123792082588[5] = -nom_x[5] + true_x[5];
   out_6511930123792082588[6] = -nom_x[6] + true_x[6];
   out_6511930123792082588[7] = -nom_x[7] + true_x[7];
   out_6511930123792082588[8] = -nom_x[8] + true_x[8];
   out_6511930123792082588[9] = -nom_x[9] + true_x[9];
   out_6511930123792082588[10] = -nom_x[10] + true_x[10];
   out_6511930123792082588[11] = -nom_x[11] + true_x[11];
   out_6511930123792082588[12] = -nom_x[12] + true_x[12];
   out_6511930123792082588[13] = -nom_x[13] + true_x[13];
   out_6511930123792082588[14] = -nom_x[14] + true_x[14];
   out_6511930123792082588[15] = -nom_x[15] + true_x[15];
   out_6511930123792082588[16] = -nom_x[16] + true_x[16];
   out_6511930123792082588[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_395487064654085752) {
   out_395487064654085752[0] = 1.0;
   out_395487064654085752[1] = 0.0;
   out_395487064654085752[2] = 0.0;
   out_395487064654085752[3] = 0.0;
   out_395487064654085752[4] = 0.0;
   out_395487064654085752[5] = 0.0;
   out_395487064654085752[6] = 0.0;
   out_395487064654085752[7] = 0.0;
   out_395487064654085752[8] = 0.0;
   out_395487064654085752[9] = 0.0;
   out_395487064654085752[10] = 0.0;
   out_395487064654085752[11] = 0.0;
   out_395487064654085752[12] = 0.0;
   out_395487064654085752[13] = 0.0;
   out_395487064654085752[14] = 0.0;
   out_395487064654085752[15] = 0.0;
   out_395487064654085752[16] = 0.0;
   out_395487064654085752[17] = 0.0;
   out_395487064654085752[18] = 0.0;
   out_395487064654085752[19] = 1.0;
   out_395487064654085752[20] = 0.0;
   out_395487064654085752[21] = 0.0;
   out_395487064654085752[22] = 0.0;
   out_395487064654085752[23] = 0.0;
   out_395487064654085752[24] = 0.0;
   out_395487064654085752[25] = 0.0;
   out_395487064654085752[26] = 0.0;
   out_395487064654085752[27] = 0.0;
   out_395487064654085752[28] = 0.0;
   out_395487064654085752[29] = 0.0;
   out_395487064654085752[30] = 0.0;
   out_395487064654085752[31] = 0.0;
   out_395487064654085752[32] = 0.0;
   out_395487064654085752[33] = 0.0;
   out_395487064654085752[34] = 0.0;
   out_395487064654085752[35] = 0.0;
   out_395487064654085752[36] = 0.0;
   out_395487064654085752[37] = 0.0;
   out_395487064654085752[38] = 1.0;
   out_395487064654085752[39] = 0.0;
   out_395487064654085752[40] = 0.0;
   out_395487064654085752[41] = 0.0;
   out_395487064654085752[42] = 0.0;
   out_395487064654085752[43] = 0.0;
   out_395487064654085752[44] = 0.0;
   out_395487064654085752[45] = 0.0;
   out_395487064654085752[46] = 0.0;
   out_395487064654085752[47] = 0.0;
   out_395487064654085752[48] = 0.0;
   out_395487064654085752[49] = 0.0;
   out_395487064654085752[50] = 0.0;
   out_395487064654085752[51] = 0.0;
   out_395487064654085752[52] = 0.0;
   out_395487064654085752[53] = 0.0;
   out_395487064654085752[54] = 0.0;
   out_395487064654085752[55] = 0.0;
   out_395487064654085752[56] = 0.0;
   out_395487064654085752[57] = 1.0;
   out_395487064654085752[58] = 0.0;
   out_395487064654085752[59] = 0.0;
   out_395487064654085752[60] = 0.0;
   out_395487064654085752[61] = 0.0;
   out_395487064654085752[62] = 0.0;
   out_395487064654085752[63] = 0.0;
   out_395487064654085752[64] = 0.0;
   out_395487064654085752[65] = 0.0;
   out_395487064654085752[66] = 0.0;
   out_395487064654085752[67] = 0.0;
   out_395487064654085752[68] = 0.0;
   out_395487064654085752[69] = 0.0;
   out_395487064654085752[70] = 0.0;
   out_395487064654085752[71] = 0.0;
   out_395487064654085752[72] = 0.0;
   out_395487064654085752[73] = 0.0;
   out_395487064654085752[74] = 0.0;
   out_395487064654085752[75] = 0.0;
   out_395487064654085752[76] = 1.0;
   out_395487064654085752[77] = 0.0;
   out_395487064654085752[78] = 0.0;
   out_395487064654085752[79] = 0.0;
   out_395487064654085752[80] = 0.0;
   out_395487064654085752[81] = 0.0;
   out_395487064654085752[82] = 0.0;
   out_395487064654085752[83] = 0.0;
   out_395487064654085752[84] = 0.0;
   out_395487064654085752[85] = 0.0;
   out_395487064654085752[86] = 0.0;
   out_395487064654085752[87] = 0.0;
   out_395487064654085752[88] = 0.0;
   out_395487064654085752[89] = 0.0;
   out_395487064654085752[90] = 0.0;
   out_395487064654085752[91] = 0.0;
   out_395487064654085752[92] = 0.0;
   out_395487064654085752[93] = 0.0;
   out_395487064654085752[94] = 0.0;
   out_395487064654085752[95] = 1.0;
   out_395487064654085752[96] = 0.0;
   out_395487064654085752[97] = 0.0;
   out_395487064654085752[98] = 0.0;
   out_395487064654085752[99] = 0.0;
   out_395487064654085752[100] = 0.0;
   out_395487064654085752[101] = 0.0;
   out_395487064654085752[102] = 0.0;
   out_395487064654085752[103] = 0.0;
   out_395487064654085752[104] = 0.0;
   out_395487064654085752[105] = 0.0;
   out_395487064654085752[106] = 0.0;
   out_395487064654085752[107] = 0.0;
   out_395487064654085752[108] = 0.0;
   out_395487064654085752[109] = 0.0;
   out_395487064654085752[110] = 0.0;
   out_395487064654085752[111] = 0.0;
   out_395487064654085752[112] = 0.0;
   out_395487064654085752[113] = 0.0;
   out_395487064654085752[114] = 1.0;
   out_395487064654085752[115] = 0.0;
   out_395487064654085752[116] = 0.0;
   out_395487064654085752[117] = 0.0;
   out_395487064654085752[118] = 0.0;
   out_395487064654085752[119] = 0.0;
   out_395487064654085752[120] = 0.0;
   out_395487064654085752[121] = 0.0;
   out_395487064654085752[122] = 0.0;
   out_395487064654085752[123] = 0.0;
   out_395487064654085752[124] = 0.0;
   out_395487064654085752[125] = 0.0;
   out_395487064654085752[126] = 0.0;
   out_395487064654085752[127] = 0.0;
   out_395487064654085752[128] = 0.0;
   out_395487064654085752[129] = 0.0;
   out_395487064654085752[130] = 0.0;
   out_395487064654085752[131] = 0.0;
   out_395487064654085752[132] = 0.0;
   out_395487064654085752[133] = 1.0;
   out_395487064654085752[134] = 0.0;
   out_395487064654085752[135] = 0.0;
   out_395487064654085752[136] = 0.0;
   out_395487064654085752[137] = 0.0;
   out_395487064654085752[138] = 0.0;
   out_395487064654085752[139] = 0.0;
   out_395487064654085752[140] = 0.0;
   out_395487064654085752[141] = 0.0;
   out_395487064654085752[142] = 0.0;
   out_395487064654085752[143] = 0.0;
   out_395487064654085752[144] = 0.0;
   out_395487064654085752[145] = 0.0;
   out_395487064654085752[146] = 0.0;
   out_395487064654085752[147] = 0.0;
   out_395487064654085752[148] = 0.0;
   out_395487064654085752[149] = 0.0;
   out_395487064654085752[150] = 0.0;
   out_395487064654085752[151] = 0.0;
   out_395487064654085752[152] = 1.0;
   out_395487064654085752[153] = 0.0;
   out_395487064654085752[154] = 0.0;
   out_395487064654085752[155] = 0.0;
   out_395487064654085752[156] = 0.0;
   out_395487064654085752[157] = 0.0;
   out_395487064654085752[158] = 0.0;
   out_395487064654085752[159] = 0.0;
   out_395487064654085752[160] = 0.0;
   out_395487064654085752[161] = 0.0;
   out_395487064654085752[162] = 0.0;
   out_395487064654085752[163] = 0.0;
   out_395487064654085752[164] = 0.0;
   out_395487064654085752[165] = 0.0;
   out_395487064654085752[166] = 0.0;
   out_395487064654085752[167] = 0.0;
   out_395487064654085752[168] = 0.0;
   out_395487064654085752[169] = 0.0;
   out_395487064654085752[170] = 0.0;
   out_395487064654085752[171] = 1.0;
   out_395487064654085752[172] = 0.0;
   out_395487064654085752[173] = 0.0;
   out_395487064654085752[174] = 0.0;
   out_395487064654085752[175] = 0.0;
   out_395487064654085752[176] = 0.0;
   out_395487064654085752[177] = 0.0;
   out_395487064654085752[178] = 0.0;
   out_395487064654085752[179] = 0.0;
   out_395487064654085752[180] = 0.0;
   out_395487064654085752[181] = 0.0;
   out_395487064654085752[182] = 0.0;
   out_395487064654085752[183] = 0.0;
   out_395487064654085752[184] = 0.0;
   out_395487064654085752[185] = 0.0;
   out_395487064654085752[186] = 0.0;
   out_395487064654085752[187] = 0.0;
   out_395487064654085752[188] = 0.0;
   out_395487064654085752[189] = 0.0;
   out_395487064654085752[190] = 1.0;
   out_395487064654085752[191] = 0.0;
   out_395487064654085752[192] = 0.0;
   out_395487064654085752[193] = 0.0;
   out_395487064654085752[194] = 0.0;
   out_395487064654085752[195] = 0.0;
   out_395487064654085752[196] = 0.0;
   out_395487064654085752[197] = 0.0;
   out_395487064654085752[198] = 0.0;
   out_395487064654085752[199] = 0.0;
   out_395487064654085752[200] = 0.0;
   out_395487064654085752[201] = 0.0;
   out_395487064654085752[202] = 0.0;
   out_395487064654085752[203] = 0.0;
   out_395487064654085752[204] = 0.0;
   out_395487064654085752[205] = 0.0;
   out_395487064654085752[206] = 0.0;
   out_395487064654085752[207] = 0.0;
   out_395487064654085752[208] = 0.0;
   out_395487064654085752[209] = 1.0;
   out_395487064654085752[210] = 0.0;
   out_395487064654085752[211] = 0.0;
   out_395487064654085752[212] = 0.0;
   out_395487064654085752[213] = 0.0;
   out_395487064654085752[214] = 0.0;
   out_395487064654085752[215] = 0.0;
   out_395487064654085752[216] = 0.0;
   out_395487064654085752[217] = 0.0;
   out_395487064654085752[218] = 0.0;
   out_395487064654085752[219] = 0.0;
   out_395487064654085752[220] = 0.0;
   out_395487064654085752[221] = 0.0;
   out_395487064654085752[222] = 0.0;
   out_395487064654085752[223] = 0.0;
   out_395487064654085752[224] = 0.0;
   out_395487064654085752[225] = 0.0;
   out_395487064654085752[226] = 0.0;
   out_395487064654085752[227] = 0.0;
   out_395487064654085752[228] = 1.0;
   out_395487064654085752[229] = 0.0;
   out_395487064654085752[230] = 0.0;
   out_395487064654085752[231] = 0.0;
   out_395487064654085752[232] = 0.0;
   out_395487064654085752[233] = 0.0;
   out_395487064654085752[234] = 0.0;
   out_395487064654085752[235] = 0.0;
   out_395487064654085752[236] = 0.0;
   out_395487064654085752[237] = 0.0;
   out_395487064654085752[238] = 0.0;
   out_395487064654085752[239] = 0.0;
   out_395487064654085752[240] = 0.0;
   out_395487064654085752[241] = 0.0;
   out_395487064654085752[242] = 0.0;
   out_395487064654085752[243] = 0.0;
   out_395487064654085752[244] = 0.0;
   out_395487064654085752[245] = 0.0;
   out_395487064654085752[246] = 0.0;
   out_395487064654085752[247] = 1.0;
   out_395487064654085752[248] = 0.0;
   out_395487064654085752[249] = 0.0;
   out_395487064654085752[250] = 0.0;
   out_395487064654085752[251] = 0.0;
   out_395487064654085752[252] = 0.0;
   out_395487064654085752[253] = 0.0;
   out_395487064654085752[254] = 0.0;
   out_395487064654085752[255] = 0.0;
   out_395487064654085752[256] = 0.0;
   out_395487064654085752[257] = 0.0;
   out_395487064654085752[258] = 0.0;
   out_395487064654085752[259] = 0.0;
   out_395487064654085752[260] = 0.0;
   out_395487064654085752[261] = 0.0;
   out_395487064654085752[262] = 0.0;
   out_395487064654085752[263] = 0.0;
   out_395487064654085752[264] = 0.0;
   out_395487064654085752[265] = 0.0;
   out_395487064654085752[266] = 1.0;
   out_395487064654085752[267] = 0.0;
   out_395487064654085752[268] = 0.0;
   out_395487064654085752[269] = 0.0;
   out_395487064654085752[270] = 0.0;
   out_395487064654085752[271] = 0.0;
   out_395487064654085752[272] = 0.0;
   out_395487064654085752[273] = 0.0;
   out_395487064654085752[274] = 0.0;
   out_395487064654085752[275] = 0.0;
   out_395487064654085752[276] = 0.0;
   out_395487064654085752[277] = 0.0;
   out_395487064654085752[278] = 0.0;
   out_395487064654085752[279] = 0.0;
   out_395487064654085752[280] = 0.0;
   out_395487064654085752[281] = 0.0;
   out_395487064654085752[282] = 0.0;
   out_395487064654085752[283] = 0.0;
   out_395487064654085752[284] = 0.0;
   out_395487064654085752[285] = 1.0;
   out_395487064654085752[286] = 0.0;
   out_395487064654085752[287] = 0.0;
   out_395487064654085752[288] = 0.0;
   out_395487064654085752[289] = 0.0;
   out_395487064654085752[290] = 0.0;
   out_395487064654085752[291] = 0.0;
   out_395487064654085752[292] = 0.0;
   out_395487064654085752[293] = 0.0;
   out_395487064654085752[294] = 0.0;
   out_395487064654085752[295] = 0.0;
   out_395487064654085752[296] = 0.0;
   out_395487064654085752[297] = 0.0;
   out_395487064654085752[298] = 0.0;
   out_395487064654085752[299] = 0.0;
   out_395487064654085752[300] = 0.0;
   out_395487064654085752[301] = 0.0;
   out_395487064654085752[302] = 0.0;
   out_395487064654085752[303] = 0.0;
   out_395487064654085752[304] = 1.0;
   out_395487064654085752[305] = 0.0;
   out_395487064654085752[306] = 0.0;
   out_395487064654085752[307] = 0.0;
   out_395487064654085752[308] = 0.0;
   out_395487064654085752[309] = 0.0;
   out_395487064654085752[310] = 0.0;
   out_395487064654085752[311] = 0.0;
   out_395487064654085752[312] = 0.0;
   out_395487064654085752[313] = 0.0;
   out_395487064654085752[314] = 0.0;
   out_395487064654085752[315] = 0.0;
   out_395487064654085752[316] = 0.0;
   out_395487064654085752[317] = 0.0;
   out_395487064654085752[318] = 0.0;
   out_395487064654085752[319] = 0.0;
   out_395487064654085752[320] = 0.0;
   out_395487064654085752[321] = 0.0;
   out_395487064654085752[322] = 0.0;
   out_395487064654085752[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_1251761914024600716) {
   out_1251761914024600716[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_1251761914024600716[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_1251761914024600716[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_1251761914024600716[3] = dt*state[12] + state[3];
   out_1251761914024600716[4] = dt*state[13] + state[4];
   out_1251761914024600716[5] = dt*state[14] + state[5];
   out_1251761914024600716[6] = state[6];
   out_1251761914024600716[7] = state[7];
   out_1251761914024600716[8] = state[8];
   out_1251761914024600716[9] = state[9];
   out_1251761914024600716[10] = state[10];
   out_1251761914024600716[11] = state[11];
   out_1251761914024600716[12] = state[12];
   out_1251761914024600716[13] = state[13];
   out_1251761914024600716[14] = state[14];
   out_1251761914024600716[15] = state[15];
   out_1251761914024600716[16] = state[16];
   out_1251761914024600716[17] = state[17];
}
void F_fun(double *state, double dt, double *out_4044101500815094470) {
   out_4044101500815094470[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4044101500815094470[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4044101500815094470[2] = 0;
   out_4044101500815094470[3] = 0;
   out_4044101500815094470[4] = 0;
   out_4044101500815094470[5] = 0;
   out_4044101500815094470[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4044101500815094470[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4044101500815094470[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4044101500815094470[9] = 0;
   out_4044101500815094470[10] = 0;
   out_4044101500815094470[11] = 0;
   out_4044101500815094470[12] = 0;
   out_4044101500815094470[13] = 0;
   out_4044101500815094470[14] = 0;
   out_4044101500815094470[15] = 0;
   out_4044101500815094470[16] = 0;
   out_4044101500815094470[17] = 0;
   out_4044101500815094470[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4044101500815094470[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4044101500815094470[20] = 0;
   out_4044101500815094470[21] = 0;
   out_4044101500815094470[22] = 0;
   out_4044101500815094470[23] = 0;
   out_4044101500815094470[24] = 0;
   out_4044101500815094470[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4044101500815094470[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4044101500815094470[27] = 0;
   out_4044101500815094470[28] = 0;
   out_4044101500815094470[29] = 0;
   out_4044101500815094470[30] = 0;
   out_4044101500815094470[31] = 0;
   out_4044101500815094470[32] = 0;
   out_4044101500815094470[33] = 0;
   out_4044101500815094470[34] = 0;
   out_4044101500815094470[35] = 0;
   out_4044101500815094470[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4044101500815094470[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4044101500815094470[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4044101500815094470[39] = 0;
   out_4044101500815094470[40] = 0;
   out_4044101500815094470[41] = 0;
   out_4044101500815094470[42] = 0;
   out_4044101500815094470[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4044101500815094470[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4044101500815094470[45] = 0;
   out_4044101500815094470[46] = 0;
   out_4044101500815094470[47] = 0;
   out_4044101500815094470[48] = 0;
   out_4044101500815094470[49] = 0;
   out_4044101500815094470[50] = 0;
   out_4044101500815094470[51] = 0;
   out_4044101500815094470[52] = 0;
   out_4044101500815094470[53] = 0;
   out_4044101500815094470[54] = 0;
   out_4044101500815094470[55] = 0;
   out_4044101500815094470[56] = 0;
   out_4044101500815094470[57] = 1;
   out_4044101500815094470[58] = 0;
   out_4044101500815094470[59] = 0;
   out_4044101500815094470[60] = 0;
   out_4044101500815094470[61] = 0;
   out_4044101500815094470[62] = 0;
   out_4044101500815094470[63] = 0;
   out_4044101500815094470[64] = 0;
   out_4044101500815094470[65] = 0;
   out_4044101500815094470[66] = dt;
   out_4044101500815094470[67] = 0;
   out_4044101500815094470[68] = 0;
   out_4044101500815094470[69] = 0;
   out_4044101500815094470[70] = 0;
   out_4044101500815094470[71] = 0;
   out_4044101500815094470[72] = 0;
   out_4044101500815094470[73] = 0;
   out_4044101500815094470[74] = 0;
   out_4044101500815094470[75] = 0;
   out_4044101500815094470[76] = 1;
   out_4044101500815094470[77] = 0;
   out_4044101500815094470[78] = 0;
   out_4044101500815094470[79] = 0;
   out_4044101500815094470[80] = 0;
   out_4044101500815094470[81] = 0;
   out_4044101500815094470[82] = 0;
   out_4044101500815094470[83] = 0;
   out_4044101500815094470[84] = 0;
   out_4044101500815094470[85] = dt;
   out_4044101500815094470[86] = 0;
   out_4044101500815094470[87] = 0;
   out_4044101500815094470[88] = 0;
   out_4044101500815094470[89] = 0;
   out_4044101500815094470[90] = 0;
   out_4044101500815094470[91] = 0;
   out_4044101500815094470[92] = 0;
   out_4044101500815094470[93] = 0;
   out_4044101500815094470[94] = 0;
   out_4044101500815094470[95] = 1;
   out_4044101500815094470[96] = 0;
   out_4044101500815094470[97] = 0;
   out_4044101500815094470[98] = 0;
   out_4044101500815094470[99] = 0;
   out_4044101500815094470[100] = 0;
   out_4044101500815094470[101] = 0;
   out_4044101500815094470[102] = 0;
   out_4044101500815094470[103] = 0;
   out_4044101500815094470[104] = dt;
   out_4044101500815094470[105] = 0;
   out_4044101500815094470[106] = 0;
   out_4044101500815094470[107] = 0;
   out_4044101500815094470[108] = 0;
   out_4044101500815094470[109] = 0;
   out_4044101500815094470[110] = 0;
   out_4044101500815094470[111] = 0;
   out_4044101500815094470[112] = 0;
   out_4044101500815094470[113] = 0;
   out_4044101500815094470[114] = 1;
   out_4044101500815094470[115] = 0;
   out_4044101500815094470[116] = 0;
   out_4044101500815094470[117] = 0;
   out_4044101500815094470[118] = 0;
   out_4044101500815094470[119] = 0;
   out_4044101500815094470[120] = 0;
   out_4044101500815094470[121] = 0;
   out_4044101500815094470[122] = 0;
   out_4044101500815094470[123] = 0;
   out_4044101500815094470[124] = 0;
   out_4044101500815094470[125] = 0;
   out_4044101500815094470[126] = 0;
   out_4044101500815094470[127] = 0;
   out_4044101500815094470[128] = 0;
   out_4044101500815094470[129] = 0;
   out_4044101500815094470[130] = 0;
   out_4044101500815094470[131] = 0;
   out_4044101500815094470[132] = 0;
   out_4044101500815094470[133] = 1;
   out_4044101500815094470[134] = 0;
   out_4044101500815094470[135] = 0;
   out_4044101500815094470[136] = 0;
   out_4044101500815094470[137] = 0;
   out_4044101500815094470[138] = 0;
   out_4044101500815094470[139] = 0;
   out_4044101500815094470[140] = 0;
   out_4044101500815094470[141] = 0;
   out_4044101500815094470[142] = 0;
   out_4044101500815094470[143] = 0;
   out_4044101500815094470[144] = 0;
   out_4044101500815094470[145] = 0;
   out_4044101500815094470[146] = 0;
   out_4044101500815094470[147] = 0;
   out_4044101500815094470[148] = 0;
   out_4044101500815094470[149] = 0;
   out_4044101500815094470[150] = 0;
   out_4044101500815094470[151] = 0;
   out_4044101500815094470[152] = 1;
   out_4044101500815094470[153] = 0;
   out_4044101500815094470[154] = 0;
   out_4044101500815094470[155] = 0;
   out_4044101500815094470[156] = 0;
   out_4044101500815094470[157] = 0;
   out_4044101500815094470[158] = 0;
   out_4044101500815094470[159] = 0;
   out_4044101500815094470[160] = 0;
   out_4044101500815094470[161] = 0;
   out_4044101500815094470[162] = 0;
   out_4044101500815094470[163] = 0;
   out_4044101500815094470[164] = 0;
   out_4044101500815094470[165] = 0;
   out_4044101500815094470[166] = 0;
   out_4044101500815094470[167] = 0;
   out_4044101500815094470[168] = 0;
   out_4044101500815094470[169] = 0;
   out_4044101500815094470[170] = 0;
   out_4044101500815094470[171] = 1;
   out_4044101500815094470[172] = 0;
   out_4044101500815094470[173] = 0;
   out_4044101500815094470[174] = 0;
   out_4044101500815094470[175] = 0;
   out_4044101500815094470[176] = 0;
   out_4044101500815094470[177] = 0;
   out_4044101500815094470[178] = 0;
   out_4044101500815094470[179] = 0;
   out_4044101500815094470[180] = 0;
   out_4044101500815094470[181] = 0;
   out_4044101500815094470[182] = 0;
   out_4044101500815094470[183] = 0;
   out_4044101500815094470[184] = 0;
   out_4044101500815094470[185] = 0;
   out_4044101500815094470[186] = 0;
   out_4044101500815094470[187] = 0;
   out_4044101500815094470[188] = 0;
   out_4044101500815094470[189] = 0;
   out_4044101500815094470[190] = 1;
   out_4044101500815094470[191] = 0;
   out_4044101500815094470[192] = 0;
   out_4044101500815094470[193] = 0;
   out_4044101500815094470[194] = 0;
   out_4044101500815094470[195] = 0;
   out_4044101500815094470[196] = 0;
   out_4044101500815094470[197] = 0;
   out_4044101500815094470[198] = 0;
   out_4044101500815094470[199] = 0;
   out_4044101500815094470[200] = 0;
   out_4044101500815094470[201] = 0;
   out_4044101500815094470[202] = 0;
   out_4044101500815094470[203] = 0;
   out_4044101500815094470[204] = 0;
   out_4044101500815094470[205] = 0;
   out_4044101500815094470[206] = 0;
   out_4044101500815094470[207] = 0;
   out_4044101500815094470[208] = 0;
   out_4044101500815094470[209] = 1;
   out_4044101500815094470[210] = 0;
   out_4044101500815094470[211] = 0;
   out_4044101500815094470[212] = 0;
   out_4044101500815094470[213] = 0;
   out_4044101500815094470[214] = 0;
   out_4044101500815094470[215] = 0;
   out_4044101500815094470[216] = 0;
   out_4044101500815094470[217] = 0;
   out_4044101500815094470[218] = 0;
   out_4044101500815094470[219] = 0;
   out_4044101500815094470[220] = 0;
   out_4044101500815094470[221] = 0;
   out_4044101500815094470[222] = 0;
   out_4044101500815094470[223] = 0;
   out_4044101500815094470[224] = 0;
   out_4044101500815094470[225] = 0;
   out_4044101500815094470[226] = 0;
   out_4044101500815094470[227] = 0;
   out_4044101500815094470[228] = 1;
   out_4044101500815094470[229] = 0;
   out_4044101500815094470[230] = 0;
   out_4044101500815094470[231] = 0;
   out_4044101500815094470[232] = 0;
   out_4044101500815094470[233] = 0;
   out_4044101500815094470[234] = 0;
   out_4044101500815094470[235] = 0;
   out_4044101500815094470[236] = 0;
   out_4044101500815094470[237] = 0;
   out_4044101500815094470[238] = 0;
   out_4044101500815094470[239] = 0;
   out_4044101500815094470[240] = 0;
   out_4044101500815094470[241] = 0;
   out_4044101500815094470[242] = 0;
   out_4044101500815094470[243] = 0;
   out_4044101500815094470[244] = 0;
   out_4044101500815094470[245] = 0;
   out_4044101500815094470[246] = 0;
   out_4044101500815094470[247] = 1;
   out_4044101500815094470[248] = 0;
   out_4044101500815094470[249] = 0;
   out_4044101500815094470[250] = 0;
   out_4044101500815094470[251] = 0;
   out_4044101500815094470[252] = 0;
   out_4044101500815094470[253] = 0;
   out_4044101500815094470[254] = 0;
   out_4044101500815094470[255] = 0;
   out_4044101500815094470[256] = 0;
   out_4044101500815094470[257] = 0;
   out_4044101500815094470[258] = 0;
   out_4044101500815094470[259] = 0;
   out_4044101500815094470[260] = 0;
   out_4044101500815094470[261] = 0;
   out_4044101500815094470[262] = 0;
   out_4044101500815094470[263] = 0;
   out_4044101500815094470[264] = 0;
   out_4044101500815094470[265] = 0;
   out_4044101500815094470[266] = 1;
   out_4044101500815094470[267] = 0;
   out_4044101500815094470[268] = 0;
   out_4044101500815094470[269] = 0;
   out_4044101500815094470[270] = 0;
   out_4044101500815094470[271] = 0;
   out_4044101500815094470[272] = 0;
   out_4044101500815094470[273] = 0;
   out_4044101500815094470[274] = 0;
   out_4044101500815094470[275] = 0;
   out_4044101500815094470[276] = 0;
   out_4044101500815094470[277] = 0;
   out_4044101500815094470[278] = 0;
   out_4044101500815094470[279] = 0;
   out_4044101500815094470[280] = 0;
   out_4044101500815094470[281] = 0;
   out_4044101500815094470[282] = 0;
   out_4044101500815094470[283] = 0;
   out_4044101500815094470[284] = 0;
   out_4044101500815094470[285] = 1;
   out_4044101500815094470[286] = 0;
   out_4044101500815094470[287] = 0;
   out_4044101500815094470[288] = 0;
   out_4044101500815094470[289] = 0;
   out_4044101500815094470[290] = 0;
   out_4044101500815094470[291] = 0;
   out_4044101500815094470[292] = 0;
   out_4044101500815094470[293] = 0;
   out_4044101500815094470[294] = 0;
   out_4044101500815094470[295] = 0;
   out_4044101500815094470[296] = 0;
   out_4044101500815094470[297] = 0;
   out_4044101500815094470[298] = 0;
   out_4044101500815094470[299] = 0;
   out_4044101500815094470[300] = 0;
   out_4044101500815094470[301] = 0;
   out_4044101500815094470[302] = 0;
   out_4044101500815094470[303] = 0;
   out_4044101500815094470[304] = 1;
   out_4044101500815094470[305] = 0;
   out_4044101500815094470[306] = 0;
   out_4044101500815094470[307] = 0;
   out_4044101500815094470[308] = 0;
   out_4044101500815094470[309] = 0;
   out_4044101500815094470[310] = 0;
   out_4044101500815094470[311] = 0;
   out_4044101500815094470[312] = 0;
   out_4044101500815094470[313] = 0;
   out_4044101500815094470[314] = 0;
   out_4044101500815094470[315] = 0;
   out_4044101500815094470[316] = 0;
   out_4044101500815094470[317] = 0;
   out_4044101500815094470[318] = 0;
   out_4044101500815094470[319] = 0;
   out_4044101500815094470[320] = 0;
   out_4044101500815094470[321] = 0;
   out_4044101500815094470[322] = 0;
   out_4044101500815094470[323] = 1;
}
void h_4(double *state, double *unused, double *out_3219747545048360308) {
   out_3219747545048360308[0] = state[6] + state[9];
   out_3219747545048360308[1] = state[7] + state[10];
   out_3219747545048360308[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_7324009744344806558) {
   out_7324009744344806558[0] = 0;
   out_7324009744344806558[1] = 0;
   out_7324009744344806558[2] = 0;
   out_7324009744344806558[3] = 0;
   out_7324009744344806558[4] = 0;
   out_7324009744344806558[5] = 0;
   out_7324009744344806558[6] = 1;
   out_7324009744344806558[7] = 0;
   out_7324009744344806558[8] = 0;
   out_7324009744344806558[9] = 1;
   out_7324009744344806558[10] = 0;
   out_7324009744344806558[11] = 0;
   out_7324009744344806558[12] = 0;
   out_7324009744344806558[13] = 0;
   out_7324009744344806558[14] = 0;
   out_7324009744344806558[15] = 0;
   out_7324009744344806558[16] = 0;
   out_7324009744344806558[17] = 0;
   out_7324009744344806558[18] = 0;
   out_7324009744344806558[19] = 0;
   out_7324009744344806558[20] = 0;
   out_7324009744344806558[21] = 0;
   out_7324009744344806558[22] = 0;
   out_7324009744344806558[23] = 0;
   out_7324009744344806558[24] = 0;
   out_7324009744344806558[25] = 1;
   out_7324009744344806558[26] = 0;
   out_7324009744344806558[27] = 0;
   out_7324009744344806558[28] = 1;
   out_7324009744344806558[29] = 0;
   out_7324009744344806558[30] = 0;
   out_7324009744344806558[31] = 0;
   out_7324009744344806558[32] = 0;
   out_7324009744344806558[33] = 0;
   out_7324009744344806558[34] = 0;
   out_7324009744344806558[35] = 0;
   out_7324009744344806558[36] = 0;
   out_7324009744344806558[37] = 0;
   out_7324009744344806558[38] = 0;
   out_7324009744344806558[39] = 0;
   out_7324009744344806558[40] = 0;
   out_7324009744344806558[41] = 0;
   out_7324009744344806558[42] = 0;
   out_7324009744344806558[43] = 0;
   out_7324009744344806558[44] = 1;
   out_7324009744344806558[45] = 0;
   out_7324009744344806558[46] = 0;
   out_7324009744344806558[47] = 1;
   out_7324009744344806558[48] = 0;
   out_7324009744344806558[49] = 0;
   out_7324009744344806558[50] = 0;
   out_7324009744344806558[51] = 0;
   out_7324009744344806558[52] = 0;
   out_7324009744344806558[53] = 0;
}
void h_10(double *state, double *unused, double *out_7457400998086649218) {
   out_7457400998086649218[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_7457400998086649218[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_7457400998086649218[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_5316857939423959508) {
   out_5316857939423959508[0] = 0;
   out_5316857939423959508[1] = 9.8100000000000005*cos(state[1]);
   out_5316857939423959508[2] = 0;
   out_5316857939423959508[3] = 0;
   out_5316857939423959508[4] = -state[8];
   out_5316857939423959508[5] = state[7];
   out_5316857939423959508[6] = 0;
   out_5316857939423959508[7] = state[5];
   out_5316857939423959508[8] = -state[4];
   out_5316857939423959508[9] = 0;
   out_5316857939423959508[10] = 0;
   out_5316857939423959508[11] = 0;
   out_5316857939423959508[12] = 1;
   out_5316857939423959508[13] = 0;
   out_5316857939423959508[14] = 0;
   out_5316857939423959508[15] = 1;
   out_5316857939423959508[16] = 0;
   out_5316857939423959508[17] = 0;
   out_5316857939423959508[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_5316857939423959508[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_5316857939423959508[20] = 0;
   out_5316857939423959508[21] = state[8];
   out_5316857939423959508[22] = 0;
   out_5316857939423959508[23] = -state[6];
   out_5316857939423959508[24] = -state[5];
   out_5316857939423959508[25] = 0;
   out_5316857939423959508[26] = state[3];
   out_5316857939423959508[27] = 0;
   out_5316857939423959508[28] = 0;
   out_5316857939423959508[29] = 0;
   out_5316857939423959508[30] = 0;
   out_5316857939423959508[31] = 1;
   out_5316857939423959508[32] = 0;
   out_5316857939423959508[33] = 0;
   out_5316857939423959508[34] = 1;
   out_5316857939423959508[35] = 0;
   out_5316857939423959508[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_5316857939423959508[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_5316857939423959508[38] = 0;
   out_5316857939423959508[39] = -state[7];
   out_5316857939423959508[40] = state[6];
   out_5316857939423959508[41] = 0;
   out_5316857939423959508[42] = state[4];
   out_5316857939423959508[43] = -state[3];
   out_5316857939423959508[44] = 0;
   out_5316857939423959508[45] = 0;
   out_5316857939423959508[46] = 0;
   out_5316857939423959508[47] = 0;
   out_5316857939423959508[48] = 0;
   out_5316857939423959508[49] = 0;
   out_5316857939423959508[50] = 1;
   out_5316857939423959508[51] = 0;
   out_5316857939423959508[52] = 0;
   out_5316857939423959508[53] = 1;
}
void h_13(double *state, double *unused, double *out_1270360222846112281) {
   out_1270360222846112281[0] = state[3];
   out_1270360222846112281[1] = state[4];
   out_1270360222846112281[2] = state[5];
}
void H_13(double *state, double *unused, double *out_7910460504032412257) {
   out_7910460504032412257[0] = 0;
   out_7910460504032412257[1] = 0;
   out_7910460504032412257[2] = 0;
   out_7910460504032412257[3] = 1;
   out_7910460504032412257[4] = 0;
   out_7910460504032412257[5] = 0;
   out_7910460504032412257[6] = 0;
   out_7910460504032412257[7] = 0;
   out_7910460504032412257[8] = 0;
   out_7910460504032412257[9] = 0;
   out_7910460504032412257[10] = 0;
   out_7910460504032412257[11] = 0;
   out_7910460504032412257[12] = 0;
   out_7910460504032412257[13] = 0;
   out_7910460504032412257[14] = 0;
   out_7910460504032412257[15] = 0;
   out_7910460504032412257[16] = 0;
   out_7910460504032412257[17] = 0;
   out_7910460504032412257[18] = 0;
   out_7910460504032412257[19] = 0;
   out_7910460504032412257[20] = 0;
   out_7910460504032412257[21] = 0;
   out_7910460504032412257[22] = 1;
   out_7910460504032412257[23] = 0;
   out_7910460504032412257[24] = 0;
   out_7910460504032412257[25] = 0;
   out_7910460504032412257[26] = 0;
   out_7910460504032412257[27] = 0;
   out_7910460504032412257[28] = 0;
   out_7910460504032412257[29] = 0;
   out_7910460504032412257[30] = 0;
   out_7910460504032412257[31] = 0;
   out_7910460504032412257[32] = 0;
   out_7910460504032412257[33] = 0;
   out_7910460504032412257[34] = 0;
   out_7910460504032412257[35] = 0;
   out_7910460504032412257[36] = 0;
   out_7910460504032412257[37] = 0;
   out_7910460504032412257[38] = 0;
   out_7910460504032412257[39] = 0;
   out_7910460504032412257[40] = 0;
   out_7910460504032412257[41] = 1;
   out_7910460504032412257[42] = 0;
   out_7910460504032412257[43] = 0;
   out_7910460504032412257[44] = 0;
   out_7910460504032412257[45] = 0;
   out_7910460504032412257[46] = 0;
   out_7910460504032412257[47] = 0;
   out_7910460504032412257[48] = 0;
   out_7910460504032412257[49] = 0;
   out_7910460504032412257[50] = 0;
   out_7910460504032412257[51] = 0;
   out_7910460504032412257[52] = 0;
   out_7910460504032412257[53] = 0;
}
void h_14(double *state, double *unused, double *out_1682712822166971256) {
   out_1682712822166971256[0] = state[6];
   out_1682712822166971256[1] = state[7];
   out_1682712822166971256[2] = state[8];
}
void H_14(double *state, double *unused, double *out_6888893217699922959) {
   out_6888893217699922959[0] = 0;
   out_6888893217699922959[1] = 0;
   out_6888893217699922959[2] = 0;
   out_6888893217699922959[3] = 0;
   out_6888893217699922959[4] = 0;
   out_6888893217699922959[5] = 0;
   out_6888893217699922959[6] = 1;
   out_6888893217699922959[7] = 0;
   out_6888893217699922959[8] = 0;
   out_6888893217699922959[9] = 0;
   out_6888893217699922959[10] = 0;
   out_6888893217699922959[11] = 0;
   out_6888893217699922959[12] = 0;
   out_6888893217699922959[13] = 0;
   out_6888893217699922959[14] = 0;
   out_6888893217699922959[15] = 0;
   out_6888893217699922959[16] = 0;
   out_6888893217699922959[17] = 0;
   out_6888893217699922959[18] = 0;
   out_6888893217699922959[19] = 0;
   out_6888893217699922959[20] = 0;
   out_6888893217699922959[21] = 0;
   out_6888893217699922959[22] = 0;
   out_6888893217699922959[23] = 0;
   out_6888893217699922959[24] = 0;
   out_6888893217699922959[25] = 1;
   out_6888893217699922959[26] = 0;
   out_6888893217699922959[27] = 0;
   out_6888893217699922959[28] = 0;
   out_6888893217699922959[29] = 0;
   out_6888893217699922959[30] = 0;
   out_6888893217699922959[31] = 0;
   out_6888893217699922959[32] = 0;
   out_6888893217699922959[33] = 0;
   out_6888893217699922959[34] = 0;
   out_6888893217699922959[35] = 0;
   out_6888893217699922959[36] = 0;
   out_6888893217699922959[37] = 0;
   out_6888893217699922959[38] = 0;
   out_6888893217699922959[39] = 0;
   out_6888893217699922959[40] = 0;
   out_6888893217699922959[41] = 0;
   out_6888893217699922959[42] = 0;
   out_6888893217699922959[43] = 0;
   out_6888893217699922959[44] = 1;
   out_6888893217699922959[45] = 0;
   out_6888893217699922959[46] = 0;
   out_6888893217699922959[47] = 0;
   out_6888893217699922959[48] = 0;
   out_6888893217699922959[49] = 0;
   out_6888893217699922959[50] = 0;
   out_6888893217699922959[51] = 0;
   out_6888893217699922959[52] = 0;
   out_6888893217699922959[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_5769582245341091425) {
  err_fun(nom_x, delta_x, out_5769582245341091425);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_6511930123792082588) {
  inv_err_fun(nom_x, true_x, out_6511930123792082588);
}
void pose_H_mod_fun(double *state, double *out_395487064654085752) {
  H_mod_fun(state, out_395487064654085752);
}
void pose_f_fun(double *state, double dt, double *out_1251761914024600716) {
  f_fun(state,  dt, out_1251761914024600716);
}
void pose_F_fun(double *state, double dt, double *out_4044101500815094470) {
  F_fun(state,  dt, out_4044101500815094470);
}
void pose_h_4(double *state, double *unused, double *out_3219747545048360308) {
  h_4(state, unused, out_3219747545048360308);
}
void pose_H_4(double *state, double *unused, double *out_7324009744344806558) {
  H_4(state, unused, out_7324009744344806558);
}
void pose_h_10(double *state, double *unused, double *out_7457400998086649218) {
  h_10(state, unused, out_7457400998086649218);
}
void pose_H_10(double *state, double *unused, double *out_5316857939423959508) {
  H_10(state, unused, out_5316857939423959508);
}
void pose_h_13(double *state, double *unused, double *out_1270360222846112281) {
  h_13(state, unused, out_1270360222846112281);
}
void pose_H_13(double *state, double *unused, double *out_7910460504032412257) {
  H_13(state, unused, out_7910460504032412257);
}
void pose_h_14(double *state, double *unused, double *out_1682712822166971256) {
  h_14(state, unused, out_1682712822166971256);
}
void pose_H_14(double *state, double *unused, double *out_6888893217699922959) {
  H_14(state, unused, out_6888893217699922959);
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
