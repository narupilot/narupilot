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
void err_fun(double *nom_x, double *delta_x, double *out_2692441494163980892) {
   out_2692441494163980892[0] = delta_x[0] + nom_x[0];
   out_2692441494163980892[1] = delta_x[1] + nom_x[1];
   out_2692441494163980892[2] = delta_x[2] + nom_x[2];
   out_2692441494163980892[3] = delta_x[3] + nom_x[3];
   out_2692441494163980892[4] = delta_x[4] + nom_x[4];
   out_2692441494163980892[5] = delta_x[5] + nom_x[5];
   out_2692441494163980892[6] = delta_x[6] + nom_x[6];
   out_2692441494163980892[7] = delta_x[7] + nom_x[7];
   out_2692441494163980892[8] = delta_x[8] + nom_x[8];
   out_2692441494163980892[9] = delta_x[9] + nom_x[9];
   out_2692441494163980892[10] = delta_x[10] + nom_x[10];
   out_2692441494163980892[11] = delta_x[11] + nom_x[11];
   out_2692441494163980892[12] = delta_x[12] + nom_x[12];
   out_2692441494163980892[13] = delta_x[13] + nom_x[13];
   out_2692441494163980892[14] = delta_x[14] + nom_x[14];
   out_2692441494163980892[15] = delta_x[15] + nom_x[15];
   out_2692441494163980892[16] = delta_x[16] + nom_x[16];
   out_2692441494163980892[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_7287541536946416109) {
   out_7287541536946416109[0] = -nom_x[0] + true_x[0];
   out_7287541536946416109[1] = -nom_x[1] + true_x[1];
   out_7287541536946416109[2] = -nom_x[2] + true_x[2];
   out_7287541536946416109[3] = -nom_x[3] + true_x[3];
   out_7287541536946416109[4] = -nom_x[4] + true_x[4];
   out_7287541536946416109[5] = -nom_x[5] + true_x[5];
   out_7287541536946416109[6] = -nom_x[6] + true_x[6];
   out_7287541536946416109[7] = -nom_x[7] + true_x[7];
   out_7287541536946416109[8] = -nom_x[8] + true_x[8];
   out_7287541536946416109[9] = -nom_x[9] + true_x[9];
   out_7287541536946416109[10] = -nom_x[10] + true_x[10];
   out_7287541536946416109[11] = -nom_x[11] + true_x[11];
   out_7287541536946416109[12] = -nom_x[12] + true_x[12];
   out_7287541536946416109[13] = -nom_x[13] + true_x[13];
   out_7287541536946416109[14] = -nom_x[14] + true_x[14];
   out_7287541536946416109[15] = -nom_x[15] + true_x[15];
   out_7287541536946416109[16] = -nom_x[16] + true_x[16];
   out_7287541536946416109[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_6815634595070329850) {
   out_6815634595070329850[0] = 1.0;
   out_6815634595070329850[1] = 0.0;
   out_6815634595070329850[2] = 0.0;
   out_6815634595070329850[3] = 0.0;
   out_6815634595070329850[4] = 0.0;
   out_6815634595070329850[5] = 0.0;
   out_6815634595070329850[6] = 0.0;
   out_6815634595070329850[7] = 0.0;
   out_6815634595070329850[8] = 0.0;
   out_6815634595070329850[9] = 0.0;
   out_6815634595070329850[10] = 0.0;
   out_6815634595070329850[11] = 0.0;
   out_6815634595070329850[12] = 0.0;
   out_6815634595070329850[13] = 0.0;
   out_6815634595070329850[14] = 0.0;
   out_6815634595070329850[15] = 0.0;
   out_6815634595070329850[16] = 0.0;
   out_6815634595070329850[17] = 0.0;
   out_6815634595070329850[18] = 0.0;
   out_6815634595070329850[19] = 1.0;
   out_6815634595070329850[20] = 0.0;
   out_6815634595070329850[21] = 0.0;
   out_6815634595070329850[22] = 0.0;
   out_6815634595070329850[23] = 0.0;
   out_6815634595070329850[24] = 0.0;
   out_6815634595070329850[25] = 0.0;
   out_6815634595070329850[26] = 0.0;
   out_6815634595070329850[27] = 0.0;
   out_6815634595070329850[28] = 0.0;
   out_6815634595070329850[29] = 0.0;
   out_6815634595070329850[30] = 0.0;
   out_6815634595070329850[31] = 0.0;
   out_6815634595070329850[32] = 0.0;
   out_6815634595070329850[33] = 0.0;
   out_6815634595070329850[34] = 0.0;
   out_6815634595070329850[35] = 0.0;
   out_6815634595070329850[36] = 0.0;
   out_6815634595070329850[37] = 0.0;
   out_6815634595070329850[38] = 1.0;
   out_6815634595070329850[39] = 0.0;
   out_6815634595070329850[40] = 0.0;
   out_6815634595070329850[41] = 0.0;
   out_6815634595070329850[42] = 0.0;
   out_6815634595070329850[43] = 0.0;
   out_6815634595070329850[44] = 0.0;
   out_6815634595070329850[45] = 0.0;
   out_6815634595070329850[46] = 0.0;
   out_6815634595070329850[47] = 0.0;
   out_6815634595070329850[48] = 0.0;
   out_6815634595070329850[49] = 0.0;
   out_6815634595070329850[50] = 0.0;
   out_6815634595070329850[51] = 0.0;
   out_6815634595070329850[52] = 0.0;
   out_6815634595070329850[53] = 0.0;
   out_6815634595070329850[54] = 0.0;
   out_6815634595070329850[55] = 0.0;
   out_6815634595070329850[56] = 0.0;
   out_6815634595070329850[57] = 1.0;
   out_6815634595070329850[58] = 0.0;
   out_6815634595070329850[59] = 0.0;
   out_6815634595070329850[60] = 0.0;
   out_6815634595070329850[61] = 0.0;
   out_6815634595070329850[62] = 0.0;
   out_6815634595070329850[63] = 0.0;
   out_6815634595070329850[64] = 0.0;
   out_6815634595070329850[65] = 0.0;
   out_6815634595070329850[66] = 0.0;
   out_6815634595070329850[67] = 0.0;
   out_6815634595070329850[68] = 0.0;
   out_6815634595070329850[69] = 0.0;
   out_6815634595070329850[70] = 0.0;
   out_6815634595070329850[71] = 0.0;
   out_6815634595070329850[72] = 0.0;
   out_6815634595070329850[73] = 0.0;
   out_6815634595070329850[74] = 0.0;
   out_6815634595070329850[75] = 0.0;
   out_6815634595070329850[76] = 1.0;
   out_6815634595070329850[77] = 0.0;
   out_6815634595070329850[78] = 0.0;
   out_6815634595070329850[79] = 0.0;
   out_6815634595070329850[80] = 0.0;
   out_6815634595070329850[81] = 0.0;
   out_6815634595070329850[82] = 0.0;
   out_6815634595070329850[83] = 0.0;
   out_6815634595070329850[84] = 0.0;
   out_6815634595070329850[85] = 0.0;
   out_6815634595070329850[86] = 0.0;
   out_6815634595070329850[87] = 0.0;
   out_6815634595070329850[88] = 0.0;
   out_6815634595070329850[89] = 0.0;
   out_6815634595070329850[90] = 0.0;
   out_6815634595070329850[91] = 0.0;
   out_6815634595070329850[92] = 0.0;
   out_6815634595070329850[93] = 0.0;
   out_6815634595070329850[94] = 0.0;
   out_6815634595070329850[95] = 1.0;
   out_6815634595070329850[96] = 0.0;
   out_6815634595070329850[97] = 0.0;
   out_6815634595070329850[98] = 0.0;
   out_6815634595070329850[99] = 0.0;
   out_6815634595070329850[100] = 0.0;
   out_6815634595070329850[101] = 0.0;
   out_6815634595070329850[102] = 0.0;
   out_6815634595070329850[103] = 0.0;
   out_6815634595070329850[104] = 0.0;
   out_6815634595070329850[105] = 0.0;
   out_6815634595070329850[106] = 0.0;
   out_6815634595070329850[107] = 0.0;
   out_6815634595070329850[108] = 0.0;
   out_6815634595070329850[109] = 0.0;
   out_6815634595070329850[110] = 0.0;
   out_6815634595070329850[111] = 0.0;
   out_6815634595070329850[112] = 0.0;
   out_6815634595070329850[113] = 0.0;
   out_6815634595070329850[114] = 1.0;
   out_6815634595070329850[115] = 0.0;
   out_6815634595070329850[116] = 0.0;
   out_6815634595070329850[117] = 0.0;
   out_6815634595070329850[118] = 0.0;
   out_6815634595070329850[119] = 0.0;
   out_6815634595070329850[120] = 0.0;
   out_6815634595070329850[121] = 0.0;
   out_6815634595070329850[122] = 0.0;
   out_6815634595070329850[123] = 0.0;
   out_6815634595070329850[124] = 0.0;
   out_6815634595070329850[125] = 0.0;
   out_6815634595070329850[126] = 0.0;
   out_6815634595070329850[127] = 0.0;
   out_6815634595070329850[128] = 0.0;
   out_6815634595070329850[129] = 0.0;
   out_6815634595070329850[130] = 0.0;
   out_6815634595070329850[131] = 0.0;
   out_6815634595070329850[132] = 0.0;
   out_6815634595070329850[133] = 1.0;
   out_6815634595070329850[134] = 0.0;
   out_6815634595070329850[135] = 0.0;
   out_6815634595070329850[136] = 0.0;
   out_6815634595070329850[137] = 0.0;
   out_6815634595070329850[138] = 0.0;
   out_6815634595070329850[139] = 0.0;
   out_6815634595070329850[140] = 0.0;
   out_6815634595070329850[141] = 0.0;
   out_6815634595070329850[142] = 0.0;
   out_6815634595070329850[143] = 0.0;
   out_6815634595070329850[144] = 0.0;
   out_6815634595070329850[145] = 0.0;
   out_6815634595070329850[146] = 0.0;
   out_6815634595070329850[147] = 0.0;
   out_6815634595070329850[148] = 0.0;
   out_6815634595070329850[149] = 0.0;
   out_6815634595070329850[150] = 0.0;
   out_6815634595070329850[151] = 0.0;
   out_6815634595070329850[152] = 1.0;
   out_6815634595070329850[153] = 0.0;
   out_6815634595070329850[154] = 0.0;
   out_6815634595070329850[155] = 0.0;
   out_6815634595070329850[156] = 0.0;
   out_6815634595070329850[157] = 0.0;
   out_6815634595070329850[158] = 0.0;
   out_6815634595070329850[159] = 0.0;
   out_6815634595070329850[160] = 0.0;
   out_6815634595070329850[161] = 0.0;
   out_6815634595070329850[162] = 0.0;
   out_6815634595070329850[163] = 0.0;
   out_6815634595070329850[164] = 0.0;
   out_6815634595070329850[165] = 0.0;
   out_6815634595070329850[166] = 0.0;
   out_6815634595070329850[167] = 0.0;
   out_6815634595070329850[168] = 0.0;
   out_6815634595070329850[169] = 0.0;
   out_6815634595070329850[170] = 0.0;
   out_6815634595070329850[171] = 1.0;
   out_6815634595070329850[172] = 0.0;
   out_6815634595070329850[173] = 0.0;
   out_6815634595070329850[174] = 0.0;
   out_6815634595070329850[175] = 0.0;
   out_6815634595070329850[176] = 0.0;
   out_6815634595070329850[177] = 0.0;
   out_6815634595070329850[178] = 0.0;
   out_6815634595070329850[179] = 0.0;
   out_6815634595070329850[180] = 0.0;
   out_6815634595070329850[181] = 0.0;
   out_6815634595070329850[182] = 0.0;
   out_6815634595070329850[183] = 0.0;
   out_6815634595070329850[184] = 0.0;
   out_6815634595070329850[185] = 0.0;
   out_6815634595070329850[186] = 0.0;
   out_6815634595070329850[187] = 0.0;
   out_6815634595070329850[188] = 0.0;
   out_6815634595070329850[189] = 0.0;
   out_6815634595070329850[190] = 1.0;
   out_6815634595070329850[191] = 0.0;
   out_6815634595070329850[192] = 0.0;
   out_6815634595070329850[193] = 0.0;
   out_6815634595070329850[194] = 0.0;
   out_6815634595070329850[195] = 0.0;
   out_6815634595070329850[196] = 0.0;
   out_6815634595070329850[197] = 0.0;
   out_6815634595070329850[198] = 0.0;
   out_6815634595070329850[199] = 0.0;
   out_6815634595070329850[200] = 0.0;
   out_6815634595070329850[201] = 0.0;
   out_6815634595070329850[202] = 0.0;
   out_6815634595070329850[203] = 0.0;
   out_6815634595070329850[204] = 0.0;
   out_6815634595070329850[205] = 0.0;
   out_6815634595070329850[206] = 0.0;
   out_6815634595070329850[207] = 0.0;
   out_6815634595070329850[208] = 0.0;
   out_6815634595070329850[209] = 1.0;
   out_6815634595070329850[210] = 0.0;
   out_6815634595070329850[211] = 0.0;
   out_6815634595070329850[212] = 0.0;
   out_6815634595070329850[213] = 0.0;
   out_6815634595070329850[214] = 0.0;
   out_6815634595070329850[215] = 0.0;
   out_6815634595070329850[216] = 0.0;
   out_6815634595070329850[217] = 0.0;
   out_6815634595070329850[218] = 0.0;
   out_6815634595070329850[219] = 0.0;
   out_6815634595070329850[220] = 0.0;
   out_6815634595070329850[221] = 0.0;
   out_6815634595070329850[222] = 0.0;
   out_6815634595070329850[223] = 0.0;
   out_6815634595070329850[224] = 0.0;
   out_6815634595070329850[225] = 0.0;
   out_6815634595070329850[226] = 0.0;
   out_6815634595070329850[227] = 0.0;
   out_6815634595070329850[228] = 1.0;
   out_6815634595070329850[229] = 0.0;
   out_6815634595070329850[230] = 0.0;
   out_6815634595070329850[231] = 0.0;
   out_6815634595070329850[232] = 0.0;
   out_6815634595070329850[233] = 0.0;
   out_6815634595070329850[234] = 0.0;
   out_6815634595070329850[235] = 0.0;
   out_6815634595070329850[236] = 0.0;
   out_6815634595070329850[237] = 0.0;
   out_6815634595070329850[238] = 0.0;
   out_6815634595070329850[239] = 0.0;
   out_6815634595070329850[240] = 0.0;
   out_6815634595070329850[241] = 0.0;
   out_6815634595070329850[242] = 0.0;
   out_6815634595070329850[243] = 0.0;
   out_6815634595070329850[244] = 0.0;
   out_6815634595070329850[245] = 0.0;
   out_6815634595070329850[246] = 0.0;
   out_6815634595070329850[247] = 1.0;
   out_6815634595070329850[248] = 0.0;
   out_6815634595070329850[249] = 0.0;
   out_6815634595070329850[250] = 0.0;
   out_6815634595070329850[251] = 0.0;
   out_6815634595070329850[252] = 0.0;
   out_6815634595070329850[253] = 0.0;
   out_6815634595070329850[254] = 0.0;
   out_6815634595070329850[255] = 0.0;
   out_6815634595070329850[256] = 0.0;
   out_6815634595070329850[257] = 0.0;
   out_6815634595070329850[258] = 0.0;
   out_6815634595070329850[259] = 0.0;
   out_6815634595070329850[260] = 0.0;
   out_6815634595070329850[261] = 0.0;
   out_6815634595070329850[262] = 0.0;
   out_6815634595070329850[263] = 0.0;
   out_6815634595070329850[264] = 0.0;
   out_6815634595070329850[265] = 0.0;
   out_6815634595070329850[266] = 1.0;
   out_6815634595070329850[267] = 0.0;
   out_6815634595070329850[268] = 0.0;
   out_6815634595070329850[269] = 0.0;
   out_6815634595070329850[270] = 0.0;
   out_6815634595070329850[271] = 0.0;
   out_6815634595070329850[272] = 0.0;
   out_6815634595070329850[273] = 0.0;
   out_6815634595070329850[274] = 0.0;
   out_6815634595070329850[275] = 0.0;
   out_6815634595070329850[276] = 0.0;
   out_6815634595070329850[277] = 0.0;
   out_6815634595070329850[278] = 0.0;
   out_6815634595070329850[279] = 0.0;
   out_6815634595070329850[280] = 0.0;
   out_6815634595070329850[281] = 0.0;
   out_6815634595070329850[282] = 0.0;
   out_6815634595070329850[283] = 0.0;
   out_6815634595070329850[284] = 0.0;
   out_6815634595070329850[285] = 1.0;
   out_6815634595070329850[286] = 0.0;
   out_6815634595070329850[287] = 0.0;
   out_6815634595070329850[288] = 0.0;
   out_6815634595070329850[289] = 0.0;
   out_6815634595070329850[290] = 0.0;
   out_6815634595070329850[291] = 0.0;
   out_6815634595070329850[292] = 0.0;
   out_6815634595070329850[293] = 0.0;
   out_6815634595070329850[294] = 0.0;
   out_6815634595070329850[295] = 0.0;
   out_6815634595070329850[296] = 0.0;
   out_6815634595070329850[297] = 0.0;
   out_6815634595070329850[298] = 0.0;
   out_6815634595070329850[299] = 0.0;
   out_6815634595070329850[300] = 0.0;
   out_6815634595070329850[301] = 0.0;
   out_6815634595070329850[302] = 0.0;
   out_6815634595070329850[303] = 0.0;
   out_6815634595070329850[304] = 1.0;
   out_6815634595070329850[305] = 0.0;
   out_6815634595070329850[306] = 0.0;
   out_6815634595070329850[307] = 0.0;
   out_6815634595070329850[308] = 0.0;
   out_6815634595070329850[309] = 0.0;
   out_6815634595070329850[310] = 0.0;
   out_6815634595070329850[311] = 0.0;
   out_6815634595070329850[312] = 0.0;
   out_6815634595070329850[313] = 0.0;
   out_6815634595070329850[314] = 0.0;
   out_6815634595070329850[315] = 0.0;
   out_6815634595070329850[316] = 0.0;
   out_6815634595070329850[317] = 0.0;
   out_6815634595070329850[318] = 0.0;
   out_6815634595070329850[319] = 0.0;
   out_6815634595070329850[320] = 0.0;
   out_6815634595070329850[321] = 0.0;
   out_6815634595070329850[322] = 0.0;
   out_6815634595070329850[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_8747140964592593259) {
   out_8747140964592593259[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_8747140964592593259[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_8747140964592593259[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_8747140964592593259[3] = dt*state[12] + state[3];
   out_8747140964592593259[4] = dt*state[13] + state[4];
   out_8747140964592593259[5] = dt*state[14] + state[5];
   out_8747140964592593259[6] = state[6];
   out_8747140964592593259[7] = state[7];
   out_8747140964592593259[8] = state[8];
   out_8747140964592593259[9] = state[9];
   out_8747140964592593259[10] = state[10];
   out_8747140964592593259[11] = state[11];
   out_8747140964592593259[12] = state[12];
   out_8747140964592593259[13] = state[13];
   out_8747140964592593259[14] = state[14];
   out_8747140964592593259[15] = state[15];
   out_8747140964592593259[16] = state[16];
   out_8747140964592593259[17] = state[17];
}
void F_fun(double *state, double dt, double *out_405932609408357986) {
   out_405932609408357986[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_405932609408357986[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_405932609408357986[2] = 0;
   out_405932609408357986[3] = 0;
   out_405932609408357986[4] = 0;
   out_405932609408357986[5] = 0;
   out_405932609408357986[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_405932609408357986[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_405932609408357986[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_405932609408357986[9] = 0;
   out_405932609408357986[10] = 0;
   out_405932609408357986[11] = 0;
   out_405932609408357986[12] = 0;
   out_405932609408357986[13] = 0;
   out_405932609408357986[14] = 0;
   out_405932609408357986[15] = 0;
   out_405932609408357986[16] = 0;
   out_405932609408357986[17] = 0;
   out_405932609408357986[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_405932609408357986[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_405932609408357986[20] = 0;
   out_405932609408357986[21] = 0;
   out_405932609408357986[22] = 0;
   out_405932609408357986[23] = 0;
   out_405932609408357986[24] = 0;
   out_405932609408357986[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_405932609408357986[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_405932609408357986[27] = 0;
   out_405932609408357986[28] = 0;
   out_405932609408357986[29] = 0;
   out_405932609408357986[30] = 0;
   out_405932609408357986[31] = 0;
   out_405932609408357986[32] = 0;
   out_405932609408357986[33] = 0;
   out_405932609408357986[34] = 0;
   out_405932609408357986[35] = 0;
   out_405932609408357986[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_405932609408357986[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_405932609408357986[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_405932609408357986[39] = 0;
   out_405932609408357986[40] = 0;
   out_405932609408357986[41] = 0;
   out_405932609408357986[42] = 0;
   out_405932609408357986[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_405932609408357986[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_405932609408357986[45] = 0;
   out_405932609408357986[46] = 0;
   out_405932609408357986[47] = 0;
   out_405932609408357986[48] = 0;
   out_405932609408357986[49] = 0;
   out_405932609408357986[50] = 0;
   out_405932609408357986[51] = 0;
   out_405932609408357986[52] = 0;
   out_405932609408357986[53] = 0;
   out_405932609408357986[54] = 0;
   out_405932609408357986[55] = 0;
   out_405932609408357986[56] = 0;
   out_405932609408357986[57] = 1;
   out_405932609408357986[58] = 0;
   out_405932609408357986[59] = 0;
   out_405932609408357986[60] = 0;
   out_405932609408357986[61] = 0;
   out_405932609408357986[62] = 0;
   out_405932609408357986[63] = 0;
   out_405932609408357986[64] = 0;
   out_405932609408357986[65] = 0;
   out_405932609408357986[66] = dt;
   out_405932609408357986[67] = 0;
   out_405932609408357986[68] = 0;
   out_405932609408357986[69] = 0;
   out_405932609408357986[70] = 0;
   out_405932609408357986[71] = 0;
   out_405932609408357986[72] = 0;
   out_405932609408357986[73] = 0;
   out_405932609408357986[74] = 0;
   out_405932609408357986[75] = 0;
   out_405932609408357986[76] = 1;
   out_405932609408357986[77] = 0;
   out_405932609408357986[78] = 0;
   out_405932609408357986[79] = 0;
   out_405932609408357986[80] = 0;
   out_405932609408357986[81] = 0;
   out_405932609408357986[82] = 0;
   out_405932609408357986[83] = 0;
   out_405932609408357986[84] = 0;
   out_405932609408357986[85] = dt;
   out_405932609408357986[86] = 0;
   out_405932609408357986[87] = 0;
   out_405932609408357986[88] = 0;
   out_405932609408357986[89] = 0;
   out_405932609408357986[90] = 0;
   out_405932609408357986[91] = 0;
   out_405932609408357986[92] = 0;
   out_405932609408357986[93] = 0;
   out_405932609408357986[94] = 0;
   out_405932609408357986[95] = 1;
   out_405932609408357986[96] = 0;
   out_405932609408357986[97] = 0;
   out_405932609408357986[98] = 0;
   out_405932609408357986[99] = 0;
   out_405932609408357986[100] = 0;
   out_405932609408357986[101] = 0;
   out_405932609408357986[102] = 0;
   out_405932609408357986[103] = 0;
   out_405932609408357986[104] = dt;
   out_405932609408357986[105] = 0;
   out_405932609408357986[106] = 0;
   out_405932609408357986[107] = 0;
   out_405932609408357986[108] = 0;
   out_405932609408357986[109] = 0;
   out_405932609408357986[110] = 0;
   out_405932609408357986[111] = 0;
   out_405932609408357986[112] = 0;
   out_405932609408357986[113] = 0;
   out_405932609408357986[114] = 1;
   out_405932609408357986[115] = 0;
   out_405932609408357986[116] = 0;
   out_405932609408357986[117] = 0;
   out_405932609408357986[118] = 0;
   out_405932609408357986[119] = 0;
   out_405932609408357986[120] = 0;
   out_405932609408357986[121] = 0;
   out_405932609408357986[122] = 0;
   out_405932609408357986[123] = 0;
   out_405932609408357986[124] = 0;
   out_405932609408357986[125] = 0;
   out_405932609408357986[126] = 0;
   out_405932609408357986[127] = 0;
   out_405932609408357986[128] = 0;
   out_405932609408357986[129] = 0;
   out_405932609408357986[130] = 0;
   out_405932609408357986[131] = 0;
   out_405932609408357986[132] = 0;
   out_405932609408357986[133] = 1;
   out_405932609408357986[134] = 0;
   out_405932609408357986[135] = 0;
   out_405932609408357986[136] = 0;
   out_405932609408357986[137] = 0;
   out_405932609408357986[138] = 0;
   out_405932609408357986[139] = 0;
   out_405932609408357986[140] = 0;
   out_405932609408357986[141] = 0;
   out_405932609408357986[142] = 0;
   out_405932609408357986[143] = 0;
   out_405932609408357986[144] = 0;
   out_405932609408357986[145] = 0;
   out_405932609408357986[146] = 0;
   out_405932609408357986[147] = 0;
   out_405932609408357986[148] = 0;
   out_405932609408357986[149] = 0;
   out_405932609408357986[150] = 0;
   out_405932609408357986[151] = 0;
   out_405932609408357986[152] = 1;
   out_405932609408357986[153] = 0;
   out_405932609408357986[154] = 0;
   out_405932609408357986[155] = 0;
   out_405932609408357986[156] = 0;
   out_405932609408357986[157] = 0;
   out_405932609408357986[158] = 0;
   out_405932609408357986[159] = 0;
   out_405932609408357986[160] = 0;
   out_405932609408357986[161] = 0;
   out_405932609408357986[162] = 0;
   out_405932609408357986[163] = 0;
   out_405932609408357986[164] = 0;
   out_405932609408357986[165] = 0;
   out_405932609408357986[166] = 0;
   out_405932609408357986[167] = 0;
   out_405932609408357986[168] = 0;
   out_405932609408357986[169] = 0;
   out_405932609408357986[170] = 0;
   out_405932609408357986[171] = 1;
   out_405932609408357986[172] = 0;
   out_405932609408357986[173] = 0;
   out_405932609408357986[174] = 0;
   out_405932609408357986[175] = 0;
   out_405932609408357986[176] = 0;
   out_405932609408357986[177] = 0;
   out_405932609408357986[178] = 0;
   out_405932609408357986[179] = 0;
   out_405932609408357986[180] = 0;
   out_405932609408357986[181] = 0;
   out_405932609408357986[182] = 0;
   out_405932609408357986[183] = 0;
   out_405932609408357986[184] = 0;
   out_405932609408357986[185] = 0;
   out_405932609408357986[186] = 0;
   out_405932609408357986[187] = 0;
   out_405932609408357986[188] = 0;
   out_405932609408357986[189] = 0;
   out_405932609408357986[190] = 1;
   out_405932609408357986[191] = 0;
   out_405932609408357986[192] = 0;
   out_405932609408357986[193] = 0;
   out_405932609408357986[194] = 0;
   out_405932609408357986[195] = 0;
   out_405932609408357986[196] = 0;
   out_405932609408357986[197] = 0;
   out_405932609408357986[198] = 0;
   out_405932609408357986[199] = 0;
   out_405932609408357986[200] = 0;
   out_405932609408357986[201] = 0;
   out_405932609408357986[202] = 0;
   out_405932609408357986[203] = 0;
   out_405932609408357986[204] = 0;
   out_405932609408357986[205] = 0;
   out_405932609408357986[206] = 0;
   out_405932609408357986[207] = 0;
   out_405932609408357986[208] = 0;
   out_405932609408357986[209] = 1;
   out_405932609408357986[210] = 0;
   out_405932609408357986[211] = 0;
   out_405932609408357986[212] = 0;
   out_405932609408357986[213] = 0;
   out_405932609408357986[214] = 0;
   out_405932609408357986[215] = 0;
   out_405932609408357986[216] = 0;
   out_405932609408357986[217] = 0;
   out_405932609408357986[218] = 0;
   out_405932609408357986[219] = 0;
   out_405932609408357986[220] = 0;
   out_405932609408357986[221] = 0;
   out_405932609408357986[222] = 0;
   out_405932609408357986[223] = 0;
   out_405932609408357986[224] = 0;
   out_405932609408357986[225] = 0;
   out_405932609408357986[226] = 0;
   out_405932609408357986[227] = 0;
   out_405932609408357986[228] = 1;
   out_405932609408357986[229] = 0;
   out_405932609408357986[230] = 0;
   out_405932609408357986[231] = 0;
   out_405932609408357986[232] = 0;
   out_405932609408357986[233] = 0;
   out_405932609408357986[234] = 0;
   out_405932609408357986[235] = 0;
   out_405932609408357986[236] = 0;
   out_405932609408357986[237] = 0;
   out_405932609408357986[238] = 0;
   out_405932609408357986[239] = 0;
   out_405932609408357986[240] = 0;
   out_405932609408357986[241] = 0;
   out_405932609408357986[242] = 0;
   out_405932609408357986[243] = 0;
   out_405932609408357986[244] = 0;
   out_405932609408357986[245] = 0;
   out_405932609408357986[246] = 0;
   out_405932609408357986[247] = 1;
   out_405932609408357986[248] = 0;
   out_405932609408357986[249] = 0;
   out_405932609408357986[250] = 0;
   out_405932609408357986[251] = 0;
   out_405932609408357986[252] = 0;
   out_405932609408357986[253] = 0;
   out_405932609408357986[254] = 0;
   out_405932609408357986[255] = 0;
   out_405932609408357986[256] = 0;
   out_405932609408357986[257] = 0;
   out_405932609408357986[258] = 0;
   out_405932609408357986[259] = 0;
   out_405932609408357986[260] = 0;
   out_405932609408357986[261] = 0;
   out_405932609408357986[262] = 0;
   out_405932609408357986[263] = 0;
   out_405932609408357986[264] = 0;
   out_405932609408357986[265] = 0;
   out_405932609408357986[266] = 1;
   out_405932609408357986[267] = 0;
   out_405932609408357986[268] = 0;
   out_405932609408357986[269] = 0;
   out_405932609408357986[270] = 0;
   out_405932609408357986[271] = 0;
   out_405932609408357986[272] = 0;
   out_405932609408357986[273] = 0;
   out_405932609408357986[274] = 0;
   out_405932609408357986[275] = 0;
   out_405932609408357986[276] = 0;
   out_405932609408357986[277] = 0;
   out_405932609408357986[278] = 0;
   out_405932609408357986[279] = 0;
   out_405932609408357986[280] = 0;
   out_405932609408357986[281] = 0;
   out_405932609408357986[282] = 0;
   out_405932609408357986[283] = 0;
   out_405932609408357986[284] = 0;
   out_405932609408357986[285] = 1;
   out_405932609408357986[286] = 0;
   out_405932609408357986[287] = 0;
   out_405932609408357986[288] = 0;
   out_405932609408357986[289] = 0;
   out_405932609408357986[290] = 0;
   out_405932609408357986[291] = 0;
   out_405932609408357986[292] = 0;
   out_405932609408357986[293] = 0;
   out_405932609408357986[294] = 0;
   out_405932609408357986[295] = 0;
   out_405932609408357986[296] = 0;
   out_405932609408357986[297] = 0;
   out_405932609408357986[298] = 0;
   out_405932609408357986[299] = 0;
   out_405932609408357986[300] = 0;
   out_405932609408357986[301] = 0;
   out_405932609408357986[302] = 0;
   out_405932609408357986[303] = 0;
   out_405932609408357986[304] = 1;
   out_405932609408357986[305] = 0;
   out_405932609408357986[306] = 0;
   out_405932609408357986[307] = 0;
   out_405932609408357986[308] = 0;
   out_405932609408357986[309] = 0;
   out_405932609408357986[310] = 0;
   out_405932609408357986[311] = 0;
   out_405932609408357986[312] = 0;
   out_405932609408357986[313] = 0;
   out_405932609408357986[314] = 0;
   out_405932609408357986[315] = 0;
   out_405932609408357986[316] = 0;
   out_405932609408357986[317] = 0;
   out_405932609408357986[318] = 0;
   out_405932609408357986[319] = 0;
   out_405932609408357986[320] = 0;
   out_405932609408357986[321] = 0;
   out_405932609408357986[322] = 0;
   out_405932609408357986[323] = 1;
}
void h_4(double *state, double *unused, double *out_1101654267632295351) {
   out_1101654267632295351[0] = state[6] + state[9];
   out_1101654267632295351[1] = state[7] + state[10];
   out_1101654267632295351[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_6478591093600141031) {
   out_6478591093600141031[0] = 0;
   out_6478591093600141031[1] = 0;
   out_6478591093600141031[2] = 0;
   out_6478591093600141031[3] = 0;
   out_6478591093600141031[4] = 0;
   out_6478591093600141031[5] = 0;
   out_6478591093600141031[6] = 1;
   out_6478591093600141031[7] = 0;
   out_6478591093600141031[8] = 0;
   out_6478591093600141031[9] = 1;
   out_6478591093600141031[10] = 0;
   out_6478591093600141031[11] = 0;
   out_6478591093600141031[12] = 0;
   out_6478591093600141031[13] = 0;
   out_6478591093600141031[14] = 0;
   out_6478591093600141031[15] = 0;
   out_6478591093600141031[16] = 0;
   out_6478591093600141031[17] = 0;
   out_6478591093600141031[18] = 0;
   out_6478591093600141031[19] = 0;
   out_6478591093600141031[20] = 0;
   out_6478591093600141031[21] = 0;
   out_6478591093600141031[22] = 0;
   out_6478591093600141031[23] = 0;
   out_6478591093600141031[24] = 0;
   out_6478591093600141031[25] = 1;
   out_6478591093600141031[26] = 0;
   out_6478591093600141031[27] = 0;
   out_6478591093600141031[28] = 1;
   out_6478591093600141031[29] = 0;
   out_6478591093600141031[30] = 0;
   out_6478591093600141031[31] = 0;
   out_6478591093600141031[32] = 0;
   out_6478591093600141031[33] = 0;
   out_6478591093600141031[34] = 0;
   out_6478591093600141031[35] = 0;
   out_6478591093600141031[36] = 0;
   out_6478591093600141031[37] = 0;
   out_6478591093600141031[38] = 0;
   out_6478591093600141031[39] = 0;
   out_6478591093600141031[40] = 0;
   out_6478591093600141031[41] = 0;
   out_6478591093600141031[42] = 0;
   out_6478591093600141031[43] = 0;
   out_6478591093600141031[44] = 1;
   out_6478591093600141031[45] = 0;
   out_6478591093600141031[46] = 0;
   out_6478591093600141031[47] = 1;
   out_6478591093600141031[48] = 0;
   out_6478591093600141031[49] = 0;
   out_6478591093600141031[50] = 0;
   out_6478591093600141031[51] = 0;
   out_6478591093600141031[52] = 0;
   out_6478591093600141031[53] = 0;
}
void h_10(double *state, double *unused, double *out_6891784684366072894) {
   out_6891784684366072894[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_6891784684366072894[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_6891784684366072894[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_4737891820136727024) {
   out_4737891820136727024[0] = 0;
   out_4737891820136727024[1] = 9.8100000000000005*cos(state[1]);
   out_4737891820136727024[2] = 0;
   out_4737891820136727024[3] = 0;
   out_4737891820136727024[4] = -state[8];
   out_4737891820136727024[5] = state[7];
   out_4737891820136727024[6] = 0;
   out_4737891820136727024[7] = state[5];
   out_4737891820136727024[8] = -state[4];
   out_4737891820136727024[9] = 0;
   out_4737891820136727024[10] = 0;
   out_4737891820136727024[11] = 0;
   out_4737891820136727024[12] = 1;
   out_4737891820136727024[13] = 0;
   out_4737891820136727024[14] = 0;
   out_4737891820136727024[15] = 1;
   out_4737891820136727024[16] = 0;
   out_4737891820136727024[17] = 0;
   out_4737891820136727024[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_4737891820136727024[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_4737891820136727024[20] = 0;
   out_4737891820136727024[21] = state[8];
   out_4737891820136727024[22] = 0;
   out_4737891820136727024[23] = -state[6];
   out_4737891820136727024[24] = -state[5];
   out_4737891820136727024[25] = 0;
   out_4737891820136727024[26] = state[3];
   out_4737891820136727024[27] = 0;
   out_4737891820136727024[28] = 0;
   out_4737891820136727024[29] = 0;
   out_4737891820136727024[30] = 0;
   out_4737891820136727024[31] = 1;
   out_4737891820136727024[32] = 0;
   out_4737891820136727024[33] = 0;
   out_4737891820136727024[34] = 1;
   out_4737891820136727024[35] = 0;
   out_4737891820136727024[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_4737891820136727024[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_4737891820136727024[38] = 0;
   out_4737891820136727024[39] = -state[7];
   out_4737891820136727024[40] = state[6];
   out_4737891820136727024[41] = 0;
   out_4737891820136727024[42] = state[4];
   out_4737891820136727024[43] = -state[3];
   out_4737891820136727024[44] = 0;
   out_4737891820136727024[45] = 0;
   out_4737891820136727024[46] = 0;
   out_4737891820136727024[47] = 0;
   out_4737891820136727024[48] = 0;
   out_4737891820136727024[49] = 0;
   out_4737891820136727024[50] = 1;
   out_4737891820136727024[51] = 0;
   out_4737891820136727024[52] = 0;
   out_4737891820136727024[53] = 1;
}
void h_13(double *state, double *unused, double *out_4887552861545207202) {
   out_4887552861545207202[0] = state[3];
   out_4887552861545207202[1] = state[4];
   out_4887552861545207202[2] = state[5];
}
void H_13(double *state, double *unused, double *out_3266317268267808230) {
   out_3266317268267808230[0] = 0;
   out_3266317268267808230[1] = 0;
   out_3266317268267808230[2] = 0;
   out_3266317268267808230[3] = 1;
   out_3266317268267808230[4] = 0;
   out_3266317268267808230[5] = 0;
   out_3266317268267808230[6] = 0;
   out_3266317268267808230[7] = 0;
   out_3266317268267808230[8] = 0;
   out_3266317268267808230[9] = 0;
   out_3266317268267808230[10] = 0;
   out_3266317268267808230[11] = 0;
   out_3266317268267808230[12] = 0;
   out_3266317268267808230[13] = 0;
   out_3266317268267808230[14] = 0;
   out_3266317268267808230[15] = 0;
   out_3266317268267808230[16] = 0;
   out_3266317268267808230[17] = 0;
   out_3266317268267808230[18] = 0;
   out_3266317268267808230[19] = 0;
   out_3266317268267808230[20] = 0;
   out_3266317268267808230[21] = 0;
   out_3266317268267808230[22] = 1;
   out_3266317268267808230[23] = 0;
   out_3266317268267808230[24] = 0;
   out_3266317268267808230[25] = 0;
   out_3266317268267808230[26] = 0;
   out_3266317268267808230[27] = 0;
   out_3266317268267808230[28] = 0;
   out_3266317268267808230[29] = 0;
   out_3266317268267808230[30] = 0;
   out_3266317268267808230[31] = 0;
   out_3266317268267808230[32] = 0;
   out_3266317268267808230[33] = 0;
   out_3266317268267808230[34] = 0;
   out_3266317268267808230[35] = 0;
   out_3266317268267808230[36] = 0;
   out_3266317268267808230[37] = 0;
   out_3266317268267808230[38] = 0;
   out_3266317268267808230[39] = 0;
   out_3266317268267808230[40] = 0;
   out_3266317268267808230[41] = 1;
   out_3266317268267808230[42] = 0;
   out_3266317268267808230[43] = 0;
   out_3266317268267808230[44] = 0;
   out_3266317268267808230[45] = 0;
   out_3266317268267808230[46] = 0;
   out_3266317268267808230[47] = 0;
   out_3266317268267808230[48] = 0;
   out_3266317268267808230[49] = 0;
   out_3266317268267808230[50] = 0;
   out_3266317268267808230[51] = 0;
   out_3266317268267808230[52] = 0;
   out_3266317268267808230[53] = 0;
}
void h_14(double *state, double *unused, double *out_5670709793951633179) {
   out_5670709793951633179[0] = state[6];
   out_5670709793951633179[1] = state[7];
   out_5670709793951633179[2] = state[8];
}
void H_14(double *state, double *unused, double *out_2515350237260656502) {
   out_2515350237260656502[0] = 0;
   out_2515350237260656502[1] = 0;
   out_2515350237260656502[2] = 0;
   out_2515350237260656502[3] = 0;
   out_2515350237260656502[4] = 0;
   out_2515350237260656502[5] = 0;
   out_2515350237260656502[6] = 1;
   out_2515350237260656502[7] = 0;
   out_2515350237260656502[8] = 0;
   out_2515350237260656502[9] = 0;
   out_2515350237260656502[10] = 0;
   out_2515350237260656502[11] = 0;
   out_2515350237260656502[12] = 0;
   out_2515350237260656502[13] = 0;
   out_2515350237260656502[14] = 0;
   out_2515350237260656502[15] = 0;
   out_2515350237260656502[16] = 0;
   out_2515350237260656502[17] = 0;
   out_2515350237260656502[18] = 0;
   out_2515350237260656502[19] = 0;
   out_2515350237260656502[20] = 0;
   out_2515350237260656502[21] = 0;
   out_2515350237260656502[22] = 0;
   out_2515350237260656502[23] = 0;
   out_2515350237260656502[24] = 0;
   out_2515350237260656502[25] = 1;
   out_2515350237260656502[26] = 0;
   out_2515350237260656502[27] = 0;
   out_2515350237260656502[28] = 0;
   out_2515350237260656502[29] = 0;
   out_2515350237260656502[30] = 0;
   out_2515350237260656502[31] = 0;
   out_2515350237260656502[32] = 0;
   out_2515350237260656502[33] = 0;
   out_2515350237260656502[34] = 0;
   out_2515350237260656502[35] = 0;
   out_2515350237260656502[36] = 0;
   out_2515350237260656502[37] = 0;
   out_2515350237260656502[38] = 0;
   out_2515350237260656502[39] = 0;
   out_2515350237260656502[40] = 0;
   out_2515350237260656502[41] = 0;
   out_2515350237260656502[42] = 0;
   out_2515350237260656502[43] = 0;
   out_2515350237260656502[44] = 1;
   out_2515350237260656502[45] = 0;
   out_2515350237260656502[46] = 0;
   out_2515350237260656502[47] = 0;
   out_2515350237260656502[48] = 0;
   out_2515350237260656502[49] = 0;
   out_2515350237260656502[50] = 0;
   out_2515350237260656502[51] = 0;
   out_2515350237260656502[52] = 0;
   out_2515350237260656502[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_2692441494163980892) {
  err_fun(nom_x, delta_x, out_2692441494163980892);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_7287541536946416109) {
  inv_err_fun(nom_x, true_x, out_7287541536946416109);
}
void pose_H_mod_fun(double *state, double *out_6815634595070329850) {
  H_mod_fun(state, out_6815634595070329850);
}
void pose_f_fun(double *state, double dt, double *out_8747140964592593259) {
  f_fun(state,  dt, out_8747140964592593259);
}
void pose_F_fun(double *state, double dt, double *out_405932609408357986) {
  F_fun(state,  dt, out_405932609408357986);
}
void pose_h_4(double *state, double *unused, double *out_1101654267632295351) {
  h_4(state, unused, out_1101654267632295351);
}
void pose_H_4(double *state, double *unused, double *out_6478591093600141031) {
  H_4(state, unused, out_6478591093600141031);
}
void pose_h_10(double *state, double *unused, double *out_6891784684366072894) {
  h_10(state, unused, out_6891784684366072894);
}
void pose_H_10(double *state, double *unused, double *out_4737891820136727024) {
  H_10(state, unused, out_4737891820136727024);
}
void pose_h_13(double *state, double *unused, double *out_4887552861545207202) {
  h_13(state, unused, out_4887552861545207202);
}
void pose_H_13(double *state, double *unused, double *out_3266317268267808230) {
  H_13(state, unused, out_3266317268267808230);
}
void pose_h_14(double *state, double *unused, double *out_5670709793951633179) {
  h_14(state, unused, out_5670709793951633179);
}
void pose_H_14(double *state, double *unused, double *out_2515350237260656502) {
  H_14(state, unused, out_2515350237260656502);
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
