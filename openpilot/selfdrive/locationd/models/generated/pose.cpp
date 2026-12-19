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
void err_fun(double *nom_x, double *delta_x, double *out_1683509385931484428) {
   out_1683509385931484428[0] = delta_x[0] + nom_x[0];
   out_1683509385931484428[1] = delta_x[1] + nom_x[1];
   out_1683509385931484428[2] = delta_x[2] + nom_x[2];
   out_1683509385931484428[3] = delta_x[3] + nom_x[3];
   out_1683509385931484428[4] = delta_x[4] + nom_x[4];
   out_1683509385931484428[5] = delta_x[5] + nom_x[5];
   out_1683509385931484428[6] = delta_x[6] + nom_x[6];
   out_1683509385931484428[7] = delta_x[7] + nom_x[7];
   out_1683509385931484428[8] = delta_x[8] + nom_x[8];
   out_1683509385931484428[9] = delta_x[9] + nom_x[9];
   out_1683509385931484428[10] = delta_x[10] + nom_x[10];
   out_1683509385931484428[11] = delta_x[11] + nom_x[11];
   out_1683509385931484428[12] = delta_x[12] + nom_x[12];
   out_1683509385931484428[13] = delta_x[13] + nom_x[13];
   out_1683509385931484428[14] = delta_x[14] + nom_x[14];
   out_1683509385931484428[15] = delta_x[15] + nom_x[15];
   out_1683509385931484428[16] = delta_x[16] + nom_x[16];
   out_1683509385931484428[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_1728687685028474845) {
   out_1728687685028474845[0] = -nom_x[0] + true_x[0];
   out_1728687685028474845[1] = -nom_x[1] + true_x[1];
   out_1728687685028474845[2] = -nom_x[2] + true_x[2];
   out_1728687685028474845[3] = -nom_x[3] + true_x[3];
   out_1728687685028474845[4] = -nom_x[4] + true_x[4];
   out_1728687685028474845[5] = -nom_x[5] + true_x[5];
   out_1728687685028474845[6] = -nom_x[6] + true_x[6];
   out_1728687685028474845[7] = -nom_x[7] + true_x[7];
   out_1728687685028474845[8] = -nom_x[8] + true_x[8];
   out_1728687685028474845[9] = -nom_x[9] + true_x[9];
   out_1728687685028474845[10] = -nom_x[10] + true_x[10];
   out_1728687685028474845[11] = -nom_x[11] + true_x[11];
   out_1728687685028474845[12] = -nom_x[12] + true_x[12];
   out_1728687685028474845[13] = -nom_x[13] + true_x[13];
   out_1728687685028474845[14] = -nom_x[14] + true_x[14];
   out_1728687685028474845[15] = -nom_x[15] + true_x[15];
   out_1728687685028474845[16] = -nom_x[16] + true_x[16];
   out_1728687685028474845[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_6648201149779981348) {
   out_6648201149779981348[0] = 1.0;
   out_6648201149779981348[1] = 0.0;
   out_6648201149779981348[2] = 0.0;
   out_6648201149779981348[3] = 0.0;
   out_6648201149779981348[4] = 0.0;
   out_6648201149779981348[5] = 0.0;
   out_6648201149779981348[6] = 0.0;
   out_6648201149779981348[7] = 0.0;
   out_6648201149779981348[8] = 0.0;
   out_6648201149779981348[9] = 0.0;
   out_6648201149779981348[10] = 0.0;
   out_6648201149779981348[11] = 0.0;
   out_6648201149779981348[12] = 0.0;
   out_6648201149779981348[13] = 0.0;
   out_6648201149779981348[14] = 0.0;
   out_6648201149779981348[15] = 0.0;
   out_6648201149779981348[16] = 0.0;
   out_6648201149779981348[17] = 0.0;
   out_6648201149779981348[18] = 0.0;
   out_6648201149779981348[19] = 1.0;
   out_6648201149779981348[20] = 0.0;
   out_6648201149779981348[21] = 0.0;
   out_6648201149779981348[22] = 0.0;
   out_6648201149779981348[23] = 0.0;
   out_6648201149779981348[24] = 0.0;
   out_6648201149779981348[25] = 0.0;
   out_6648201149779981348[26] = 0.0;
   out_6648201149779981348[27] = 0.0;
   out_6648201149779981348[28] = 0.0;
   out_6648201149779981348[29] = 0.0;
   out_6648201149779981348[30] = 0.0;
   out_6648201149779981348[31] = 0.0;
   out_6648201149779981348[32] = 0.0;
   out_6648201149779981348[33] = 0.0;
   out_6648201149779981348[34] = 0.0;
   out_6648201149779981348[35] = 0.0;
   out_6648201149779981348[36] = 0.0;
   out_6648201149779981348[37] = 0.0;
   out_6648201149779981348[38] = 1.0;
   out_6648201149779981348[39] = 0.0;
   out_6648201149779981348[40] = 0.0;
   out_6648201149779981348[41] = 0.0;
   out_6648201149779981348[42] = 0.0;
   out_6648201149779981348[43] = 0.0;
   out_6648201149779981348[44] = 0.0;
   out_6648201149779981348[45] = 0.0;
   out_6648201149779981348[46] = 0.0;
   out_6648201149779981348[47] = 0.0;
   out_6648201149779981348[48] = 0.0;
   out_6648201149779981348[49] = 0.0;
   out_6648201149779981348[50] = 0.0;
   out_6648201149779981348[51] = 0.0;
   out_6648201149779981348[52] = 0.0;
   out_6648201149779981348[53] = 0.0;
   out_6648201149779981348[54] = 0.0;
   out_6648201149779981348[55] = 0.0;
   out_6648201149779981348[56] = 0.0;
   out_6648201149779981348[57] = 1.0;
   out_6648201149779981348[58] = 0.0;
   out_6648201149779981348[59] = 0.0;
   out_6648201149779981348[60] = 0.0;
   out_6648201149779981348[61] = 0.0;
   out_6648201149779981348[62] = 0.0;
   out_6648201149779981348[63] = 0.0;
   out_6648201149779981348[64] = 0.0;
   out_6648201149779981348[65] = 0.0;
   out_6648201149779981348[66] = 0.0;
   out_6648201149779981348[67] = 0.0;
   out_6648201149779981348[68] = 0.0;
   out_6648201149779981348[69] = 0.0;
   out_6648201149779981348[70] = 0.0;
   out_6648201149779981348[71] = 0.0;
   out_6648201149779981348[72] = 0.0;
   out_6648201149779981348[73] = 0.0;
   out_6648201149779981348[74] = 0.0;
   out_6648201149779981348[75] = 0.0;
   out_6648201149779981348[76] = 1.0;
   out_6648201149779981348[77] = 0.0;
   out_6648201149779981348[78] = 0.0;
   out_6648201149779981348[79] = 0.0;
   out_6648201149779981348[80] = 0.0;
   out_6648201149779981348[81] = 0.0;
   out_6648201149779981348[82] = 0.0;
   out_6648201149779981348[83] = 0.0;
   out_6648201149779981348[84] = 0.0;
   out_6648201149779981348[85] = 0.0;
   out_6648201149779981348[86] = 0.0;
   out_6648201149779981348[87] = 0.0;
   out_6648201149779981348[88] = 0.0;
   out_6648201149779981348[89] = 0.0;
   out_6648201149779981348[90] = 0.0;
   out_6648201149779981348[91] = 0.0;
   out_6648201149779981348[92] = 0.0;
   out_6648201149779981348[93] = 0.0;
   out_6648201149779981348[94] = 0.0;
   out_6648201149779981348[95] = 1.0;
   out_6648201149779981348[96] = 0.0;
   out_6648201149779981348[97] = 0.0;
   out_6648201149779981348[98] = 0.0;
   out_6648201149779981348[99] = 0.0;
   out_6648201149779981348[100] = 0.0;
   out_6648201149779981348[101] = 0.0;
   out_6648201149779981348[102] = 0.0;
   out_6648201149779981348[103] = 0.0;
   out_6648201149779981348[104] = 0.0;
   out_6648201149779981348[105] = 0.0;
   out_6648201149779981348[106] = 0.0;
   out_6648201149779981348[107] = 0.0;
   out_6648201149779981348[108] = 0.0;
   out_6648201149779981348[109] = 0.0;
   out_6648201149779981348[110] = 0.0;
   out_6648201149779981348[111] = 0.0;
   out_6648201149779981348[112] = 0.0;
   out_6648201149779981348[113] = 0.0;
   out_6648201149779981348[114] = 1.0;
   out_6648201149779981348[115] = 0.0;
   out_6648201149779981348[116] = 0.0;
   out_6648201149779981348[117] = 0.0;
   out_6648201149779981348[118] = 0.0;
   out_6648201149779981348[119] = 0.0;
   out_6648201149779981348[120] = 0.0;
   out_6648201149779981348[121] = 0.0;
   out_6648201149779981348[122] = 0.0;
   out_6648201149779981348[123] = 0.0;
   out_6648201149779981348[124] = 0.0;
   out_6648201149779981348[125] = 0.0;
   out_6648201149779981348[126] = 0.0;
   out_6648201149779981348[127] = 0.0;
   out_6648201149779981348[128] = 0.0;
   out_6648201149779981348[129] = 0.0;
   out_6648201149779981348[130] = 0.0;
   out_6648201149779981348[131] = 0.0;
   out_6648201149779981348[132] = 0.0;
   out_6648201149779981348[133] = 1.0;
   out_6648201149779981348[134] = 0.0;
   out_6648201149779981348[135] = 0.0;
   out_6648201149779981348[136] = 0.0;
   out_6648201149779981348[137] = 0.0;
   out_6648201149779981348[138] = 0.0;
   out_6648201149779981348[139] = 0.0;
   out_6648201149779981348[140] = 0.0;
   out_6648201149779981348[141] = 0.0;
   out_6648201149779981348[142] = 0.0;
   out_6648201149779981348[143] = 0.0;
   out_6648201149779981348[144] = 0.0;
   out_6648201149779981348[145] = 0.0;
   out_6648201149779981348[146] = 0.0;
   out_6648201149779981348[147] = 0.0;
   out_6648201149779981348[148] = 0.0;
   out_6648201149779981348[149] = 0.0;
   out_6648201149779981348[150] = 0.0;
   out_6648201149779981348[151] = 0.0;
   out_6648201149779981348[152] = 1.0;
   out_6648201149779981348[153] = 0.0;
   out_6648201149779981348[154] = 0.0;
   out_6648201149779981348[155] = 0.0;
   out_6648201149779981348[156] = 0.0;
   out_6648201149779981348[157] = 0.0;
   out_6648201149779981348[158] = 0.0;
   out_6648201149779981348[159] = 0.0;
   out_6648201149779981348[160] = 0.0;
   out_6648201149779981348[161] = 0.0;
   out_6648201149779981348[162] = 0.0;
   out_6648201149779981348[163] = 0.0;
   out_6648201149779981348[164] = 0.0;
   out_6648201149779981348[165] = 0.0;
   out_6648201149779981348[166] = 0.0;
   out_6648201149779981348[167] = 0.0;
   out_6648201149779981348[168] = 0.0;
   out_6648201149779981348[169] = 0.0;
   out_6648201149779981348[170] = 0.0;
   out_6648201149779981348[171] = 1.0;
   out_6648201149779981348[172] = 0.0;
   out_6648201149779981348[173] = 0.0;
   out_6648201149779981348[174] = 0.0;
   out_6648201149779981348[175] = 0.0;
   out_6648201149779981348[176] = 0.0;
   out_6648201149779981348[177] = 0.0;
   out_6648201149779981348[178] = 0.0;
   out_6648201149779981348[179] = 0.0;
   out_6648201149779981348[180] = 0.0;
   out_6648201149779981348[181] = 0.0;
   out_6648201149779981348[182] = 0.0;
   out_6648201149779981348[183] = 0.0;
   out_6648201149779981348[184] = 0.0;
   out_6648201149779981348[185] = 0.0;
   out_6648201149779981348[186] = 0.0;
   out_6648201149779981348[187] = 0.0;
   out_6648201149779981348[188] = 0.0;
   out_6648201149779981348[189] = 0.0;
   out_6648201149779981348[190] = 1.0;
   out_6648201149779981348[191] = 0.0;
   out_6648201149779981348[192] = 0.0;
   out_6648201149779981348[193] = 0.0;
   out_6648201149779981348[194] = 0.0;
   out_6648201149779981348[195] = 0.0;
   out_6648201149779981348[196] = 0.0;
   out_6648201149779981348[197] = 0.0;
   out_6648201149779981348[198] = 0.0;
   out_6648201149779981348[199] = 0.0;
   out_6648201149779981348[200] = 0.0;
   out_6648201149779981348[201] = 0.0;
   out_6648201149779981348[202] = 0.0;
   out_6648201149779981348[203] = 0.0;
   out_6648201149779981348[204] = 0.0;
   out_6648201149779981348[205] = 0.0;
   out_6648201149779981348[206] = 0.0;
   out_6648201149779981348[207] = 0.0;
   out_6648201149779981348[208] = 0.0;
   out_6648201149779981348[209] = 1.0;
   out_6648201149779981348[210] = 0.0;
   out_6648201149779981348[211] = 0.0;
   out_6648201149779981348[212] = 0.0;
   out_6648201149779981348[213] = 0.0;
   out_6648201149779981348[214] = 0.0;
   out_6648201149779981348[215] = 0.0;
   out_6648201149779981348[216] = 0.0;
   out_6648201149779981348[217] = 0.0;
   out_6648201149779981348[218] = 0.0;
   out_6648201149779981348[219] = 0.0;
   out_6648201149779981348[220] = 0.0;
   out_6648201149779981348[221] = 0.0;
   out_6648201149779981348[222] = 0.0;
   out_6648201149779981348[223] = 0.0;
   out_6648201149779981348[224] = 0.0;
   out_6648201149779981348[225] = 0.0;
   out_6648201149779981348[226] = 0.0;
   out_6648201149779981348[227] = 0.0;
   out_6648201149779981348[228] = 1.0;
   out_6648201149779981348[229] = 0.0;
   out_6648201149779981348[230] = 0.0;
   out_6648201149779981348[231] = 0.0;
   out_6648201149779981348[232] = 0.0;
   out_6648201149779981348[233] = 0.0;
   out_6648201149779981348[234] = 0.0;
   out_6648201149779981348[235] = 0.0;
   out_6648201149779981348[236] = 0.0;
   out_6648201149779981348[237] = 0.0;
   out_6648201149779981348[238] = 0.0;
   out_6648201149779981348[239] = 0.0;
   out_6648201149779981348[240] = 0.0;
   out_6648201149779981348[241] = 0.0;
   out_6648201149779981348[242] = 0.0;
   out_6648201149779981348[243] = 0.0;
   out_6648201149779981348[244] = 0.0;
   out_6648201149779981348[245] = 0.0;
   out_6648201149779981348[246] = 0.0;
   out_6648201149779981348[247] = 1.0;
   out_6648201149779981348[248] = 0.0;
   out_6648201149779981348[249] = 0.0;
   out_6648201149779981348[250] = 0.0;
   out_6648201149779981348[251] = 0.0;
   out_6648201149779981348[252] = 0.0;
   out_6648201149779981348[253] = 0.0;
   out_6648201149779981348[254] = 0.0;
   out_6648201149779981348[255] = 0.0;
   out_6648201149779981348[256] = 0.0;
   out_6648201149779981348[257] = 0.0;
   out_6648201149779981348[258] = 0.0;
   out_6648201149779981348[259] = 0.0;
   out_6648201149779981348[260] = 0.0;
   out_6648201149779981348[261] = 0.0;
   out_6648201149779981348[262] = 0.0;
   out_6648201149779981348[263] = 0.0;
   out_6648201149779981348[264] = 0.0;
   out_6648201149779981348[265] = 0.0;
   out_6648201149779981348[266] = 1.0;
   out_6648201149779981348[267] = 0.0;
   out_6648201149779981348[268] = 0.0;
   out_6648201149779981348[269] = 0.0;
   out_6648201149779981348[270] = 0.0;
   out_6648201149779981348[271] = 0.0;
   out_6648201149779981348[272] = 0.0;
   out_6648201149779981348[273] = 0.0;
   out_6648201149779981348[274] = 0.0;
   out_6648201149779981348[275] = 0.0;
   out_6648201149779981348[276] = 0.0;
   out_6648201149779981348[277] = 0.0;
   out_6648201149779981348[278] = 0.0;
   out_6648201149779981348[279] = 0.0;
   out_6648201149779981348[280] = 0.0;
   out_6648201149779981348[281] = 0.0;
   out_6648201149779981348[282] = 0.0;
   out_6648201149779981348[283] = 0.0;
   out_6648201149779981348[284] = 0.0;
   out_6648201149779981348[285] = 1.0;
   out_6648201149779981348[286] = 0.0;
   out_6648201149779981348[287] = 0.0;
   out_6648201149779981348[288] = 0.0;
   out_6648201149779981348[289] = 0.0;
   out_6648201149779981348[290] = 0.0;
   out_6648201149779981348[291] = 0.0;
   out_6648201149779981348[292] = 0.0;
   out_6648201149779981348[293] = 0.0;
   out_6648201149779981348[294] = 0.0;
   out_6648201149779981348[295] = 0.0;
   out_6648201149779981348[296] = 0.0;
   out_6648201149779981348[297] = 0.0;
   out_6648201149779981348[298] = 0.0;
   out_6648201149779981348[299] = 0.0;
   out_6648201149779981348[300] = 0.0;
   out_6648201149779981348[301] = 0.0;
   out_6648201149779981348[302] = 0.0;
   out_6648201149779981348[303] = 0.0;
   out_6648201149779981348[304] = 1.0;
   out_6648201149779981348[305] = 0.0;
   out_6648201149779981348[306] = 0.0;
   out_6648201149779981348[307] = 0.0;
   out_6648201149779981348[308] = 0.0;
   out_6648201149779981348[309] = 0.0;
   out_6648201149779981348[310] = 0.0;
   out_6648201149779981348[311] = 0.0;
   out_6648201149779981348[312] = 0.0;
   out_6648201149779981348[313] = 0.0;
   out_6648201149779981348[314] = 0.0;
   out_6648201149779981348[315] = 0.0;
   out_6648201149779981348[316] = 0.0;
   out_6648201149779981348[317] = 0.0;
   out_6648201149779981348[318] = 0.0;
   out_6648201149779981348[319] = 0.0;
   out_6648201149779981348[320] = 0.0;
   out_6648201149779981348[321] = 0.0;
   out_6648201149779981348[322] = 0.0;
   out_6648201149779981348[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_4047360428303315914) {
   out_4047360428303315914[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_4047360428303315914[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_4047360428303315914[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_4047360428303315914[3] = dt*state[12] + state[3];
   out_4047360428303315914[4] = dt*state[13] + state[4];
   out_4047360428303315914[5] = dt*state[14] + state[5];
   out_4047360428303315914[6] = state[6];
   out_4047360428303315914[7] = state[7];
   out_4047360428303315914[8] = state[8];
   out_4047360428303315914[9] = state[9];
   out_4047360428303315914[10] = state[10];
   out_4047360428303315914[11] = state[11];
   out_4047360428303315914[12] = state[12];
   out_4047360428303315914[13] = state[13];
   out_4047360428303315914[14] = state[14];
   out_4047360428303315914[15] = state[15];
   out_4047360428303315914[16] = state[16];
   out_4047360428303315914[17] = state[17];
}
void F_fun(double *state, double dt, double *out_2367392283246272583) {
   out_2367392283246272583[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_2367392283246272583[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_2367392283246272583[2] = 0;
   out_2367392283246272583[3] = 0;
   out_2367392283246272583[4] = 0;
   out_2367392283246272583[5] = 0;
   out_2367392283246272583[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_2367392283246272583[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_2367392283246272583[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_2367392283246272583[9] = 0;
   out_2367392283246272583[10] = 0;
   out_2367392283246272583[11] = 0;
   out_2367392283246272583[12] = 0;
   out_2367392283246272583[13] = 0;
   out_2367392283246272583[14] = 0;
   out_2367392283246272583[15] = 0;
   out_2367392283246272583[16] = 0;
   out_2367392283246272583[17] = 0;
   out_2367392283246272583[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_2367392283246272583[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_2367392283246272583[20] = 0;
   out_2367392283246272583[21] = 0;
   out_2367392283246272583[22] = 0;
   out_2367392283246272583[23] = 0;
   out_2367392283246272583[24] = 0;
   out_2367392283246272583[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_2367392283246272583[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_2367392283246272583[27] = 0;
   out_2367392283246272583[28] = 0;
   out_2367392283246272583[29] = 0;
   out_2367392283246272583[30] = 0;
   out_2367392283246272583[31] = 0;
   out_2367392283246272583[32] = 0;
   out_2367392283246272583[33] = 0;
   out_2367392283246272583[34] = 0;
   out_2367392283246272583[35] = 0;
   out_2367392283246272583[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_2367392283246272583[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_2367392283246272583[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_2367392283246272583[39] = 0;
   out_2367392283246272583[40] = 0;
   out_2367392283246272583[41] = 0;
   out_2367392283246272583[42] = 0;
   out_2367392283246272583[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_2367392283246272583[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_2367392283246272583[45] = 0;
   out_2367392283246272583[46] = 0;
   out_2367392283246272583[47] = 0;
   out_2367392283246272583[48] = 0;
   out_2367392283246272583[49] = 0;
   out_2367392283246272583[50] = 0;
   out_2367392283246272583[51] = 0;
   out_2367392283246272583[52] = 0;
   out_2367392283246272583[53] = 0;
   out_2367392283246272583[54] = 0;
   out_2367392283246272583[55] = 0;
   out_2367392283246272583[56] = 0;
   out_2367392283246272583[57] = 1;
   out_2367392283246272583[58] = 0;
   out_2367392283246272583[59] = 0;
   out_2367392283246272583[60] = 0;
   out_2367392283246272583[61] = 0;
   out_2367392283246272583[62] = 0;
   out_2367392283246272583[63] = 0;
   out_2367392283246272583[64] = 0;
   out_2367392283246272583[65] = 0;
   out_2367392283246272583[66] = dt;
   out_2367392283246272583[67] = 0;
   out_2367392283246272583[68] = 0;
   out_2367392283246272583[69] = 0;
   out_2367392283246272583[70] = 0;
   out_2367392283246272583[71] = 0;
   out_2367392283246272583[72] = 0;
   out_2367392283246272583[73] = 0;
   out_2367392283246272583[74] = 0;
   out_2367392283246272583[75] = 0;
   out_2367392283246272583[76] = 1;
   out_2367392283246272583[77] = 0;
   out_2367392283246272583[78] = 0;
   out_2367392283246272583[79] = 0;
   out_2367392283246272583[80] = 0;
   out_2367392283246272583[81] = 0;
   out_2367392283246272583[82] = 0;
   out_2367392283246272583[83] = 0;
   out_2367392283246272583[84] = 0;
   out_2367392283246272583[85] = dt;
   out_2367392283246272583[86] = 0;
   out_2367392283246272583[87] = 0;
   out_2367392283246272583[88] = 0;
   out_2367392283246272583[89] = 0;
   out_2367392283246272583[90] = 0;
   out_2367392283246272583[91] = 0;
   out_2367392283246272583[92] = 0;
   out_2367392283246272583[93] = 0;
   out_2367392283246272583[94] = 0;
   out_2367392283246272583[95] = 1;
   out_2367392283246272583[96] = 0;
   out_2367392283246272583[97] = 0;
   out_2367392283246272583[98] = 0;
   out_2367392283246272583[99] = 0;
   out_2367392283246272583[100] = 0;
   out_2367392283246272583[101] = 0;
   out_2367392283246272583[102] = 0;
   out_2367392283246272583[103] = 0;
   out_2367392283246272583[104] = dt;
   out_2367392283246272583[105] = 0;
   out_2367392283246272583[106] = 0;
   out_2367392283246272583[107] = 0;
   out_2367392283246272583[108] = 0;
   out_2367392283246272583[109] = 0;
   out_2367392283246272583[110] = 0;
   out_2367392283246272583[111] = 0;
   out_2367392283246272583[112] = 0;
   out_2367392283246272583[113] = 0;
   out_2367392283246272583[114] = 1;
   out_2367392283246272583[115] = 0;
   out_2367392283246272583[116] = 0;
   out_2367392283246272583[117] = 0;
   out_2367392283246272583[118] = 0;
   out_2367392283246272583[119] = 0;
   out_2367392283246272583[120] = 0;
   out_2367392283246272583[121] = 0;
   out_2367392283246272583[122] = 0;
   out_2367392283246272583[123] = 0;
   out_2367392283246272583[124] = 0;
   out_2367392283246272583[125] = 0;
   out_2367392283246272583[126] = 0;
   out_2367392283246272583[127] = 0;
   out_2367392283246272583[128] = 0;
   out_2367392283246272583[129] = 0;
   out_2367392283246272583[130] = 0;
   out_2367392283246272583[131] = 0;
   out_2367392283246272583[132] = 0;
   out_2367392283246272583[133] = 1;
   out_2367392283246272583[134] = 0;
   out_2367392283246272583[135] = 0;
   out_2367392283246272583[136] = 0;
   out_2367392283246272583[137] = 0;
   out_2367392283246272583[138] = 0;
   out_2367392283246272583[139] = 0;
   out_2367392283246272583[140] = 0;
   out_2367392283246272583[141] = 0;
   out_2367392283246272583[142] = 0;
   out_2367392283246272583[143] = 0;
   out_2367392283246272583[144] = 0;
   out_2367392283246272583[145] = 0;
   out_2367392283246272583[146] = 0;
   out_2367392283246272583[147] = 0;
   out_2367392283246272583[148] = 0;
   out_2367392283246272583[149] = 0;
   out_2367392283246272583[150] = 0;
   out_2367392283246272583[151] = 0;
   out_2367392283246272583[152] = 1;
   out_2367392283246272583[153] = 0;
   out_2367392283246272583[154] = 0;
   out_2367392283246272583[155] = 0;
   out_2367392283246272583[156] = 0;
   out_2367392283246272583[157] = 0;
   out_2367392283246272583[158] = 0;
   out_2367392283246272583[159] = 0;
   out_2367392283246272583[160] = 0;
   out_2367392283246272583[161] = 0;
   out_2367392283246272583[162] = 0;
   out_2367392283246272583[163] = 0;
   out_2367392283246272583[164] = 0;
   out_2367392283246272583[165] = 0;
   out_2367392283246272583[166] = 0;
   out_2367392283246272583[167] = 0;
   out_2367392283246272583[168] = 0;
   out_2367392283246272583[169] = 0;
   out_2367392283246272583[170] = 0;
   out_2367392283246272583[171] = 1;
   out_2367392283246272583[172] = 0;
   out_2367392283246272583[173] = 0;
   out_2367392283246272583[174] = 0;
   out_2367392283246272583[175] = 0;
   out_2367392283246272583[176] = 0;
   out_2367392283246272583[177] = 0;
   out_2367392283246272583[178] = 0;
   out_2367392283246272583[179] = 0;
   out_2367392283246272583[180] = 0;
   out_2367392283246272583[181] = 0;
   out_2367392283246272583[182] = 0;
   out_2367392283246272583[183] = 0;
   out_2367392283246272583[184] = 0;
   out_2367392283246272583[185] = 0;
   out_2367392283246272583[186] = 0;
   out_2367392283246272583[187] = 0;
   out_2367392283246272583[188] = 0;
   out_2367392283246272583[189] = 0;
   out_2367392283246272583[190] = 1;
   out_2367392283246272583[191] = 0;
   out_2367392283246272583[192] = 0;
   out_2367392283246272583[193] = 0;
   out_2367392283246272583[194] = 0;
   out_2367392283246272583[195] = 0;
   out_2367392283246272583[196] = 0;
   out_2367392283246272583[197] = 0;
   out_2367392283246272583[198] = 0;
   out_2367392283246272583[199] = 0;
   out_2367392283246272583[200] = 0;
   out_2367392283246272583[201] = 0;
   out_2367392283246272583[202] = 0;
   out_2367392283246272583[203] = 0;
   out_2367392283246272583[204] = 0;
   out_2367392283246272583[205] = 0;
   out_2367392283246272583[206] = 0;
   out_2367392283246272583[207] = 0;
   out_2367392283246272583[208] = 0;
   out_2367392283246272583[209] = 1;
   out_2367392283246272583[210] = 0;
   out_2367392283246272583[211] = 0;
   out_2367392283246272583[212] = 0;
   out_2367392283246272583[213] = 0;
   out_2367392283246272583[214] = 0;
   out_2367392283246272583[215] = 0;
   out_2367392283246272583[216] = 0;
   out_2367392283246272583[217] = 0;
   out_2367392283246272583[218] = 0;
   out_2367392283246272583[219] = 0;
   out_2367392283246272583[220] = 0;
   out_2367392283246272583[221] = 0;
   out_2367392283246272583[222] = 0;
   out_2367392283246272583[223] = 0;
   out_2367392283246272583[224] = 0;
   out_2367392283246272583[225] = 0;
   out_2367392283246272583[226] = 0;
   out_2367392283246272583[227] = 0;
   out_2367392283246272583[228] = 1;
   out_2367392283246272583[229] = 0;
   out_2367392283246272583[230] = 0;
   out_2367392283246272583[231] = 0;
   out_2367392283246272583[232] = 0;
   out_2367392283246272583[233] = 0;
   out_2367392283246272583[234] = 0;
   out_2367392283246272583[235] = 0;
   out_2367392283246272583[236] = 0;
   out_2367392283246272583[237] = 0;
   out_2367392283246272583[238] = 0;
   out_2367392283246272583[239] = 0;
   out_2367392283246272583[240] = 0;
   out_2367392283246272583[241] = 0;
   out_2367392283246272583[242] = 0;
   out_2367392283246272583[243] = 0;
   out_2367392283246272583[244] = 0;
   out_2367392283246272583[245] = 0;
   out_2367392283246272583[246] = 0;
   out_2367392283246272583[247] = 1;
   out_2367392283246272583[248] = 0;
   out_2367392283246272583[249] = 0;
   out_2367392283246272583[250] = 0;
   out_2367392283246272583[251] = 0;
   out_2367392283246272583[252] = 0;
   out_2367392283246272583[253] = 0;
   out_2367392283246272583[254] = 0;
   out_2367392283246272583[255] = 0;
   out_2367392283246272583[256] = 0;
   out_2367392283246272583[257] = 0;
   out_2367392283246272583[258] = 0;
   out_2367392283246272583[259] = 0;
   out_2367392283246272583[260] = 0;
   out_2367392283246272583[261] = 0;
   out_2367392283246272583[262] = 0;
   out_2367392283246272583[263] = 0;
   out_2367392283246272583[264] = 0;
   out_2367392283246272583[265] = 0;
   out_2367392283246272583[266] = 1;
   out_2367392283246272583[267] = 0;
   out_2367392283246272583[268] = 0;
   out_2367392283246272583[269] = 0;
   out_2367392283246272583[270] = 0;
   out_2367392283246272583[271] = 0;
   out_2367392283246272583[272] = 0;
   out_2367392283246272583[273] = 0;
   out_2367392283246272583[274] = 0;
   out_2367392283246272583[275] = 0;
   out_2367392283246272583[276] = 0;
   out_2367392283246272583[277] = 0;
   out_2367392283246272583[278] = 0;
   out_2367392283246272583[279] = 0;
   out_2367392283246272583[280] = 0;
   out_2367392283246272583[281] = 0;
   out_2367392283246272583[282] = 0;
   out_2367392283246272583[283] = 0;
   out_2367392283246272583[284] = 0;
   out_2367392283246272583[285] = 1;
   out_2367392283246272583[286] = 0;
   out_2367392283246272583[287] = 0;
   out_2367392283246272583[288] = 0;
   out_2367392283246272583[289] = 0;
   out_2367392283246272583[290] = 0;
   out_2367392283246272583[291] = 0;
   out_2367392283246272583[292] = 0;
   out_2367392283246272583[293] = 0;
   out_2367392283246272583[294] = 0;
   out_2367392283246272583[295] = 0;
   out_2367392283246272583[296] = 0;
   out_2367392283246272583[297] = 0;
   out_2367392283246272583[298] = 0;
   out_2367392283246272583[299] = 0;
   out_2367392283246272583[300] = 0;
   out_2367392283246272583[301] = 0;
   out_2367392283246272583[302] = 0;
   out_2367392283246272583[303] = 0;
   out_2367392283246272583[304] = 1;
   out_2367392283246272583[305] = 0;
   out_2367392283246272583[306] = 0;
   out_2367392283246272583[307] = 0;
   out_2367392283246272583[308] = 0;
   out_2367392283246272583[309] = 0;
   out_2367392283246272583[310] = 0;
   out_2367392283246272583[311] = 0;
   out_2367392283246272583[312] = 0;
   out_2367392283246272583[313] = 0;
   out_2367392283246272583[314] = 0;
   out_2367392283246272583[315] = 0;
   out_2367392283246272583[316] = 0;
   out_2367392283246272583[317] = 0;
   out_2367392283246272583[318] = 0;
   out_2367392283246272583[319] = 0;
   out_2367392283246272583[320] = 0;
   out_2367392283246272583[321] = 0;
   out_2367392283246272583[322] = 0;
   out_2367392283246272583[323] = 1;
}
void h_4(double *state, double *unused, double *out_4695411759131680794) {
   out_4695411759131680794[0] = state[6] + state[9];
   out_4695411759131680794[1] = state[7] + state[10];
   out_4695411759131680794[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_2932814909388416582) {
   out_2932814909388416582[0] = 0;
   out_2932814909388416582[1] = 0;
   out_2932814909388416582[2] = 0;
   out_2932814909388416582[3] = 0;
   out_2932814909388416582[4] = 0;
   out_2932814909388416582[5] = 0;
   out_2932814909388416582[6] = 1;
   out_2932814909388416582[7] = 0;
   out_2932814909388416582[8] = 0;
   out_2932814909388416582[9] = 1;
   out_2932814909388416582[10] = 0;
   out_2932814909388416582[11] = 0;
   out_2932814909388416582[12] = 0;
   out_2932814909388416582[13] = 0;
   out_2932814909388416582[14] = 0;
   out_2932814909388416582[15] = 0;
   out_2932814909388416582[16] = 0;
   out_2932814909388416582[17] = 0;
   out_2932814909388416582[18] = 0;
   out_2932814909388416582[19] = 0;
   out_2932814909388416582[20] = 0;
   out_2932814909388416582[21] = 0;
   out_2932814909388416582[22] = 0;
   out_2932814909388416582[23] = 0;
   out_2932814909388416582[24] = 0;
   out_2932814909388416582[25] = 1;
   out_2932814909388416582[26] = 0;
   out_2932814909388416582[27] = 0;
   out_2932814909388416582[28] = 1;
   out_2932814909388416582[29] = 0;
   out_2932814909388416582[30] = 0;
   out_2932814909388416582[31] = 0;
   out_2932814909388416582[32] = 0;
   out_2932814909388416582[33] = 0;
   out_2932814909388416582[34] = 0;
   out_2932814909388416582[35] = 0;
   out_2932814909388416582[36] = 0;
   out_2932814909388416582[37] = 0;
   out_2932814909388416582[38] = 0;
   out_2932814909388416582[39] = 0;
   out_2932814909388416582[40] = 0;
   out_2932814909388416582[41] = 0;
   out_2932814909388416582[42] = 0;
   out_2932814909388416582[43] = 0;
   out_2932814909388416582[44] = 1;
   out_2932814909388416582[45] = 0;
   out_2932814909388416582[46] = 0;
   out_2932814909388416582[47] = 1;
   out_2932814909388416582[48] = 0;
   out_2932814909388416582[49] = 0;
   out_2932814909388416582[50] = 0;
   out_2932814909388416582[51] = 0;
   out_2932814909388416582[52] = 0;
   out_2932814909388416582[53] = 0;
}
void h_10(double *state, double *unused, double *out_3099941036276442254) {
   out_3099941036276442254[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_3099941036276442254[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_3099941036276442254[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_4247548256565875186) {
   out_4247548256565875186[0] = 0;
   out_4247548256565875186[1] = 9.8100000000000005*cos(state[1]);
   out_4247548256565875186[2] = 0;
   out_4247548256565875186[3] = 0;
   out_4247548256565875186[4] = -state[8];
   out_4247548256565875186[5] = state[7];
   out_4247548256565875186[6] = 0;
   out_4247548256565875186[7] = state[5];
   out_4247548256565875186[8] = -state[4];
   out_4247548256565875186[9] = 0;
   out_4247548256565875186[10] = 0;
   out_4247548256565875186[11] = 0;
   out_4247548256565875186[12] = 1;
   out_4247548256565875186[13] = 0;
   out_4247548256565875186[14] = 0;
   out_4247548256565875186[15] = 1;
   out_4247548256565875186[16] = 0;
   out_4247548256565875186[17] = 0;
   out_4247548256565875186[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_4247548256565875186[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_4247548256565875186[20] = 0;
   out_4247548256565875186[21] = state[8];
   out_4247548256565875186[22] = 0;
   out_4247548256565875186[23] = -state[6];
   out_4247548256565875186[24] = -state[5];
   out_4247548256565875186[25] = 0;
   out_4247548256565875186[26] = state[3];
   out_4247548256565875186[27] = 0;
   out_4247548256565875186[28] = 0;
   out_4247548256565875186[29] = 0;
   out_4247548256565875186[30] = 0;
   out_4247548256565875186[31] = 1;
   out_4247548256565875186[32] = 0;
   out_4247548256565875186[33] = 0;
   out_4247548256565875186[34] = 1;
   out_4247548256565875186[35] = 0;
   out_4247548256565875186[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_4247548256565875186[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_4247548256565875186[38] = 0;
   out_4247548256565875186[39] = -state[7];
   out_4247548256565875186[40] = state[6];
   out_4247548256565875186[41] = 0;
   out_4247548256565875186[42] = state[4];
   out_4247548256565875186[43] = -state[3];
   out_4247548256565875186[44] = 0;
   out_4247548256565875186[45] = 0;
   out_4247548256565875186[46] = 0;
   out_4247548256565875186[47] = 0;
   out_4247548256565875186[48] = 0;
   out_4247548256565875186[49] = 0;
   out_4247548256565875186[50] = 1;
   out_4247548256565875186[51] = 0;
   out_4247548256565875186[52] = 0;
   out_4247548256565875186[53] = 1;
}
void h_13(double *state, double *unused, double *out_1797732272896816676) {
   out_1797732272896816676[0] = state[3];
   out_1797732272896816676[1] = state[4];
   out_1797732272896816676[2] = state[5];
}
void H_13(double *state, double *unused, double *out_7903297956004434105) {
   out_7903297956004434105[0] = 0;
   out_7903297956004434105[1] = 0;
   out_7903297956004434105[2] = 0;
   out_7903297956004434105[3] = 1;
   out_7903297956004434105[4] = 0;
   out_7903297956004434105[5] = 0;
   out_7903297956004434105[6] = 0;
   out_7903297956004434105[7] = 0;
   out_7903297956004434105[8] = 0;
   out_7903297956004434105[9] = 0;
   out_7903297956004434105[10] = 0;
   out_7903297956004434105[11] = 0;
   out_7903297956004434105[12] = 0;
   out_7903297956004434105[13] = 0;
   out_7903297956004434105[14] = 0;
   out_7903297956004434105[15] = 0;
   out_7903297956004434105[16] = 0;
   out_7903297956004434105[17] = 0;
   out_7903297956004434105[18] = 0;
   out_7903297956004434105[19] = 0;
   out_7903297956004434105[20] = 0;
   out_7903297956004434105[21] = 0;
   out_7903297956004434105[22] = 1;
   out_7903297956004434105[23] = 0;
   out_7903297956004434105[24] = 0;
   out_7903297956004434105[25] = 0;
   out_7903297956004434105[26] = 0;
   out_7903297956004434105[27] = 0;
   out_7903297956004434105[28] = 0;
   out_7903297956004434105[29] = 0;
   out_7903297956004434105[30] = 0;
   out_7903297956004434105[31] = 0;
   out_7903297956004434105[32] = 0;
   out_7903297956004434105[33] = 0;
   out_7903297956004434105[34] = 0;
   out_7903297956004434105[35] = 0;
   out_7903297956004434105[36] = 0;
   out_7903297956004434105[37] = 0;
   out_7903297956004434105[38] = 0;
   out_7903297956004434105[39] = 0;
   out_7903297956004434105[40] = 0;
   out_7903297956004434105[41] = 1;
   out_7903297956004434105[42] = 0;
   out_7903297956004434105[43] = 0;
   out_7903297956004434105[44] = 0;
   out_7903297956004434105[45] = 0;
   out_7903297956004434105[46] = 0;
   out_7903297956004434105[47] = 0;
   out_7903297956004434105[48] = 0;
   out_7903297956004434105[49] = 0;
   out_7903297956004434105[50] = 0;
   out_7903297956004434105[51] = 0;
   out_7903297956004434105[52] = 0;
   out_7903297956004434105[53] = 0;
}
void h_14(double *state, double *unused, double *out_5050286489041627101) {
   out_5050286489041627101[0] = state[6];
   out_5050286489041627101[1] = state[7];
   out_5050286489041627101[2] = state[8];
}
void H_14(double *state, double *unused, double *out_6896055765727901111) {
   out_6896055765727901111[0] = 0;
   out_6896055765727901111[1] = 0;
   out_6896055765727901111[2] = 0;
   out_6896055765727901111[3] = 0;
   out_6896055765727901111[4] = 0;
   out_6896055765727901111[5] = 0;
   out_6896055765727901111[6] = 1;
   out_6896055765727901111[7] = 0;
   out_6896055765727901111[8] = 0;
   out_6896055765727901111[9] = 0;
   out_6896055765727901111[10] = 0;
   out_6896055765727901111[11] = 0;
   out_6896055765727901111[12] = 0;
   out_6896055765727901111[13] = 0;
   out_6896055765727901111[14] = 0;
   out_6896055765727901111[15] = 0;
   out_6896055765727901111[16] = 0;
   out_6896055765727901111[17] = 0;
   out_6896055765727901111[18] = 0;
   out_6896055765727901111[19] = 0;
   out_6896055765727901111[20] = 0;
   out_6896055765727901111[21] = 0;
   out_6896055765727901111[22] = 0;
   out_6896055765727901111[23] = 0;
   out_6896055765727901111[24] = 0;
   out_6896055765727901111[25] = 1;
   out_6896055765727901111[26] = 0;
   out_6896055765727901111[27] = 0;
   out_6896055765727901111[28] = 0;
   out_6896055765727901111[29] = 0;
   out_6896055765727901111[30] = 0;
   out_6896055765727901111[31] = 0;
   out_6896055765727901111[32] = 0;
   out_6896055765727901111[33] = 0;
   out_6896055765727901111[34] = 0;
   out_6896055765727901111[35] = 0;
   out_6896055765727901111[36] = 0;
   out_6896055765727901111[37] = 0;
   out_6896055765727901111[38] = 0;
   out_6896055765727901111[39] = 0;
   out_6896055765727901111[40] = 0;
   out_6896055765727901111[41] = 0;
   out_6896055765727901111[42] = 0;
   out_6896055765727901111[43] = 0;
   out_6896055765727901111[44] = 1;
   out_6896055765727901111[45] = 0;
   out_6896055765727901111[46] = 0;
   out_6896055765727901111[47] = 0;
   out_6896055765727901111[48] = 0;
   out_6896055765727901111[49] = 0;
   out_6896055765727901111[50] = 0;
   out_6896055765727901111[51] = 0;
   out_6896055765727901111[52] = 0;
   out_6896055765727901111[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_1683509385931484428) {
  err_fun(nom_x, delta_x, out_1683509385931484428);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_1728687685028474845) {
  inv_err_fun(nom_x, true_x, out_1728687685028474845);
}
void pose_H_mod_fun(double *state, double *out_6648201149779981348) {
  H_mod_fun(state, out_6648201149779981348);
}
void pose_f_fun(double *state, double dt, double *out_4047360428303315914) {
  f_fun(state,  dt, out_4047360428303315914);
}
void pose_F_fun(double *state, double dt, double *out_2367392283246272583) {
  F_fun(state,  dt, out_2367392283246272583);
}
void pose_h_4(double *state, double *unused, double *out_4695411759131680794) {
  h_4(state, unused, out_4695411759131680794);
}
void pose_H_4(double *state, double *unused, double *out_2932814909388416582) {
  H_4(state, unused, out_2932814909388416582);
}
void pose_h_10(double *state, double *unused, double *out_3099941036276442254) {
  h_10(state, unused, out_3099941036276442254);
}
void pose_H_10(double *state, double *unused, double *out_4247548256565875186) {
  H_10(state, unused, out_4247548256565875186);
}
void pose_h_13(double *state, double *unused, double *out_1797732272896816676) {
  h_13(state, unused, out_1797732272896816676);
}
void pose_H_13(double *state, double *unused, double *out_7903297956004434105) {
  H_13(state, unused, out_7903297956004434105);
}
void pose_h_14(double *state, double *unused, double *out_5050286489041627101) {
  h_14(state, unused, out_5050286489041627101);
}
void pose_H_14(double *state, double *unused, double *out_6896055765727901111) {
  H_14(state, unused, out_6896055765727901111);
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
