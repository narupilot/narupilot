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
void err_fun(double *nom_x, double *delta_x, double *out_4086576654110710235) {
   out_4086576654110710235[0] = delta_x[0] + nom_x[0];
   out_4086576654110710235[1] = delta_x[1] + nom_x[1];
   out_4086576654110710235[2] = delta_x[2] + nom_x[2];
   out_4086576654110710235[3] = delta_x[3] + nom_x[3];
   out_4086576654110710235[4] = delta_x[4] + nom_x[4];
   out_4086576654110710235[5] = delta_x[5] + nom_x[5];
   out_4086576654110710235[6] = delta_x[6] + nom_x[6];
   out_4086576654110710235[7] = delta_x[7] + nom_x[7];
   out_4086576654110710235[8] = delta_x[8] + nom_x[8];
   out_4086576654110710235[9] = delta_x[9] + nom_x[9];
   out_4086576654110710235[10] = delta_x[10] + nom_x[10];
   out_4086576654110710235[11] = delta_x[11] + nom_x[11];
   out_4086576654110710235[12] = delta_x[12] + nom_x[12];
   out_4086576654110710235[13] = delta_x[13] + nom_x[13];
   out_4086576654110710235[14] = delta_x[14] + nom_x[14];
   out_4086576654110710235[15] = delta_x[15] + nom_x[15];
   out_4086576654110710235[16] = delta_x[16] + nom_x[16];
   out_4086576654110710235[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_2313811691311446672) {
   out_2313811691311446672[0] = -nom_x[0] + true_x[0];
   out_2313811691311446672[1] = -nom_x[1] + true_x[1];
   out_2313811691311446672[2] = -nom_x[2] + true_x[2];
   out_2313811691311446672[3] = -nom_x[3] + true_x[3];
   out_2313811691311446672[4] = -nom_x[4] + true_x[4];
   out_2313811691311446672[5] = -nom_x[5] + true_x[5];
   out_2313811691311446672[6] = -nom_x[6] + true_x[6];
   out_2313811691311446672[7] = -nom_x[7] + true_x[7];
   out_2313811691311446672[8] = -nom_x[8] + true_x[8];
   out_2313811691311446672[9] = -nom_x[9] + true_x[9];
   out_2313811691311446672[10] = -nom_x[10] + true_x[10];
   out_2313811691311446672[11] = -nom_x[11] + true_x[11];
   out_2313811691311446672[12] = -nom_x[12] + true_x[12];
   out_2313811691311446672[13] = -nom_x[13] + true_x[13];
   out_2313811691311446672[14] = -nom_x[14] + true_x[14];
   out_2313811691311446672[15] = -nom_x[15] + true_x[15];
   out_2313811691311446672[16] = -nom_x[16] + true_x[16];
   out_2313811691311446672[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_2818180817553507094) {
   out_2818180817553507094[0] = 1.0;
   out_2818180817553507094[1] = 0.0;
   out_2818180817553507094[2] = 0.0;
   out_2818180817553507094[3] = 0.0;
   out_2818180817553507094[4] = 0.0;
   out_2818180817553507094[5] = 0.0;
   out_2818180817553507094[6] = 0.0;
   out_2818180817553507094[7] = 0.0;
   out_2818180817553507094[8] = 0.0;
   out_2818180817553507094[9] = 0.0;
   out_2818180817553507094[10] = 0.0;
   out_2818180817553507094[11] = 0.0;
   out_2818180817553507094[12] = 0.0;
   out_2818180817553507094[13] = 0.0;
   out_2818180817553507094[14] = 0.0;
   out_2818180817553507094[15] = 0.0;
   out_2818180817553507094[16] = 0.0;
   out_2818180817553507094[17] = 0.0;
   out_2818180817553507094[18] = 0.0;
   out_2818180817553507094[19] = 1.0;
   out_2818180817553507094[20] = 0.0;
   out_2818180817553507094[21] = 0.0;
   out_2818180817553507094[22] = 0.0;
   out_2818180817553507094[23] = 0.0;
   out_2818180817553507094[24] = 0.0;
   out_2818180817553507094[25] = 0.0;
   out_2818180817553507094[26] = 0.0;
   out_2818180817553507094[27] = 0.0;
   out_2818180817553507094[28] = 0.0;
   out_2818180817553507094[29] = 0.0;
   out_2818180817553507094[30] = 0.0;
   out_2818180817553507094[31] = 0.0;
   out_2818180817553507094[32] = 0.0;
   out_2818180817553507094[33] = 0.0;
   out_2818180817553507094[34] = 0.0;
   out_2818180817553507094[35] = 0.0;
   out_2818180817553507094[36] = 0.0;
   out_2818180817553507094[37] = 0.0;
   out_2818180817553507094[38] = 1.0;
   out_2818180817553507094[39] = 0.0;
   out_2818180817553507094[40] = 0.0;
   out_2818180817553507094[41] = 0.0;
   out_2818180817553507094[42] = 0.0;
   out_2818180817553507094[43] = 0.0;
   out_2818180817553507094[44] = 0.0;
   out_2818180817553507094[45] = 0.0;
   out_2818180817553507094[46] = 0.0;
   out_2818180817553507094[47] = 0.0;
   out_2818180817553507094[48] = 0.0;
   out_2818180817553507094[49] = 0.0;
   out_2818180817553507094[50] = 0.0;
   out_2818180817553507094[51] = 0.0;
   out_2818180817553507094[52] = 0.0;
   out_2818180817553507094[53] = 0.0;
   out_2818180817553507094[54] = 0.0;
   out_2818180817553507094[55] = 0.0;
   out_2818180817553507094[56] = 0.0;
   out_2818180817553507094[57] = 1.0;
   out_2818180817553507094[58] = 0.0;
   out_2818180817553507094[59] = 0.0;
   out_2818180817553507094[60] = 0.0;
   out_2818180817553507094[61] = 0.0;
   out_2818180817553507094[62] = 0.0;
   out_2818180817553507094[63] = 0.0;
   out_2818180817553507094[64] = 0.0;
   out_2818180817553507094[65] = 0.0;
   out_2818180817553507094[66] = 0.0;
   out_2818180817553507094[67] = 0.0;
   out_2818180817553507094[68] = 0.0;
   out_2818180817553507094[69] = 0.0;
   out_2818180817553507094[70] = 0.0;
   out_2818180817553507094[71] = 0.0;
   out_2818180817553507094[72] = 0.0;
   out_2818180817553507094[73] = 0.0;
   out_2818180817553507094[74] = 0.0;
   out_2818180817553507094[75] = 0.0;
   out_2818180817553507094[76] = 1.0;
   out_2818180817553507094[77] = 0.0;
   out_2818180817553507094[78] = 0.0;
   out_2818180817553507094[79] = 0.0;
   out_2818180817553507094[80] = 0.0;
   out_2818180817553507094[81] = 0.0;
   out_2818180817553507094[82] = 0.0;
   out_2818180817553507094[83] = 0.0;
   out_2818180817553507094[84] = 0.0;
   out_2818180817553507094[85] = 0.0;
   out_2818180817553507094[86] = 0.0;
   out_2818180817553507094[87] = 0.0;
   out_2818180817553507094[88] = 0.0;
   out_2818180817553507094[89] = 0.0;
   out_2818180817553507094[90] = 0.0;
   out_2818180817553507094[91] = 0.0;
   out_2818180817553507094[92] = 0.0;
   out_2818180817553507094[93] = 0.0;
   out_2818180817553507094[94] = 0.0;
   out_2818180817553507094[95] = 1.0;
   out_2818180817553507094[96] = 0.0;
   out_2818180817553507094[97] = 0.0;
   out_2818180817553507094[98] = 0.0;
   out_2818180817553507094[99] = 0.0;
   out_2818180817553507094[100] = 0.0;
   out_2818180817553507094[101] = 0.0;
   out_2818180817553507094[102] = 0.0;
   out_2818180817553507094[103] = 0.0;
   out_2818180817553507094[104] = 0.0;
   out_2818180817553507094[105] = 0.0;
   out_2818180817553507094[106] = 0.0;
   out_2818180817553507094[107] = 0.0;
   out_2818180817553507094[108] = 0.0;
   out_2818180817553507094[109] = 0.0;
   out_2818180817553507094[110] = 0.0;
   out_2818180817553507094[111] = 0.0;
   out_2818180817553507094[112] = 0.0;
   out_2818180817553507094[113] = 0.0;
   out_2818180817553507094[114] = 1.0;
   out_2818180817553507094[115] = 0.0;
   out_2818180817553507094[116] = 0.0;
   out_2818180817553507094[117] = 0.0;
   out_2818180817553507094[118] = 0.0;
   out_2818180817553507094[119] = 0.0;
   out_2818180817553507094[120] = 0.0;
   out_2818180817553507094[121] = 0.0;
   out_2818180817553507094[122] = 0.0;
   out_2818180817553507094[123] = 0.0;
   out_2818180817553507094[124] = 0.0;
   out_2818180817553507094[125] = 0.0;
   out_2818180817553507094[126] = 0.0;
   out_2818180817553507094[127] = 0.0;
   out_2818180817553507094[128] = 0.0;
   out_2818180817553507094[129] = 0.0;
   out_2818180817553507094[130] = 0.0;
   out_2818180817553507094[131] = 0.0;
   out_2818180817553507094[132] = 0.0;
   out_2818180817553507094[133] = 1.0;
   out_2818180817553507094[134] = 0.0;
   out_2818180817553507094[135] = 0.0;
   out_2818180817553507094[136] = 0.0;
   out_2818180817553507094[137] = 0.0;
   out_2818180817553507094[138] = 0.0;
   out_2818180817553507094[139] = 0.0;
   out_2818180817553507094[140] = 0.0;
   out_2818180817553507094[141] = 0.0;
   out_2818180817553507094[142] = 0.0;
   out_2818180817553507094[143] = 0.0;
   out_2818180817553507094[144] = 0.0;
   out_2818180817553507094[145] = 0.0;
   out_2818180817553507094[146] = 0.0;
   out_2818180817553507094[147] = 0.0;
   out_2818180817553507094[148] = 0.0;
   out_2818180817553507094[149] = 0.0;
   out_2818180817553507094[150] = 0.0;
   out_2818180817553507094[151] = 0.0;
   out_2818180817553507094[152] = 1.0;
   out_2818180817553507094[153] = 0.0;
   out_2818180817553507094[154] = 0.0;
   out_2818180817553507094[155] = 0.0;
   out_2818180817553507094[156] = 0.0;
   out_2818180817553507094[157] = 0.0;
   out_2818180817553507094[158] = 0.0;
   out_2818180817553507094[159] = 0.0;
   out_2818180817553507094[160] = 0.0;
   out_2818180817553507094[161] = 0.0;
   out_2818180817553507094[162] = 0.0;
   out_2818180817553507094[163] = 0.0;
   out_2818180817553507094[164] = 0.0;
   out_2818180817553507094[165] = 0.0;
   out_2818180817553507094[166] = 0.0;
   out_2818180817553507094[167] = 0.0;
   out_2818180817553507094[168] = 0.0;
   out_2818180817553507094[169] = 0.0;
   out_2818180817553507094[170] = 0.0;
   out_2818180817553507094[171] = 1.0;
   out_2818180817553507094[172] = 0.0;
   out_2818180817553507094[173] = 0.0;
   out_2818180817553507094[174] = 0.0;
   out_2818180817553507094[175] = 0.0;
   out_2818180817553507094[176] = 0.0;
   out_2818180817553507094[177] = 0.0;
   out_2818180817553507094[178] = 0.0;
   out_2818180817553507094[179] = 0.0;
   out_2818180817553507094[180] = 0.0;
   out_2818180817553507094[181] = 0.0;
   out_2818180817553507094[182] = 0.0;
   out_2818180817553507094[183] = 0.0;
   out_2818180817553507094[184] = 0.0;
   out_2818180817553507094[185] = 0.0;
   out_2818180817553507094[186] = 0.0;
   out_2818180817553507094[187] = 0.0;
   out_2818180817553507094[188] = 0.0;
   out_2818180817553507094[189] = 0.0;
   out_2818180817553507094[190] = 1.0;
   out_2818180817553507094[191] = 0.0;
   out_2818180817553507094[192] = 0.0;
   out_2818180817553507094[193] = 0.0;
   out_2818180817553507094[194] = 0.0;
   out_2818180817553507094[195] = 0.0;
   out_2818180817553507094[196] = 0.0;
   out_2818180817553507094[197] = 0.0;
   out_2818180817553507094[198] = 0.0;
   out_2818180817553507094[199] = 0.0;
   out_2818180817553507094[200] = 0.0;
   out_2818180817553507094[201] = 0.0;
   out_2818180817553507094[202] = 0.0;
   out_2818180817553507094[203] = 0.0;
   out_2818180817553507094[204] = 0.0;
   out_2818180817553507094[205] = 0.0;
   out_2818180817553507094[206] = 0.0;
   out_2818180817553507094[207] = 0.0;
   out_2818180817553507094[208] = 0.0;
   out_2818180817553507094[209] = 1.0;
   out_2818180817553507094[210] = 0.0;
   out_2818180817553507094[211] = 0.0;
   out_2818180817553507094[212] = 0.0;
   out_2818180817553507094[213] = 0.0;
   out_2818180817553507094[214] = 0.0;
   out_2818180817553507094[215] = 0.0;
   out_2818180817553507094[216] = 0.0;
   out_2818180817553507094[217] = 0.0;
   out_2818180817553507094[218] = 0.0;
   out_2818180817553507094[219] = 0.0;
   out_2818180817553507094[220] = 0.0;
   out_2818180817553507094[221] = 0.0;
   out_2818180817553507094[222] = 0.0;
   out_2818180817553507094[223] = 0.0;
   out_2818180817553507094[224] = 0.0;
   out_2818180817553507094[225] = 0.0;
   out_2818180817553507094[226] = 0.0;
   out_2818180817553507094[227] = 0.0;
   out_2818180817553507094[228] = 1.0;
   out_2818180817553507094[229] = 0.0;
   out_2818180817553507094[230] = 0.0;
   out_2818180817553507094[231] = 0.0;
   out_2818180817553507094[232] = 0.0;
   out_2818180817553507094[233] = 0.0;
   out_2818180817553507094[234] = 0.0;
   out_2818180817553507094[235] = 0.0;
   out_2818180817553507094[236] = 0.0;
   out_2818180817553507094[237] = 0.0;
   out_2818180817553507094[238] = 0.0;
   out_2818180817553507094[239] = 0.0;
   out_2818180817553507094[240] = 0.0;
   out_2818180817553507094[241] = 0.0;
   out_2818180817553507094[242] = 0.0;
   out_2818180817553507094[243] = 0.0;
   out_2818180817553507094[244] = 0.0;
   out_2818180817553507094[245] = 0.0;
   out_2818180817553507094[246] = 0.0;
   out_2818180817553507094[247] = 1.0;
   out_2818180817553507094[248] = 0.0;
   out_2818180817553507094[249] = 0.0;
   out_2818180817553507094[250] = 0.0;
   out_2818180817553507094[251] = 0.0;
   out_2818180817553507094[252] = 0.0;
   out_2818180817553507094[253] = 0.0;
   out_2818180817553507094[254] = 0.0;
   out_2818180817553507094[255] = 0.0;
   out_2818180817553507094[256] = 0.0;
   out_2818180817553507094[257] = 0.0;
   out_2818180817553507094[258] = 0.0;
   out_2818180817553507094[259] = 0.0;
   out_2818180817553507094[260] = 0.0;
   out_2818180817553507094[261] = 0.0;
   out_2818180817553507094[262] = 0.0;
   out_2818180817553507094[263] = 0.0;
   out_2818180817553507094[264] = 0.0;
   out_2818180817553507094[265] = 0.0;
   out_2818180817553507094[266] = 1.0;
   out_2818180817553507094[267] = 0.0;
   out_2818180817553507094[268] = 0.0;
   out_2818180817553507094[269] = 0.0;
   out_2818180817553507094[270] = 0.0;
   out_2818180817553507094[271] = 0.0;
   out_2818180817553507094[272] = 0.0;
   out_2818180817553507094[273] = 0.0;
   out_2818180817553507094[274] = 0.0;
   out_2818180817553507094[275] = 0.0;
   out_2818180817553507094[276] = 0.0;
   out_2818180817553507094[277] = 0.0;
   out_2818180817553507094[278] = 0.0;
   out_2818180817553507094[279] = 0.0;
   out_2818180817553507094[280] = 0.0;
   out_2818180817553507094[281] = 0.0;
   out_2818180817553507094[282] = 0.0;
   out_2818180817553507094[283] = 0.0;
   out_2818180817553507094[284] = 0.0;
   out_2818180817553507094[285] = 1.0;
   out_2818180817553507094[286] = 0.0;
   out_2818180817553507094[287] = 0.0;
   out_2818180817553507094[288] = 0.0;
   out_2818180817553507094[289] = 0.0;
   out_2818180817553507094[290] = 0.0;
   out_2818180817553507094[291] = 0.0;
   out_2818180817553507094[292] = 0.0;
   out_2818180817553507094[293] = 0.0;
   out_2818180817553507094[294] = 0.0;
   out_2818180817553507094[295] = 0.0;
   out_2818180817553507094[296] = 0.0;
   out_2818180817553507094[297] = 0.0;
   out_2818180817553507094[298] = 0.0;
   out_2818180817553507094[299] = 0.0;
   out_2818180817553507094[300] = 0.0;
   out_2818180817553507094[301] = 0.0;
   out_2818180817553507094[302] = 0.0;
   out_2818180817553507094[303] = 0.0;
   out_2818180817553507094[304] = 1.0;
   out_2818180817553507094[305] = 0.0;
   out_2818180817553507094[306] = 0.0;
   out_2818180817553507094[307] = 0.0;
   out_2818180817553507094[308] = 0.0;
   out_2818180817553507094[309] = 0.0;
   out_2818180817553507094[310] = 0.0;
   out_2818180817553507094[311] = 0.0;
   out_2818180817553507094[312] = 0.0;
   out_2818180817553507094[313] = 0.0;
   out_2818180817553507094[314] = 0.0;
   out_2818180817553507094[315] = 0.0;
   out_2818180817553507094[316] = 0.0;
   out_2818180817553507094[317] = 0.0;
   out_2818180817553507094[318] = 0.0;
   out_2818180817553507094[319] = 0.0;
   out_2818180817553507094[320] = 0.0;
   out_2818180817553507094[321] = 0.0;
   out_2818180817553507094[322] = 0.0;
   out_2818180817553507094[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_6792618081935305749) {
   out_6792618081935305749[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_6792618081935305749[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_6792618081935305749[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_6792618081935305749[3] = dt*state[12] + state[3];
   out_6792618081935305749[4] = dt*state[13] + state[4];
   out_6792618081935305749[5] = dt*state[14] + state[5];
   out_6792618081935305749[6] = state[6];
   out_6792618081935305749[7] = state[7];
   out_6792618081935305749[8] = state[8];
   out_6792618081935305749[9] = state[9];
   out_6792618081935305749[10] = state[10];
   out_6792618081935305749[11] = state[11];
   out_6792618081935305749[12] = state[12];
   out_6792618081935305749[13] = state[13];
   out_6792618081935305749[14] = state[14];
   out_6792618081935305749[15] = state[15];
   out_6792618081935305749[16] = state[16];
   out_6792618081935305749[17] = state[17];
}
void F_fun(double *state, double dt, double *out_4468061132135617107) {
   out_4468061132135617107[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4468061132135617107[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4468061132135617107[2] = 0;
   out_4468061132135617107[3] = 0;
   out_4468061132135617107[4] = 0;
   out_4468061132135617107[5] = 0;
   out_4468061132135617107[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4468061132135617107[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4468061132135617107[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4468061132135617107[9] = 0;
   out_4468061132135617107[10] = 0;
   out_4468061132135617107[11] = 0;
   out_4468061132135617107[12] = 0;
   out_4468061132135617107[13] = 0;
   out_4468061132135617107[14] = 0;
   out_4468061132135617107[15] = 0;
   out_4468061132135617107[16] = 0;
   out_4468061132135617107[17] = 0;
   out_4468061132135617107[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4468061132135617107[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4468061132135617107[20] = 0;
   out_4468061132135617107[21] = 0;
   out_4468061132135617107[22] = 0;
   out_4468061132135617107[23] = 0;
   out_4468061132135617107[24] = 0;
   out_4468061132135617107[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4468061132135617107[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4468061132135617107[27] = 0;
   out_4468061132135617107[28] = 0;
   out_4468061132135617107[29] = 0;
   out_4468061132135617107[30] = 0;
   out_4468061132135617107[31] = 0;
   out_4468061132135617107[32] = 0;
   out_4468061132135617107[33] = 0;
   out_4468061132135617107[34] = 0;
   out_4468061132135617107[35] = 0;
   out_4468061132135617107[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4468061132135617107[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4468061132135617107[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4468061132135617107[39] = 0;
   out_4468061132135617107[40] = 0;
   out_4468061132135617107[41] = 0;
   out_4468061132135617107[42] = 0;
   out_4468061132135617107[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4468061132135617107[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4468061132135617107[45] = 0;
   out_4468061132135617107[46] = 0;
   out_4468061132135617107[47] = 0;
   out_4468061132135617107[48] = 0;
   out_4468061132135617107[49] = 0;
   out_4468061132135617107[50] = 0;
   out_4468061132135617107[51] = 0;
   out_4468061132135617107[52] = 0;
   out_4468061132135617107[53] = 0;
   out_4468061132135617107[54] = 0;
   out_4468061132135617107[55] = 0;
   out_4468061132135617107[56] = 0;
   out_4468061132135617107[57] = 1;
   out_4468061132135617107[58] = 0;
   out_4468061132135617107[59] = 0;
   out_4468061132135617107[60] = 0;
   out_4468061132135617107[61] = 0;
   out_4468061132135617107[62] = 0;
   out_4468061132135617107[63] = 0;
   out_4468061132135617107[64] = 0;
   out_4468061132135617107[65] = 0;
   out_4468061132135617107[66] = dt;
   out_4468061132135617107[67] = 0;
   out_4468061132135617107[68] = 0;
   out_4468061132135617107[69] = 0;
   out_4468061132135617107[70] = 0;
   out_4468061132135617107[71] = 0;
   out_4468061132135617107[72] = 0;
   out_4468061132135617107[73] = 0;
   out_4468061132135617107[74] = 0;
   out_4468061132135617107[75] = 0;
   out_4468061132135617107[76] = 1;
   out_4468061132135617107[77] = 0;
   out_4468061132135617107[78] = 0;
   out_4468061132135617107[79] = 0;
   out_4468061132135617107[80] = 0;
   out_4468061132135617107[81] = 0;
   out_4468061132135617107[82] = 0;
   out_4468061132135617107[83] = 0;
   out_4468061132135617107[84] = 0;
   out_4468061132135617107[85] = dt;
   out_4468061132135617107[86] = 0;
   out_4468061132135617107[87] = 0;
   out_4468061132135617107[88] = 0;
   out_4468061132135617107[89] = 0;
   out_4468061132135617107[90] = 0;
   out_4468061132135617107[91] = 0;
   out_4468061132135617107[92] = 0;
   out_4468061132135617107[93] = 0;
   out_4468061132135617107[94] = 0;
   out_4468061132135617107[95] = 1;
   out_4468061132135617107[96] = 0;
   out_4468061132135617107[97] = 0;
   out_4468061132135617107[98] = 0;
   out_4468061132135617107[99] = 0;
   out_4468061132135617107[100] = 0;
   out_4468061132135617107[101] = 0;
   out_4468061132135617107[102] = 0;
   out_4468061132135617107[103] = 0;
   out_4468061132135617107[104] = dt;
   out_4468061132135617107[105] = 0;
   out_4468061132135617107[106] = 0;
   out_4468061132135617107[107] = 0;
   out_4468061132135617107[108] = 0;
   out_4468061132135617107[109] = 0;
   out_4468061132135617107[110] = 0;
   out_4468061132135617107[111] = 0;
   out_4468061132135617107[112] = 0;
   out_4468061132135617107[113] = 0;
   out_4468061132135617107[114] = 1;
   out_4468061132135617107[115] = 0;
   out_4468061132135617107[116] = 0;
   out_4468061132135617107[117] = 0;
   out_4468061132135617107[118] = 0;
   out_4468061132135617107[119] = 0;
   out_4468061132135617107[120] = 0;
   out_4468061132135617107[121] = 0;
   out_4468061132135617107[122] = 0;
   out_4468061132135617107[123] = 0;
   out_4468061132135617107[124] = 0;
   out_4468061132135617107[125] = 0;
   out_4468061132135617107[126] = 0;
   out_4468061132135617107[127] = 0;
   out_4468061132135617107[128] = 0;
   out_4468061132135617107[129] = 0;
   out_4468061132135617107[130] = 0;
   out_4468061132135617107[131] = 0;
   out_4468061132135617107[132] = 0;
   out_4468061132135617107[133] = 1;
   out_4468061132135617107[134] = 0;
   out_4468061132135617107[135] = 0;
   out_4468061132135617107[136] = 0;
   out_4468061132135617107[137] = 0;
   out_4468061132135617107[138] = 0;
   out_4468061132135617107[139] = 0;
   out_4468061132135617107[140] = 0;
   out_4468061132135617107[141] = 0;
   out_4468061132135617107[142] = 0;
   out_4468061132135617107[143] = 0;
   out_4468061132135617107[144] = 0;
   out_4468061132135617107[145] = 0;
   out_4468061132135617107[146] = 0;
   out_4468061132135617107[147] = 0;
   out_4468061132135617107[148] = 0;
   out_4468061132135617107[149] = 0;
   out_4468061132135617107[150] = 0;
   out_4468061132135617107[151] = 0;
   out_4468061132135617107[152] = 1;
   out_4468061132135617107[153] = 0;
   out_4468061132135617107[154] = 0;
   out_4468061132135617107[155] = 0;
   out_4468061132135617107[156] = 0;
   out_4468061132135617107[157] = 0;
   out_4468061132135617107[158] = 0;
   out_4468061132135617107[159] = 0;
   out_4468061132135617107[160] = 0;
   out_4468061132135617107[161] = 0;
   out_4468061132135617107[162] = 0;
   out_4468061132135617107[163] = 0;
   out_4468061132135617107[164] = 0;
   out_4468061132135617107[165] = 0;
   out_4468061132135617107[166] = 0;
   out_4468061132135617107[167] = 0;
   out_4468061132135617107[168] = 0;
   out_4468061132135617107[169] = 0;
   out_4468061132135617107[170] = 0;
   out_4468061132135617107[171] = 1;
   out_4468061132135617107[172] = 0;
   out_4468061132135617107[173] = 0;
   out_4468061132135617107[174] = 0;
   out_4468061132135617107[175] = 0;
   out_4468061132135617107[176] = 0;
   out_4468061132135617107[177] = 0;
   out_4468061132135617107[178] = 0;
   out_4468061132135617107[179] = 0;
   out_4468061132135617107[180] = 0;
   out_4468061132135617107[181] = 0;
   out_4468061132135617107[182] = 0;
   out_4468061132135617107[183] = 0;
   out_4468061132135617107[184] = 0;
   out_4468061132135617107[185] = 0;
   out_4468061132135617107[186] = 0;
   out_4468061132135617107[187] = 0;
   out_4468061132135617107[188] = 0;
   out_4468061132135617107[189] = 0;
   out_4468061132135617107[190] = 1;
   out_4468061132135617107[191] = 0;
   out_4468061132135617107[192] = 0;
   out_4468061132135617107[193] = 0;
   out_4468061132135617107[194] = 0;
   out_4468061132135617107[195] = 0;
   out_4468061132135617107[196] = 0;
   out_4468061132135617107[197] = 0;
   out_4468061132135617107[198] = 0;
   out_4468061132135617107[199] = 0;
   out_4468061132135617107[200] = 0;
   out_4468061132135617107[201] = 0;
   out_4468061132135617107[202] = 0;
   out_4468061132135617107[203] = 0;
   out_4468061132135617107[204] = 0;
   out_4468061132135617107[205] = 0;
   out_4468061132135617107[206] = 0;
   out_4468061132135617107[207] = 0;
   out_4468061132135617107[208] = 0;
   out_4468061132135617107[209] = 1;
   out_4468061132135617107[210] = 0;
   out_4468061132135617107[211] = 0;
   out_4468061132135617107[212] = 0;
   out_4468061132135617107[213] = 0;
   out_4468061132135617107[214] = 0;
   out_4468061132135617107[215] = 0;
   out_4468061132135617107[216] = 0;
   out_4468061132135617107[217] = 0;
   out_4468061132135617107[218] = 0;
   out_4468061132135617107[219] = 0;
   out_4468061132135617107[220] = 0;
   out_4468061132135617107[221] = 0;
   out_4468061132135617107[222] = 0;
   out_4468061132135617107[223] = 0;
   out_4468061132135617107[224] = 0;
   out_4468061132135617107[225] = 0;
   out_4468061132135617107[226] = 0;
   out_4468061132135617107[227] = 0;
   out_4468061132135617107[228] = 1;
   out_4468061132135617107[229] = 0;
   out_4468061132135617107[230] = 0;
   out_4468061132135617107[231] = 0;
   out_4468061132135617107[232] = 0;
   out_4468061132135617107[233] = 0;
   out_4468061132135617107[234] = 0;
   out_4468061132135617107[235] = 0;
   out_4468061132135617107[236] = 0;
   out_4468061132135617107[237] = 0;
   out_4468061132135617107[238] = 0;
   out_4468061132135617107[239] = 0;
   out_4468061132135617107[240] = 0;
   out_4468061132135617107[241] = 0;
   out_4468061132135617107[242] = 0;
   out_4468061132135617107[243] = 0;
   out_4468061132135617107[244] = 0;
   out_4468061132135617107[245] = 0;
   out_4468061132135617107[246] = 0;
   out_4468061132135617107[247] = 1;
   out_4468061132135617107[248] = 0;
   out_4468061132135617107[249] = 0;
   out_4468061132135617107[250] = 0;
   out_4468061132135617107[251] = 0;
   out_4468061132135617107[252] = 0;
   out_4468061132135617107[253] = 0;
   out_4468061132135617107[254] = 0;
   out_4468061132135617107[255] = 0;
   out_4468061132135617107[256] = 0;
   out_4468061132135617107[257] = 0;
   out_4468061132135617107[258] = 0;
   out_4468061132135617107[259] = 0;
   out_4468061132135617107[260] = 0;
   out_4468061132135617107[261] = 0;
   out_4468061132135617107[262] = 0;
   out_4468061132135617107[263] = 0;
   out_4468061132135617107[264] = 0;
   out_4468061132135617107[265] = 0;
   out_4468061132135617107[266] = 1;
   out_4468061132135617107[267] = 0;
   out_4468061132135617107[268] = 0;
   out_4468061132135617107[269] = 0;
   out_4468061132135617107[270] = 0;
   out_4468061132135617107[271] = 0;
   out_4468061132135617107[272] = 0;
   out_4468061132135617107[273] = 0;
   out_4468061132135617107[274] = 0;
   out_4468061132135617107[275] = 0;
   out_4468061132135617107[276] = 0;
   out_4468061132135617107[277] = 0;
   out_4468061132135617107[278] = 0;
   out_4468061132135617107[279] = 0;
   out_4468061132135617107[280] = 0;
   out_4468061132135617107[281] = 0;
   out_4468061132135617107[282] = 0;
   out_4468061132135617107[283] = 0;
   out_4468061132135617107[284] = 0;
   out_4468061132135617107[285] = 1;
   out_4468061132135617107[286] = 0;
   out_4468061132135617107[287] = 0;
   out_4468061132135617107[288] = 0;
   out_4468061132135617107[289] = 0;
   out_4468061132135617107[290] = 0;
   out_4468061132135617107[291] = 0;
   out_4468061132135617107[292] = 0;
   out_4468061132135617107[293] = 0;
   out_4468061132135617107[294] = 0;
   out_4468061132135617107[295] = 0;
   out_4468061132135617107[296] = 0;
   out_4468061132135617107[297] = 0;
   out_4468061132135617107[298] = 0;
   out_4468061132135617107[299] = 0;
   out_4468061132135617107[300] = 0;
   out_4468061132135617107[301] = 0;
   out_4468061132135617107[302] = 0;
   out_4468061132135617107[303] = 0;
   out_4468061132135617107[304] = 1;
   out_4468061132135617107[305] = 0;
   out_4468061132135617107[306] = 0;
   out_4468061132135617107[307] = 0;
   out_4468061132135617107[308] = 0;
   out_4468061132135617107[309] = 0;
   out_4468061132135617107[310] = 0;
   out_4468061132135617107[311] = 0;
   out_4468061132135617107[312] = 0;
   out_4468061132135617107[313] = 0;
   out_4468061132135617107[314] = 0;
   out_4468061132135617107[315] = 0;
   out_4468061132135617107[316] = 0;
   out_4468061132135617107[317] = 0;
   out_4468061132135617107[318] = 0;
   out_4468061132135617107[319] = 0;
   out_4468061132135617107[320] = 0;
   out_4468061132135617107[321] = 0;
   out_4468061132135617107[322] = 0;
   out_4468061132135617107[323] = 1;
}
void h_4(double *state, double *unused, double *out_8537951274355795930) {
   out_8537951274355795930[0] = state[6] + state[9];
   out_8537951274355795930[1] = state[7] + state[10];
   out_8537951274355795930[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_8666262624305465815) {
   out_8666262624305465815[0] = 0;
   out_8666262624305465815[1] = 0;
   out_8666262624305465815[2] = 0;
   out_8666262624305465815[3] = 0;
   out_8666262624305465815[4] = 0;
   out_8666262624305465815[5] = 0;
   out_8666262624305465815[6] = 1;
   out_8666262624305465815[7] = 0;
   out_8666262624305465815[8] = 0;
   out_8666262624305465815[9] = 1;
   out_8666262624305465815[10] = 0;
   out_8666262624305465815[11] = 0;
   out_8666262624305465815[12] = 0;
   out_8666262624305465815[13] = 0;
   out_8666262624305465815[14] = 0;
   out_8666262624305465815[15] = 0;
   out_8666262624305465815[16] = 0;
   out_8666262624305465815[17] = 0;
   out_8666262624305465815[18] = 0;
   out_8666262624305465815[19] = 0;
   out_8666262624305465815[20] = 0;
   out_8666262624305465815[21] = 0;
   out_8666262624305465815[22] = 0;
   out_8666262624305465815[23] = 0;
   out_8666262624305465815[24] = 0;
   out_8666262624305465815[25] = 1;
   out_8666262624305465815[26] = 0;
   out_8666262624305465815[27] = 0;
   out_8666262624305465815[28] = 1;
   out_8666262624305465815[29] = 0;
   out_8666262624305465815[30] = 0;
   out_8666262624305465815[31] = 0;
   out_8666262624305465815[32] = 0;
   out_8666262624305465815[33] = 0;
   out_8666262624305465815[34] = 0;
   out_8666262624305465815[35] = 0;
   out_8666262624305465815[36] = 0;
   out_8666262624305465815[37] = 0;
   out_8666262624305465815[38] = 0;
   out_8666262624305465815[39] = 0;
   out_8666262624305465815[40] = 0;
   out_8666262624305465815[41] = 0;
   out_8666262624305465815[42] = 0;
   out_8666262624305465815[43] = 0;
   out_8666262624305465815[44] = 1;
   out_8666262624305465815[45] = 0;
   out_8666262624305465815[46] = 0;
   out_8666262624305465815[47] = 1;
   out_8666262624305465815[48] = 0;
   out_8666262624305465815[49] = 0;
   out_8666262624305465815[50] = 0;
   out_8666262624305465815[51] = 0;
   out_8666262624305465815[52] = 0;
   out_8666262624305465815[53] = 0;
}
void h_10(double *state, double *unused, double *out_3938211087776205721) {
   out_3938211087776205721[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_3938211087776205721[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_3938211087776205721[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_174742734438696480) {
   out_174742734438696480[0] = 0;
   out_174742734438696480[1] = 9.8100000000000005*cos(state[1]);
   out_174742734438696480[2] = 0;
   out_174742734438696480[3] = 0;
   out_174742734438696480[4] = -state[8];
   out_174742734438696480[5] = state[7];
   out_174742734438696480[6] = 0;
   out_174742734438696480[7] = state[5];
   out_174742734438696480[8] = -state[4];
   out_174742734438696480[9] = 0;
   out_174742734438696480[10] = 0;
   out_174742734438696480[11] = 0;
   out_174742734438696480[12] = 1;
   out_174742734438696480[13] = 0;
   out_174742734438696480[14] = 0;
   out_174742734438696480[15] = 1;
   out_174742734438696480[16] = 0;
   out_174742734438696480[17] = 0;
   out_174742734438696480[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_174742734438696480[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_174742734438696480[20] = 0;
   out_174742734438696480[21] = state[8];
   out_174742734438696480[22] = 0;
   out_174742734438696480[23] = -state[6];
   out_174742734438696480[24] = -state[5];
   out_174742734438696480[25] = 0;
   out_174742734438696480[26] = state[3];
   out_174742734438696480[27] = 0;
   out_174742734438696480[28] = 0;
   out_174742734438696480[29] = 0;
   out_174742734438696480[30] = 0;
   out_174742734438696480[31] = 1;
   out_174742734438696480[32] = 0;
   out_174742734438696480[33] = 0;
   out_174742734438696480[34] = 1;
   out_174742734438696480[35] = 0;
   out_174742734438696480[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_174742734438696480[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_174742734438696480[38] = 0;
   out_174742734438696480[39] = -state[7];
   out_174742734438696480[40] = state[6];
   out_174742734438696480[41] = 0;
   out_174742734438696480[42] = state[4];
   out_174742734438696480[43] = -state[3];
   out_174742734438696480[44] = 0;
   out_174742734438696480[45] = 0;
   out_174742734438696480[46] = 0;
   out_174742734438696480[47] = 0;
   out_174742734438696480[48] = 0;
   out_174742734438696480[49] = 0;
   out_174742734438696480[50] = 1;
   out_174742734438696480[51] = 0;
   out_174742734438696480[52] = 0;
   out_174742734438696480[53] = 1;
}
void h_13(double *state, double *unused, double *out_5297089715949622669) {
   out_5297089715949622669[0] = state[3];
   out_5297089715949622669[1] = state[4];
   out_5297089715949622669[2] = state[5];
}
void H_13(double *state, double *unused, double *out_5453988798973133014) {
   out_5453988798973133014[0] = 0;
   out_5453988798973133014[1] = 0;
   out_5453988798973133014[2] = 0;
   out_5453988798973133014[3] = 1;
   out_5453988798973133014[4] = 0;
   out_5453988798973133014[5] = 0;
   out_5453988798973133014[6] = 0;
   out_5453988798973133014[7] = 0;
   out_5453988798973133014[8] = 0;
   out_5453988798973133014[9] = 0;
   out_5453988798973133014[10] = 0;
   out_5453988798973133014[11] = 0;
   out_5453988798973133014[12] = 0;
   out_5453988798973133014[13] = 0;
   out_5453988798973133014[14] = 0;
   out_5453988798973133014[15] = 0;
   out_5453988798973133014[16] = 0;
   out_5453988798973133014[17] = 0;
   out_5453988798973133014[18] = 0;
   out_5453988798973133014[19] = 0;
   out_5453988798973133014[20] = 0;
   out_5453988798973133014[21] = 0;
   out_5453988798973133014[22] = 1;
   out_5453988798973133014[23] = 0;
   out_5453988798973133014[24] = 0;
   out_5453988798973133014[25] = 0;
   out_5453988798973133014[26] = 0;
   out_5453988798973133014[27] = 0;
   out_5453988798973133014[28] = 0;
   out_5453988798973133014[29] = 0;
   out_5453988798973133014[30] = 0;
   out_5453988798973133014[31] = 0;
   out_5453988798973133014[32] = 0;
   out_5453988798973133014[33] = 0;
   out_5453988798973133014[34] = 0;
   out_5453988798973133014[35] = 0;
   out_5453988798973133014[36] = 0;
   out_5453988798973133014[37] = 0;
   out_5453988798973133014[38] = 0;
   out_5453988798973133014[39] = 0;
   out_5453988798973133014[40] = 0;
   out_5453988798973133014[41] = 1;
   out_5453988798973133014[42] = 0;
   out_5453988798973133014[43] = 0;
   out_5453988798973133014[44] = 0;
   out_5453988798973133014[45] = 0;
   out_5453988798973133014[46] = 0;
   out_5453988798973133014[47] = 0;
   out_5453988798973133014[48] = 0;
   out_5453988798973133014[49] = 0;
   out_5453988798973133014[50] = 0;
   out_5453988798973133014[51] = 0;
   out_5453988798973133014[52] = 0;
   out_5453988798973133014[53] = 0;
}
void h_14(double *state, double *unused, double *out_4183689480595321327) {
   out_4183689480595321327[0] = state[6];
   out_4183689480595321327[1] = state[7];
   out_4183689480595321327[2] = state[8];
}
void H_14(double *state, double *unused, double *out_4703021767965981286) {
   out_4703021767965981286[0] = 0;
   out_4703021767965981286[1] = 0;
   out_4703021767965981286[2] = 0;
   out_4703021767965981286[3] = 0;
   out_4703021767965981286[4] = 0;
   out_4703021767965981286[5] = 0;
   out_4703021767965981286[6] = 1;
   out_4703021767965981286[7] = 0;
   out_4703021767965981286[8] = 0;
   out_4703021767965981286[9] = 0;
   out_4703021767965981286[10] = 0;
   out_4703021767965981286[11] = 0;
   out_4703021767965981286[12] = 0;
   out_4703021767965981286[13] = 0;
   out_4703021767965981286[14] = 0;
   out_4703021767965981286[15] = 0;
   out_4703021767965981286[16] = 0;
   out_4703021767965981286[17] = 0;
   out_4703021767965981286[18] = 0;
   out_4703021767965981286[19] = 0;
   out_4703021767965981286[20] = 0;
   out_4703021767965981286[21] = 0;
   out_4703021767965981286[22] = 0;
   out_4703021767965981286[23] = 0;
   out_4703021767965981286[24] = 0;
   out_4703021767965981286[25] = 1;
   out_4703021767965981286[26] = 0;
   out_4703021767965981286[27] = 0;
   out_4703021767965981286[28] = 0;
   out_4703021767965981286[29] = 0;
   out_4703021767965981286[30] = 0;
   out_4703021767965981286[31] = 0;
   out_4703021767965981286[32] = 0;
   out_4703021767965981286[33] = 0;
   out_4703021767965981286[34] = 0;
   out_4703021767965981286[35] = 0;
   out_4703021767965981286[36] = 0;
   out_4703021767965981286[37] = 0;
   out_4703021767965981286[38] = 0;
   out_4703021767965981286[39] = 0;
   out_4703021767965981286[40] = 0;
   out_4703021767965981286[41] = 0;
   out_4703021767965981286[42] = 0;
   out_4703021767965981286[43] = 0;
   out_4703021767965981286[44] = 1;
   out_4703021767965981286[45] = 0;
   out_4703021767965981286[46] = 0;
   out_4703021767965981286[47] = 0;
   out_4703021767965981286[48] = 0;
   out_4703021767965981286[49] = 0;
   out_4703021767965981286[50] = 0;
   out_4703021767965981286[51] = 0;
   out_4703021767965981286[52] = 0;
   out_4703021767965981286[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_4086576654110710235) {
  err_fun(nom_x, delta_x, out_4086576654110710235);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_2313811691311446672) {
  inv_err_fun(nom_x, true_x, out_2313811691311446672);
}
void pose_H_mod_fun(double *state, double *out_2818180817553507094) {
  H_mod_fun(state, out_2818180817553507094);
}
void pose_f_fun(double *state, double dt, double *out_6792618081935305749) {
  f_fun(state,  dt, out_6792618081935305749);
}
void pose_F_fun(double *state, double dt, double *out_4468061132135617107) {
  F_fun(state,  dt, out_4468061132135617107);
}
void pose_h_4(double *state, double *unused, double *out_8537951274355795930) {
  h_4(state, unused, out_8537951274355795930);
}
void pose_H_4(double *state, double *unused, double *out_8666262624305465815) {
  H_4(state, unused, out_8666262624305465815);
}
void pose_h_10(double *state, double *unused, double *out_3938211087776205721) {
  h_10(state, unused, out_3938211087776205721);
}
void pose_H_10(double *state, double *unused, double *out_174742734438696480) {
  H_10(state, unused, out_174742734438696480);
}
void pose_h_13(double *state, double *unused, double *out_5297089715949622669) {
  h_13(state, unused, out_5297089715949622669);
}
void pose_H_13(double *state, double *unused, double *out_5453988798973133014) {
  H_13(state, unused, out_5453988798973133014);
}
void pose_h_14(double *state, double *unused, double *out_4183689480595321327) {
  h_14(state, unused, out_4183689480595321327);
}
void pose_H_14(double *state, double *unused, double *out_4703021767965981286) {
  H_14(state, unused, out_4703021767965981286);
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
