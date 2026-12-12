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
void err_fun(double *nom_x, double *delta_x, double *out_2074355473587177947) {
   out_2074355473587177947[0] = delta_x[0] + nom_x[0];
   out_2074355473587177947[1] = delta_x[1] + nom_x[1];
   out_2074355473587177947[2] = delta_x[2] + nom_x[2];
   out_2074355473587177947[3] = delta_x[3] + nom_x[3];
   out_2074355473587177947[4] = delta_x[4] + nom_x[4];
   out_2074355473587177947[5] = delta_x[5] + nom_x[5];
   out_2074355473587177947[6] = delta_x[6] + nom_x[6];
   out_2074355473587177947[7] = delta_x[7] + nom_x[7];
   out_2074355473587177947[8] = delta_x[8] + nom_x[8];
   out_2074355473587177947[9] = delta_x[9] + nom_x[9];
   out_2074355473587177947[10] = delta_x[10] + nom_x[10];
   out_2074355473587177947[11] = delta_x[11] + nom_x[11];
   out_2074355473587177947[12] = delta_x[12] + nom_x[12];
   out_2074355473587177947[13] = delta_x[13] + nom_x[13];
   out_2074355473587177947[14] = delta_x[14] + nom_x[14];
   out_2074355473587177947[15] = delta_x[15] + nom_x[15];
   out_2074355473587177947[16] = delta_x[16] + nom_x[16];
   out_2074355473587177947[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_8479713805919659249) {
   out_8479713805919659249[0] = -nom_x[0] + true_x[0];
   out_8479713805919659249[1] = -nom_x[1] + true_x[1];
   out_8479713805919659249[2] = -nom_x[2] + true_x[2];
   out_8479713805919659249[3] = -nom_x[3] + true_x[3];
   out_8479713805919659249[4] = -nom_x[4] + true_x[4];
   out_8479713805919659249[5] = -nom_x[5] + true_x[5];
   out_8479713805919659249[6] = -nom_x[6] + true_x[6];
   out_8479713805919659249[7] = -nom_x[7] + true_x[7];
   out_8479713805919659249[8] = -nom_x[8] + true_x[8];
   out_8479713805919659249[9] = -nom_x[9] + true_x[9];
   out_8479713805919659249[10] = -nom_x[10] + true_x[10];
   out_8479713805919659249[11] = -nom_x[11] + true_x[11];
   out_8479713805919659249[12] = -nom_x[12] + true_x[12];
   out_8479713805919659249[13] = -nom_x[13] + true_x[13];
   out_8479713805919659249[14] = -nom_x[14] + true_x[14];
   out_8479713805919659249[15] = -nom_x[15] + true_x[15];
   out_8479713805919659249[16] = -nom_x[16] + true_x[16];
   out_8479713805919659249[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_6813480799754656653) {
   out_6813480799754656653[0] = 1.0;
   out_6813480799754656653[1] = 0.0;
   out_6813480799754656653[2] = 0.0;
   out_6813480799754656653[3] = 0.0;
   out_6813480799754656653[4] = 0.0;
   out_6813480799754656653[5] = 0.0;
   out_6813480799754656653[6] = 0.0;
   out_6813480799754656653[7] = 0.0;
   out_6813480799754656653[8] = 0.0;
   out_6813480799754656653[9] = 0.0;
   out_6813480799754656653[10] = 0.0;
   out_6813480799754656653[11] = 0.0;
   out_6813480799754656653[12] = 0.0;
   out_6813480799754656653[13] = 0.0;
   out_6813480799754656653[14] = 0.0;
   out_6813480799754656653[15] = 0.0;
   out_6813480799754656653[16] = 0.0;
   out_6813480799754656653[17] = 0.0;
   out_6813480799754656653[18] = 0.0;
   out_6813480799754656653[19] = 1.0;
   out_6813480799754656653[20] = 0.0;
   out_6813480799754656653[21] = 0.0;
   out_6813480799754656653[22] = 0.0;
   out_6813480799754656653[23] = 0.0;
   out_6813480799754656653[24] = 0.0;
   out_6813480799754656653[25] = 0.0;
   out_6813480799754656653[26] = 0.0;
   out_6813480799754656653[27] = 0.0;
   out_6813480799754656653[28] = 0.0;
   out_6813480799754656653[29] = 0.0;
   out_6813480799754656653[30] = 0.0;
   out_6813480799754656653[31] = 0.0;
   out_6813480799754656653[32] = 0.0;
   out_6813480799754656653[33] = 0.0;
   out_6813480799754656653[34] = 0.0;
   out_6813480799754656653[35] = 0.0;
   out_6813480799754656653[36] = 0.0;
   out_6813480799754656653[37] = 0.0;
   out_6813480799754656653[38] = 1.0;
   out_6813480799754656653[39] = 0.0;
   out_6813480799754656653[40] = 0.0;
   out_6813480799754656653[41] = 0.0;
   out_6813480799754656653[42] = 0.0;
   out_6813480799754656653[43] = 0.0;
   out_6813480799754656653[44] = 0.0;
   out_6813480799754656653[45] = 0.0;
   out_6813480799754656653[46] = 0.0;
   out_6813480799754656653[47] = 0.0;
   out_6813480799754656653[48] = 0.0;
   out_6813480799754656653[49] = 0.0;
   out_6813480799754656653[50] = 0.0;
   out_6813480799754656653[51] = 0.0;
   out_6813480799754656653[52] = 0.0;
   out_6813480799754656653[53] = 0.0;
   out_6813480799754656653[54] = 0.0;
   out_6813480799754656653[55] = 0.0;
   out_6813480799754656653[56] = 0.0;
   out_6813480799754656653[57] = 1.0;
   out_6813480799754656653[58] = 0.0;
   out_6813480799754656653[59] = 0.0;
   out_6813480799754656653[60] = 0.0;
   out_6813480799754656653[61] = 0.0;
   out_6813480799754656653[62] = 0.0;
   out_6813480799754656653[63] = 0.0;
   out_6813480799754656653[64] = 0.0;
   out_6813480799754656653[65] = 0.0;
   out_6813480799754656653[66] = 0.0;
   out_6813480799754656653[67] = 0.0;
   out_6813480799754656653[68] = 0.0;
   out_6813480799754656653[69] = 0.0;
   out_6813480799754656653[70] = 0.0;
   out_6813480799754656653[71] = 0.0;
   out_6813480799754656653[72] = 0.0;
   out_6813480799754656653[73] = 0.0;
   out_6813480799754656653[74] = 0.0;
   out_6813480799754656653[75] = 0.0;
   out_6813480799754656653[76] = 1.0;
   out_6813480799754656653[77] = 0.0;
   out_6813480799754656653[78] = 0.0;
   out_6813480799754656653[79] = 0.0;
   out_6813480799754656653[80] = 0.0;
   out_6813480799754656653[81] = 0.0;
   out_6813480799754656653[82] = 0.0;
   out_6813480799754656653[83] = 0.0;
   out_6813480799754656653[84] = 0.0;
   out_6813480799754656653[85] = 0.0;
   out_6813480799754656653[86] = 0.0;
   out_6813480799754656653[87] = 0.0;
   out_6813480799754656653[88] = 0.0;
   out_6813480799754656653[89] = 0.0;
   out_6813480799754656653[90] = 0.0;
   out_6813480799754656653[91] = 0.0;
   out_6813480799754656653[92] = 0.0;
   out_6813480799754656653[93] = 0.0;
   out_6813480799754656653[94] = 0.0;
   out_6813480799754656653[95] = 1.0;
   out_6813480799754656653[96] = 0.0;
   out_6813480799754656653[97] = 0.0;
   out_6813480799754656653[98] = 0.0;
   out_6813480799754656653[99] = 0.0;
   out_6813480799754656653[100] = 0.0;
   out_6813480799754656653[101] = 0.0;
   out_6813480799754656653[102] = 0.0;
   out_6813480799754656653[103] = 0.0;
   out_6813480799754656653[104] = 0.0;
   out_6813480799754656653[105] = 0.0;
   out_6813480799754656653[106] = 0.0;
   out_6813480799754656653[107] = 0.0;
   out_6813480799754656653[108] = 0.0;
   out_6813480799754656653[109] = 0.0;
   out_6813480799754656653[110] = 0.0;
   out_6813480799754656653[111] = 0.0;
   out_6813480799754656653[112] = 0.0;
   out_6813480799754656653[113] = 0.0;
   out_6813480799754656653[114] = 1.0;
   out_6813480799754656653[115] = 0.0;
   out_6813480799754656653[116] = 0.0;
   out_6813480799754656653[117] = 0.0;
   out_6813480799754656653[118] = 0.0;
   out_6813480799754656653[119] = 0.0;
   out_6813480799754656653[120] = 0.0;
   out_6813480799754656653[121] = 0.0;
   out_6813480799754656653[122] = 0.0;
   out_6813480799754656653[123] = 0.0;
   out_6813480799754656653[124] = 0.0;
   out_6813480799754656653[125] = 0.0;
   out_6813480799754656653[126] = 0.0;
   out_6813480799754656653[127] = 0.0;
   out_6813480799754656653[128] = 0.0;
   out_6813480799754656653[129] = 0.0;
   out_6813480799754656653[130] = 0.0;
   out_6813480799754656653[131] = 0.0;
   out_6813480799754656653[132] = 0.0;
   out_6813480799754656653[133] = 1.0;
   out_6813480799754656653[134] = 0.0;
   out_6813480799754656653[135] = 0.0;
   out_6813480799754656653[136] = 0.0;
   out_6813480799754656653[137] = 0.0;
   out_6813480799754656653[138] = 0.0;
   out_6813480799754656653[139] = 0.0;
   out_6813480799754656653[140] = 0.0;
   out_6813480799754656653[141] = 0.0;
   out_6813480799754656653[142] = 0.0;
   out_6813480799754656653[143] = 0.0;
   out_6813480799754656653[144] = 0.0;
   out_6813480799754656653[145] = 0.0;
   out_6813480799754656653[146] = 0.0;
   out_6813480799754656653[147] = 0.0;
   out_6813480799754656653[148] = 0.0;
   out_6813480799754656653[149] = 0.0;
   out_6813480799754656653[150] = 0.0;
   out_6813480799754656653[151] = 0.0;
   out_6813480799754656653[152] = 1.0;
   out_6813480799754656653[153] = 0.0;
   out_6813480799754656653[154] = 0.0;
   out_6813480799754656653[155] = 0.0;
   out_6813480799754656653[156] = 0.0;
   out_6813480799754656653[157] = 0.0;
   out_6813480799754656653[158] = 0.0;
   out_6813480799754656653[159] = 0.0;
   out_6813480799754656653[160] = 0.0;
   out_6813480799754656653[161] = 0.0;
   out_6813480799754656653[162] = 0.0;
   out_6813480799754656653[163] = 0.0;
   out_6813480799754656653[164] = 0.0;
   out_6813480799754656653[165] = 0.0;
   out_6813480799754656653[166] = 0.0;
   out_6813480799754656653[167] = 0.0;
   out_6813480799754656653[168] = 0.0;
   out_6813480799754656653[169] = 0.0;
   out_6813480799754656653[170] = 0.0;
   out_6813480799754656653[171] = 1.0;
   out_6813480799754656653[172] = 0.0;
   out_6813480799754656653[173] = 0.0;
   out_6813480799754656653[174] = 0.0;
   out_6813480799754656653[175] = 0.0;
   out_6813480799754656653[176] = 0.0;
   out_6813480799754656653[177] = 0.0;
   out_6813480799754656653[178] = 0.0;
   out_6813480799754656653[179] = 0.0;
   out_6813480799754656653[180] = 0.0;
   out_6813480799754656653[181] = 0.0;
   out_6813480799754656653[182] = 0.0;
   out_6813480799754656653[183] = 0.0;
   out_6813480799754656653[184] = 0.0;
   out_6813480799754656653[185] = 0.0;
   out_6813480799754656653[186] = 0.0;
   out_6813480799754656653[187] = 0.0;
   out_6813480799754656653[188] = 0.0;
   out_6813480799754656653[189] = 0.0;
   out_6813480799754656653[190] = 1.0;
   out_6813480799754656653[191] = 0.0;
   out_6813480799754656653[192] = 0.0;
   out_6813480799754656653[193] = 0.0;
   out_6813480799754656653[194] = 0.0;
   out_6813480799754656653[195] = 0.0;
   out_6813480799754656653[196] = 0.0;
   out_6813480799754656653[197] = 0.0;
   out_6813480799754656653[198] = 0.0;
   out_6813480799754656653[199] = 0.0;
   out_6813480799754656653[200] = 0.0;
   out_6813480799754656653[201] = 0.0;
   out_6813480799754656653[202] = 0.0;
   out_6813480799754656653[203] = 0.0;
   out_6813480799754656653[204] = 0.0;
   out_6813480799754656653[205] = 0.0;
   out_6813480799754656653[206] = 0.0;
   out_6813480799754656653[207] = 0.0;
   out_6813480799754656653[208] = 0.0;
   out_6813480799754656653[209] = 1.0;
   out_6813480799754656653[210] = 0.0;
   out_6813480799754656653[211] = 0.0;
   out_6813480799754656653[212] = 0.0;
   out_6813480799754656653[213] = 0.0;
   out_6813480799754656653[214] = 0.0;
   out_6813480799754656653[215] = 0.0;
   out_6813480799754656653[216] = 0.0;
   out_6813480799754656653[217] = 0.0;
   out_6813480799754656653[218] = 0.0;
   out_6813480799754656653[219] = 0.0;
   out_6813480799754656653[220] = 0.0;
   out_6813480799754656653[221] = 0.0;
   out_6813480799754656653[222] = 0.0;
   out_6813480799754656653[223] = 0.0;
   out_6813480799754656653[224] = 0.0;
   out_6813480799754656653[225] = 0.0;
   out_6813480799754656653[226] = 0.0;
   out_6813480799754656653[227] = 0.0;
   out_6813480799754656653[228] = 1.0;
   out_6813480799754656653[229] = 0.0;
   out_6813480799754656653[230] = 0.0;
   out_6813480799754656653[231] = 0.0;
   out_6813480799754656653[232] = 0.0;
   out_6813480799754656653[233] = 0.0;
   out_6813480799754656653[234] = 0.0;
   out_6813480799754656653[235] = 0.0;
   out_6813480799754656653[236] = 0.0;
   out_6813480799754656653[237] = 0.0;
   out_6813480799754656653[238] = 0.0;
   out_6813480799754656653[239] = 0.0;
   out_6813480799754656653[240] = 0.0;
   out_6813480799754656653[241] = 0.0;
   out_6813480799754656653[242] = 0.0;
   out_6813480799754656653[243] = 0.0;
   out_6813480799754656653[244] = 0.0;
   out_6813480799754656653[245] = 0.0;
   out_6813480799754656653[246] = 0.0;
   out_6813480799754656653[247] = 1.0;
   out_6813480799754656653[248] = 0.0;
   out_6813480799754656653[249] = 0.0;
   out_6813480799754656653[250] = 0.0;
   out_6813480799754656653[251] = 0.0;
   out_6813480799754656653[252] = 0.0;
   out_6813480799754656653[253] = 0.0;
   out_6813480799754656653[254] = 0.0;
   out_6813480799754656653[255] = 0.0;
   out_6813480799754656653[256] = 0.0;
   out_6813480799754656653[257] = 0.0;
   out_6813480799754656653[258] = 0.0;
   out_6813480799754656653[259] = 0.0;
   out_6813480799754656653[260] = 0.0;
   out_6813480799754656653[261] = 0.0;
   out_6813480799754656653[262] = 0.0;
   out_6813480799754656653[263] = 0.0;
   out_6813480799754656653[264] = 0.0;
   out_6813480799754656653[265] = 0.0;
   out_6813480799754656653[266] = 1.0;
   out_6813480799754656653[267] = 0.0;
   out_6813480799754656653[268] = 0.0;
   out_6813480799754656653[269] = 0.0;
   out_6813480799754656653[270] = 0.0;
   out_6813480799754656653[271] = 0.0;
   out_6813480799754656653[272] = 0.0;
   out_6813480799754656653[273] = 0.0;
   out_6813480799754656653[274] = 0.0;
   out_6813480799754656653[275] = 0.0;
   out_6813480799754656653[276] = 0.0;
   out_6813480799754656653[277] = 0.0;
   out_6813480799754656653[278] = 0.0;
   out_6813480799754656653[279] = 0.0;
   out_6813480799754656653[280] = 0.0;
   out_6813480799754656653[281] = 0.0;
   out_6813480799754656653[282] = 0.0;
   out_6813480799754656653[283] = 0.0;
   out_6813480799754656653[284] = 0.0;
   out_6813480799754656653[285] = 1.0;
   out_6813480799754656653[286] = 0.0;
   out_6813480799754656653[287] = 0.0;
   out_6813480799754656653[288] = 0.0;
   out_6813480799754656653[289] = 0.0;
   out_6813480799754656653[290] = 0.0;
   out_6813480799754656653[291] = 0.0;
   out_6813480799754656653[292] = 0.0;
   out_6813480799754656653[293] = 0.0;
   out_6813480799754656653[294] = 0.0;
   out_6813480799754656653[295] = 0.0;
   out_6813480799754656653[296] = 0.0;
   out_6813480799754656653[297] = 0.0;
   out_6813480799754656653[298] = 0.0;
   out_6813480799754656653[299] = 0.0;
   out_6813480799754656653[300] = 0.0;
   out_6813480799754656653[301] = 0.0;
   out_6813480799754656653[302] = 0.0;
   out_6813480799754656653[303] = 0.0;
   out_6813480799754656653[304] = 1.0;
   out_6813480799754656653[305] = 0.0;
   out_6813480799754656653[306] = 0.0;
   out_6813480799754656653[307] = 0.0;
   out_6813480799754656653[308] = 0.0;
   out_6813480799754656653[309] = 0.0;
   out_6813480799754656653[310] = 0.0;
   out_6813480799754656653[311] = 0.0;
   out_6813480799754656653[312] = 0.0;
   out_6813480799754656653[313] = 0.0;
   out_6813480799754656653[314] = 0.0;
   out_6813480799754656653[315] = 0.0;
   out_6813480799754656653[316] = 0.0;
   out_6813480799754656653[317] = 0.0;
   out_6813480799754656653[318] = 0.0;
   out_6813480799754656653[319] = 0.0;
   out_6813480799754656653[320] = 0.0;
   out_6813480799754656653[321] = 0.0;
   out_6813480799754656653[322] = 0.0;
   out_6813480799754656653[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_7668001848431592148) {
   out_7668001848431592148[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_7668001848431592148[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_7668001848431592148[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_7668001848431592148[3] = dt*state[12] + state[3];
   out_7668001848431592148[4] = dt*state[13] + state[4];
   out_7668001848431592148[5] = dt*state[14] + state[5];
   out_7668001848431592148[6] = state[6];
   out_7668001848431592148[7] = state[7];
   out_7668001848431592148[8] = state[8];
   out_7668001848431592148[9] = state[9];
   out_7668001848431592148[10] = state[10];
   out_7668001848431592148[11] = state[11];
   out_7668001848431592148[12] = state[12];
   out_7668001848431592148[13] = state[13];
   out_7668001848431592148[14] = state[14];
   out_7668001848431592148[15] = state[15];
   out_7668001848431592148[16] = state[16];
   out_7668001848431592148[17] = state[17];
}
void F_fun(double *state, double dt, double *out_6359455112014411434) {
   out_6359455112014411434[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6359455112014411434[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6359455112014411434[2] = 0;
   out_6359455112014411434[3] = 0;
   out_6359455112014411434[4] = 0;
   out_6359455112014411434[5] = 0;
   out_6359455112014411434[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6359455112014411434[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6359455112014411434[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6359455112014411434[9] = 0;
   out_6359455112014411434[10] = 0;
   out_6359455112014411434[11] = 0;
   out_6359455112014411434[12] = 0;
   out_6359455112014411434[13] = 0;
   out_6359455112014411434[14] = 0;
   out_6359455112014411434[15] = 0;
   out_6359455112014411434[16] = 0;
   out_6359455112014411434[17] = 0;
   out_6359455112014411434[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_6359455112014411434[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_6359455112014411434[20] = 0;
   out_6359455112014411434[21] = 0;
   out_6359455112014411434[22] = 0;
   out_6359455112014411434[23] = 0;
   out_6359455112014411434[24] = 0;
   out_6359455112014411434[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_6359455112014411434[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_6359455112014411434[27] = 0;
   out_6359455112014411434[28] = 0;
   out_6359455112014411434[29] = 0;
   out_6359455112014411434[30] = 0;
   out_6359455112014411434[31] = 0;
   out_6359455112014411434[32] = 0;
   out_6359455112014411434[33] = 0;
   out_6359455112014411434[34] = 0;
   out_6359455112014411434[35] = 0;
   out_6359455112014411434[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6359455112014411434[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6359455112014411434[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6359455112014411434[39] = 0;
   out_6359455112014411434[40] = 0;
   out_6359455112014411434[41] = 0;
   out_6359455112014411434[42] = 0;
   out_6359455112014411434[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6359455112014411434[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6359455112014411434[45] = 0;
   out_6359455112014411434[46] = 0;
   out_6359455112014411434[47] = 0;
   out_6359455112014411434[48] = 0;
   out_6359455112014411434[49] = 0;
   out_6359455112014411434[50] = 0;
   out_6359455112014411434[51] = 0;
   out_6359455112014411434[52] = 0;
   out_6359455112014411434[53] = 0;
   out_6359455112014411434[54] = 0;
   out_6359455112014411434[55] = 0;
   out_6359455112014411434[56] = 0;
   out_6359455112014411434[57] = 1;
   out_6359455112014411434[58] = 0;
   out_6359455112014411434[59] = 0;
   out_6359455112014411434[60] = 0;
   out_6359455112014411434[61] = 0;
   out_6359455112014411434[62] = 0;
   out_6359455112014411434[63] = 0;
   out_6359455112014411434[64] = 0;
   out_6359455112014411434[65] = 0;
   out_6359455112014411434[66] = dt;
   out_6359455112014411434[67] = 0;
   out_6359455112014411434[68] = 0;
   out_6359455112014411434[69] = 0;
   out_6359455112014411434[70] = 0;
   out_6359455112014411434[71] = 0;
   out_6359455112014411434[72] = 0;
   out_6359455112014411434[73] = 0;
   out_6359455112014411434[74] = 0;
   out_6359455112014411434[75] = 0;
   out_6359455112014411434[76] = 1;
   out_6359455112014411434[77] = 0;
   out_6359455112014411434[78] = 0;
   out_6359455112014411434[79] = 0;
   out_6359455112014411434[80] = 0;
   out_6359455112014411434[81] = 0;
   out_6359455112014411434[82] = 0;
   out_6359455112014411434[83] = 0;
   out_6359455112014411434[84] = 0;
   out_6359455112014411434[85] = dt;
   out_6359455112014411434[86] = 0;
   out_6359455112014411434[87] = 0;
   out_6359455112014411434[88] = 0;
   out_6359455112014411434[89] = 0;
   out_6359455112014411434[90] = 0;
   out_6359455112014411434[91] = 0;
   out_6359455112014411434[92] = 0;
   out_6359455112014411434[93] = 0;
   out_6359455112014411434[94] = 0;
   out_6359455112014411434[95] = 1;
   out_6359455112014411434[96] = 0;
   out_6359455112014411434[97] = 0;
   out_6359455112014411434[98] = 0;
   out_6359455112014411434[99] = 0;
   out_6359455112014411434[100] = 0;
   out_6359455112014411434[101] = 0;
   out_6359455112014411434[102] = 0;
   out_6359455112014411434[103] = 0;
   out_6359455112014411434[104] = dt;
   out_6359455112014411434[105] = 0;
   out_6359455112014411434[106] = 0;
   out_6359455112014411434[107] = 0;
   out_6359455112014411434[108] = 0;
   out_6359455112014411434[109] = 0;
   out_6359455112014411434[110] = 0;
   out_6359455112014411434[111] = 0;
   out_6359455112014411434[112] = 0;
   out_6359455112014411434[113] = 0;
   out_6359455112014411434[114] = 1;
   out_6359455112014411434[115] = 0;
   out_6359455112014411434[116] = 0;
   out_6359455112014411434[117] = 0;
   out_6359455112014411434[118] = 0;
   out_6359455112014411434[119] = 0;
   out_6359455112014411434[120] = 0;
   out_6359455112014411434[121] = 0;
   out_6359455112014411434[122] = 0;
   out_6359455112014411434[123] = 0;
   out_6359455112014411434[124] = 0;
   out_6359455112014411434[125] = 0;
   out_6359455112014411434[126] = 0;
   out_6359455112014411434[127] = 0;
   out_6359455112014411434[128] = 0;
   out_6359455112014411434[129] = 0;
   out_6359455112014411434[130] = 0;
   out_6359455112014411434[131] = 0;
   out_6359455112014411434[132] = 0;
   out_6359455112014411434[133] = 1;
   out_6359455112014411434[134] = 0;
   out_6359455112014411434[135] = 0;
   out_6359455112014411434[136] = 0;
   out_6359455112014411434[137] = 0;
   out_6359455112014411434[138] = 0;
   out_6359455112014411434[139] = 0;
   out_6359455112014411434[140] = 0;
   out_6359455112014411434[141] = 0;
   out_6359455112014411434[142] = 0;
   out_6359455112014411434[143] = 0;
   out_6359455112014411434[144] = 0;
   out_6359455112014411434[145] = 0;
   out_6359455112014411434[146] = 0;
   out_6359455112014411434[147] = 0;
   out_6359455112014411434[148] = 0;
   out_6359455112014411434[149] = 0;
   out_6359455112014411434[150] = 0;
   out_6359455112014411434[151] = 0;
   out_6359455112014411434[152] = 1;
   out_6359455112014411434[153] = 0;
   out_6359455112014411434[154] = 0;
   out_6359455112014411434[155] = 0;
   out_6359455112014411434[156] = 0;
   out_6359455112014411434[157] = 0;
   out_6359455112014411434[158] = 0;
   out_6359455112014411434[159] = 0;
   out_6359455112014411434[160] = 0;
   out_6359455112014411434[161] = 0;
   out_6359455112014411434[162] = 0;
   out_6359455112014411434[163] = 0;
   out_6359455112014411434[164] = 0;
   out_6359455112014411434[165] = 0;
   out_6359455112014411434[166] = 0;
   out_6359455112014411434[167] = 0;
   out_6359455112014411434[168] = 0;
   out_6359455112014411434[169] = 0;
   out_6359455112014411434[170] = 0;
   out_6359455112014411434[171] = 1;
   out_6359455112014411434[172] = 0;
   out_6359455112014411434[173] = 0;
   out_6359455112014411434[174] = 0;
   out_6359455112014411434[175] = 0;
   out_6359455112014411434[176] = 0;
   out_6359455112014411434[177] = 0;
   out_6359455112014411434[178] = 0;
   out_6359455112014411434[179] = 0;
   out_6359455112014411434[180] = 0;
   out_6359455112014411434[181] = 0;
   out_6359455112014411434[182] = 0;
   out_6359455112014411434[183] = 0;
   out_6359455112014411434[184] = 0;
   out_6359455112014411434[185] = 0;
   out_6359455112014411434[186] = 0;
   out_6359455112014411434[187] = 0;
   out_6359455112014411434[188] = 0;
   out_6359455112014411434[189] = 0;
   out_6359455112014411434[190] = 1;
   out_6359455112014411434[191] = 0;
   out_6359455112014411434[192] = 0;
   out_6359455112014411434[193] = 0;
   out_6359455112014411434[194] = 0;
   out_6359455112014411434[195] = 0;
   out_6359455112014411434[196] = 0;
   out_6359455112014411434[197] = 0;
   out_6359455112014411434[198] = 0;
   out_6359455112014411434[199] = 0;
   out_6359455112014411434[200] = 0;
   out_6359455112014411434[201] = 0;
   out_6359455112014411434[202] = 0;
   out_6359455112014411434[203] = 0;
   out_6359455112014411434[204] = 0;
   out_6359455112014411434[205] = 0;
   out_6359455112014411434[206] = 0;
   out_6359455112014411434[207] = 0;
   out_6359455112014411434[208] = 0;
   out_6359455112014411434[209] = 1;
   out_6359455112014411434[210] = 0;
   out_6359455112014411434[211] = 0;
   out_6359455112014411434[212] = 0;
   out_6359455112014411434[213] = 0;
   out_6359455112014411434[214] = 0;
   out_6359455112014411434[215] = 0;
   out_6359455112014411434[216] = 0;
   out_6359455112014411434[217] = 0;
   out_6359455112014411434[218] = 0;
   out_6359455112014411434[219] = 0;
   out_6359455112014411434[220] = 0;
   out_6359455112014411434[221] = 0;
   out_6359455112014411434[222] = 0;
   out_6359455112014411434[223] = 0;
   out_6359455112014411434[224] = 0;
   out_6359455112014411434[225] = 0;
   out_6359455112014411434[226] = 0;
   out_6359455112014411434[227] = 0;
   out_6359455112014411434[228] = 1;
   out_6359455112014411434[229] = 0;
   out_6359455112014411434[230] = 0;
   out_6359455112014411434[231] = 0;
   out_6359455112014411434[232] = 0;
   out_6359455112014411434[233] = 0;
   out_6359455112014411434[234] = 0;
   out_6359455112014411434[235] = 0;
   out_6359455112014411434[236] = 0;
   out_6359455112014411434[237] = 0;
   out_6359455112014411434[238] = 0;
   out_6359455112014411434[239] = 0;
   out_6359455112014411434[240] = 0;
   out_6359455112014411434[241] = 0;
   out_6359455112014411434[242] = 0;
   out_6359455112014411434[243] = 0;
   out_6359455112014411434[244] = 0;
   out_6359455112014411434[245] = 0;
   out_6359455112014411434[246] = 0;
   out_6359455112014411434[247] = 1;
   out_6359455112014411434[248] = 0;
   out_6359455112014411434[249] = 0;
   out_6359455112014411434[250] = 0;
   out_6359455112014411434[251] = 0;
   out_6359455112014411434[252] = 0;
   out_6359455112014411434[253] = 0;
   out_6359455112014411434[254] = 0;
   out_6359455112014411434[255] = 0;
   out_6359455112014411434[256] = 0;
   out_6359455112014411434[257] = 0;
   out_6359455112014411434[258] = 0;
   out_6359455112014411434[259] = 0;
   out_6359455112014411434[260] = 0;
   out_6359455112014411434[261] = 0;
   out_6359455112014411434[262] = 0;
   out_6359455112014411434[263] = 0;
   out_6359455112014411434[264] = 0;
   out_6359455112014411434[265] = 0;
   out_6359455112014411434[266] = 1;
   out_6359455112014411434[267] = 0;
   out_6359455112014411434[268] = 0;
   out_6359455112014411434[269] = 0;
   out_6359455112014411434[270] = 0;
   out_6359455112014411434[271] = 0;
   out_6359455112014411434[272] = 0;
   out_6359455112014411434[273] = 0;
   out_6359455112014411434[274] = 0;
   out_6359455112014411434[275] = 0;
   out_6359455112014411434[276] = 0;
   out_6359455112014411434[277] = 0;
   out_6359455112014411434[278] = 0;
   out_6359455112014411434[279] = 0;
   out_6359455112014411434[280] = 0;
   out_6359455112014411434[281] = 0;
   out_6359455112014411434[282] = 0;
   out_6359455112014411434[283] = 0;
   out_6359455112014411434[284] = 0;
   out_6359455112014411434[285] = 1;
   out_6359455112014411434[286] = 0;
   out_6359455112014411434[287] = 0;
   out_6359455112014411434[288] = 0;
   out_6359455112014411434[289] = 0;
   out_6359455112014411434[290] = 0;
   out_6359455112014411434[291] = 0;
   out_6359455112014411434[292] = 0;
   out_6359455112014411434[293] = 0;
   out_6359455112014411434[294] = 0;
   out_6359455112014411434[295] = 0;
   out_6359455112014411434[296] = 0;
   out_6359455112014411434[297] = 0;
   out_6359455112014411434[298] = 0;
   out_6359455112014411434[299] = 0;
   out_6359455112014411434[300] = 0;
   out_6359455112014411434[301] = 0;
   out_6359455112014411434[302] = 0;
   out_6359455112014411434[303] = 0;
   out_6359455112014411434[304] = 1;
   out_6359455112014411434[305] = 0;
   out_6359455112014411434[306] = 0;
   out_6359455112014411434[307] = 0;
   out_6359455112014411434[308] = 0;
   out_6359455112014411434[309] = 0;
   out_6359455112014411434[310] = 0;
   out_6359455112014411434[311] = 0;
   out_6359455112014411434[312] = 0;
   out_6359455112014411434[313] = 0;
   out_6359455112014411434[314] = 0;
   out_6359455112014411434[315] = 0;
   out_6359455112014411434[316] = 0;
   out_6359455112014411434[317] = 0;
   out_6359455112014411434[318] = 0;
   out_6359455112014411434[319] = 0;
   out_6359455112014411434[320] = 0;
   out_6359455112014411434[321] = 0;
   out_6359455112014411434[322] = 0;
   out_6359455112014411434[323] = 1;
}
void h_4(double *state, double *unused, double *out_6396964554167135976) {
   out_6396964554167135976[0] = state[6] + state[9];
   out_6396964554167135976[1] = state[7] + state[10];
   out_6396964554167135976[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_2130880866303164689) {
   out_2130880866303164689[0] = 0;
   out_2130880866303164689[1] = 0;
   out_2130880866303164689[2] = 0;
   out_2130880866303164689[3] = 0;
   out_2130880866303164689[4] = 0;
   out_2130880866303164689[5] = 0;
   out_2130880866303164689[6] = 1;
   out_2130880866303164689[7] = 0;
   out_2130880866303164689[8] = 0;
   out_2130880866303164689[9] = 1;
   out_2130880866303164689[10] = 0;
   out_2130880866303164689[11] = 0;
   out_2130880866303164689[12] = 0;
   out_2130880866303164689[13] = 0;
   out_2130880866303164689[14] = 0;
   out_2130880866303164689[15] = 0;
   out_2130880866303164689[16] = 0;
   out_2130880866303164689[17] = 0;
   out_2130880866303164689[18] = 0;
   out_2130880866303164689[19] = 0;
   out_2130880866303164689[20] = 0;
   out_2130880866303164689[21] = 0;
   out_2130880866303164689[22] = 0;
   out_2130880866303164689[23] = 0;
   out_2130880866303164689[24] = 0;
   out_2130880866303164689[25] = 1;
   out_2130880866303164689[26] = 0;
   out_2130880866303164689[27] = 0;
   out_2130880866303164689[28] = 1;
   out_2130880866303164689[29] = 0;
   out_2130880866303164689[30] = 0;
   out_2130880866303164689[31] = 0;
   out_2130880866303164689[32] = 0;
   out_2130880866303164689[33] = 0;
   out_2130880866303164689[34] = 0;
   out_2130880866303164689[35] = 0;
   out_2130880866303164689[36] = 0;
   out_2130880866303164689[37] = 0;
   out_2130880866303164689[38] = 0;
   out_2130880866303164689[39] = 0;
   out_2130880866303164689[40] = 0;
   out_2130880866303164689[41] = 0;
   out_2130880866303164689[42] = 0;
   out_2130880866303164689[43] = 0;
   out_2130880866303164689[44] = 1;
   out_2130880866303164689[45] = 0;
   out_2130880866303164689[46] = 0;
   out_2130880866303164689[47] = 1;
   out_2130880866303164689[48] = 0;
   out_2130880866303164689[49] = 0;
   out_2130880866303164689[50] = 0;
   out_2130880866303164689[51] = 0;
   out_2130880866303164689[52] = 0;
   out_2130880866303164689[53] = 0;
}
void h_10(double *state, double *unused, double *out_6118498189227468590) {
   out_6118498189227468590[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_6118498189227468590[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_6118498189227468590[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_3790834448149329816) {
   out_3790834448149329816[0] = 0;
   out_3790834448149329816[1] = 9.8100000000000005*cos(state[1]);
   out_3790834448149329816[2] = 0;
   out_3790834448149329816[3] = 0;
   out_3790834448149329816[4] = -state[8];
   out_3790834448149329816[5] = state[7];
   out_3790834448149329816[6] = 0;
   out_3790834448149329816[7] = state[5];
   out_3790834448149329816[8] = -state[4];
   out_3790834448149329816[9] = 0;
   out_3790834448149329816[10] = 0;
   out_3790834448149329816[11] = 0;
   out_3790834448149329816[12] = 1;
   out_3790834448149329816[13] = 0;
   out_3790834448149329816[14] = 0;
   out_3790834448149329816[15] = 1;
   out_3790834448149329816[16] = 0;
   out_3790834448149329816[17] = 0;
   out_3790834448149329816[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_3790834448149329816[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_3790834448149329816[20] = 0;
   out_3790834448149329816[21] = state[8];
   out_3790834448149329816[22] = 0;
   out_3790834448149329816[23] = -state[6];
   out_3790834448149329816[24] = -state[5];
   out_3790834448149329816[25] = 0;
   out_3790834448149329816[26] = state[3];
   out_3790834448149329816[27] = 0;
   out_3790834448149329816[28] = 0;
   out_3790834448149329816[29] = 0;
   out_3790834448149329816[30] = 0;
   out_3790834448149329816[31] = 1;
   out_3790834448149329816[32] = 0;
   out_3790834448149329816[33] = 0;
   out_3790834448149329816[34] = 1;
   out_3790834448149329816[35] = 0;
   out_3790834448149329816[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_3790834448149329816[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_3790834448149329816[38] = 0;
   out_3790834448149329816[39] = -state[7];
   out_3790834448149329816[40] = state[6];
   out_3790834448149329816[41] = 0;
   out_3790834448149329816[42] = state[4];
   out_3790834448149329816[43] = -state[3];
   out_3790834448149329816[44] = 0;
   out_3790834448149329816[45] = 0;
   out_3790834448149329816[46] = 0;
   out_3790834448149329816[47] = 0;
   out_3790834448149329816[48] = 0;
   out_3790834448149329816[49] = 0;
   out_3790834448149329816[50] = 1;
   out_3790834448149329816[51] = 0;
   out_3790834448149329816[52] = 0;
   out_3790834448149329816[53] = 1;
}
void h_13(double *state, double *unused, double *out_8662195490701305961) {
   out_8662195490701305961[0] = state[3];
   out_8662195490701305961[1] = state[4];
   out_8662195490701305961[2] = state[5];
}
void H_13(double *state, double *unused, double *out_1081392959029168112) {
   out_1081392959029168112[0] = 0;
   out_1081392959029168112[1] = 0;
   out_1081392959029168112[2] = 0;
   out_1081392959029168112[3] = 1;
   out_1081392959029168112[4] = 0;
   out_1081392959029168112[5] = 0;
   out_1081392959029168112[6] = 0;
   out_1081392959029168112[7] = 0;
   out_1081392959029168112[8] = 0;
   out_1081392959029168112[9] = 0;
   out_1081392959029168112[10] = 0;
   out_1081392959029168112[11] = 0;
   out_1081392959029168112[12] = 0;
   out_1081392959029168112[13] = 0;
   out_1081392959029168112[14] = 0;
   out_1081392959029168112[15] = 0;
   out_1081392959029168112[16] = 0;
   out_1081392959029168112[17] = 0;
   out_1081392959029168112[18] = 0;
   out_1081392959029168112[19] = 0;
   out_1081392959029168112[20] = 0;
   out_1081392959029168112[21] = 0;
   out_1081392959029168112[22] = 1;
   out_1081392959029168112[23] = 0;
   out_1081392959029168112[24] = 0;
   out_1081392959029168112[25] = 0;
   out_1081392959029168112[26] = 0;
   out_1081392959029168112[27] = 0;
   out_1081392959029168112[28] = 0;
   out_1081392959029168112[29] = 0;
   out_1081392959029168112[30] = 0;
   out_1081392959029168112[31] = 0;
   out_1081392959029168112[32] = 0;
   out_1081392959029168112[33] = 0;
   out_1081392959029168112[34] = 0;
   out_1081392959029168112[35] = 0;
   out_1081392959029168112[36] = 0;
   out_1081392959029168112[37] = 0;
   out_1081392959029168112[38] = 0;
   out_1081392959029168112[39] = 0;
   out_1081392959029168112[40] = 0;
   out_1081392959029168112[41] = 1;
   out_1081392959029168112[42] = 0;
   out_1081392959029168112[43] = 0;
   out_1081392959029168112[44] = 0;
   out_1081392959029168112[45] = 0;
   out_1081392959029168112[46] = 0;
   out_1081392959029168112[47] = 0;
   out_1081392959029168112[48] = 0;
   out_1081392959029168112[49] = 0;
   out_1081392959029168112[50] = 0;
   out_1081392959029168112[51] = 0;
   out_1081392959029168112[52] = 0;
   out_1081392959029168112[53] = 0;
}
void h_14(double *state, double *unused, double *out_6562021725077403942) {
   out_6562021725077403942[0] = state[6];
   out_6562021725077403942[1] = state[7];
   out_6562021725077403942[2] = state[8];
}
void H_14(double *state, double *unused, double *out_5213669298598536985) {
   out_5213669298598536985[0] = 0;
   out_5213669298598536985[1] = 0;
   out_5213669298598536985[2] = 0;
   out_5213669298598536985[3] = 0;
   out_5213669298598536985[4] = 0;
   out_5213669298598536985[5] = 0;
   out_5213669298598536985[6] = 1;
   out_5213669298598536985[7] = 0;
   out_5213669298598536985[8] = 0;
   out_5213669298598536985[9] = 0;
   out_5213669298598536985[10] = 0;
   out_5213669298598536985[11] = 0;
   out_5213669298598536985[12] = 0;
   out_5213669298598536985[13] = 0;
   out_5213669298598536985[14] = 0;
   out_5213669298598536985[15] = 0;
   out_5213669298598536985[16] = 0;
   out_5213669298598536985[17] = 0;
   out_5213669298598536985[18] = 0;
   out_5213669298598536985[19] = 0;
   out_5213669298598536985[20] = 0;
   out_5213669298598536985[21] = 0;
   out_5213669298598536985[22] = 0;
   out_5213669298598536985[23] = 0;
   out_5213669298598536985[24] = 0;
   out_5213669298598536985[25] = 1;
   out_5213669298598536985[26] = 0;
   out_5213669298598536985[27] = 0;
   out_5213669298598536985[28] = 0;
   out_5213669298598536985[29] = 0;
   out_5213669298598536985[30] = 0;
   out_5213669298598536985[31] = 0;
   out_5213669298598536985[32] = 0;
   out_5213669298598536985[33] = 0;
   out_5213669298598536985[34] = 0;
   out_5213669298598536985[35] = 0;
   out_5213669298598536985[36] = 0;
   out_5213669298598536985[37] = 0;
   out_5213669298598536985[38] = 0;
   out_5213669298598536985[39] = 0;
   out_5213669298598536985[40] = 0;
   out_5213669298598536985[41] = 0;
   out_5213669298598536985[42] = 0;
   out_5213669298598536985[43] = 0;
   out_5213669298598536985[44] = 1;
   out_5213669298598536985[45] = 0;
   out_5213669298598536985[46] = 0;
   out_5213669298598536985[47] = 0;
   out_5213669298598536985[48] = 0;
   out_5213669298598536985[49] = 0;
   out_5213669298598536985[50] = 0;
   out_5213669298598536985[51] = 0;
   out_5213669298598536985[52] = 0;
   out_5213669298598536985[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_2074355473587177947) {
  err_fun(nom_x, delta_x, out_2074355473587177947);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_8479713805919659249) {
  inv_err_fun(nom_x, true_x, out_8479713805919659249);
}
void pose_H_mod_fun(double *state, double *out_6813480799754656653) {
  H_mod_fun(state, out_6813480799754656653);
}
void pose_f_fun(double *state, double dt, double *out_7668001848431592148) {
  f_fun(state,  dt, out_7668001848431592148);
}
void pose_F_fun(double *state, double dt, double *out_6359455112014411434) {
  F_fun(state,  dt, out_6359455112014411434);
}
void pose_h_4(double *state, double *unused, double *out_6396964554167135976) {
  h_4(state, unused, out_6396964554167135976);
}
void pose_H_4(double *state, double *unused, double *out_2130880866303164689) {
  H_4(state, unused, out_2130880866303164689);
}
void pose_h_10(double *state, double *unused, double *out_6118498189227468590) {
  h_10(state, unused, out_6118498189227468590);
}
void pose_H_10(double *state, double *unused, double *out_3790834448149329816) {
  H_10(state, unused, out_3790834448149329816);
}
void pose_h_13(double *state, double *unused, double *out_8662195490701305961) {
  h_13(state, unused, out_8662195490701305961);
}
void pose_H_13(double *state, double *unused, double *out_1081392959029168112) {
  H_13(state, unused, out_1081392959029168112);
}
void pose_h_14(double *state, double *unused, double *out_6562021725077403942) {
  h_14(state, unused, out_6562021725077403942);
}
void pose_H_14(double *state, double *unused, double *out_5213669298598536985) {
  H_14(state, unused, out_5213669298598536985);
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
