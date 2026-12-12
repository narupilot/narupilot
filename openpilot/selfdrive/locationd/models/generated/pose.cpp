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
void err_fun(double *nom_x, double *delta_x, double *out_7566785040773826231) {
   out_7566785040773826231[0] = delta_x[0] + nom_x[0];
   out_7566785040773826231[1] = delta_x[1] + nom_x[1];
   out_7566785040773826231[2] = delta_x[2] + nom_x[2];
   out_7566785040773826231[3] = delta_x[3] + nom_x[3];
   out_7566785040773826231[4] = delta_x[4] + nom_x[4];
   out_7566785040773826231[5] = delta_x[5] + nom_x[5];
   out_7566785040773826231[6] = delta_x[6] + nom_x[6];
   out_7566785040773826231[7] = delta_x[7] + nom_x[7];
   out_7566785040773826231[8] = delta_x[8] + nom_x[8];
   out_7566785040773826231[9] = delta_x[9] + nom_x[9];
   out_7566785040773826231[10] = delta_x[10] + nom_x[10];
   out_7566785040773826231[11] = delta_x[11] + nom_x[11];
   out_7566785040773826231[12] = delta_x[12] + nom_x[12];
   out_7566785040773826231[13] = delta_x[13] + nom_x[13];
   out_7566785040773826231[14] = delta_x[14] + nom_x[14];
   out_7566785040773826231[15] = delta_x[15] + nom_x[15];
   out_7566785040773826231[16] = delta_x[16] + nom_x[16];
   out_7566785040773826231[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_1826844359417866480) {
   out_1826844359417866480[0] = -nom_x[0] + true_x[0];
   out_1826844359417866480[1] = -nom_x[1] + true_x[1];
   out_1826844359417866480[2] = -nom_x[2] + true_x[2];
   out_1826844359417866480[3] = -nom_x[3] + true_x[3];
   out_1826844359417866480[4] = -nom_x[4] + true_x[4];
   out_1826844359417866480[5] = -nom_x[5] + true_x[5];
   out_1826844359417866480[6] = -nom_x[6] + true_x[6];
   out_1826844359417866480[7] = -nom_x[7] + true_x[7];
   out_1826844359417866480[8] = -nom_x[8] + true_x[8];
   out_1826844359417866480[9] = -nom_x[9] + true_x[9];
   out_1826844359417866480[10] = -nom_x[10] + true_x[10];
   out_1826844359417866480[11] = -nom_x[11] + true_x[11];
   out_1826844359417866480[12] = -nom_x[12] + true_x[12];
   out_1826844359417866480[13] = -nom_x[13] + true_x[13];
   out_1826844359417866480[14] = -nom_x[14] + true_x[14];
   out_1826844359417866480[15] = -nom_x[15] + true_x[15];
   out_1826844359417866480[16] = -nom_x[16] + true_x[16];
   out_1826844359417866480[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_509703437766899377) {
   out_509703437766899377[0] = 1.0;
   out_509703437766899377[1] = 0.0;
   out_509703437766899377[2] = 0.0;
   out_509703437766899377[3] = 0.0;
   out_509703437766899377[4] = 0.0;
   out_509703437766899377[5] = 0.0;
   out_509703437766899377[6] = 0.0;
   out_509703437766899377[7] = 0.0;
   out_509703437766899377[8] = 0.0;
   out_509703437766899377[9] = 0.0;
   out_509703437766899377[10] = 0.0;
   out_509703437766899377[11] = 0.0;
   out_509703437766899377[12] = 0.0;
   out_509703437766899377[13] = 0.0;
   out_509703437766899377[14] = 0.0;
   out_509703437766899377[15] = 0.0;
   out_509703437766899377[16] = 0.0;
   out_509703437766899377[17] = 0.0;
   out_509703437766899377[18] = 0.0;
   out_509703437766899377[19] = 1.0;
   out_509703437766899377[20] = 0.0;
   out_509703437766899377[21] = 0.0;
   out_509703437766899377[22] = 0.0;
   out_509703437766899377[23] = 0.0;
   out_509703437766899377[24] = 0.0;
   out_509703437766899377[25] = 0.0;
   out_509703437766899377[26] = 0.0;
   out_509703437766899377[27] = 0.0;
   out_509703437766899377[28] = 0.0;
   out_509703437766899377[29] = 0.0;
   out_509703437766899377[30] = 0.0;
   out_509703437766899377[31] = 0.0;
   out_509703437766899377[32] = 0.0;
   out_509703437766899377[33] = 0.0;
   out_509703437766899377[34] = 0.0;
   out_509703437766899377[35] = 0.0;
   out_509703437766899377[36] = 0.0;
   out_509703437766899377[37] = 0.0;
   out_509703437766899377[38] = 1.0;
   out_509703437766899377[39] = 0.0;
   out_509703437766899377[40] = 0.0;
   out_509703437766899377[41] = 0.0;
   out_509703437766899377[42] = 0.0;
   out_509703437766899377[43] = 0.0;
   out_509703437766899377[44] = 0.0;
   out_509703437766899377[45] = 0.0;
   out_509703437766899377[46] = 0.0;
   out_509703437766899377[47] = 0.0;
   out_509703437766899377[48] = 0.0;
   out_509703437766899377[49] = 0.0;
   out_509703437766899377[50] = 0.0;
   out_509703437766899377[51] = 0.0;
   out_509703437766899377[52] = 0.0;
   out_509703437766899377[53] = 0.0;
   out_509703437766899377[54] = 0.0;
   out_509703437766899377[55] = 0.0;
   out_509703437766899377[56] = 0.0;
   out_509703437766899377[57] = 1.0;
   out_509703437766899377[58] = 0.0;
   out_509703437766899377[59] = 0.0;
   out_509703437766899377[60] = 0.0;
   out_509703437766899377[61] = 0.0;
   out_509703437766899377[62] = 0.0;
   out_509703437766899377[63] = 0.0;
   out_509703437766899377[64] = 0.0;
   out_509703437766899377[65] = 0.0;
   out_509703437766899377[66] = 0.0;
   out_509703437766899377[67] = 0.0;
   out_509703437766899377[68] = 0.0;
   out_509703437766899377[69] = 0.0;
   out_509703437766899377[70] = 0.0;
   out_509703437766899377[71] = 0.0;
   out_509703437766899377[72] = 0.0;
   out_509703437766899377[73] = 0.0;
   out_509703437766899377[74] = 0.0;
   out_509703437766899377[75] = 0.0;
   out_509703437766899377[76] = 1.0;
   out_509703437766899377[77] = 0.0;
   out_509703437766899377[78] = 0.0;
   out_509703437766899377[79] = 0.0;
   out_509703437766899377[80] = 0.0;
   out_509703437766899377[81] = 0.0;
   out_509703437766899377[82] = 0.0;
   out_509703437766899377[83] = 0.0;
   out_509703437766899377[84] = 0.0;
   out_509703437766899377[85] = 0.0;
   out_509703437766899377[86] = 0.0;
   out_509703437766899377[87] = 0.0;
   out_509703437766899377[88] = 0.0;
   out_509703437766899377[89] = 0.0;
   out_509703437766899377[90] = 0.0;
   out_509703437766899377[91] = 0.0;
   out_509703437766899377[92] = 0.0;
   out_509703437766899377[93] = 0.0;
   out_509703437766899377[94] = 0.0;
   out_509703437766899377[95] = 1.0;
   out_509703437766899377[96] = 0.0;
   out_509703437766899377[97] = 0.0;
   out_509703437766899377[98] = 0.0;
   out_509703437766899377[99] = 0.0;
   out_509703437766899377[100] = 0.0;
   out_509703437766899377[101] = 0.0;
   out_509703437766899377[102] = 0.0;
   out_509703437766899377[103] = 0.0;
   out_509703437766899377[104] = 0.0;
   out_509703437766899377[105] = 0.0;
   out_509703437766899377[106] = 0.0;
   out_509703437766899377[107] = 0.0;
   out_509703437766899377[108] = 0.0;
   out_509703437766899377[109] = 0.0;
   out_509703437766899377[110] = 0.0;
   out_509703437766899377[111] = 0.0;
   out_509703437766899377[112] = 0.0;
   out_509703437766899377[113] = 0.0;
   out_509703437766899377[114] = 1.0;
   out_509703437766899377[115] = 0.0;
   out_509703437766899377[116] = 0.0;
   out_509703437766899377[117] = 0.0;
   out_509703437766899377[118] = 0.0;
   out_509703437766899377[119] = 0.0;
   out_509703437766899377[120] = 0.0;
   out_509703437766899377[121] = 0.0;
   out_509703437766899377[122] = 0.0;
   out_509703437766899377[123] = 0.0;
   out_509703437766899377[124] = 0.0;
   out_509703437766899377[125] = 0.0;
   out_509703437766899377[126] = 0.0;
   out_509703437766899377[127] = 0.0;
   out_509703437766899377[128] = 0.0;
   out_509703437766899377[129] = 0.0;
   out_509703437766899377[130] = 0.0;
   out_509703437766899377[131] = 0.0;
   out_509703437766899377[132] = 0.0;
   out_509703437766899377[133] = 1.0;
   out_509703437766899377[134] = 0.0;
   out_509703437766899377[135] = 0.0;
   out_509703437766899377[136] = 0.0;
   out_509703437766899377[137] = 0.0;
   out_509703437766899377[138] = 0.0;
   out_509703437766899377[139] = 0.0;
   out_509703437766899377[140] = 0.0;
   out_509703437766899377[141] = 0.0;
   out_509703437766899377[142] = 0.0;
   out_509703437766899377[143] = 0.0;
   out_509703437766899377[144] = 0.0;
   out_509703437766899377[145] = 0.0;
   out_509703437766899377[146] = 0.0;
   out_509703437766899377[147] = 0.0;
   out_509703437766899377[148] = 0.0;
   out_509703437766899377[149] = 0.0;
   out_509703437766899377[150] = 0.0;
   out_509703437766899377[151] = 0.0;
   out_509703437766899377[152] = 1.0;
   out_509703437766899377[153] = 0.0;
   out_509703437766899377[154] = 0.0;
   out_509703437766899377[155] = 0.0;
   out_509703437766899377[156] = 0.0;
   out_509703437766899377[157] = 0.0;
   out_509703437766899377[158] = 0.0;
   out_509703437766899377[159] = 0.0;
   out_509703437766899377[160] = 0.0;
   out_509703437766899377[161] = 0.0;
   out_509703437766899377[162] = 0.0;
   out_509703437766899377[163] = 0.0;
   out_509703437766899377[164] = 0.0;
   out_509703437766899377[165] = 0.0;
   out_509703437766899377[166] = 0.0;
   out_509703437766899377[167] = 0.0;
   out_509703437766899377[168] = 0.0;
   out_509703437766899377[169] = 0.0;
   out_509703437766899377[170] = 0.0;
   out_509703437766899377[171] = 1.0;
   out_509703437766899377[172] = 0.0;
   out_509703437766899377[173] = 0.0;
   out_509703437766899377[174] = 0.0;
   out_509703437766899377[175] = 0.0;
   out_509703437766899377[176] = 0.0;
   out_509703437766899377[177] = 0.0;
   out_509703437766899377[178] = 0.0;
   out_509703437766899377[179] = 0.0;
   out_509703437766899377[180] = 0.0;
   out_509703437766899377[181] = 0.0;
   out_509703437766899377[182] = 0.0;
   out_509703437766899377[183] = 0.0;
   out_509703437766899377[184] = 0.0;
   out_509703437766899377[185] = 0.0;
   out_509703437766899377[186] = 0.0;
   out_509703437766899377[187] = 0.0;
   out_509703437766899377[188] = 0.0;
   out_509703437766899377[189] = 0.0;
   out_509703437766899377[190] = 1.0;
   out_509703437766899377[191] = 0.0;
   out_509703437766899377[192] = 0.0;
   out_509703437766899377[193] = 0.0;
   out_509703437766899377[194] = 0.0;
   out_509703437766899377[195] = 0.0;
   out_509703437766899377[196] = 0.0;
   out_509703437766899377[197] = 0.0;
   out_509703437766899377[198] = 0.0;
   out_509703437766899377[199] = 0.0;
   out_509703437766899377[200] = 0.0;
   out_509703437766899377[201] = 0.0;
   out_509703437766899377[202] = 0.0;
   out_509703437766899377[203] = 0.0;
   out_509703437766899377[204] = 0.0;
   out_509703437766899377[205] = 0.0;
   out_509703437766899377[206] = 0.0;
   out_509703437766899377[207] = 0.0;
   out_509703437766899377[208] = 0.0;
   out_509703437766899377[209] = 1.0;
   out_509703437766899377[210] = 0.0;
   out_509703437766899377[211] = 0.0;
   out_509703437766899377[212] = 0.0;
   out_509703437766899377[213] = 0.0;
   out_509703437766899377[214] = 0.0;
   out_509703437766899377[215] = 0.0;
   out_509703437766899377[216] = 0.0;
   out_509703437766899377[217] = 0.0;
   out_509703437766899377[218] = 0.0;
   out_509703437766899377[219] = 0.0;
   out_509703437766899377[220] = 0.0;
   out_509703437766899377[221] = 0.0;
   out_509703437766899377[222] = 0.0;
   out_509703437766899377[223] = 0.0;
   out_509703437766899377[224] = 0.0;
   out_509703437766899377[225] = 0.0;
   out_509703437766899377[226] = 0.0;
   out_509703437766899377[227] = 0.0;
   out_509703437766899377[228] = 1.0;
   out_509703437766899377[229] = 0.0;
   out_509703437766899377[230] = 0.0;
   out_509703437766899377[231] = 0.0;
   out_509703437766899377[232] = 0.0;
   out_509703437766899377[233] = 0.0;
   out_509703437766899377[234] = 0.0;
   out_509703437766899377[235] = 0.0;
   out_509703437766899377[236] = 0.0;
   out_509703437766899377[237] = 0.0;
   out_509703437766899377[238] = 0.0;
   out_509703437766899377[239] = 0.0;
   out_509703437766899377[240] = 0.0;
   out_509703437766899377[241] = 0.0;
   out_509703437766899377[242] = 0.0;
   out_509703437766899377[243] = 0.0;
   out_509703437766899377[244] = 0.0;
   out_509703437766899377[245] = 0.0;
   out_509703437766899377[246] = 0.0;
   out_509703437766899377[247] = 1.0;
   out_509703437766899377[248] = 0.0;
   out_509703437766899377[249] = 0.0;
   out_509703437766899377[250] = 0.0;
   out_509703437766899377[251] = 0.0;
   out_509703437766899377[252] = 0.0;
   out_509703437766899377[253] = 0.0;
   out_509703437766899377[254] = 0.0;
   out_509703437766899377[255] = 0.0;
   out_509703437766899377[256] = 0.0;
   out_509703437766899377[257] = 0.0;
   out_509703437766899377[258] = 0.0;
   out_509703437766899377[259] = 0.0;
   out_509703437766899377[260] = 0.0;
   out_509703437766899377[261] = 0.0;
   out_509703437766899377[262] = 0.0;
   out_509703437766899377[263] = 0.0;
   out_509703437766899377[264] = 0.0;
   out_509703437766899377[265] = 0.0;
   out_509703437766899377[266] = 1.0;
   out_509703437766899377[267] = 0.0;
   out_509703437766899377[268] = 0.0;
   out_509703437766899377[269] = 0.0;
   out_509703437766899377[270] = 0.0;
   out_509703437766899377[271] = 0.0;
   out_509703437766899377[272] = 0.0;
   out_509703437766899377[273] = 0.0;
   out_509703437766899377[274] = 0.0;
   out_509703437766899377[275] = 0.0;
   out_509703437766899377[276] = 0.0;
   out_509703437766899377[277] = 0.0;
   out_509703437766899377[278] = 0.0;
   out_509703437766899377[279] = 0.0;
   out_509703437766899377[280] = 0.0;
   out_509703437766899377[281] = 0.0;
   out_509703437766899377[282] = 0.0;
   out_509703437766899377[283] = 0.0;
   out_509703437766899377[284] = 0.0;
   out_509703437766899377[285] = 1.0;
   out_509703437766899377[286] = 0.0;
   out_509703437766899377[287] = 0.0;
   out_509703437766899377[288] = 0.0;
   out_509703437766899377[289] = 0.0;
   out_509703437766899377[290] = 0.0;
   out_509703437766899377[291] = 0.0;
   out_509703437766899377[292] = 0.0;
   out_509703437766899377[293] = 0.0;
   out_509703437766899377[294] = 0.0;
   out_509703437766899377[295] = 0.0;
   out_509703437766899377[296] = 0.0;
   out_509703437766899377[297] = 0.0;
   out_509703437766899377[298] = 0.0;
   out_509703437766899377[299] = 0.0;
   out_509703437766899377[300] = 0.0;
   out_509703437766899377[301] = 0.0;
   out_509703437766899377[302] = 0.0;
   out_509703437766899377[303] = 0.0;
   out_509703437766899377[304] = 1.0;
   out_509703437766899377[305] = 0.0;
   out_509703437766899377[306] = 0.0;
   out_509703437766899377[307] = 0.0;
   out_509703437766899377[308] = 0.0;
   out_509703437766899377[309] = 0.0;
   out_509703437766899377[310] = 0.0;
   out_509703437766899377[311] = 0.0;
   out_509703437766899377[312] = 0.0;
   out_509703437766899377[313] = 0.0;
   out_509703437766899377[314] = 0.0;
   out_509703437766899377[315] = 0.0;
   out_509703437766899377[316] = 0.0;
   out_509703437766899377[317] = 0.0;
   out_509703437766899377[318] = 0.0;
   out_509703437766899377[319] = 0.0;
   out_509703437766899377[320] = 0.0;
   out_509703437766899377[321] = 0.0;
   out_509703437766899377[322] = 0.0;
   out_509703437766899377[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_8596542661091979041) {
   out_8596542661091979041[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_8596542661091979041[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_8596542661091979041[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_8596542661091979041[3] = dt*state[12] + state[3];
   out_8596542661091979041[4] = dt*state[13] + state[4];
   out_8596542661091979041[5] = dt*state[14] + state[5];
   out_8596542661091979041[6] = state[6];
   out_8596542661091979041[7] = state[7];
   out_8596542661091979041[8] = state[8];
   out_8596542661091979041[9] = state[9];
   out_8596542661091979041[10] = state[10];
   out_8596542661091979041[11] = state[11];
   out_8596542661091979041[12] = state[12];
   out_8596542661091979041[13] = state[13];
   out_8596542661091979041[14] = state[14];
   out_8596542661091979041[15] = state[15];
   out_8596542661091979041[16] = state[16];
   out_8596542661091979041[17] = state[17];
}
void F_fun(double *state, double dt, double *out_3471420682789089881) {
   out_3471420682789089881[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_3471420682789089881[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_3471420682789089881[2] = 0;
   out_3471420682789089881[3] = 0;
   out_3471420682789089881[4] = 0;
   out_3471420682789089881[5] = 0;
   out_3471420682789089881[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_3471420682789089881[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_3471420682789089881[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_3471420682789089881[9] = 0;
   out_3471420682789089881[10] = 0;
   out_3471420682789089881[11] = 0;
   out_3471420682789089881[12] = 0;
   out_3471420682789089881[13] = 0;
   out_3471420682789089881[14] = 0;
   out_3471420682789089881[15] = 0;
   out_3471420682789089881[16] = 0;
   out_3471420682789089881[17] = 0;
   out_3471420682789089881[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_3471420682789089881[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_3471420682789089881[20] = 0;
   out_3471420682789089881[21] = 0;
   out_3471420682789089881[22] = 0;
   out_3471420682789089881[23] = 0;
   out_3471420682789089881[24] = 0;
   out_3471420682789089881[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_3471420682789089881[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_3471420682789089881[27] = 0;
   out_3471420682789089881[28] = 0;
   out_3471420682789089881[29] = 0;
   out_3471420682789089881[30] = 0;
   out_3471420682789089881[31] = 0;
   out_3471420682789089881[32] = 0;
   out_3471420682789089881[33] = 0;
   out_3471420682789089881[34] = 0;
   out_3471420682789089881[35] = 0;
   out_3471420682789089881[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_3471420682789089881[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_3471420682789089881[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_3471420682789089881[39] = 0;
   out_3471420682789089881[40] = 0;
   out_3471420682789089881[41] = 0;
   out_3471420682789089881[42] = 0;
   out_3471420682789089881[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_3471420682789089881[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_3471420682789089881[45] = 0;
   out_3471420682789089881[46] = 0;
   out_3471420682789089881[47] = 0;
   out_3471420682789089881[48] = 0;
   out_3471420682789089881[49] = 0;
   out_3471420682789089881[50] = 0;
   out_3471420682789089881[51] = 0;
   out_3471420682789089881[52] = 0;
   out_3471420682789089881[53] = 0;
   out_3471420682789089881[54] = 0;
   out_3471420682789089881[55] = 0;
   out_3471420682789089881[56] = 0;
   out_3471420682789089881[57] = 1;
   out_3471420682789089881[58] = 0;
   out_3471420682789089881[59] = 0;
   out_3471420682789089881[60] = 0;
   out_3471420682789089881[61] = 0;
   out_3471420682789089881[62] = 0;
   out_3471420682789089881[63] = 0;
   out_3471420682789089881[64] = 0;
   out_3471420682789089881[65] = 0;
   out_3471420682789089881[66] = dt;
   out_3471420682789089881[67] = 0;
   out_3471420682789089881[68] = 0;
   out_3471420682789089881[69] = 0;
   out_3471420682789089881[70] = 0;
   out_3471420682789089881[71] = 0;
   out_3471420682789089881[72] = 0;
   out_3471420682789089881[73] = 0;
   out_3471420682789089881[74] = 0;
   out_3471420682789089881[75] = 0;
   out_3471420682789089881[76] = 1;
   out_3471420682789089881[77] = 0;
   out_3471420682789089881[78] = 0;
   out_3471420682789089881[79] = 0;
   out_3471420682789089881[80] = 0;
   out_3471420682789089881[81] = 0;
   out_3471420682789089881[82] = 0;
   out_3471420682789089881[83] = 0;
   out_3471420682789089881[84] = 0;
   out_3471420682789089881[85] = dt;
   out_3471420682789089881[86] = 0;
   out_3471420682789089881[87] = 0;
   out_3471420682789089881[88] = 0;
   out_3471420682789089881[89] = 0;
   out_3471420682789089881[90] = 0;
   out_3471420682789089881[91] = 0;
   out_3471420682789089881[92] = 0;
   out_3471420682789089881[93] = 0;
   out_3471420682789089881[94] = 0;
   out_3471420682789089881[95] = 1;
   out_3471420682789089881[96] = 0;
   out_3471420682789089881[97] = 0;
   out_3471420682789089881[98] = 0;
   out_3471420682789089881[99] = 0;
   out_3471420682789089881[100] = 0;
   out_3471420682789089881[101] = 0;
   out_3471420682789089881[102] = 0;
   out_3471420682789089881[103] = 0;
   out_3471420682789089881[104] = dt;
   out_3471420682789089881[105] = 0;
   out_3471420682789089881[106] = 0;
   out_3471420682789089881[107] = 0;
   out_3471420682789089881[108] = 0;
   out_3471420682789089881[109] = 0;
   out_3471420682789089881[110] = 0;
   out_3471420682789089881[111] = 0;
   out_3471420682789089881[112] = 0;
   out_3471420682789089881[113] = 0;
   out_3471420682789089881[114] = 1;
   out_3471420682789089881[115] = 0;
   out_3471420682789089881[116] = 0;
   out_3471420682789089881[117] = 0;
   out_3471420682789089881[118] = 0;
   out_3471420682789089881[119] = 0;
   out_3471420682789089881[120] = 0;
   out_3471420682789089881[121] = 0;
   out_3471420682789089881[122] = 0;
   out_3471420682789089881[123] = 0;
   out_3471420682789089881[124] = 0;
   out_3471420682789089881[125] = 0;
   out_3471420682789089881[126] = 0;
   out_3471420682789089881[127] = 0;
   out_3471420682789089881[128] = 0;
   out_3471420682789089881[129] = 0;
   out_3471420682789089881[130] = 0;
   out_3471420682789089881[131] = 0;
   out_3471420682789089881[132] = 0;
   out_3471420682789089881[133] = 1;
   out_3471420682789089881[134] = 0;
   out_3471420682789089881[135] = 0;
   out_3471420682789089881[136] = 0;
   out_3471420682789089881[137] = 0;
   out_3471420682789089881[138] = 0;
   out_3471420682789089881[139] = 0;
   out_3471420682789089881[140] = 0;
   out_3471420682789089881[141] = 0;
   out_3471420682789089881[142] = 0;
   out_3471420682789089881[143] = 0;
   out_3471420682789089881[144] = 0;
   out_3471420682789089881[145] = 0;
   out_3471420682789089881[146] = 0;
   out_3471420682789089881[147] = 0;
   out_3471420682789089881[148] = 0;
   out_3471420682789089881[149] = 0;
   out_3471420682789089881[150] = 0;
   out_3471420682789089881[151] = 0;
   out_3471420682789089881[152] = 1;
   out_3471420682789089881[153] = 0;
   out_3471420682789089881[154] = 0;
   out_3471420682789089881[155] = 0;
   out_3471420682789089881[156] = 0;
   out_3471420682789089881[157] = 0;
   out_3471420682789089881[158] = 0;
   out_3471420682789089881[159] = 0;
   out_3471420682789089881[160] = 0;
   out_3471420682789089881[161] = 0;
   out_3471420682789089881[162] = 0;
   out_3471420682789089881[163] = 0;
   out_3471420682789089881[164] = 0;
   out_3471420682789089881[165] = 0;
   out_3471420682789089881[166] = 0;
   out_3471420682789089881[167] = 0;
   out_3471420682789089881[168] = 0;
   out_3471420682789089881[169] = 0;
   out_3471420682789089881[170] = 0;
   out_3471420682789089881[171] = 1;
   out_3471420682789089881[172] = 0;
   out_3471420682789089881[173] = 0;
   out_3471420682789089881[174] = 0;
   out_3471420682789089881[175] = 0;
   out_3471420682789089881[176] = 0;
   out_3471420682789089881[177] = 0;
   out_3471420682789089881[178] = 0;
   out_3471420682789089881[179] = 0;
   out_3471420682789089881[180] = 0;
   out_3471420682789089881[181] = 0;
   out_3471420682789089881[182] = 0;
   out_3471420682789089881[183] = 0;
   out_3471420682789089881[184] = 0;
   out_3471420682789089881[185] = 0;
   out_3471420682789089881[186] = 0;
   out_3471420682789089881[187] = 0;
   out_3471420682789089881[188] = 0;
   out_3471420682789089881[189] = 0;
   out_3471420682789089881[190] = 1;
   out_3471420682789089881[191] = 0;
   out_3471420682789089881[192] = 0;
   out_3471420682789089881[193] = 0;
   out_3471420682789089881[194] = 0;
   out_3471420682789089881[195] = 0;
   out_3471420682789089881[196] = 0;
   out_3471420682789089881[197] = 0;
   out_3471420682789089881[198] = 0;
   out_3471420682789089881[199] = 0;
   out_3471420682789089881[200] = 0;
   out_3471420682789089881[201] = 0;
   out_3471420682789089881[202] = 0;
   out_3471420682789089881[203] = 0;
   out_3471420682789089881[204] = 0;
   out_3471420682789089881[205] = 0;
   out_3471420682789089881[206] = 0;
   out_3471420682789089881[207] = 0;
   out_3471420682789089881[208] = 0;
   out_3471420682789089881[209] = 1;
   out_3471420682789089881[210] = 0;
   out_3471420682789089881[211] = 0;
   out_3471420682789089881[212] = 0;
   out_3471420682789089881[213] = 0;
   out_3471420682789089881[214] = 0;
   out_3471420682789089881[215] = 0;
   out_3471420682789089881[216] = 0;
   out_3471420682789089881[217] = 0;
   out_3471420682789089881[218] = 0;
   out_3471420682789089881[219] = 0;
   out_3471420682789089881[220] = 0;
   out_3471420682789089881[221] = 0;
   out_3471420682789089881[222] = 0;
   out_3471420682789089881[223] = 0;
   out_3471420682789089881[224] = 0;
   out_3471420682789089881[225] = 0;
   out_3471420682789089881[226] = 0;
   out_3471420682789089881[227] = 0;
   out_3471420682789089881[228] = 1;
   out_3471420682789089881[229] = 0;
   out_3471420682789089881[230] = 0;
   out_3471420682789089881[231] = 0;
   out_3471420682789089881[232] = 0;
   out_3471420682789089881[233] = 0;
   out_3471420682789089881[234] = 0;
   out_3471420682789089881[235] = 0;
   out_3471420682789089881[236] = 0;
   out_3471420682789089881[237] = 0;
   out_3471420682789089881[238] = 0;
   out_3471420682789089881[239] = 0;
   out_3471420682789089881[240] = 0;
   out_3471420682789089881[241] = 0;
   out_3471420682789089881[242] = 0;
   out_3471420682789089881[243] = 0;
   out_3471420682789089881[244] = 0;
   out_3471420682789089881[245] = 0;
   out_3471420682789089881[246] = 0;
   out_3471420682789089881[247] = 1;
   out_3471420682789089881[248] = 0;
   out_3471420682789089881[249] = 0;
   out_3471420682789089881[250] = 0;
   out_3471420682789089881[251] = 0;
   out_3471420682789089881[252] = 0;
   out_3471420682789089881[253] = 0;
   out_3471420682789089881[254] = 0;
   out_3471420682789089881[255] = 0;
   out_3471420682789089881[256] = 0;
   out_3471420682789089881[257] = 0;
   out_3471420682789089881[258] = 0;
   out_3471420682789089881[259] = 0;
   out_3471420682789089881[260] = 0;
   out_3471420682789089881[261] = 0;
   out_3471420682789089881[262] = 0;
   out_3471420682789089881[263] = 0;
   out_3471420682789089881[264] = 0;
   out_3471420682789089881[265] = 0;
   out_3471420682789089881[266] = 1;
   out_3471420682789089881[267] = 0;
   out_3471420682789089881[268] = 0;
   out_3471420682789089881[269] = 0;
   out_3471420682789089881[270] = 0;
   out_3471420682789089881[271] = 0;
   out_3471420682789089881[272] = 0;
   out_3471420682789089881[273] = 0;
   out_3471420682789089881[274] = 0;
   out_3471420682789089881[275] = 0;
   out_3471420682789089881[276] = 0;
   out_3471420682789089881[277] = 0;
   out_3471420682789089881[278] = 0;
   out_3471420682789089881[279] = 0;
   out_3471420682789089881[280] = 0;
   out_3471420682789089881[281] = 0;
   out_3471420682789089881[282] = 0;
   out_3471420682789089881[283] = 0;
   out_3471420682789089881[284] = 0;
   out_3471420682789089881[285] = 1;
   out_3471420682789089881[286] = 0;
   out_3471420682789089881[287] = 0;
   out_3471420682789089881[288] = 0;
   out_3471420682789089881[289] = 0;
   out_3471420682789089881[290] = 0;
   out_3471420682789089881[291] = 0;
   out_3471420682789089881[292] = 0;
   out_3471420682789089881[293] = 0;
   out_3471420682789089881[294] = 0;
   out_3471420682789089881[295] = 0;
   out_3471420682789089881[296] = 0;
   out_3471420682789089881[297] = 0;
   out_3471420682789089881[298] = 0;
   out_3471420682789089881[299] = 0;
   out_3471420682789089881[300] = 0;
   out_3471420682789089881[301] = 0;
   out_3471420682789089881[302] = 0;
   out_3471420682789089881[303] = 0;
   out_3471420682789089881[304] = 1;
   out_3471420682789089881[305] = 0;
   out_3471420682789089881[306] = 0;
   out_3471420682789089881[307] = 0;
   out_3471420682789089881[308] = 0;
   out_3471420682789089881[309] = 0;
   out_3471420682789089881[310] = 0;
   out_3471420682789089881[311] = 0;
   out_3471420682789089881[312] = 0;
   out_3471420682789089881[313] = 0;
   out_3471420682789089881[314] = 0;
   out_3471420682789089881[315] = 0;
   out_3471420682789089881[316] = 0;
   out_3471420682789089881[317] = 0;
   out_3471420682789089881[318] = 0;
   out_3471420682789089881[319] = 0;
   out_3471420682789089881[320] = 0;
   out_3471420682789089881[321] = 0;
   out_3471420682789089881[322] = 0;
   out_3471420682789089881[323] = 1;
}
void h_4(double *state, double *unused, double *out_5651242551479684432) {
   out_5651242551479684432[0] = state[6] + state[9];
   out_5651242551479684432[1] = state[7] + state[10];
   out_5651242551479684432[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_3517324472042065813) {
   out_3517324472042065813[0] = 0;
   out_3517324472042065813[1] = 0;
   out_3517324472042065813[2] = 0;
   out_3517324472042065813[3] = 0;
   out_3517324472042065813[4] = 0;
   out_3517324472042065813[5] = 0;
   out_3517324472042065813[6] = 1;
   out_3517324472042065813[7] = 0;
   out_3517324472042065813[8] = 0;
   out_3517324472042065813[9] = 1;
   out_3517324472042065813[10] = 0;
   out_3517324472042065813[11] = 0;
   out_3517324472042065813[12] = 0;
   out_3517324472042065813[13] = 0;
   out_3517324472042065813[14] = 0;
   out_3517324472042065813[15] = 0;
   out_3517324472042065813[16] = 0;
   out_3517324472042065813[17] = 0;
   out_3517324472042065813[18] = 0;
   out_3517324472042065813[19] = 0;
   out_3517324472042065813[20] = 0;
   out_3517324472042065813[21] = 0;
   out_3517324472042065813[22] = 0;
   out_3517324472042065813[23] = 0;
   out_3517324472042065813[24] = 0;
   out_3517324472042065813[25] = 1;
   out_3517324472042065813[26] = 0;
   out_3517324472042065813[27] = 0;
   out_3517324472042065813[28] = 1;
   out_3517324472042065813[29] = 0;
   out_3517324472042065813[30] = 0;
   out_3517324472042065813[31] = 0;
   out_3517324472042065813[32] = 0;
   out_3517324472042065813[33] = 0;
   out_3517324472042065813[34] = 0;
   out_3517324472042065813[35] = 0;
   out_3517324472042065813[36] = 0;
   out_3517324472042065813[37] = 0;
   out_3517324472042065813[38] = 0;
   out_3517324472042065813[39] = 0;
   out_3517324472042065813[40] = 0;
   out_3517324472042065813[41] = 0;
   out_3517324472042065813[42] = 0;
   out_3517324472042065813[43] = 0;
   out_3517324472042065813[44] = 1;
   out_3517324472042065813[45] = 0;
   out_3517324472042065813[46] = 0;
   out_3517324472042065813[47] = 1;
   out_3517324472042065813[48] = 0;
   out_3517324472042065813[49] = 0;
   out_3517324472042065813[50] = 0;
   out_3517324472042065813[51] = 0;
   out_3517324472042065813[52] = 0;
   out_3517324472042065813[53] = 0;
}
void h_10(double *state, double *unused, double *out_4750791957698053443) {
   out_4750791957698053443[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_4750791957698053443[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_4750791957698053443[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_4261543653241185253) {
   out_4261543653241185253[0] = 0;
   out_4261543653241185253[1] = 9.8100000000000005*cos(state[1]);
   out_4261543653241185253[2] = 0;
   out_4261543653241185253[3] = 0;
   out_4261543653241185253[4] = -state[8];
   out_4261543653241185253[5] = state[7];
   out_4261543653241185253[6] = 0;
   out_4261543653241185253[7] = state[5];
   out_4261543653241185253[8] = -state[4];
   out_4261543653241185253[9] = 0;
   out_4261543653241185253[10] = 0;
   out_4261543653241185253[11] = 0;
   out_4261543653241185253[12] = 1;
   out_4261543653241185253[13] = 0;
   out_4261543653241185253[14] = 0;
   out_4261543653241185253[15] = 1;
   out_4261543653241185253[16] = 0;
   out_4261543653241185253[17] = 0;
   out_4261543653241185253[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_4261543653241185253[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_4261543653241185253[20] = 0;
   out_4261543653241185253[21] = state[8];
   out_4261543653241185253[22] = 0;
   out_4261543653241185253[23] = -state[6];
   out_4261543653241185253[24] = -state[5];
   out_4261543653241185253[25] = 0;
   out_4261543653241185253[26] = state[3];
   out_4261543653241185253[27] = 0;
   out_4261543653241185253[28] = 0;
   out_4261543653241185253[29] = 0;
   out_4261543653241185253[30] = 0;
   out_4261543653241185253[31] = 1;
   out_4261543653241185253[32] = 0;
   out_4261543653241185253[33] = 0;
   out_4261543653241185253[34] = 1;
   out_4261543653241185253[35] = 0;
   out_4261543653241185253[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_4261543653241185253[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_4261543653241185253[38] = 0;
   out_4261543653241185253[39] = -state[7];
   out_4261543653241185253[40] = state[6];
   out_4261543653241185253[41] = 0;
   out_4261543653241185253[42] = state[4];
   out_4261543653241185253[43] = -state[3];
   out_4261543653241185253[44] = 0;
   out_4261543653241185253[45] = 0;
   out_4261543653241185253[46] = 0;
   out_4261543653241185253[47] = 0;
   out_4261543653241185253[48] = 0;
   out_4261543653241185253[49] = 0;
   out_4261543653241185253[50] = 1;
   out_4261543653241185253[51] = 0;
   out_4261543653241185253[52] = 0;
   out_4261543653241185253[53] = 1;
}
void h_13(double *state, double *unused, double *out_5071209468013188648) {
   out_5071209468013188648[0] = state[3];
   out_5071209468013188648[1] = state[4];
   out_5071209468013188648[2] = state[5];
}
void H_13(double *state, double *unused, double *out_6729598297374398614) {
   out_6729598297374398614[0] = 0;
   out_6729598297374398614[1] = 0;
   out_6729598297374398614[2] = 0;
   out_6729598297374398614[3] = 1;
   out_6729598297374398614[4] = 0;
   out_6729598297374398614[5] = 0;
   out_6729598297374398614[6] = 0;
   out_6729598297374398614[7] = 0;
   out_6729598297374398614[8] = 0;
   out_6729598297374398614[9] = 0;
   out_6729598297374398614[10] = 0;
   out_6729598297374398614[11] = 0;
   out_6729598297374398614[12] = 0;
   out_6729598297374398614[13] = 0;
   out_6729598297374398614[14] = 0;
   out_6729598297374398614[15] = 0;
   out_6729598297374398614[16] = 0;
   out_6729598297374398614[17] = 0;
   out_6729598297374398614[18] = 0;
   out_6729598297374398614[19] = 0;
   out_6729598297374398614[20] = 0;
   out_6729598297374398614[21] = 0;
   out_6729598297374398614[22] = 1;
   out_6729598297374398614[23] = 0;
   out_6729598297374398614[24] = 0;
   out_6729598297374398614[25] = 0;
   out_6729598297374398614[26] = 0;
   out_6729598297374398614[27] = 0;
   out_6729598297374398614[28] = 0;
   out_6729598297374398614[29] = 0;
   out_6729598297374398614[30] = 0;
   out_6729598297374398614[31] = 0;
   out_6729598297374398614[32] = 0;
   out_6729598297374398614[33] = 0;
   out_6729598297374398614[34] = 0;
   out_6729598297374398614[35] = 0;
   out_6729598297374398614[36] = 0;
   out_6729598297374398614[37] = 0;
   out_6729598297374398614[38] = 0;
   out_6729598297374398614[39] = 0;
   out_6729598297374398614[40] = 0;
   out_6729598297374398614[41] = 1;
   out_6729598297374398614[42] = 0;
   out_6729598297374398614[43] = 0;
   out_6729598297374398614[44] = 0;
   out_6729598297374398614[45] = 0;
   out_6729598297374398614[46] = 0;
   out_6729598297374398614[47] = 0;
   out_6729598297374398614[48] = 0;
   out_6729598297374398614[49] = 0;
   out_6729598297374398614[50] = 0;
   out_6729598297374398614[51] = 0;
   out_6729598297374398614[52] = 0;
   out_6729598297374398614[53] = 0;
}
void h_14(double *state, double *unused, double *out_170600032958069413) {
   out_170600032958069413[0] = state[6];
   out_170600032958069413[1] = state[7];
   out_170600032958069413[2] = state[8];
}
void H_14(double *state, double *unused, double *out_7480565328381550342) {
   out_7480565328381550342[0] = 0;
   out_7480565328381550342[1] = 0;
   out_7480565328381550342[2] = 0;
   out_7480565328381550342[3] = 0;
   out_7480565328381550342[4] = 0;
   out_7480565328381550342[5] = 0;
   out_7480565328381550342[6] = 1;
   out_7480565328381550342[7] = 0;
   out_7480565328381550342[8] = 0;
   out_7480565328381550342[9] = 0;
   out_7480565328381550342[10] = 0;
   out_7480565328381550342[11] = 0;
   out_7480565328381550342[12] = 0;
   out_7480565328381550342[13] = 0;
   out_7480565328381550342[14] = 0;
   out_7480565328381550342[15] = 0;
   out_7480565328381550342[16] = 0;
   out_7480565328381550342[17] = 0;
   out_7480565328381550342[18] = 0;
   out_7480565328381550342[19] = 0;
   out_7480565328381550342[20] = 0;
   out_7480565328381550342[21] = 0;
   out_7480565328381550342[22] = 0;
   out_7480565328381550342[23] = 0;
   out_7480565328381550342[24] = 0;
   out_7480565328381550342[25] = 1;
   out_7480565328381550342[26] = 0;
   out_7480565328381550342[27] = 0;
   out_7480565328381550342[28] = 0;
   out_7480565328381550342[29] = 0;
   out_7480565328381550342[30] = 0;
   out_7480565328381550342[31] = 0;
   out_7480565328381550342[32] = 0;
   out_7480565328381550342[33] = 0;
   out_7480565328381550342[34] = 0;
   out_7480565328381550342[35] = 0;
   out_7480565328381550342[36] = 0;
   out_7480565328381550342[37] = 0;
   out_7480565328381550342[38] = 0;
   out_7480565328381550342[39] = 0;
   out_7480565328381550342[40] = 0;
   out_7480565328381550342[41] = 0;
   out_7480565328381550342[42] = 0;
   out_7480565328381550342[43] = 0;
   out_7480565328381550342[44] = 1;
   out_7480565328381550342[45] = 0;
   out_7480565328381550342[46] = 0;
   out_7480565328381550342[47] = 0;
   out_7480565328381550342[48] = 0;
   out_7480565328381550342[49] = 0;
   out_7480565328381550342[50] = 0;
   out_7480565328381550342[51] = 0;
   out_7480565328381550342[52] = 0;
   out_7480565328381550342[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_7566785040773826231) {
  err_fun(nom_x, delta_x, out_7566785040773826231);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_1826844359417866480) {
  inv_err_fun(nom_x, true_x, out_1826844359417866480);
}
void pose_H_mod_fun(double *state, double *out_509703437766899377) {
  H_mod_fun(state, out_509703437766899377);
}
void pose_f_fun(double *state, double dt, double *out_8596542661091979041) {
  f_fun(state,  dt, out_8596542661091979041);
}
void pose_F_fun(double *state, double dt, double *out_3471420682789089881) {
  F_fun(state,  dt, out_3471420682789089881);
}
void pose_h_4(double *state, double *unused, double *out_5651242551479684432) {
  h_4(state, unused, out_5651242551479684432);
}
void pose_H_4(double *state, double *unused, double *out_3517324472042065813) {
  H_4(state, unused, out_3517324472042065813);
}
void pose_h_10(double *state, double *unused, double *out_4750791957698053443) {
  h_10(state, unused, out_4750791957698053443);
}
void pose_H_10(double *state, double *unused, double *out_4261543653241185253) {
  H_10(state, unused, out_4261543653241185253);
}
void pose_h_13(double *state, double *unused, double *out_5071209468013188648) {
  h_13(state, unused, out_5071209468013188648);
}
void pose_H_13(double *state, double *unused, double *out_6729598297374398614) {
  H_13(state, unused, out_6729598297374398614);
}
void pose_h_14(double *state, double *unused, double *out_170600032958069413) {
  h_14(state, unused, out_170600032958069413);
}
void pose_H_14(double *state, double *unused, double *out_7480565328381550342) {
  H_14(state, unused, out_7480565328381550342);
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
