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
void err_fun(double *nom_x, double *delta_x, double *out_3102594283202967119) {
   out_3102594283202967119[0] = delta_x[0] + nom_x[0];
   out_3102594283202967119[1] = delta_x[1] + nom_x[1];
   out_3102594283202967119[2] = delta_x[2] + nom_x[2];
   out_3102594283202967119[3] = delta_x[3] + nom_x[3];
   out_3102594283202967119[4] = delta_x[4] + nom_x[4];
   out_3102594283202967119[5] = delta_x[5] + nom_x[5];
   out_3102594283202967119[6] = delta_x[6] + nom_x[6];
   out_3102594283202967119[7] = delta_x[7] + nom_x[7];
   out_3102594283202967119[8] = delta_x[8] + nom_x[8];
   out_3102594283202967119[9] = delta_x[9] + nom_x[9];
   out_3102594283202967119[10] = delta_x[10] + nom_x[10];
   out_3102594283202967119[11] = delta_x[11] + nom_x[11];
   out_3102594283202967119[12] = delta_x[12] + nom_x[12];
   out_3102594283202967119[13] = delta_x[13] + nom_x[13];
   out_3102594283202967119[14] = delta_x[14] + nom_x[14];
   out_3102594283202967119[15] = delta_x[15] + nom_x[15];
   out_3102594283202967119[16] = delta_x[16] + nom_x[16];
   out_3102594283202967119[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_9134747426446697539) {
   out_9134747426446697539[0] = -nom_x[0] + true_x[0];
   out_9134747426446697539[1] = -nom_x[1] + true_x[1];
   out_9134747426446697539[2] = -nom_x[2] + true_x[2];
   out_9134747426446697539[3] = -nom_x[3] + true_x[3];
   out_9134747426446697539[4] = -nom_x[4] + true_x[4];
   out_9134747426446697539[5] = -nom_x[5] + true_x[5];
   out_9134747426446697539[6] = -nom_x[6] + true_x[6];
   out_9134747426446697539[7] = -nom_x[7] + true_x[7];
   out_9134747426446697539[8] = -nom_x[8] + true_x[8];
   out_9134747426446697539[9] = -nom_x[9] + true_x[9];
   out_9134747426446697539[10] = -nom_x[10] + true_x[10];
   out_9134747426446697539[11] = -nom_x[11] + true_x[11];
   out_9134747426446697539[12] = -nom_x[12] + true_x[12];
   out_9134747426446697539[13] = -nom_x[13] + true_x[13];
   out_9134747426446697539[14] = -nom_x[14] + true_x[14];
   out_9134747426446697539[15] = -nom_x[15] + true_x[15];
   out_9134747426446697539[16] = -nom_x[16] + true_x[16];
   out_9134747426446697539[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_905162334337647907) {
   out_905162334337647907[0] = 1.0;
   out_905162334337647907[1] = 0.0;
   out_905162334337647907[2] = 0.0;
   out_905162334337647907[3] = 0.0;
   out_905162334337647907[4] = 0.0;
   out_905162334337647907[5] = 0.0;
   out_905162334337647907[6] = 0.0;
   out_905162334337647907[7] = 0.0;
   out_905162334337647907[8] = 0.0;
   out_905162334337647907[9] = 0.0;
   out_905162334337647907[10] = 0.0;
   out_905162334337647907[11] = 0.0;
   out_905162334337647907[12] = 0.0;
   out_905162334337647907[13] = 0.0;
   out_905162334337647907[14] = 0.0;
   out_905162334337647907[15] = 0.0;
   out_905162334337647907[16] = 0.0;
   out_905162334337647907[17] = 0.0;
   out_905162334337647907[18] = 0.0;
   out_905162334337647907[19] = 1.0;
   out_905162334337647907[20] = 0.0;
   out_905162334337647907[21] = 0.0;
   out_905162334337647907[22] = 0.0;
   out_905162334337647907[23] = 0.0;
   out_905162334337647907[24] = 0.0;
   out_905162334337647907[25] = 0.0;
   out_905162334337647907[26] = 0.0;
   out_905162334337647907[27] = 0.0;
   out_905162334337647907[28] = 0.0;
   out_905162334337647907[29] = 0.0;
   out_905162334337647907[30] = 0.0;
   out_905162334337647907[31] = 0.0;
   out_905162334337647907[32] = 0.0;
   out_905162334337647907[33] = 0.0;
   out_905162334337647907[34] = 0.0;
   out_905162334337647907[35] = 0.0;
   out_905162334337647907[36] = 0.0;
   out_905162334337647907[37] = 0.0;
   out_905162334337647907[38] = 1.0;
   out_905162334337647907[39] = 0.0;
   out_905162334337647907[40] = 0.0;
   out_905162334337647907[41] = 0.0;
   out_905162334337647907[42] = 0.0;
   out_905162334337647907[43] = 0.0;
   out_905162334337647907[44] = 0.0;
   out_905162334337647907[45] = 0.0;
   out_905162334337647907[46] = 0.0;
   out_905162334337647907[47] = 0.0;
   out_905162334337647907[48] = 0.0;
   out_905162334337647907[49] = 0.0;
   out_905162334337647907[50] = 0.0;
   out_905162334337647907[51] = 0.0;
   out_905162334337647907[52] = 0.0;
   out_905162334337647907[53] = 0.0;
   out_905162334337647907[54] = 0.0;
   out_905162334337647907[55] = 0.0;
   out_905162334337647907[56] = 0.0;
   out_905162334337647907[57] = 1.0;
   out_905162334337647907[58] = 0.0;
   out_905162334337647907[59] = 0.0;
   out_905162334337647907[60] = 0.0;
   out_905162334337647907[61] = 0.0;
   out_905162334337647907[62] = 0.0;
   out_905162334337647907[63] = 0.0;
   out_905162334337647907[64] = 0.0;
   out_905162334337647907[65] = 0.0;
   out_905162334337647907[66] = 0.0;
   out_905162334337647907[67] = 0.0;
   out_905162334337647907[68] = 0.0;
   out_905162334337647907[69] = 0.0;
   out_905162334337647907[70] = 0.0;
   out_905162334337647907[71] = 0.0;
   out_905162334337647907[72] = 0.0;
   out_905162334337647907[73] = 0.0;
   out_905162334337647907[74] = 0.0;
   out_905162334337647907[75] = 0.0;
   out_905162334337647907[76] = 1.0;
   out_905162334337647907[77] = 0.0;
   out_905162334337647907[78] = 0.0;
   out_905162334337647907[79] = 0.0;
   out_905162334337647907[80] = 0.0;
   out_905162334337647907[81] = 0.0;
   out_905162334337647907[82] = 0.0;
   out_905162334337647907[83] = 0.0;
   out_905162334337647907[84] = 0.0;
   out_905162334337647907[85] = 0.0;
   out_905162334337647907[86] = 0.0;
   out_905162334337647907[87] = 0.0;
   out_905162334337647907[88] = 0.0;
   out_905162334337647907[89] = 0.0;
   out_905162334337647907[90] = 0.0;
   out_905162334337647907[91] = 0.0;
   out_905162334337647907[92] = 0.0;
   out_905162334337647907[93] = 0.0;
   out_905162334337647907[94] = 0.0;
   out_905162334337647907[95] = 1.0;
   out_905162334337647907[96] = 0.0;
   out_905162334337647907[97] = 0.0;
   out_905162334337647907[98] = 0.0;
   out_905162334337647907[99] = 0.0;
   out_905162334337647907[100] = 0.0;
   out_905162334337647907[101] = 0.0;
   out_905162334337647907[102] = 0.0;
   out_905162334337647907[103] = 0.0;
   out_905162334337647907[104] = 0.0;
   out_905162334337647907[105] = 0.0;
   out_905162334337647907[106] = 0.0;
   out_905162334337647907[107] = 0.0;
   out_905162334337647907[108] = 0.0;
   out_905162334337647907[109] = 0.0;
   out_905162334337647907[110] = 0.0;
   out_905162334337647907[111] = 0.0;
   out_905162334337647907[112] = 0.0;
   out_905162334337647907[113] = 0.0;
   out_905162334337647907[114] = 1.0;
   out_905162334337647907[115] = 0.0;
   out_905162334337647907[116] = 0.0;
   out_905162334337647907[117] = 0.0;
   out_905162334337647907[118] = 0.0;
   out_905162334337647907[119] = 0.0;
   out_905162334337647907[120] = 0.0;
   out_905162334337647907[121] = 0.0;
   out_905162334337647907[122] = 0.0;
   out_905162334337647907[123] = 0.0;
   out_905162334337647907[124] = 0.0;
   out_905162334337647907[125] = 0.0;
   out_905162334337647907[126] = 0.0;
   out_905162334337647907[127] = 0.0;
   out_905162334337647907[128] = 0.0;
   out_905162334337647907[129] = 0.0;
   out_905162334337647907[130] = 0.0;
   out_905162334337647907[131] = 0.0;
   out_905162334337647907[132] = 0.0;
   out_905162334337647907[133] = 1.0;
   out_905162334337647907[134] = 0.0;
   out_905162334337647907[135] = 0.0;
   out_905162334337647907[136] = 0.0;
   out_905162334337647907[137] = 0.0;
   out_905162334337647907[138] = 0.0;
   out_905162334337647907[139] = 0.0;
   out_905162334337647907[140] = 0.0;
   out_905162334337647907[141] = 0.0;
   out_905162334337647907[142] = 0.0;
   out_905162334337647907[143] = 0.0;
   out_905162334337647907[144] = 0.0;
   out_905162334337647907[145] = 0.0;
   out_905162334337647907[146] = 0.0;
   out_905162334337647907[147] = 0.0;
   out_905162334337647907[148] = 0.0;
   out_905162334337647907[149] = 0.0;
   out_905162334337647907[150] = 0.0;
   out_905162334337647907[151] = 0.0;
   out_905162334337647907[152] = 1.0;
   out_905162334337647907[153] = 0.0;
   out_905162334337647907[154] = 0.0;
   out_905162334337647907[155] = 0.0;
   out_905162334337647907[156] = 0.0;
   out_905162334337647907[157] = 0.0;
   out_905162334337647907[158] = 0.0;
   out_905162334337647907[159] = 0.0;
   out_905162334337647907[160] = 0.0;
   out_905162334337647907[161] = 0.0;
   out_905162334337647907[162] = 0.0;
   out_905162334337647907[163] = 0.0;
   out_905162334337647907[164] = 0.0;
   out_905162334337647907[165] = 0.0;
   out_905162334337647907[166] = 0.0;
   out_905162334337647907[167] = 0.0;
   out_905162334337647907[168] = 0.0;
   out_905162334337647907[169] = 0.0;
   out_905162334337647907[170] = 0.0;
   out_905162334337647907[171] = 1.0;
   out_905162334337647907[172] = 0.0;
   out_905162334337647907[173] = 0.0;
   out_905162334337647907[174] = 0.0;
   out_905162334337647907[175] = 0.0;
   out_905162334337647907[176] = 0.0;
   out_905162334337647907[177] = 0.0;
   out_905162334337647907[178] = 0.0;
   out_905162334337647907[179] = 0.0;
   out_905162334337647907[180] = 0.0;
   out_905162334337647907[181] = 0.0;
   out_905162334337647907[182] = 0.0;
   out_905162334337647907[183] = 0.0;
   out_905162334337647907[184] = 0.0;
   out_905162334337647907[185] = 0.0;
   out_905162334337647907[186] = 0.0;
   out_905162334337647907[187] = 0.0;
   out_905162334337647907[188] = 0.0;
   out_905162334337647907[189] = 0.0;
   out_905162334337647907[190] = 1.0;
   out_905162334337647907[191] = 0.0;
   out_905162334337647907[192] = 0.0;
   out_905162334337647907[193] = 0.0;
   out_905162334337647907[194] = 0.0;
   out_905162334337647907[195] = 0.0;
   out_905162334337647907[196] = 0.0;
   out_905162334337647907[197] = 0.0;
   out_905162334337647907[198] = 0.0;
   out_905162334337647907[199] = 0.0;
   out_905162334337647907[200] = 0.0;
   out_905162334337647907[201] = 0.0;
   out_905162334337647907[202] = 0.0;
   out_905162334337647907[203] = 0.0;
   out_905162334337647907[204] = 0.0;
   out_905162334337647907[205] = 0.0;
   out_905162334337647907[206] = 0.0;
   out_905162334337647907[207] = 0.0;
   out_905162334337647907[208] = 0.0;
   out_905162334337647907[209] = 1.0;
   out_905162334337647907[210] = 0.0;
   out_905162334337647907[211] = 0.0;
   out_905162334337647907[212] = 0.0;
   out_905162334337647907[213] = 0.0;
   out_905162334337647907[214] = 0.0;
   out_905162334337647907[215] = 0.0;
   out_905162334337647907[216] = 0.0;
   out_905162334337647907[217] = 0.0;
   out_905162334337647907[218] = 0.0;
   out_905162334337647907[219] = 0.0;
   out_905162334337647907[220] = 0.0;
   out_905162334337647907[221] = 0.0;
   out_905162334337647907[222] = 0.0;
   out_905162334337647907[223] = 0.0;
   out_905162334337647907[224] = 0.0;
   out_905162334337647907[225] = 0.0;
   out_905162334337647907[226] = 0.0;
   out_905162334337647907[227] = 0.0;
   out_905162334337647907[228] = 1.0;
   out_905162334337647907[229] = 0.0;
   out_905162334337647907[230] = 0.0;
   out_905162334337647907[231] = 0.0;
   out_905162334337647907[232] = 0.0;
   out_905162334337647907[233] = 0.0;
   out_905162334337647907[234] = 0.0;
   out_905162334337647907[235] = 0.0;
   out_905162334337647907[236] = 0.0;
   out_905162334337647907[237] = 0.0;
   out_905162334337647907[238] = 0.0;
   out_905162334337647907[239] = 0.0;
   out_905162334337647907[240] = 0.0;
   out_905162334337647907[241] = 0.0;
   out_905162334337647907[242] = 0.0;
   out_905162334337647907[243] = 0.0;
   out_905162334337647907[244] = 0.0;
   out_905162334337647907[245] = 0.0;
   out_905162334337647907[246] = 0.0;
   out_905162334337647907[247] = 1.0;
   out_905162334337647907[248] = 0.0;
   out_905162334337647907[249] = 0.0;
   out_905162334337647907[250] = 0.0;
   out_905162334337647907[251] = 0.0;
   out_905162334337647907[252] = 0.0;
   out_905162334337647907[253] = 0.0;
   out_905162334337647907[254] = 0.0;
   out_905162334337647907[255] = 0.0;
   out_905162334337647907[256] = 0.0;
   out_905162334337647907[257] = 0.0;
   out_905162334337647907[258] = 0.0;
   out_905162334337647907[259] = 0.0;
   out_905162334337647907[260] = 0.0;
   out_905162334337647907[261] = 0.0;
   out_905162334337647907[262] = 0.0;
   out_905162334337647907[263] = 0.0;
   out_905162334337647907[264] = 0.0;
   out_905162334337647907[265] = 0.0;
   out_905162334337647907[266] = 1.0;
   out_905162334337647907[267] = 0.0;
   out_905162334337647907[268] = 0.0;
   out_905162334337647907[269] = 0.0;
   out_905162334337647907[270] = 0.0;
   out_905162334337647907[271] = 0.0;
   out_905162334337647907[272] = 0.0;
   out_905162334337647907[273] = 0.0;
   out_905162334337647907[274] = 0.0;
   out_905162334337647907[275] = 0.0;
   out_905162334337647907[276] = 0.0;
   out_905162334337647907[277] = 0.0;
   out_905162334337647907[278] = 0.0;
   out_905162334337647907[279] = 0.0;
   out_905162334337647907[280] = 0.0;
   out_905162334337647907[281] = 0.0;
   out_905162334337647907[282] = 0.0;
   out_905162334337647907[283] = 0.0;
   out_905162334337647907[284] = 0.0;
   out_905162334337647907[285] = 1.0;
   out_905162334337647907[286] = 0.0;
   out_905162334337647907[287] = 0.0;
   out_905162334337647907[288] = 0.0;
   out_905162334337647907[289] = 0.0;
   out_905162334337647907[290] = 0.0;
   out_905162334337647907[291] = 0.0;
   out_905162334337647907[292] = 0.0;
   out_905162334337647907[293] = 0.0;
   out_905162334337647907[294] = 0.0;
   out_905162334337647907[295] = 0.0;
   out_905162334337647907[296] = 0.0;
   out_905162334337647907[297] = 0.0;
   out_905162334337647907[298] = 0.0;
   out_905162334337647907[299] = 0.0;
   out_905162334337647907[300] = 0.0;
   out_905162334337647907[301] = 0.0;
   out_905162334337647907[302] = 0.0;
   out_905162334337647907[303] = 0.0;
   out_905162334337647907[304] = 1.0;
   out_905162334337647907[305] = 0.0;
   out_905162334337647907[306] = 0.0;
   out_905162334337647907[307] = 0.0;
   out_905162334337647907[308] = 0.0;
   out_905162334337647907[309] = 0.0;
   out_905162334337647907[310] = 0.0;
   out_905162334337647907[311] = 0.0;
   out_905162334337647907[312] = 0.0;
   out_905162334337647907[313] = 0.0;
   out_905162334337647907[314] = 0.0;
   out_905162334337647907[315] = 0.0;
   out_905162334337647907[316] = 0.0;
   out_905162334337647907[317] = 0.0;
   out_905162334337647907[318] = 0.0;
   out_905162334337647907[319] = 0.0;
   out_905162334337647907[320] = 0.0;
   out_905162334337647907[321] = 0.0;
   out_905162334337647907[322] = 0.0;
   out_905162334337647907[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_3882643567008549189) {
   out_3882643567008549189[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_3882643567008549189[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_3882643567008549189[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_3882643567008549189[3] = dt*state[12] + state[3];
   out_3882643567008549189[4] = dt*state[13] + state[4];
   out_3882643567008549189[5] = dt*state[14] + state[5];
   out_3882643567008549189[6] = state[6];
   out_3882643567008549189[7] = state[7];
   out_3882643567008549189[8] = state[8];
   out_3882643567008549189[9] = state[9];
   out_3882643567008549189[10] = state[10];
   out_3882643567008549189[11] = state[11];
   out_3882643567008549189[12] = state[12];
   out_3882643567008549189[13] = state[13];
   out_3882643567008549189[14] = state[14];
   out_3882643567008549189[15] = state[15];
   out_3882643567008549189[16] = state[16];
   out_3882643567008549189[17] = state[17];
}
void F_fun(double *state, double dt, double *out_3951232576626748020) {
   out_3951232576626748020[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_3951232576626748020[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_3951232576626748020[2] = 0;
   out_3951232576626748020[3] = 0;
   out_3951232576626748020[4] = 0;
   out_3951232576626748020[5] = 0;
   out_3951232576626748020[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_3951232576626748020[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_3951232576626748020[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_3951232576626748020[9] = 0;
   out_3951232576626748020[10] = 0;
   out_3951232576626748020[11] = 0;
   out_3951232576626748020[12] = 0;
   out_3951232576626748020[13] = 0;
   out_3951232576626748020[14] = 0;
   out_3951232576626748020[15] = 0;
   out_3951232576626748020[16] = 0;
   out_3951232576626748020[17] = 0;
   out_3951232576626748020[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_3951232576626748020[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_3951232576626748020[20] = 0;
   out_3951232576626748020[21] = 0;
   out_3951232576626748020[22] = 0;
   out_3951232576626748020[23] = 0;
   out_3951232576626748020[24] = 0;
   out_3951232576626748020[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_3951232576626748020[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_3951232576626748020[27] = 0;
   out_3951232576626748020[28] = 0;
   out_3951232576626748020[29] = 0;
   out_3951232576626748020[30] = 0;
   out_3951232576626748020[31] = 0;
   out_3951232576626748020[32] = 0;
   out_3951232576626748020[33] = 0;
   out_3951232576626748020[34] = 0;
   out_3951232576626748020[35] = 0;
   out_3951232576626748020[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_3951232576626748020[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_3951232576626748020[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_3951232576626748020[39] = 0;
   out_3951232576626748020[40] = 0;
   out_3951232576626748020[41] = 0;
   out_3951232576626748020[42] = 0;
   out_3951232576626748020[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_3951232576626748020[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_3951232576626748020[45] = 0;
   out_3951232576626748020[46] = 0;
   out_3951232576626748020[47] = 0;
   out_3951232576626748020[48] = 0;
   out_3951232576626748020[49] = 0;
   out_3951232576626748020[50] = 0;
   out_3951232576626748020[51] = 0;
   out_3951232576626748020[52] = 0;
   out_3951232576626748020[53] = 0;
   out_3951232576626748020[54] = 0;
   out_3951232576626748020[55] = 0;
   out_3951232576626748020[56] = 0;
   out_3951232576626748020[57] = 1;
   out_3951232576626748020[58] = 0;
   out_3951232576626748020[59] = 0;
   out_3951232576626748020[60] = 0;
   out_3951232576626748020[61] = 0;
   out_3951232576626748020[62] = 0;
   out_3951232576626748020[63] = 0;
   out_3951232576626748020[64] = 0;
   out_3951232576626748020[65] = 0;
   out_3951232576626748020[66] = dt;
   out_3951232576626748020[67] = 0;
   out_3951232576626748020[68] = 0;
   out_3951232576626748020[69] = 0;
   out_3951232576626748020[70] = 0;
   out_3951232576626748020[71] = 0;
   out_3951232576626748020[72] = 0;
   out_3951232576626748020[73] = 0;
   out_3951232576626748020[74] = 0;
   out_3951232576626748020[75] = 0;
   out_3951232576626748020[76] = 1;
   out_3951232576626748020[77] = 0;
   out_3951232576626748020[78] = 0;
   out_3951232576626748020[79] = 0;
   out_3951232576626748020[80] = 0;
   out_3951232576626748020[81] = 0;
   out_3951232576626748020[82] = 0;
   out_3951232576626748020[83] = 0;
   out_3951232576626748020[84] = 0;
   out_3951232576626748020[85] = dt;
   out_3951232576626748020[86] = 0;
   out_3951232576626748020[87] = 0;
   out_3951232576626748020[88] = 0;
   out_3951232576626748020[89] = 0;
   out_3951232576626748020[90] = 0;
   out_3951232576626748020[91] = 0;
   out_3951232576626748020[92] = 0;
   out_3951232576626748020[93] = 0;
   out_3951232576626748020[94] = 0;
   out_3951232576626748020[95] = 1;
   out_3951232576626748020[96] = 0;
   out_3951232576626748020[97] = 0;
   out_3951232576626748020[98] = 0;
   out_3951232576626748020[99] = 0;
   out_3951232576626748020[100] = 0;
   out_3951232576626748020[101] = 0;
   out_3951232576626748020[102] = 0;
   out_3951232576626748020[103] = 0;
   out_3951232576626748020[104] = dt;
   out_3951232576626748020[105] = 0;
   out_3951232576626748020[106] = 0;
   out_3951232576626748020[107] = 0;
   out_3951232576626748020[108] = 0;
   out_3951232576626748020[109] = 0;
   out_3951232576626748020[110] = 0;
   out_3951232576626748020[111] = 0;
   out_3951232576626748020[112] = 0;
   out_3951232576626748020[113] = 0;
   out_3951232576626748020[114] = 1;
   out_3951232576626748020[115] = 0;
   out_3951232576626748020[116] = 0;
   out_3951232576626748020[117] = 0;
   out_3951232576626748020[118] = 0;
   out_3951232576626748020[119] = 0;
   out_3951232576626748020[120] = 0;
   out_3951232576626748020[121] = 0;
   out_3951232576626748020[122] = 0;
   out_3951232576626748020[123] = 0;
   out_3951232576626748020[124] = 0;
   out_3951232576626748020[125] = 0;
   out_3951232576626748020[126] = 0;
   out_3951232576626748020[127] = 0;
   out_3951232576626748020[128] = 0;
   out_3951232576626748020[129] = 0;
   out_3951232576626748020[130] = 0;
   out_3951232576626748020[131] = 0;
   out_3951232576626748020[132] = 0;
   out_3951232576626748020[133] = 1;
   out_3951232576626748020[134] = 0;
   out_3951232576626748020[135] = 0;
   out_3951232576626748020[136] = 0;
   out_3951232576626748020[137] = 0;
   out_3951232576626748020[138] = 0;
   out_3951232576626748020[139] = 0;
   out_3951232576626748020[140] = 0;
   out_3951232576626748020[141] = 0;
   out_3951232576626748020[142] = 0;
   out_3951232576626748020[143] = 0;
   out_3951232576626748020[144] = 0;
   out_3951232576626748020[145] = 0;
   out_3951232576626748020[146] = 0;
   out_3951232576626748020[147] = 0;
   out_3951232576626748020[148] = 0;
   out_3951232576626748020[149] = 0;
   out_3951232576626748020[150] = 0;
   out_3951232576626748020[151] = 0;
   out_3951232576626748020[152] = 1;
   out_3951232576626748020[153] = 0;
   out_3951232576626748020[154] = 0;
   out_3951232576626748020[155] = 0;
   out_3951232576626748020[156] = 0;
   out_3951232576626748020[157] = 0;
   out_3951232576626748020[158] = 0;
   out_3951232576626748020[159] = 0;
   out_3951232576626748020[160] = 0;
   out_3951232576626748020[161] = 0;
   out_3951232576626748020[162] = 0;
   out_3951232576626748020[163] = 0;
   out_3951232576626748020[164] = 0;
   out_3951232576626748020[165] = 0;
   out_3951232576626748020[166] = 0;
   out_3951232576626748020[167] = 0;
   out_3951232576626748020[168] = 0;
   out_3951232576626748020[169] = 0;
   out_3951232576626748020[170] = 0;
   out_3951232576626748020[171] = 1;
   out_3951232576626748020[172] = 0;
   out_3951232576626748020[173] = 0;
   out_3951232576626748020[174] = 0;
   out_3951232576626748020[175] = 0;
   out_3951232576626748020[176] = 0;
   out_3951232576626748020[177] = 0;
   out_3951232576626748020[178] = 0;
   out_3951232576626748020[179] = 0;
   out_3951232576626748020[180] = 0;
   out_3951232576626748020[181] = 0;
   out_3951232576626748020[182] = 0;
   out_3951232576626748020[183] = 0;
   out_3951232576626748020[184] = 0;
   out_3951232576626748020[185] = 0;
   out_3951232576626748020[186] = 0;
   out_3951232576626748020[187] = 0;
   out_3951232576626748020[188] = 0;
   out_3951232576626748020[189] = 0;
   out_3951232576626748020[190] = 1;
   out_3951232576626748020[191] = 0;
   out_3951232576626748020[192] = 0;
   out_3951232576626748020[193] = 0;
   out_3951232576626748020[194] = 0;
   out_3951232576626748020[195] = 0;
   out_3951232576626748020[196] = 0;
   out_3951232576626748020[197] = 0;
   out_3951232576626748020[198] = 0;
   out_3951232576626748020[199] = 0;
   out_3951232576626748020[200] = 0;
   out_3951232576626748020[201] = 0;
   out_3951232576626748020[202] = 0;
   out_3951232576626748020[203] = 0;
   out_3951232576626748020[204] = 0;
   out_3951232576626748020[205] = 0;
   out_3951232576626748020[206] = 0;
   out_3951232576626748020[207] = 0;
   out_3951232576626748020[208] = 0;
   out_3951232576626748020[209] = 1;
   out_3951232576626748020[210] = 0;
   out_3951232576626748020[211] = 0;
   out_3951232576626748020[212] = 0;
   out_3951232576626748020[213] = 0;
   out_3951232576626748020[214] = 0;
   out_3951232576626748020[215] = 0;
   out_3951232576626748020[216] = 0;
   out_3951232576626748020[217] = 0;
   out_3951232576626748020[218] = 0;
   out_3951232576626748020[219] = 0;
   out_3951232576626748020[220] = 0;
   out_3951232576626748020[221] = 0;
   out_3951232576626748020[222] = 0;
   out_3951232576626748020[223] = 0;
   out_3951232576626748020[224] = 0;
   out_3951232576626748020[225] = 0;
   out_3951232576626748020[226] = 0;
   out_3951232576626748020[227] = 0;
   out_3951232576626748020[228] = 1;
   out_3951232576626748020[229] = 0;
   out_3951232576626748020[230] = 0;
   out_3951232576626748020[231] = 0;
   out_3951232576626748020[232] = 0;
   out_3951232576626748020[233] = 0;
   out_3951232576626748020[234] = 0;
   out_3951232576626748020[235] = 0;
   out_3951232576626748020[236] = 0;
   out_3951232576626748020[237] = 0;
   out_3951232576626748020[238] = 0;
   out_3951232576626748020[239] = 0;
   out_3951232576626748020[240] = 0;
   out_3951232576626748020[241] = 0;
   out_3951232576626748020[242] = 0;
   out_3951232576626748020[243] = 0;
   out_3951232576626748020[244] = 0;
   out_3951232576626748020[245] = 0;
   out_3951232576626748020[246] = 0;
   out_3951232576626748020[247] = 1;
   out_3951232576626748020[248] = 0;
   out_3951232576626748020[249] = 0;
   out_3951232576626748020[250] = 0;
   out_3951232576626748020[251] = 0;
   out_3951232576626748020[252] = 0;
   out_3951232576626748020[253] = 0;
   out_3951232576626748020[254] = 0;
   out_3951232576626748020[255] = 0;
   out_3951232576626748020[256] = 0;
   out_3951232576626748020[257] = 0;
   out_3951232576626748020[258] = 0;
   out_3951232576626748020[259] = 0;
   out_3951232576626748020[260] = 0;
   out_3951232576626748020[261] = 0;
   out_3951232576626748020[262] = 0;
   out_3951232576626748020[263] = 0;
   out_3951232576626748020[264] = 0;
   out_3951232576626748020[265] = 0;
   out_3951232576626748020[266] = 1;
   out_3951232576626748020[267] = 0;
   out_3951232576626748020[268] = 0;
   out_3951232576626748020[269] = 0;
   out_3951232576626748020[270] = 0;
   out_3951232576626748020[271] = 0;
   out_3951232576626748020[272] = 0;
   out_3951232576626748020[273] = 0;
   out_3951232576626748020[274] = 0;
   out_3951232576626748020[275] = 0;
   out_3951232576626748020[276] = 0;
   out_3951232576626748020[277] = 0;
   out_3951232576626748020[278] = 0;
   out_3951232576626748020[279] = 0;
   out_3951232576626748020[280] = 0;
   out_3951232576626748020[281] = 0;
   out_3951232576626748020[282] = 0;
   out_3951232576626748020[283] = 0;
   out_3951232576626748020[284] = 0;
   out_3951232576626748020[285] = 1;
   out_3951232576626748020[286] = 0;
   out_3951232576626748020[287] = 0;
   out_3951232576626748020[288] = 0;
   out_3951232576626748020[289] = 0;
   out_3951232576626748020[290] = 0;
   out_3951232576626748020[291] = 0;
   out_3951232576626748020[292] = 0;
   out_3951232576626748020[293] = 0;
   out_3951232576626748020[294] = 0;
   out_3951232576626748020[295] = 0;
   out_3951232576626748020[296] = 0;
   out_3951232576626748020[297] = 0;
   out_3951232576626748020[298] = 0;
   out_3951232576626748020[299] = 0;
   out_3951232576626748020[300] = 0;
   out_3951232576626748020[301] = 0;
   out_3951232576626748020[302] = 0;
   out_3951232576626748020[303] = 0;
   out_3951232576626748020[304] = 1;
   out_3951232576626748020[305] = 0;
   out_3951232576626748020[306] = 0;
   out_3951232576626748020[307] = 0;
   out_3951232576626748020[308] = 0;
   out_3951232576626748020[309] = 0;
   out_3951232576626748020[310] = 0;
   out_3951232576626748020[311] = 0;
   out_3951232576626748020[312] = 0;
   out_3951232576626748020[313] = 0;
   out_3951232576626748020[314] = 0;
   out_3951232576626748020[315] = 0;
   out_3951232576626748020[316] = 0;
   out_3951232576626748020[317] = 0;
   out_3951232576626748020[318] = 0;
   out_3951232576626748020[319] = 0;
   out_3951232576626748020[320] = 0;
   out_3951232576626748020[321] = 0;
   out_3951232576626748020[322] = 0;
   out_3951232576626748020[323] = 1;
}
void h_4(double *state, double *unused, double *out_466308818665099333) {
   out_466308818665099333[0] = state[6] + state[9];
   out_466308818665099333[1] = state[7] + state[10];
   out_466308818665099333[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_4179384413128597160) {
   out_4179384413128597160[0] = 0;
   out_4179384413128597160[1] = 0;
   out_4179384413128597160[2] = 0;
   out_4179384413128597160[3] = 0;
   out_4179384413128597160[4] = 0;
   out_4179384413128597160[5] = 0;
   out_4179384413128597160[6] = 1;
   out_4179384413128597160[7] = 0;
   out_4179384413128597160[8] = 0;
   out_4179384413128597160[9] = 1;
   out_4179384413128597160[10] = 0;
   out_4179384413128597160[11] = 0;
   out_4179384413128597160[12] = 0;
   out_4179384413128597160[13] = 0;
   out_4179384413128597160[14] = 0;
   out_4179384413128597160[15] = 0;
   out_4179384413128597160[16] = 0;
   out_4179384413128597160[17] = 0;
   out_4179384413128597160[18] = 0;
   out_4179384413128597160[19] = 0;
   out_4179384413128597160[20] = 0;
   out_4179384413128597160[21] = 0;
   out_4179384413128597160[22] = 0;
   out_4179384413128597160[23] = 0;
   out_4179384413128597160[24] = 0;
   out_4179384413128597160[25] = 1;
   out_4179384413128597160[26] = 0;
   out_4179384413128597160[27] = 0;
   out_4179384413128597160[28] = 1;
   out_4179384413128597160[29] = 0;
   out_4179384413128597160[30] = 0;
   out_4179384413128597160[31] = 0;
   out_4179384413128597160[32] = 0;
   out_4179384413128597160[33] = 0;
   out_4179384413128597160[34] = 0;
   out_4179384413128597160[35] = 0;
   out_4179384413128597160[36] = 0;
   out_4179384413128597160[37] = 0;
   out_4179384413128597160[38] = 0;
   out_4179384413128597160[39] = 0;
   out_4179384413128597160[40] = 0;
   out_4179384413128597160[41] = 0;
   out_4179384413128597160[42] = 0;
   out_4179384413128597160[43] = 0;
   out_4179384413128597160[44] = 1;
   out_4179384413128597160[45] = 0;
   out_4179384413128597160[46] = 0;
   out_4179384413128597160[47] = 1;
   out_4179384413128597160[48] = 0;
   out_4179384413128597160[49] = 0;
   out_4179384413128597160[50] = 0;
   out_4179384413128597160[51] = 0;
   out_4179384413128597160[52] = 0;
   out_4179384413128597160[53] = 0;
}
void h_10(double *state, double *unused, double *out_2838711724688825559) {
   out_2838711724688825559[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_2838711724688825559[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_2838711724688825559[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_3851400673181539340) {
   out_3851400673181539340[0] = 0;
   out_3851400673181539340[1] = 9.8100000000000005*cos(state[1]);
   out_3851400673181539340[2] = 0;
   out_3851400673181539340[3] = 0;
   out_3851400673181539340[4] = -state[8];
   out_3851400673181539340[5] = state[7];
   out_3851400673181539340[6] = 0;
   out_3851400673181539340[7] = state[5];
   out_3851400673181539340[8] = -state[4];
   out_3851400673181539340[9] = 0;
   out_3851400673181539340[10] = 0;
   out_3851400673181539340[11] = 0;
   out_3851400673181539340[12] = 1;
   out_3851400673181539340[13] = 0;
   out_3851400673181539340[14] = 0;
   out_3851400673181539340[15] = 1;
   out_3851400673181539340[16] = 0;
   out_3851400673181539340[17] = 0;
   out_3851400673181539340[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_3851400673181539340[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_3851400673181539340[20] = 0;
   out_3851400673181539340[21] = state[8];
   out_3851400673181539340[22] = 0;
   out_3851400673181539340[23] = -state[6];
   out_3851400673181539340[24] = -state[5];
   out_3851400673181539340[25] = 0;
   out_3851400673181539340[26] = state[3];
   out_3851400673181539340[27] = 0;
   out_3851400673181539340[28] = 0;
   out_3851400673181539340[29] = 0;
   out_3851400673181539340[30] = 0;
   out_3851400673181539340[31] = 1;
   out_3851400673181539340[32] = 0;
   out_3851400673181539340[33] = 0;
   out_3851400673181539340[34] = 1;
   out_3851400673181539340[35] = 0;
   out_3851400673181539340[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_3851400673181539340[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_3851400673181539340[38] = 0;
   out_3851400673181539340[39] = -state[7];
   out_3851400673181539340[40] = state[6];
   out_3851400673181539340[41] = 0;
   out_3851400673181539340[42] = state[4];
   out_3851400673181539340[43] = -state[3];
   out_3851400673181539340[44] = 0;
   out_3851400673181539340[45] = 0;
   out_3851400673181539340[46] = 0;
   out_3851400673181539340[47] = 0;
   out_3851400673181539340[48] = 0;
   out_3851400673181539340[49] = 0;
   out_3851400673181539340[50] = 1;
   out_3851400673181539340[51] = 0;
   out_3851400673181539340[52] = 0;
   out_3851400673181539340[53] = 1;
}
void h_13(double *state, double *unused, double *out_3605811707127408484) {
   out_3605811707127408484[0] = state[3];
   out_3605811707127408484[1] = state[4];
   out_3605811707127408484[2] = state[5];
}
void H_13(double *state, double *unused, double *out_967110587796264359) {
   out_967110587796264359[0] = 0;
   out_967110587796264359[1] = 0;
   out_967110587796264359[2] = 0;
   out_967110587796264359[3] = 1;
   out_967110587796264359[4] = 0;
   out_967110587796264359[5] = 0;
   out_967110587796264359[6] = 0;
   out_967110587796264359[7] = 0;
   out_967110587796264359[8] = 0;
   out_967110587796264359[9] = 0;
   out_967110587796264359[10] = 0;
   out_967110587796264359[11] = 0;
   out_967110587796264359[12] = 0;
   out_967110587796264359[13] = 0;
   out_967110587796264359[14] = 0;
   out_967110587796264359[15] = 0;
   out_967110587796264359[16] = 0;
   out_967110587796264359[17] = 0;
   out_967110587796264359[18] = 0;
   out_967110587796264359[19] = 0;
   out_967110587796264359[20] = 0;
   out_967110587796264359[21] = 0;
   out_967110587796264359[22] = 1;
   out_967110587796264359[23] = 0;
   out_967110587796264359[24] = 0;
   out_967110587796264359[25] = 0;
   out_967110587796264359[26] = 0;
   out_967110587796264359[27] = 0;
   out_967110587796264359[28] = 0;
   out_967110587796264359[29] = 0;
   out_967110587796264359[30] = 0;
   out_967110587796264359[31] = 0;
   out_967110587796264359[32] = 0;
   out_967110587796264359[33] = 0;
   out_967110587796264359[34] = 0;
   out_967110587796264359[35] = 0;
   out_967110587796264359[36] = 0;
   out_967110587796264359[37] = 0;
   out_967110587796264359[38] = 0;
   out_967110587796264359[39] = 0;
   out_967110587796264359[40] = 0;
   out_967110587796264359[41] = 1;
   out_967110587796264359[42] = 0;
   out_967110587796264359[43] = 0;
   out_967110587796264359[44] = 0;
   out_967110587796264359[45] = 0;
   out_967110587796264359[46] = 0;
   out_967110587796264359[47] = 0;
   out_967110587796264359[48] = 0;
   out_967110587796264359[49] = 0;
   out_967110587796264359[50] = 0;
   out_967110587796264359[51] = 0;
   out_967110587796264359[52] = 0;
   out_967110587796264359[53] = 0;
}
void h_14(double *state, double *unused, double *out_2818603409717167197) {
   out_2818603409717167197[0] = state[6];
   out_2818603409717167197[1] = state[7];
   out_2818603409717167197[2] = state[8];
}
void H_14(double *state, double *unused, double *out_216143556789112631) {
   out_216143556789112631[0] = 0;
   out_216143556789112631[1] = 0;
   out_216143556789112631[2] = 0;
   out_216143556789112631[3] = 0;
   out_216143556789112631[4] = 0;
   out_216143556789112631[5] = 0;
   out_216143556789112631[6] = 1;
   out_216143556789112631[7] = 0;
   out_216143556789112631[8] = 0;
   out_216143556789112631[9] = 0;
   out_216143556789112631[10] = 0;
   out_216143556789112631[11] = 0;
   out_216143556789112631[12] = 0;
   out_216143556789112631[13] = 0;
   out_216143556789112631[14] = 0;
   out_216143556789112631[15] = 0;
   out_216143556789112631[16] = 0;
   out_216143556789112631[17] = 0;
   out_216143556789112631[18] = 0;
   out_216143556789112631[19] = 0;
   out_216143556789112631[20] = 0;
   out_216143556789112631[21] = 0;
   out_216143556789112631[22] = 0;
   out_216143556789112631[23] = 0;
   out_216143556789112631[24] = 0;
   out_216143556789112631[25] = 1;
   out_216143556789112631[26] = 0;
   out_216143556789112631[27] = 0;
   out_216143556789112631[28] = 0;
   out_216143556789112631[29] = 0;
   out_216143556789112631[30] = 0;
   out_216143556789112631[31] = 0;
   out_216143556789112631[32] = 0;
   out_216143556789112631[33] = 0;
   out_216143556789112631[34] = 0;
   out_216143556789112631[35] = 0;
   out_216143556789112631[36] = 0;
   out_216143556789112631[37] = 0;
   out_216143556789112631[38] = 0;
   out_216143556789112631[39] = 0;
   out_216143556789112631[40] = 0;
   out_216143556789112631[41] = 0;
   out_216143556789112631[42] = 0;
   out_216143556789112631[43] = 0;
   out_216143556789112631[44] = 1;
   out_216143556789112631[45] = 0;
   out_216143556789112631[46] = 0;
   out_216143556789112631[47] = 0;
   out_216143556789112631[48] = 0;
   out_216143556789112631[49] = 0;
   out_216143556789112631[50] = 0;
   out_216143556789112631[51] = 0;
   out_216143556789112631[52] = 0;
   out_216143556789112631[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_3102594283202967119) {
  err_fun(nom_x, delta_x, out_3102594283202967119);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_9134747426446697539) {
  inv_err_fun(nom_x, true_x, out_9134747426446697539);
}
void pose_H_mod_fun(double *state, double *out_905162334337647907) {
  H_mod_fun(state, out_905162334337647907);
}
void pose_f_fun(double *state, double dt, double *out_3882643567008549189) {
  f_fun(state,  dt, out_3882643567008549189);
}
void pose_F_fun(double *state, double dt, double *out_3951232576626748020) {
  F_fun(state,  dt, out_3951232576626748020);
}
void pose_h_4(double *state, double *unused, double *out_466308818665099333) {
  h_4(state, unused, out_466308818665099333);
}
void pose_H_4(double *state, double *unused, double *out_4179384413128597160) {
  H_4(state, unused, out_4179384413128597160);
}
void pose_h_10(double *state, double *unused, double *out_2838711724688825559) {
  h_10(state, unused, out_2838711724688825559);
}
void pose_H_10(double *state, double *unused, double *out_3851400673181539340) {
  H_10(state, unused, out_3851400673181539340);
}
void pose_h_13(double *state, double *unused, double *out_3605811707127408484) {
  h_13(state, unused, out_3605811707127408484);
}
void pose_H_13(double *state, double *unused, double *out_967110587796264359) {
  H_13(state, unused, out_967110587796264359);
}
void pose_h_14(double *state, double *unused, double *out_2818603409717167197) {
  h_14(state, unused, out_2818603409717167197);
}
void pose_H_14(double *state, double *unused, double *out_216143556789112631) {
  H_14(state, unused, out_216143556789112631);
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
