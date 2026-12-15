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
void err_fun(double *nom_x, double *delta_x, double *out_2287629690128253903) {
   out_2287629690128253903[0] = delta_x[0] + nom_x[0];
   out_2287629690128253903[1] = delta_x[1] + nom_x[1];
   out_2287629690128253903[2] = delta_x[2] + nom_x[2];
   out_2287629690128253903[3] = delta_x[3] + nom_x[3];
   out_2287629690128253903[4] = delta_x[4] + nom_x[4];
   out_2287629690128253903[5] = delta_x[5] + nom_x[5];
   out_2287629690128253903[6] = delta_x[6] + nom_x[6];
   out_2287629690128253903[7] = delta_x[7] + nom_x[7];
   out_2287629690128253903[8] = delta_x[8] + nom_x[8];
   out_2287629690128253903[9] = delta_x[9] + nom_x[9];
   out_2287629690128253903[10] = delta_x[10] + nom_x[10];
   out_2287629690128253903[11] = delta_x[11] + nom_x[11];
   out_2287629690128253903[12] = delta_x[12] + nom_x[12];
   out_2287629690128253903[13] = delta_x[13] + nom_x[13];
   out_2287629690128253903[14] = delta_x[14] + nom_x[14];
   out_2287629690128253903[15] = delta_x[15] + nom_x[15];
   out_2287629690128253903[16] = delta_x[16] + nom_x[16];
   out_2287629690128253903[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_5112917670223829612) {
   out_5112917670223829612[0] = -nom_x[0] + true_x[0];
   out_5112917670223829612[1] = -nom_x[1] + true_x[1];
   out_5112917670223829612[2] = -nom_x[2] + true_x[2];
   out_5112917670223829612[3] = -nom_x[3] + true_x[3];
   out_5112917670223829612[4] = -nom_x[4] + true_x[4];
   out_5112917670223829612[5] = -nom_x[5] + true_x[5];
   out_5112917670223829612[6] = -nom_x[6] + true_x[6];
   out_5112917670223829612[7] = -nom_x[7] + true_x[7];
   out_5112917670223829612[8] = -nom_x[8] + true_x[8];
   out_5112917670223829612[9] = -nom_x[9] + true_x[9];
   out_5112917670223829612[10] = -nom_x[10] + true_x[10];
   out_5112917670223829612[11] = -nom_x[11] + true_x[11];
   out_5112917670223829612[12] = -nom_x[12] + true_x[12];
   out_5112917670223829612[13] = -nom_x[13] + true_x[13];
   out_5112917670223829612[14] = -nom_x[14] + true_x[14];
   out_5112917670223829612[15] = -nom_x[15] + true_x[15];
   out_5112917670223829612[16] = -nom_x[16] + true_x[16];
   out_5112917670223829612[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_2070511115891261812) {
   out_2070511115891261812[0] = 1.0;
   out_2070511115891261812[1] = 0.0;
   out_2070511115891261812[2] = 0.0;
   out_2070511115891261812[3] = 0.0;
   out_2070511115891261812[4] = 0.0;
   out_2070511115891261812[5] = 0.0;
   out_2070511115891261812[6] = 0.0;
   out_2070511115891261812[7] = 0.0;
   out_2070511115891261812[8] = 0.0;
   out_2070511115891261812[9] = 0.0;
   out_2070511115891261812[10] = 0.0;
   out_2070511115891261812[11] = 0.0;
   out_2070511115891261812[12] = 0.0;
   out_2070511115891261812[13] = 0.0;
   out_2070511115891261812[14] = 0.0;
   out_2070511115891261812[15] = 0.0;
   out_2070511115891261812[16] = 0.0;
   out_2070511115891261812[17] = 0.0;
   out_2070511115891261812[18] = 0.0;
   out_2070511115891261812[19] = 1.0;
   out_2070511115891261812[20] = 0.0;
   out_2070511115891261812[21] = 0.0;
   out_2070511115891261812[22] = 0.0;
   out_2070511115891261812[23] = 0.0;
   out_2070511115891261812[24] = 0.0;
   out_2070511115891261812[25] = 0.0;
   out_2070511115891261812[26] = 0.0;
   out_2070511115891261812[27] = 0.0;
   out_2070511115891261812[28] = 0.0;
   out_2070511115891261812[29] = 0.0;
   out_2070511115891261812[30] = 0.0;
   out_2070511115891261812[31] = 0.0;
   out_2070511115891261812[32] = 0.0;
   out_2070511115891261812[33] = 0.0;
   out_2070511115891261812[34] = 0.0;
   out_2070511115891261812[35] = 0.0;
   out_2070511115891261812[36] = 0.0;
   out_2070511115891261812[37] = 0.0;
   out_2070511115891261812[38] = 1.0;
   out_2070511115891261812[39] = 0.0;
   out_2070511115891261812[40] = 0.0;
   out_2070511115891261812[41] = 0.0;
   out_2070511115891261812[42] = 0.0;
   out_2070511115891261812[43] = 0.0;
   out_2070511115891261812[44] = 0.0;
   out_2070511115891261812[45] = 0.0;
   out_2070511115891261812[46] = 0.0;
   out_2070511115891261812[47] = 0.0;
   out_2070511115891261812[48] = 0.0;
   out_2070511115891261812[49] = 0.0;
   out_2070511115891261812[50] = 0.0;
   out_2070511115891261812[51] = 0.0;
   out_2070511115891261812[52] = 0.0;
   out_2070511115891261812[53] = 0.0;
   out_2070511115891261812[54] = 0.0;
   out_2070511115891261812[55] = 0.0;
   out_2070511115891261812[56] = 0.0;
   out_2070511115891261812[57] = 1.0;
   out_2070511115891261812[58] = 0.0;
   out_2070511115891261812[59] = 0.0;
   out_2070511115891261812[60] = 0.0;
   out_2070511115891261812[61] = 0.0;
   out_2070511115891261812[62] = 0.0;
   out_2070511115891261812[63] = 0.0;
   out_2070511115891261812[64] = 0.0;
   out_2070511115891261812[65] = 0.0;
   out_2070511115891261812[66] = 0.0;
   out_2070511115891261812[67] = 0.0;
   out_2070511115891261812[68] = 0.0;
   out_2070511115891261812[69] = 0.0;
   out_2070511115891261812[70] = 0.0;
   out_2070511115891261812[71] = 0.0;
   out_2070511115891261812[72] = 0.0;
   out_2070511115891261812[73] = 0.0;
   out_2070511115891261812[74] = 0.0;
   out_2070511115891261812[75] = 0.0;
   out_2070511115891261812[76] = 1.0;
   out_2070511115891261812[77] = 0.0;
   out_2070511115891261812[78] = 0.0;
   out_2070511115891261812[79] = 0.0;
   out_2070511115891261812[80] = 0.0;
   out_2070511115891261812[81] = 0.0;
   out_2070511115891261812[82] = 0.0;
   out_2070511115891261812[83] = 0.0;
   out_2070511115891261812[84] = 0.0;
   out_2070511115891261812[85] = 0.0;
   out_2070511115891261812[86] = 0.0;
   out_2070511115891261812[87] = 0.0;
   out_2070511115891261812[88] = 0.0;
   out_2070511115891261812[89] = 0.0;
   out_2070511115891261812[90] = 0.0;
   out_2070511115891261812[91] = 0.0;
   out_2070511115891261812[92] = 0.0;
   out_2070511115891261812[93] = 0.0;
   out_2070511115891261812[94] = 0.0;
   out_2070511115891261812[95] = 1.0;
   out_2070511115891261812[96] = 0.0;
   out_2070511115891261812[97] = 0.0;
   out_2070511115891261812[98] = 0.0;
   out_2070511115891261812[99] = 0.0;
   out_2070511115891261812[100] = 0.0;
   out_2070511115891261812[101] = 0.0;
   out_2070511115891261812[102] = 0.0;
   out_2070511115891261812[103] = 0.0;
   out_2070511115891261812[104] = 0.0;
   out_2070511115891261812[105] = 0.0;
   out_2070511115891261812[106] = 0.0;
   out_2070511115891261812[107] = 0.0;
   out_2070511115891261812[108] = 0.0;
   out_2070511115891261812[109] = 0.0;
   out_2070511115891261812[110] = 0.0;
   out_2070511115891261812[111] = 0.0;
   out_2070511115891261812[112] = 0.0;
   out_2070511115891261812[113] = 0.0;
   out_2070511115891261812[114] = 1.0;
   out_2070511115891261812[115] = 0.0;
   out_2070511115891261812[116] = 0.0;
   out_2070511115891261812[117] = 0.0;
   out_2070511115891261812[118] = 0.0;
   out_2070511115891261812[119] = 0.0;
   out_2070511115891261812[120] = 0.0;
   out_2070511115891261812[121] = 0.0;
   out_2070511115891261812[122] = 0.0;
   out_2070511115891261812[123] = 0.0;
   out_2070511115891261812[124] = 0.0;
   out_2070511115891261812[125] = 0.0;
   out_2070511115891261812[126] = 0.0;
   out_2070511115891261812[127] = 0.0;
   out_2070511115891261812[128] = 0.0;
   out_2070511115891261812[129] = 0.0;
   out_2070511115891261812[130] = 0.0;
   out_2070511115891261812[131] = 0.0;
   out_2070511115891261812[132] = 0.0;
   out_2070511115891261812[133] = 1.0;
   out_2070511115891261812[134] = 0.0;
   out_2070511115891261812[135] = 0.0;
   out_2070511115891261812[136] = 0.0;
   out_2070511115891261812[137] = 0.0;
   out_2070511115891261812[138] = 0.0;
   out_2070511115891261812[139] = 0.0;
   out_2070511115891261812[140] = 0.0;
   out_2070511115891261812[141] = 0.0;
   out_2070511115891261812[142] = 0.0;
   out_2070511115891261812[143] = 0.0;
   out_2070511115891261812[144] = 0.0;
   out_2070511115891261812[145] = 0.0;
   out_2070511115891261812[146] = 0.0;
   out_2070511115891261812[147] = 0.0;
   out_2070511115891261812[148] = 0.0;
   out_2070511115891261812[149] = 0.0;
   out_2070511115891261812[150] = 0.0;
   out_2070511115891261812[151] = 0.0;
   out_2070511115891261812[152] = 1.0;
   out_2070511115891261812[153] = 0.0;
   out_2070511115891261812[154] = 0.0;
   out_2070511115891261812[155] = 0.0;
   out_2070511115891261812[156] = 0.0;
   out_2070511115891261812[157] = 0.0;
   out_2070511115891261812[158] = 0.0;
   out_2070511115891261812[159] = 0.0;
   out_2070511115891261812[160] = 0.0;
   out_2070511115891261812[161] = 0.0;
   out_2070511115891261812[162] = 0.0;
   out_2070511115891261812[163] = 0.0;
   out_2070511115891261812[164] = 0.0;
   out_2070511115891261812[165] = 0.0;
   out_2070511115891261812[166] = 0.0;
   out_2070511115891261812[167] = 0.0;
   out_2070511115891261812[168] = 0.0;
   out_2070511115891261812[169] = 0.0;
   out_2070511115891261812[170] = 0.0;
   out_2070511115891261812[171] = 1.0;
   out_2070511115891261812[172] = 0.0;
   out_2070511115891261812[173] = 0.0;
   out_2070511115891261812[174] = 0.0;
   out_2070511115891261812[175] = 0.0;
   out_2070511115891261812[176] = 0.0;
   out_2070511115891261812[177] = 0.0;
   out_2070511115891261812[178] = 0.0;
   out_2070511115891261812[179] = 0.0;
   out_2070511115891261812[180] = 0.0;
   out_2070511115891261812[181] = 0.0;
   out_2070511115891261812[182] = 0.0;
   out_2070511115891261812[183] = 0.0;
   out_2070511115891261812[184] = 0.0;
   out_2070511115891261812[185] = 0.0;
   out_2070511115891261812[186] = 0.0;
   out_2070511115891261812[187] = 0.0;
   out_2070511115891261812[188] = 0.0;
   out_2070511115891261812[189] = 0.0;
   out_2070511115891261812[190] = 1.0;
   out_2070511115891261812[191] = 0.0;
   out_2070511115891261812[192] = 0.0;
   out_2070511115891261812[193] = 0.0;
   out_2070511115891261812[194] = 0.0;
   out_2070511115891261812[195] = 0.0;
   out_2070511115891261812[196] = 0.0;
   out_2070511115891261812[197] = 0.0;
   out_2070511115891261812[198] = 0.0;
   out_2070511115891261812[199] = 0.0;
   out_2070511115891261812[200] = 0.0;
   out_2070511115891261812[201] = 0.0;
   out_2070511115891261812[202] = 0.0;
   out_2070511115891261812[203] = 0.0;
   out_2070511115891261812[204] = 0.0;
   out_2070511115891261812[205] = 0.0;
   out_2070511115891261812[206] = 0.0;
   out_2070511115891261812[207] = 0.0;
   out_2070511115891261812[208] = 0.0;
   out_2070511115891261812[209] = 1.0;
   out_2070511115891261812[210] = 0.0;
   out_2070511115891261812[211] = 0.0;
   out_2070511115891261812[212] = 0.0;
   out_2070511115891261812[213] = 0.0;
   out_2070511115891261812[214] = 0.0;
   out_2070511115891261812[215] = 0.0;
   out_2070511115891261812[216] = 0.0;
   out_2070511115891261812[217] = 0.0;
   out_2070511115891261812[218] = 0.0;
   out_2070511115891261812[219] = 0.0;
   out_2070511115891261812[220] = 0.0;
   out_2070511115891261812[221] = 0.0;
   out_2070511115891261812[222] = 0.0;
   out_2070511115891261812[223] = 0.0;
   out_2070511115891261812[224] = 0.0;
   out_2070511115891261812[225] = 0.0;
   out_2070511115891261812[226] = 0.0;
   out_2070511115891261812[227] = 0.0;
   out_2070511115891261812[228] = 1.0;
   out_2070511115891261812[229] = 0.0;
   out_2070511115891261812[230] = 0.0;
   out_2070511115891261812[231] = 0.0;
   out_2070511115891261812[232] = 0.0;
   out_2070511115891261812[233] = 0.0;
   out_2070511115891261812[234] = 0.0;
   out_2070511115891261812[235] = 0.0;
   out_2070511115891261812[236] = 0.0;
   out_2070511115891261812[237] = 0.0;
   out_2070511115891261812[238] = 0.0;
   out_2070511115891261812[239] = 0.0;
   out_2070511115891261812[240] = 0.0;
   out_2070511115891261812[241] = 0.0;
   out_2070511115891261812[242] = 0.0;
   out_2070511115891261812[243] = 0.0;
   out_2070511115891261812[244] = 0.0;
   out_2070511115891261812[245] = 0.0;
   out_2070511115891261812[246] = 0.0;
   out_2070511115891261812[247] = 1.0;
   out_2070511115891261812[248] = 0.0;
   out_2070511115891261812[249] = 0.0;
   out_2070511115891261812[250] = 0.0;
   out_2070511115891261812[251] = 0.0;
   out_2070511115891261812[252] = 0.0;
   out_2070511115891261812[253] = 0.0;
   out_2070511115891261812[254] = 0.0;
   out_2070511115891261812[255] = 0.0;
   out_2070511115891261812[256] = 0.0;
   out_2070511115891261812[257] = 0.0;
   out_2070511115891261812[258] = 0.0;
   out_2070511115891261812[259] = 0.0;
   out_2070511115891261812[260] = 0.0;
   out_2070511115891261812[261] = 0.0;
   out_2070511115891261812[262] = 0.0;
   out_2070511115891261812[263] = 0.0;
   out_2070511115891261812[264] = 0.0;
   out_2070511115891261812[265] = 0.0;
   out_2070511115891261812[266] = 1.0;
   out_2070511115891261812[267] = 0.0;
   out_2070511115891261812[268] = 0.0;
   out_2070511115891261812[269] = 0.0;
   out_2070511115891261812[270] = 0.0;
   out_2070511115891261812[271] = 0.0;
   out_2070511115891261812[272] = 0.0;
   out_2070511115891261812[273] = 0.0;
   out_2070511115891261812[274] = 0.0;
   out_2070511115891261812[275] = 0.0;
   out_2070511115891261812[276] = 0.0;
   out_2070511115891261812[277] = 0.0;
   out_2070511115891261812[278] = 0.0;
   out_2070511115891261812[279] = 0.0;
   out_2070511115891261812[280] = 0.0;
   out_2070511115891261812[281] = 0.0;
   out_2070511115891261812[282] = 0.0;
   out_2070511115891261812[283] = 0.0;
   out_2070511115891261812[284] = 0.0;
   out_2070511115891261812[285] = 1.0;
   out_2070511115891261812[286] = 0.0;
   out_2070511115891261812[287] = 0.0;
   out_2070511115891261812[288] = 0.0;
   out_2070511115891261812[289] = 0.0;
   out_2070511115891261812[290] = 0.0;
   out_2070511115891261812[291] = 0.0;
   out_2070511115891261812[292] = 0.0;
   out_2070511115891261812[293] = 0.0;
   out_2070511115891261812[294] = 0.0;
   out_2070511115891261812[295] = 0.0;
   out_2070511115891261812[296] = 0.0;
   out_2070511115891261812[297] = 0.0;
   out_2070511115891261812[298] = 0.0;
   out_2070511115891261812[299] = 0.0;
   out_2070511115891261812[300] = 0.0;
   out_2070511115891261812[301] = 0.0;
   out_2070511115891261812[302] = 0.0;
   out_2070511115891261812[303] = 0.0;
   out_2070511115891261812[304] = 1.0;
   out_2070511115891261812[305] = 0.0;
   out_2070511115891261812[306] = 0.0;
   out_2070511115891261812[307] = 0.0;
   out_2070511115891261812[308] = 0.0;
   out_2070511115891261812[309] = 0.0;
   out_2070511115891261812[310] = 0.0;
   out_2070511115891261812[311] = 0.0;
   out_2070511115891261812[312] = 0.0;
   out_2070511115891261812[313] = 0.0;
   out_2070511115891261812[314] = 0.0;
   out_2070511115891261812[315] = 0.0;
   out_2070511115891261812[316] = 0.0;
   out_2070511115891261812[317] = 0.0;
   out_2070511115891261812[318] = 0.0;
   out_2070511115891261812[319] = 0.0;
   out_2070511115891261812[320] = 0.0;
   out_2070511115891261812[321] = 0.0;
   out_2070511115891261812[322] = 0.0;
   out_2070511115891261812[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_3255886105337486855) {
   out_3255886105337486855[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_3255886105337486855[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_3255886105337486855[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_3255886105337486855[3] = dt*state[12] + state[3];
   out_3255886105337486855[4] = dt*state[13] + state[4];
   out_3255886105337486855[5] = dt*state[14] + state[5];
   out_3255886105337486855[6] = state[6];
   out_3255886105337486855[7] = state[7];
   out_3255886105337486855[8] = state[8];
   out_3255886105337486855[9] = state[9];
   out_3255886105337486855[10] = state[10];
   out_3255886105337486855[11] = state[11];
   out_3255886105337486855[12] = state[12];
   out_3255886105337486855[13] = state[13];
   out_3255886105337486855[14] = state[14];
   out_3255886105337486855[15] = state[15];
   out_3255886105337486855[16] = state[16];
   out_3255886105337486855[17] = state[17];
}
void F_fun(double *state, double dt, double *out_5400023632689666761) {
   out_5400023632689666761[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_5400023632689666761[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_5400023632689666761[2] = 0;
   out_5400023632689666761[3] = 0;
   out_5400023632689666761[4] = 0;
   out_5400023632689666761[5] = 0;
   out_5400023632689666761[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_5400023632689666761[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_5400023632689666761[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_5400023632689666761[9] = 0;
   out_5400023632689666761[10] = 0;
   out_5400023632689666761[11] = 0;
   out_5400023632689666761[12] = 0;
   out_5400023632689666761[13] = 0;
   out_5400023632689666761[14] = 0;
   out_5400023632689666761[15] = 0;
   out_5400023632689666761[16] = 0;
   out_5400023632689666761[17] = 0;
   out_5400023632689666761[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_5400023632689666761[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_5400023632689666761[20] = 0;
   out_5400023632689666761[21] = 0;
   out_5400023632689666761[22] = 0;
   out_5400023632689666761[23] = 0;
   out_5400023632689666761[24] = 0;
   out_5400023632689666761[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_5400023632689666761[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_5400023632689666761[27] = 0;
   out_5400023632689666761[28] = 0;
   out_5400023632689666761[29] = 0;
   out_5400023632689666761[30] = 0;
   out_5400023632689666761[31] = 0;
   out_5400023632689666761[32] = 0;
   out_5400023632689666761[33] = 0;
   out_5400023632689666761[34] = 0;
   out_5400023632689666761[35] = 0;
   out_5400023632689666761[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_5400023632689666761[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_5400023632689666761[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_5400023632689666761[39] = 0;
   out_5400023632689666761[40] = 0;
   out_5400023632689666761[41] = 0;
   out_5400023632689666761[42] = 0;
   out_5400023632689666761[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_5400023632689666761[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_5400023632689666761[45] = 0;
   out_5400023632689666761[46] = 0;
   out_5400023632689666761[47] = 0;
   out_5400023632689666761[48] = 0;
   out_5400023632689666761[49] = 0;
   out_5400023632689666761[50] = 0;
   out_5400023632689666761[51] = 0;
   out_5400023632689666761[52] = 0;
   out_5400023632689666761[53] = 0;
   out_5400023632689666761[54] = 0;
   out_5400023632689666761[55] = 0;
   out_5400023632689666761[56] = 0;
   out_5400023632689666761[57] = 1;
   out_5400023632689666761[58] = 0;
   out_5400023632689666761[59] = 0;
   out_5400023632689666761[60] = 0;
   out_5400023632689666761[61] = 0;
   out_5400023632689666761[62] = 0;
   out_5400023632689666761[63] = 0;
   out_5400023632689666761[64] = 0;
   out_5400023632689666761[65] = 0;
   out_5400023632689666761[66] = dt;
   out_5400023632689666761[67] = 0;
   out_5400023632689666761[68] = 0;
   out_5400023632689666761[69] = 0;
   out_5400023632689666761[70] = 0;
   out_5400023632689666761[71] = 0;
   out_5400023632689666761[72] = 0;
   out_5400023632689666761[73] = 0;
   out_5400023632689666761[74] = 0;
   out_5400023632689666761[75] = 0;
   out_5400023632689666761[76] = 1;
   out_5400023632689666761[77] = 0;
   out_5400023632689666761[78] = 0;
   out_5400023632689666761[79] = 0;
   out_5400023632689666761[80] = 0;
   out_5400023632689666761[81] = 0;
   out_5400023632689666761[82] = 0;
   out_5400023632689666761[83] = 0;
   out_5400023632689666761[84] = 0;
   out_5400023632689666761[85] = dt;
   out_5400023632689666761[86] = 0;
   out_5400023632689666761[87] = 0;
   out_5400023632689666761[88] = 0;
   out_5400023632689666761[89] = 0;
   out_5400023632689666761[90] = 0;
   out_5400023632689666761[91] = 0;
   out_5400023632689666761[92] = 0;
   out_5400023632689666761[93] = 0;
   out_5400023632689666761[94] = 0;
   out_5400023632689666761[95] = 1;
   out_5400023632689666761[96] = 0;
   out_5400023632689666761[97] = 0;
   out_5400023632689666761[98] = 0;
   out_5400023632689666761[99] = 0;
   out_5400023632689666761[100] = 0;
   out_5400023632689666761[101] = 0;
   out_5400023632689666761[102] = 0;
   out_5400023632689666761[103] = 0;
   out_5400023632689666761[104] = dt;
   out_5400023632689666761[105] = 0;
   out_5400023632689666761[106] = 0;
   out_5400023632689666761[107] = 0;
   out_5400023632689666761[108] = 0;
   out_5400023632689666761[109] = 0;
   out_5400023632689666761[110] = 0;
   out_5400023632689666761[111] = 0;
   out_5400023632689666761[112] = 0;
   out_5400023632689666761[113] = 0;
   out_5400023632689666761[114] = 1;
   out_5400023632689666761[115] = 0;
   out_5400023632689666761[116] = 0;
   out_5400023632689666761[117] = 0;
   out_5400023632689666761[118] = 0;
   out_5400023632689666761[119] = 0;
   out_5400023632689666761[120] = 0;
   out_5400023632689666761[121] = 0;
   out_5400023632689666761[122] = 0;
   out_5400023632689666761[123] = 0;
   out_5400023632689666761[124] = 0;
   out_5400023632689666761[125] = 0;
   out_5400023632689666761[126] = 0;
   out_5400023632689666761[127] = 0;
   out_5400023632689666761[128] = 0;
   out_5400023632689666761[129] = 0;
   out_5400023632689666761[130] = 0;
   out_5400023632689666761[131] = 0;
   out_5400023632689666761[132] = 0;
   out_5400023632689666761[133] = 1;
   out_5400023632689666761[134] = 0;
   out_5400023632689666761[135] = 0;
   out_5400023632689666761[136] = 0;
   out_5400023632689666761[137] = 0;
   out_5400023632689666761[138] = 0;
   out_5400023632689666761[139] = 0;
   out_5400023632689666761[140] = 0;
   out_5400023632689666761[141] = 0;
   out_5400023632689666761[142] = 0;
   out_5400023632689666761[143] = 0;
   out_5400023632689666761[144] = 0;
   out_5400023632689666761[145] = 0;
   out_5400023632689666761[146] = 0;
   out_5400023632689666761[147] = 0;
   out_5400023632689666761[148] = 0;
   out_5400023632689666761[149] = 0;
   out_5400023632689666761[150] = 0;
   out_5400023632689666761[151] = 0;
   out_5400023632689666761[152] = 1;
   out_5400023632689666761[153] = 0;
   out_5400023632689666761[154] = 0;
   out_5400023632689666761[155] = 0;
   out_5400023632689666761[156] = 0;
   out_5400023632689666761[157] = 0;
   out_5400023632689666761[158] = 0;
   out_5400023632689666761[159] = 0;
   out_5400023632689666761[160] = 0;
   out_5400023632689666761[161] = 0;
   out_5400023632689666761[162] = 0;
   out_5400023632689666761[163] = 0;
   out_5400023632689666761[164] = 0;
   out_5400023632689666761[165] = 0;
   out_5400023632689666761[166] = 0;
   out_5400023632689666761[167] = 0;
   out_5400023632689666761[168] = 0;
   out_5400023632689666761[169] = 0;
   out_5400023632689666761[170] = 0;
   out_5400023632689666761[171] = 1;
   out_5400023632689666761[172] = 0;
   out_5400023632689666761[173] = 0;
   out_5400023632689666761[174] = 0;
   out_5400023632689666761[175] = 0;
   out_5400023632689666761[176] = 0;
   out_5400023632689666761[177] = 0;
   out_5400023632689666761[178] = 0;
   out_5400023632689666761[179] = 0;
   out_5400023632689666761[180] = 0;
   out_5400023632689666761[181] = 0;
   out_5400023632689666761[182] = 0;
   out_5400023632689666761[183] = 0;
   out_5400023632689666761[184] = 0;
   out_5400023632689666761[185] = 0;
   out_5400023632689666761[186] = 0;
   out_5400023632689666761[187] = 0;
   out_5400023632689666761[188] = 0;
   out_5400023632689666761[189] = 0;
   out_5400023632689666761[190] = 1;
   out_5400023632689666761[191] = 0;
   out_5400023632689666761[192] = 0;
   out_5400023632689666761[193] = 0;
   out_5400023632689666761[194] = 0;
   out_5400023632689666761[195] = 0;
   out_5400023632689666761[196] = 0;
   out_5400023632689666761[197] = 0;
   out_5400023632689666761[198] = 0;
   out_5400023632689666761[199] = 0;
   out_5400023632689666761[200] = 0;
   out_5400023632689666761[201] = 0;
   out_5400023632689666761[202] = 0;
   out_5400023632689666761[203] = 0;
   out_5400023632689666761[204] = 0;
   out_5400023632689666761[205] = 0;
   out_5400023632689666761[206] = 0;
   out_5400023632689666761[207] = 0;
   out_5400023632689666761[208] = 0;
   out_5400023632689666761[209] = 1;
   out_5400023632689666761[210] = 0;
   out_5400023632689666761[211] = 0;
   out_5400023632689666761[212] = 0;
   out_5400023632689666761[213] = 0;
   out_5400023632689666761[214] = 0;
   out_5400023632689666761[215] = 0;
   out_5400023632689666761[216] = 0;
   out_5400023632689666761[217] = 0;
   out_5400023632689666761[218] = 0;
   out_5400023632689666761[219] = 0;
   out_5400023632689666761[220] = 0;
   out_5400023632689666761[221] = 0;
   out_5400023632689666761[222] = 0;
   out_5400023632689666761[223] = 0;
   out_5400023632689666761[224] = 0;
   out_5400023632689666761[225] = 0;
   out_5400023632689666761[226] = 0;
   out_5400023632689666761[227] = 0;
   out_5400023632689666761[228] = 1;
   out_5400023632689666761[229] = 0;
   out_5400023632689666761[230] = 0;
   out_5400023632689666761[231] = 0;
   out_5400023632689666761[232] = 0;
   out_5400023632689666761[233] = 0;
   out_5400023632689666761[234] = 0;
   out_5400023632689666761[235] = 0;
   out_5400023632689666761[236] = 0;
   out_5400023632689666761[237] = 0;
   out_5400023632689666761[238] = 0;
   out_5400023632689666761[239] = 0;
   out_5400023632689666761[240] = 0;
   out_5400023632689666761[241] = 0;
   out_5400023632689666761[242] = 0;
   out_5400023632689666761[243] = 0;
   out_5400023632689666761[244] = 0;
   out_5400023632689666761[245] = 0;
   out_5400023632689666761[246] = 0;
   out_5400023632689666761[247] = 1;
   out_5400023632689666761[248] = 0;
   out_5400023632689666761[249] = 0;
   out_5400023632689666761[250] = 0;
   out_5400023632689666761[251] = 0;
   out_5400023632689666761[252] = 0;
   out_5400023632689666761[253] = 0;
   out_5400023632689666761[254] = 0;
   out_5400023632689666761[255] = 0;
   out_5400023632689666761[256] = 0;
   out_5400023632689666761[257] = 0;
   out_5400023632689666761[258] = 0;
   out_5400023632689666761[259] = 0;
   out_5400023632689666761[260] = 0;
   out_5400023632689666761[261] = 0;
   out_5400023632689666761[262] = 0;
   out_5400023632689666761[263] = 0;
   out_5400023632689666761[264] = 0;
   out_5400023632689666761[265] = 0;
   out_5400023632689666761[266] = 1;
   out_5400023632689666761[267] = 0;
   out_5400023632689666761[268] = 0;
   out_5400023632689666761[269] = 0;
   out_5400023632689666761[270] = 0;
   out_5400023632689666761[271] = 0;
   out_5400023632689666761[272] = 0;
   out_5400023632689666761[273] = 0;
   out_5400023632689666761[274] = 0;
   out_5400023632689666761[275] = 0;
   out_5400023632689666761[276] = 0;
   out_5400023632689666761[277] = 0;
   out_5400023632689666761[278] = 0;
   out_5400023632689666761[279] = 0;
   out_5400023632689666761[280] = 0;
   out_5400023632689666761[281] = 0;
   out_5400023632689666761[282] = 0;
   out_5400023632689666761[283] = 0;
   out_5400023632689666761[284] = 0;
   out_5400023632689666761[285] = 1;
   out_5400023632689666761[286] = 0;
   out_5400023632689666761[287] = 0;
   out_5400023632689666761[288] = 0;
   out_5400023632689666761[289] = 0;
   out_5400023632689666761[290] = 0;
   out_5400023632689666761[291] = 0;
   out_5400023632689666761[292] = 0;
   out_5400023632689666761[293] = 0;
   out_5400023632689666761[294] = 0;
   out_5400023632689666761[295] = 0;
   out_5400023632689666761[296] = 0;
   out_5400023632689666761[297] = 0;
   out_5400023632689666761[298] = 0;
   out_5400023632689666761[299] = 0;
   out_5400023632689666761[300] = 0;
   out_5400023632689666761[301] = 0;
   out_5400023632689666761[302] = 0;
   out_5400023632689666761[303] = 0;
   out_5400023632689666761[304] = 1;
   out_5400023632689666761[305] = 0;
   out_5400023632689666761[306] = 0;
   out_5400023632689666761[307] = 0;
   out_5400023632689666761[308] = 0;
   out_5400023632689666761[309] = 0;
   out_5400023632689666761[310] = 0;
   out_5400023632689666761[311] = 0;
   out_5400023632689666761[312] = 0;
   out_5400023632689666761[313] = 0;
   out_5400023632689666761[314] = 0;
   out_5400023632689666761[315] = 0;
   out_5400023632689666761[316] = 0;
   out_5400023632689666761[317] = 0;
   out_5400023632689666761[318] = 0;
   out_5400023632689666761[319] = 0;
   out_5400023632689666761[320] = 0;
   out_5400023632689666761[321] = 0;
   out_5400023632689666761[322] = 0;
   out_5400023632689666761[323] = 1;
}
void h_4(double *state, double *unused, double *out_5904997821135056972) {
   out_5904997821135056972[0] = state[6] + state[9];
   out_5904997821135056972[1] = state[7] + state[10];
   out_5904997821135056972[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_2445352876037242335) {
   out_2445352876037242335[0] = 0;
   out_2445352876037242335[1] = 0;
   out_2445352876037242335[2] = 0;
   out_2445352876037242335[3] = 0;
   out_2445352876037242335[4] = 0;
   out_2445352876037242335[5] = 0;
   out_2445352876037242335[6] = 1;
   out_2445352876037242335[7] = 0;
   out_2445352876037242335[8] = 0;
   out_2445352876037242335[9] = 1;
   out_2445352876037242335[10] = 0;
   out_2445352876037242335[11] = 0;
   out_2445352876037242335[12] = 0;
   out_2445352876037242335[13] = 0;
   out_2445352876037242335[14] = 0;
   out_2445352876037242335[15] = 0;
   out_2445352876037242335[16] = 0;
   out_2445352876037242335[17] = 0;
   out_2445352876037242335[18] = 0;
   out_2445352876037242335[19] = 0;
   out_2445352876037242335[20] = 0;
   out_2445352876037242335[21] = 0;
   out_2445352876037242335[22] = 0;
   out_2445352876037242335[23] = 0;
   out_2445352876037242335[24] = 0;
   out_2445352876037242335[25] = 1;
   out_2445352876037242335[26] = 0;
   out_2445352876037242335[27] = 0;
   out_2445352876037242335[28] = 1;
   out_2445352876037242335[29] = 0;
   out_2445352876037242335[30] = 0;
   out_2445352876037242335[31] = 0;
   out_2445352876037242335[32] = 0;
   out_2445352876037242335[33] = 0;
   out_2445352876037242335[34] = 0;
   out_2445352876037242335[35] = 0;
   out_2445352876037242335[36] = 0;
   out_2445352876037242335[37] = 0;
   out_2445352876037242335[38] = 0;
   out_2445352876037242335[39] = 0;
   out_2445352876037242335[40] = 0;
   out_2445352876037242335[41] = 0;
   out_2445352876037242335[42] = 0;
   out_2445352876037242335[43] = 0;
   out_2445352876037242335[44] = 1;
   out_2445352876037242335[45] = 0;
   out_2445352876037242335[46] = 0;
   out_2445352876037242335[47] = 1;
   out_2445352876037242335[48] = 0;
   out_2445352876037242335[49] = 0;
   out_2445352876037242335[50] = 0;
   out_2445352876037242335[51] = 0;
   out_2445352876037242335[52] = 0;
   out_2445352876037242335[53] = 0;
}
void h_10(double *state, double *unused, double *out_4552857672609264868) {
   out_4552857672609264868[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_4552857672609264868[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_4552857672609264868[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_2564072530968029288) {
   out_2564072530968029288[0] = 0;
   out_2564072530968029288[1] = 9.8100000000000005*cos(state[1]);
   out_2564072530968029288[2] = 0;
   out_2564072530968029288[3] = 0;
   out_2564072530968029288[4] = -state[8];
   out_2564072530968029288[5] = state[7];
   out_2564072530968029288[6] = 0;
   out_2564072530968029288[7] = state[5];
   out_2564072530968029288[8] = -state[4];
   out_2564072530968029288[9] = 0;
   out_2564072530968029288[10] = 0;
   out_2564072530968029288[11] = 0;
   out_2564072530968029288[12] = 1;
   out_2564072530968029288[13] = 0;
   out_2564072530968029288[14] = 0;
   out_2564072530968029288[15] = 1;
   out_2564072530968029288[16] = 0;
   out_2564072530968029288[17] = 0;
   out_2564072530968029288[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_2564072530968029288[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_2564072530968029288[20] = 0;
   out_2564072530968029288[21] = state[8];
   out_2564072530968029288[22] = 0;
   out_2564072530968029288[23] = -state[6];
   out_2564072530968029288[24] = -state[5];
   out_2564072530968029288[25] = 0;
   out_2564072530968029288[26] = state[3];
   out_2564072530968029288[27] = 0;
   out_2564072530968029288[28] = 0;
   out_2564072530968029288[29] = 0;
   out_2564072530968029288[30] = 0;
   out_2564072530968029288[31] = 1;
   out_2564072530968029288[32] = 0;
   out_2564072530968029288[33] = 0;
   out_2564072530968029288[34] = 1;
   out_2564072530968029288[35] = 0;
   out_2564072530968029288[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_2564072530968029288[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_2564072530968029288[38] = 0;
   out_2564072530968029288[39] = -state[7];
   out_2564072530968029288[40] = state[6];
   out_2564072530968029288[41] = 0;
   out_2564072530968029288[42] = state[4];
   out_2564072530968029288[43] = -state[3];
   out_2564072530968029288[44] = 0;
   out_2564072530968029288[45] = 0;
   out_2564072530968029288[46] = 0;
   out_2564072530968029288[47] = 0;
   out_2564072530968029288[48] = 0;
   out_2564072530968029288[49] = 0;
   out_2564072530968029288[50] = 1;
   out_2564072530968029288[51] = 0;
   out_2564072530968029288[52] = 0;
   out_2564072530968029288[53] = 1;
}
void h_13(double *state, double *unused, double *out_6487836223269687028) {
   out_6487836223269687028[0] = state[3];
   out_6487836223269687028[1] = state[4];
   out_6487836223269687028[2] = state[5];
}
void H_13(double *state, double *unused, double *out_5165278332279458594) {
   out_5165278332279458594[0] = 0;
   out_5165278332279458594[1] = 0;
   out_5165278332279458594[2] = 0;
   out_5165278332279458594[3] = 1;
   out_5165278332279458594[4] = 0;
   out_5165278332279458594[5] = 0;
   out_5165278332279458594[6] = 0;
   out_5165278332279458594[7] = 0;
   out_5165278332279458594[8] = 0;
   out_5165278332279458594[9] = 0;
   out_5165278332279458594[10] = 0;
   out_5165278332279458594[11] = 0;
   out_5165278332279458594[12] = 0;
   out_5165278332279458594[13] = 0;
   out_5165278332279458594[14] = 0;
   out_5165278332279458594[15] = 0;
   out_5165278332279458594[16] = 0;
   out_5165278332279458594[17] = 0;
   out_5165278332279458594[18] = 0;
   out_5165278332279458594[19] = 0;
   out_5165278332279458594[20] = 0;
   out_5165278332279458594[21] = 0;
   out_5165278332279458594[22] = 1;
   out_5165278332279458594[23] = 0;
   out_5165278332279458594[24] = 0;
   out_5165278332279458594[25] = 0;
   out_5165278332279458594[26] = 0;
   out_5165278332279458594[27] = 0;
   out_5165278332279458594[28] = 0;
   out_5165278332279458594[29] = 0;
   out_5165278332279458594[30] = 0;
   out_5165278332279458594[31] = 0;
   out_5165278332279458594[32] = 0;
   out_5165278332279458594[33] = 0;
   out_5165278332279458594[34] = 0;
   out_5165278332279458594[35] = 0;
   out_5165278332279458594[36] = 0;
   out_5165278332279458594[37] = 0;
   out_5165278332279458594[38] = 0;
   out_5165278332279458594[39] = 0;
   out_5165278332279458594[40] = 0;
   out_5165278332279458594[41] = 1;
   out_5165278332279458594[42] = 0;
   out_5165278332279458594[43] = 0;
   out_5165278332279458594[44] = 0;
   out_5165278332279458594[45] = 0;
   out_5165278332279458594[46] = 0;
   out_5165278332279458594[47] = 0;
   out_5165278332279458594[48] = 0;
   out_5165278332279458594[49] = 0;
   out_5165278332279458594[50] = 0;
   out_5165278332279458594[51] = 0;
   out_5165278332279458594[52] = 0;
   out_5165278332279458594[53] = 0;
}
void h_14(double *state, double *unused, double *out_7750287675568422149) {
   out_7750287675568422149[0] = state[6];
   out_7750287675568422149[1] = state[7];
   out_7750287675568422149[2] = state[8];
}
void H_14(double *state, double *unused, double *out_1517887980302242194) {
   out_1517887980302242194[0] = 0;
   out_1517887980302242194[1] = 0;
   out_1517887980302242194[2] = 0;
   out_1517887980302242194[3] = 0;
   out_1517887980302242194[4] = 0;
   out_1517887980302242194[5] = 0;
   out_1517887980302242194[6] = 1;
   out_1517887980302242194[7] = 0;
   out_1517887980302242194[8] = 0;
   out_1517887980302242194[9] = 0;
   out_1517887980302242194[10] = 0;
   out_1517887980302242194[11] = 0;
   out_1517887980302242194[12] = 0;
   out_1517887980302242194[13] = 0;
   out_1517887980302242194[14] = 0;
   out_1517887980302242194[15] = 0;
   out_1517887980302242194[16] = 0;
   out_1517887980302242194[17] = 0;
   out_1517887980302242194[18] = 0;
   out_1517887980302242194[19] = 0;
   out_1517887980302242194[20] = 0;
   out_1517887980302242194[21] = 0;
   out_1517887980302242194[22] = 0;
   out_1517887980302242194[23] = 0;
   out_1517887980302242194[24] = 0;
   out_1517887980302242194[25] = 1;
   out_1517887980302242194[26] = 0;
   out_1517887980302242194[27] = 0;
   out_1517887980302242194[28] = 0;
   out_1517887980302242194[29] = 0;
   out_1517887980302242194[30] = 0;
   out_1517887980302242194[31] = 0;
   out_1517887980302242194[32] = 0;
   out_1517887980302242194[33] = 0;
   out_1517887980302242194[34] = 0;
   out_1517887980302242194[35] = 0;
   out_1517887980302242194[36] = 0;
   out_1517887980302242194[37] = 0;
   out_1517887980302242194[38] = 0;
   out_1517887980302242194[39] = 0;
   out_1517887980302242194[40] = 0;
   out_1517887980302242194[41] = 0;
   out_1517887980302242194[42] = 0;
   out_1517887980302242194[43] = 0;
   out_1517887980302242194[44] = 1;
   out_1517887980302242194[45] = 0;
   out_1517887980302242194[46] = 0;
   out_1517887980302242194[47] = 0;
   out_1517887980302242194[48] = 0;
   out_1517887980302242194[49] = 0;
   out_1517887980302242194[50] = 0;
   out_1517887980302242194[51] = 0;
   out_1517887980302242194[52] = 0;
   out_1517887980302242194[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_2287629690128253903) {
  err_fun(nom_x, delta_x, out_2287629690128253903);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_5112917670223829612) {
  inv_err_fun(nom_x, true_x, out_5112917670223829612);
}
void pose_H_mod_fun(double *state, double *out_2070511115891261812) {
  H_mod_fun(state, out_2070511115891261812);
}
void pose_f_fun(double *state, double dt, double *out_3255886105337486855) {
  f_fun(state,  dt, out_3255886105337486855);
}
void pose_F_fun(double *state, double dt, double *out_5400023632689666761) {
  F_fun(state,  dt, out_5400023632689666761);
}
void pose_h_4(double *state, double *unused, double *out_5904997821135056972) {
  h_4(state, unused, out_5904997821135056972);
}
void pose_H_4(double *state, double *unused, double *out_2445352876037242335) {
  H_4(state, unused, out_2445352876037242335);
}
void pose_h_10(double *state, double *unused, double *out_4552857672609264868) {
  h_10(state, unused, out_4552857672609264868);
}
void pose_H_10(double *state, double *unused, double *out_2564072530968029288) {
  H_10(state, unused, out_2564072530968029288);
}
void pose_h_13(double *state, double *unused, double *out_6487836223269687028) {
  h_13(state, unused, out_6487836223269687028);
}
void pose_H_13(double *state, double *unused, double *out_5165278332279458594) {
  H_13(state, unused, out_5165278332279458594);
}
void pose_h_14(double *state, double *unused, double *out_7750287675568422149) {
  h_14(state, unused, out_7750287675568422149);
}
void pose_H_14(double *state, double *unused, double *out_1517887980302242194) {
  H_14(state, unused, out_1517887980302242194);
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
