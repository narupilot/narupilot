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
void err_fun(double *nom_x, double *delta_x, double *out_1815425020230448845) {
   out_1815425020230448845[0] = delta_x[0] + nom_x[0];
   out_1815425020230448845[1] = delta_x[1] + nom_x[1];
   out_1815425020230448845[2] = delta_x[2] + nom_x[2];
   out_1815425020230448845[3] = delta_x[3] + nom_x[3];
   out_1815425020230448845[4] = delta_x[4] + nom_x[4];
   out_1815425020230448845[5] = delta_x[5] + nom_x[5];
   out_1815425020230448845[6] = delta_x[6] + nom_x[6];
   out_1815425020230448845[7] = delta_x[7] + nom_x[7];
   out_1815425020230448845[8] = delta_x[8] + nom_x[8];
   out_1815425020230448845[9] = delta_x[9] + nom_x[9];
   out_1815425020230448845[10] = delta_x[10] + nom_x[10];
   out_1815425020230448845[11] = delta_x[11] + nom_x[11];
   out_1815425020230448845[12] = delta_x[12] + nom_x[12];
   out_1815425020230448845[13] = delta_x[13] + nom_x[13];
   out_1815425020230448845[14] = delta_x[14] + nom_x[14];
   out_1815425020230448845[15] = delta_x[15] + nom_x[15];
   out_1815425020230448845[16] = delta_x[16] + nom_x[16];
   out_1815425020230448845[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_554352355437978139) {
   out_554352355437978139[0] = -nom_x[0] + true_x[0];
   out_554352355437978139[1] = -nom_x[1] + true_x[1];
   out_554352355437978139[2] = -nom_x[2] + true_x[2];
   out_554352355437978139[3] = -nom_x[3] + true_x[3];
   out_554352355437978139[4] = -nom_x[4] + true_x[4];
   out_554352355437978139[5] = -nom_x[5] + true_x[5];
   out_554352355437978139[6] = -nom_x[6] + true_x[6];
   out_554352355437978139[7] = -nom_x[7] + true_x[7];
   out_554352355437978139[8] = -nom_x[8] + true_x[8];
   out_554352355437978139[9] = -nom_x[9] + true_x[9];
   out_554352355437978139[10] = -nom_x[10] + true_x[10];
   out_554352355437978139[11] = -nom_x[11] + true_x[11];
   out_554352355437978139[12] = -nom_x[12] + true_x[12];
   out_554352355437978139[13] = -nom_x[13] + true_x[13];
   out_554352355437978139[14] = -nom_x[14] + true_x[14];
   out_554352355437978139[15] = -nom_x[15] + true_x[15];
   out_554352355437978139[16] = -nom_x[16] + true_x[16];
   out_554352355437978139[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_4710186225229194827) {
   out_4710186225229194827[0] = 1.0;
   out_4710186225229194827[1] = 0.0;
   out_4710186225229194827[2] = 0.0;
   out_4710186225229194827[3] = 0.0;
   out_4710186225229194827[4] = 0.0;
   out_4710186225229194827[5] = 0.0;
   out_4710186225229194827[6] = 0.0;
   out_4710186225229194827[7] = 0.0;
   out_4710186225229194827[8] = 0.0;
   out_4710186225229194827[9] = 0.0;
   out_4710186225229194827[10] = 0.0;
   out_4710186225229194827[11] = 0.0;
   out_4710186225229194827[12] = 0.0;
   out_4710186225229194827[13] = 0.0;
   out_4710186225229194827[14] = 0.0;
   out_4710186225229194827[15] = 0.0;
   out_4710186225229194827[16] = 0.0;
   out_4710186225229194827[17] = 0.0;
   out_4710186225229194827[18] = 0.0;
   out_4710186225229194827[19] = 1.0;
   out_4710186225229194827[20] = 0.0;
   out_4710186225229194827[21] = 0.0;
   out_4710186225229194827[22] = 0.0;
   out_4710186225229194827[23] = 0.0;
   out_4710186225229194827[24] = 0.0;
   out_4710186225229194827[25] = 0.0;
   out_4710186225229194827[26] = 0.0;
   out_4710186225229194827[27] = 0.0;
   out_4710186225229194827[28] = 0.0;
   out_4710186225229194827[29] = 0.0;
   out_4710186225229194827[30] = 0.0;
   out_4710186225229194827[31] = 0.0;
   out_4710186225229194827[32] = 0.0;
   out_4710186225229194827[33] = 0.0;
   out_4710186225229194827[34] = 0.0;
   out_4710186225229194827[35] = 0.0;
   out_4710186225229194827[36] = 0.0;
   out_4710186225229194827[37] = 0.0;
   out_4710186225229194827[38] = 1.0;
   out_4710186225229194827[39] = 0.0;
   out_4710186225229194827[40] = 0.0;
   out_4710186225229194827[41] = 0.0;
   out_4710186225229194827[42] = 0.0;
   out_4710186225229194827[43] = 0.0;
   out_4710186225229194827[44] = 0.0;
   out_4710186225229194827[45] = 0.0;
   out_4710186225229194827[46] = 0.0;
   out_4710186225229194827[47] = 0.0;
   out_4710186225229194827[48] = 0.0;
   out_4710186225229194827[49] = 0.0;
   out_4710186225229194827[50] = 0.0;
   out_4710186225229194827[51] = 0.0;
   out_4710186225229194827[52] = 0.0;
   out_4710186225229194827[53] = 0.0;
   out_4710186225229194827[54] = 0.0;
   out_4710186225229194827[55] = 0.0;
   out_4710186225229194827[56] = 0.0;
   out_4710186225229194827[57] = 1.0;
   out_4710186225229194827[58] = 0.0;
   out_4710186225229194827[59] = 0.0;
   out_4710186225229194827[60] = 0.0;
   out_4710186225229194827[61] = 0.0;
   out_4710186225229194827[62] = 0.0;
   out_4710186225229194827[63] = 0.0;
   out_4710186225229194827[64] = 0.0;
   out_4710186225229194827[65] = 0.0;
   out_4710186225229194827[66] = 0.0;
   out_4710186225229194827[67] = 0.0;
   out_4710186225229194827[68] = 0.0;
   out_4710186225229194827[69] = 0.0;
   out_4710186225229194827[70] = 0.0;
   out_4710186225229194827[71] = 0.0;
   out_4710186225229194827[72] = 0.0;
   out_4710186225229194827[73] = 0.0;
   out_4710186225229194827[74] = 0.0;
   out_4710186225229194827[75] = 0.0;
   out_4710186225229194827[76] = 1.0;
   out_4710186225229194827[77] = 0.0;
   out_4710186225229194827[78] = 0.0;
   out_4710186225229194827[79] = 0.0;
   out_4710186225229194827[80] = 0.0;
   out_4710186225229194827[81] = 0.0;
   out_4710186225229194827[82] = 0.0;
   out_4710186225229194827[83] = 0.0;
   out_4710186225229194827[84] = 0.0;
   out_4710186225229194827[85] = 0.0;
   out_4710186225229194827[86] = 0.0;
   out_4710186225229194827[87] = 0.0;
   out_4710186225229194827[88] = 0.0;
   out_4710186225229194827[89] = 0.0;
   out_4710186225229194827[90] = 0.0;
   out_4710186225229194827[91] = 0.0;
   out_4710186225229194827[92] = 0.0;
   out_4710186225229194827[93] = 0.0;
   out_4710186225229194827[94] = 0.0;
   out_4710186225229194827[95] = 1.0;
   out_4710186225229194827[96] = 0.0;
   out_4710186225229194827[97] = 0.0;
   out_4710186225229194827[98] = 0.0;
   out_4710186225229194827[99] = 0.0;
   out_4710186225229194827[100] = 0.0;
   out_4710186225229194827[101] = 0.0;
   out_4710186225229194827[102] = 0.0;
   out_4710186225229194827[103] = 0.0;
   out_4710186225229194827[104] = 0.0;
   out_4710186225229194827[105] = 0.0;
   out_4710186225229194827[106] = 0.0;
   out_4710186225229194827[107] = 0.0;
   out_4710186225229194827[108] = 0.0;
   out_4710186225229194827[109] = 0.0;
   out_4710186225229194827[110] = 0.0;
   out_4710186225229194827[111] = 0.0;
   out_4710186225229194827[112] = 0.0;
   out_4710186225229194827[113] = 0.0;
   out_4710186225229194827[114] = 1.0;
   out_4710186225229194827[115] = 0.0;
   out_4710186225229194827[116] = 0.0;
   out_4710186225229194827[117] = 0.0;
   out_4710186225229194827[118] = 0.0;
   out_4710186225229194827[119] = 0.0;
   out_4710186225229194827[120] = 0.0;
   out_4710186225229194827[121] = 0.0;
   out_4710186225229194827[122] = 0.0;
   out_4710186225229194827[123] = 0.0;
   out_4710186225229194827[124] = 0.0;
   out_4710186225229194827[125] = 0.0;
   out_4710186225229194827[126] = 0.0;
   out_4710186225229194827[127] = 0.0;
   out_4710186225229194827[128] = 0.0;
   out_4710186225229194827[129] = 0.0;
   out_4710186225229194827[130] = 0.0;
   out_4710186225229194827[131] = 0.0;
   out_4710186225229194827[132] = 0.0;
   out_4710186225229194827[133] = 1.0;
   out_4710186225229194827[134] = 0.0;
   out_4710186225229194827[135] = 0.0;
   out_4710186225229194827[136] = 0.0;
   out_4710186225229194827[137] = 0.0;
   out_4710186225229194827[138] = 0.0;
   out_4710186225229194827[139] = 0.0;
   out_4710186225229194827[140] = 0.0;
   out_4710186225229194827[141] = 0.0;
   out_4710186225229194827[142] = 0.0;
   out_4710186225229194827[143] = 0.0;
   out_4710186225229194827[144] = 0.0;
   out_4710186225229194827[145] = 0.0;
   out_4710186225229194827[146] = 0.0;
   out_4710186225229194827[147] = 0.0;
   out_4710186225229194827[148] = 0.0;
   out_4710186225229194827[149] = 0.0;
   out_4710186225229194827[150] = 0.0;
   out_4710186225229194827[151] = 0.0;
   out_4710186225229194827[152] = 1.0;
   out_4710186225229194827[153] = 0.0;
   out_4710186225229194827[154] = 0.0;
   out_4710186225229194827[155] = 0.0;
   out_4710186225229194827[156] = 0.0;
   out_4710186225229194827[157] = 0.0;
   out_4710186225229194827[158] = 0.0;
   out_4710186225229194827[159] = 0.0;
   out_4710186225229194827[160] = 0.0;
   out_4710186225229194827[161] = 0.0;
   out_4710186225229194827[162] = 0.0;
   out_4710186225229194827[163] = 0.0;
   out_4710186225229194827[164] = 0.0;
   out_4710186225229194827[165] = 0.0;
   out_4710186225229194827[166] = 0.0;
   out_4710186225229194827[167] = 0.0;
   out_4710186225229194827[168] = 0.0;
   out_4710186225229194827[169] = 0.0;
   out_4710186225229194827[170] = 0.0;
   out_4710186225229194827[171] = 1.0;
   out_4710186225229194827[172] = 0.0;
   out_4710186225229194827[173] = 0.0;
   out_4710186225229194827[174] = 0.0;
   out_4710186225229194827[175] = 0.0;
   out_4710186225229194827[176] = 0.0;
   out_4710186225229194827[177] = 0.0;
   out_4710186225229194827[178] = 0.0;
   out_4710186225229194827[179] = 0.0;
   out_4710186225229194827[180] = 0.0;
   out_4710186225229194827[181] = 0.0;
   out_4710186225229194827[182] = 0.0;
   out_4710186225229194827[183] = 0.0;
   out_4710186225229194827[184] = 0.0;
   out_4710186225229194827[185] = 0.0;
   out_4710186225229194827[186] = 0.0;
   out_4710186225229194827[187] = 0.0;
   out_4710186225229194827[188] = 0.0;
   out_4710186225229194827[189] = 0.0;
   out_4710186225229194827[190] = 1.0;
   out_4710186225229194827[191] = 0.0;
   out_4710186225229194827[192] = 0.0;
   out_4710186225229194827[193] = 0.0;
   out_4710186225229194827[194] = 0.0;
   out_4710186225229194827[195] = 0.0;
   out_4710186225229194827[196] = 0.0;
   out_4710186225229194827[197] = 0.0;
   out_4710186225229194827[198] = 0.0;
   out_4710186225229194827[199] = 0.0;
   out_4710186225229194827[200] = 0.0;
   out_4710186225229194827[201] = 0.0;
   out_4710186225229194827[202] = 0.0;
   out_4710186225229194827[203] = 0.0;
   out_4710186225229194827[204] = 0.0;
   out_4710186225229194827[205] = 0.0;
   out_4710186225229194827[206] = 0.0;
   out_4710186225229194827[207] = 0.0;
   out_4710186225229194827[208] = 0.0;
   out_4710186225229194827[209] = 1.0;
   out_4710186225229194827[210] = 0.0;
   out_4710186225229194827[211] = 0.0;
   out_4710186225229194827[212] = 0.0;
   out_4710186225229194827[213] = 0.0;
   out_4710186225229194827[214] = 0.0;
   out_4710186225229194827[215] = 0.0;
   out_4710186225229194827[216] = 0.0;
   out_4710186225229194827[217] = 0.0;
   out_4710186225229194827[218] = 0.0;
   out_4710186225229194827[219] = 0.0;
   out_4710186225229194827[220] = 0.0;
   out_4710186225229194827[221] = 0.0;
   out_4710186225229194827[222] = 0.0;
   out_4710186225229194827[223] = 0.0;
   out_4710186225229194827[224] = 0.0;
   out_4710186225229194827[225] = 0.0;
   out_4710186225229194827[226] = 0.0;
   out_4710186225229194827[227] = 0.0;
   out_4710186225229194827[228] = 1.0;
   out_4710186225229194827[229] = 0.0;
   out_4710186225229194827[230] = 0.0;
   out_4710186225229194827[231] = 0.0;
   out_4710186225229194827[232] = 0.0;
   out_4710186225229194827[233] = 0.0;
   out_4710186225229194827[234] = 0.0;
   out_4710186225229194827[235] = 0.0;
   out_4710186225229194827[236] = 0.0;
   out_4710186225229194827[237] = 0.0;
   out_4710186225229194827[238] = 0.0;
   out_4710186225229194827[239] = 0.0;
   out_4710186225229194827[240] = 0.0;
   out_4710186225229194827[241] = 0.0;
   out_4710186225229194827[242] = 0.0;
   out_4710186225229194827[243] = 0.0;
   out_4710186225229194827[244] = 0.0;
   out_4710186225229194827[245] = 0.0;
   out_4710186225229194827[246] = 0.0;
   out_4710186225229194827[247] = 1.0;
   out_4710186225229194827[248] = 0.0;
   out_4710186225229194827[249] = 0.0;
   out_4710186225229194827[250] = 0.0;
   out_4710186225229194827[251] = 0.0;
   out_4710186225229194827[252] = 0.0;
   out_4710186225229194827[253] = 0.0;
   out_4710186225229194827[254] = 0.0;
   out_4710186225229194827[255] = 0.0;
   out_4710186225229194827[256] = 0.0;
   out_4710186225229194827[257] = 0.0;
   out_4710186225229194827[258] = 0.0;
   out_4710186225229194827[259] = 0.0;
   out_4710186225229194827[260] = 0.0;
   out_4710186225229194827[261] = 0.0;
   out_4710186225229194827[262] = 0.0;
   out_4710186225229194827[263] = 0.0;
   out_4710186225229194827[264] = 0.0;
   out_4710186225229194827[265] = 0.0;
   out_4710186225229194827[266] = 1.0;
   out_4710186225229194827[267] = 0.0;
   out_4710186225229194827[268] = 0.0;
   out_4710186225229194827[269] = 0.0;
   out_4710186225229194827[270] = 0.0;
   out_4710186225229194827[271] = 0.0;
   out_4710186225229194827[272] = 0.0;
   out_4710186225229194827[273] = 0.0;
   out_4710186225229194827[274] = 0.0;
   out_4710186225229194827[275] = 0.0;
   out_4710186225229194827[276] = 0.0;
   out_4710186225229194827[277] = 0.0;
   out_4710186225229194827[278] = 0.0;
   out_4710186225229194827[279] = 0.0;
   out_4710186225229194827[280] = 0.0;
   out_4710186225229194827[281] = 0.0;
   out_4710186225229194827[282] = 0.0;
   out_4710186225229194827[283] = 0.0;
   out_4710186225229194827[284] = 0.0;
   out_4710186225229194827[285] = 1.0;
   out_4710186225229194827[286] = 0.0;
   out_4710186225229194827[287] = 0.0;
   out_4710186225229194827[288] = 0.0;
   out_4710186225229194827[289] = 0.0;
   out_4710186225229194827[290] = 0.0;
   out_4710186225229194827[291] = 0.0;
   out_4710186225229194827[292] = 0.0;
   out_4710186225229194827[293] = 0.0;
   out_4710186225229194827[294] = 0.0;
   out_4710186225229194827[295] = 0.0;
   out_4710186225229194827[296] = 0.0;
   out_4710186225229194827[297] = 0.0;
   out_4710186225229194827[298] = 0.0;
   out_4710186225229194827[299] = 0.0;
   out_4710186225229194827[300] = 0.0;
   out_4710186225229194827[301] = 0.0;
   out_4710186225229194827[302] = 0.0;
   out_4710186225229194827[303] = 0.0;
   out_4710186225229194827[304] = 1.0;
   out_4710186225229194827[305] = 0.0;
   out_4710186225229194827[306] = 0.0;
   out_4710186225229194827[307] = 0.0;
   out_4710186225229194827[308] = 0.0;
   out_4710186225229194827[309] = 0.0;
   out_4710186225229194827[310] = 0.0;
   out_4710186225229194827[311] = 0.0;
   out_4710186225229194827[312] = 0.0;
   out_4710186225229194827[313] = 0.0;
   out_4710186225229194827[314] = 0.0;
   out_4710186225229194827[315] = 0.0;
   out_4710186225229194827[316] = 0.0;
   out_4710186225229194827[317] = 0.0;
   out_4710186225229194827[318] = 0.0;
   out_4710186225229194827[319] = 0.0;
   out_4710186225229194827[320] = 0.0;
   out_4710186225229194827[321] = 0.0;
   out_4710186225229194827[322] = 0.0;
   out_4710186225229194827[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_6279824333378999346) {
   out_6279824333378999346[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_6279824333378999346[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_6279824333378999346[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_6279824333378999346[3] = dt*state[12] + state[3];
   out_6279824333378999346[4] = dt*state[13] + state[4];
   out_6279824333378999346[5] = dt*state[14] + state[5];
   out_6279824333378999346[6] = state[6];
   out_6279824333378999346[7] = state[7];
   out_6279824333378999346[8] = state[8];
   out_6279824333378999346[9] = state[9];
   out_6279824333378999346[10] = state[10];
   out_6279824333378999346[11] = state[11];
   out_6279824333378999346[12] = state[12];
   out_6279824333378999346[13] = state[13];
   out_6279824333378999346[14] = state[14];
   out_6279824333378999346[15] = state[15];
   out_6279824333378999346[16] = state[16];
   out_6279824333378999346[17] = state[17];
}
void F_fun(double *state, double dt, double *out_6528268115986572816) {
   out_6528268115986572816[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6528268115986572816[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6528268115986572816[2] = 0;
   out_6528268115986572816[3] = 0;
   out_6528268115986572816[4] = 0;
   out_6528268115986572816[5] = 0;
   out_6528268115986572816[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6528268115986572816[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6528268115986572816[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6528268115986572816[9] = 0;
   out_6528268115986572816[10] = 0;
   out_6528268115986572816[11] = 0;
   out_6528268115986572816[12] = 0;
   out_6528268115986572816[13] = 0;
   out_6528268115986572816[14] = 0;
   out_6528268115986572816[15] = 0;
   out_6528268115986572816[16] = 0;
   out_6528268115986572816[17] = 0;
   out_6528268115986572816[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_6528268115986572816[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_6528268115986572816[20] = 0;
   out_6528268115986572816[21] = 0;
   out_6528268115986572816[22] = 0;
   out_6528268115986572816[23] = 0;
   out_6528268115986572816[24] = 0;
   out_6528268115986572816[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_6528268115986572816[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_6528268115986572816[27] = 0;
   out_6528268115986572816[28] = 0;
   out_6528268115986572816[29] = 0;
   out_6528268115986572816[30] = 0;
   out_6528268115986572816[31] = 0;
   out_6528268115986572816[32] = 0;
   out_6528268115986572816[33] = 0;
   out_6528268115986572816[34] = 0;
   out_6528268115986572816[35] = 0;
   out_6528268115986572816[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6528268115986572816[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6528268115986572816[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6528268115986572816[39] = 0;
   out_6528268115986572816[40] = 0;
   out_6528268115986572816[41] = 0;
   out_6528268115986572816[42] = 0;
   out_6528268115986572816[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6528268115986572816[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6528268115986572816[45] = 0;
   out_6528268115986572816[46] = 0;
   out_6528268115986572816[47] = 0;
   out_6528268115986572816[48] = 0;
   out_6528268115986572816[49] = 0;
   out_6528268115986572816[50] = 0;
   out_6528268115986572816[51] = 0;
   out_6528268115986572816[52] = 0;
   out_6528268115986572816[53] = 0;
   out_6528268115986572816[54] = 0;
   out_6528268115986572816[55] = 0;
   out_6528268115986572816[56] = 0;
   out_6528268115986572816[57] = 1;
   out_6528268115986572816[58] = 0;
   out_6528268115986572816[59] = 0;
   out_6528268115986572816[60] = 0;
   out_6528268115986572816[61] = 0;
   out_6528268115986572816[62] = 0;
   out_6528268115986572816[63] = 0;
   out_6528268115986572816[64] = 0;
   out_6528268115986572816[65] = 0;
   out_6528268115986572816[66] = dt;
   out_6528268115986572816[67] = 0;
   out_6528268115986572816[68] = 0;
   out_6528268115986572816[69] = 0;
   out_6528268115986572816[70] = 0;
   out_6528268115986572816[71] = 0;
   out_6528268115986572816[72] = 0;
   out_6528268115986572816[73] = 0;
   out_6528268115986572816[74] = 0;
   out_6528268115986572816[75] = 0;
   out_6528268115986572816[76] = 1;
   out_6528268115986572816[77] = 0;
   out_6528268115986572816[78] = 0;
   out_6528268115986572816[79] = 0;
   out_6528268115986572816[80] = 0;
   out_6528268115986572816[81] = 0;
   out_6528268115986572816[82] = 0;
   out_6528268115986572816[83] = 0;
   out_6528268115986572816[84] = 0;
   out_6528268115986572816[85] = dt;
   out_6528268115986572816[86] = 0;
   out_6528268115986572816[87] = 0;
   out_6528268115986572816[88] = 0;
   out_6528268115986572816[89] = 0;
   out_6528268115986572816[90] = 0;
   out_6528268115986572816[91] = 0;
   out_6528268115986572816[92] = 0;
   out_6528268115986572816[93] = 0;
   out_6528268115986572816[94] = 0;
   out_6528268115986572816[95] = 1;
   out_6528268115986572816[96] = 0;
   out_6528268115986572816[97] = 0;
   out_6528268115986572816[98] = 0;
   out_6528268115986572816[99] = 0;
   out_6528268115986572816[100] = 0;
   out_6528268115986572816[101] = 0;
   out_6528268115986572816[102] = 0;
   out_6528268115986572816[103] = 0;
   out_6528268115986572816[104] = dt;
   out_6528268115986572816[105] = 0;
   out_6528268115986572816[106] = 0;
   out_6528268115986572816[107] = 0;
   out_6528268115986572816[108] = 0;
   out_6528268115986572816[109] = 0;
   out_6528268115986572816[110] = 0;
   out_6528268115986572816[111] = 0;
   out_6528268115986572816[112] = 0;
   out_6528268115986572816[113] = 0;
   out_6528268115986572816[114] = 1;
   out_6528268115986572816[115] = 0;
   out_6528268115986572816[116] = 0;
   out_6528268115986572816[117] = 0;
   out_6528268115986572816[118] = 0;
   out_6528268115986572816[119] = 0;
   out_6528268115986572816[120] = 0;
   out_6528268115986572816[121] = 0;
   out_6528268115986572816[122] = 0;
   out_6528268115986572816[123] = 0;
   out_6528268115986572816[124] = 0;
   out_6528268115986572816[125] = 0;
   out_6528268115986572816[126] = 0;
   out_6528268115986572816[127] = 0;
   out_6528268115986572816[128] = 0;
   out_6528268115986572816[129] = 0;
   out_6528268115986572816[130] = 0;
   out_6528268115986572816[131] = 0;
   out_6528268115986572816[132] = 0;
   out_6528268115986572816[133] = 1;
   out_6528268115986572816[134] = 0;
   out_6528268115986572816[135] = 0;
   out_6528268115986572816[136] = 0;
   out_6528268115986572816[137] = 0;
   out_6528268115986572816[138] = 0;
   out_6528268115986572816[139] = 0;
   out_6528268115986572816[140] = 0;
   out_6528268115986572816[141] = 0;
   out_6528268115986572816[142] = 0;
   out_6528268115986572816[143] = 0;
   out_6528268115986572816[144] = 0;
   out_6528268115986572816[145] = 0;
   out_6528268115986572816[146] = 0;
   out_6528268115986572816[147] = 0;
   out_6528268115986572816[148] = 0;
   out_6528268115986572816[149] = 0;
   out_6528268115986572816[150] = 0;
   out_6528268115986572816[151] = 0;
   out_6528268115986572816[152] = 1;
   out_6528268115986572816[153] = 0;
   out_6528268115986572816[154] = 0;
   out_6528268115986572816[155] = 0;
   out_6528268115986572816[156] = 0;
   out_6528268115986572816[157] = 0;
   out_6528268115986572816[158] = 0;
   out_6528268115986572816[159] = 0;
   out_6528268115986572816[160] = 0;
   out_6528268115986572816[161] = 0;
   out_6528268115986572816[162] = 0;
   out_6528268115986572816[163] = 0;
   out_6528268115986572816[164] = 0;
   out_6528268115986572816[165] = 0;
   out_6528268115986572816[166] = 0;
   out_6528268115986572816[167] = 0;
   out_6528268115986572816[168] = 0;
   out_6528268115986572816[169] = 0;
   out_6528268115986572816[170] = 0;
   out_6528268115986572816[171] = 1;
   out_6528268115986572816[172] = 0;
   out_6528268115986572816[173] = 0;
   out_6528268115986572816[174] = 0;
   out_6528268115986572816[175] = 0;
   out_6528268115986572816[176] = 0;
   out_6528268115986572816[177] = 0;
   out_6528268115986572816[178] = 0;
   out_6528268115986572816[179] = 0;
   out_6528268115986572816[180] = 0;
   out_6528268115986572816[181] = 0;
   out_6528268115986572816[182] = 0;
   out_6528268115986572816[183] = 0;
   out_6528268115986572816[184] = 0;
   out_6528268115986572816[185] = 0;
   out_6528268115986572816[186] = 0;
   out_6528268115986572816[187] = 0;
   out_6528268115986572816[188] = 0;
   out_6528268115986572816[189] = 0;
   out_6528268115986572816[190] = 1;
   out_6528268115986572816[191] = 0;
   out_6528268115986572816[192] = 0;
   out_6528268115986572816[193] = 0;
   out_6528268115986572816[194] = 0;
   out_6528268115986572816[195] = 0;
   out_6528268115986572816[196] = 0;
   out_6528268115986572816[197] = 0;
   out_6528268115986572816[198] = 0;
   out_6528268115986572816[199] = 0;
   out_6528268115986572816[200] = 0;
   out_6528268115986572816[201] = 0;
   out_6528268115986572816[202] = 0;
   out_6528268115986572816[203] = 0;
   out_6528268115986572816[204] = 0;
   out_6528268115986572816[205] = 0;
   out_6528268115986572816[206] = 0;
   out_6528268115986572816[207] = 0;
   out_6528268115986572816[208] = 0;
   out_6528268115986572816[209] = 1;
   out_6528268115986572816[210] = 0;
   out_6528268115986572816[211] = 0;
   out_6528268115986572816[212] = 0;
   out_6528268115986572816[213] = 0;
   out_6528268115986572816[214] = 0;
   out_6528268115986572816[215] = 0;
   out_6528268115986572816[216] = 0;
   out_6528268115986572816[217] = 0;
   out_6528268115986572816[218] = 0;
   out_6528268115986572816[219] = 0;
   out_6528268115986572816[220] = 0;
   out_6528268115986572816[221] = 0;
   out_6528268115986572816[222] = 0;
   out_6528268115986572816[223] = 0;
   out_6528268115986572816[224] = 0;
   out_6528268115986572816[225] = 0;
   out_6528268115986572816[226] = 0;
   out_6528268115986572816[227] = 0;
   out_6528268115986572816[228] = 1;
   out_6528268115986572816[229] = 0;
   out_6528268115986572816[230] = 0;
   out_6528268115986572816[231] = 0;
   out_6528268115986572816[232] = 0;
   out_6528268115986572816[233] = 0;
   out_6528268115986572816[234] = 0;
   out_6528268115986572816[235] = 0;
   out_6528268115986572816[236] = 0;
   out_6528268115986572816[237] = 0;
   out_6528268115986572816[238] = 0;
   out_6528268115986572816[239] = 0;
   out_6528268115986572816[240] = 0;
   out_6528268115986572816[241] = 0;
   out_6528268115986572816[242] = 0;
   out_6528268115986572816[243] = 0;
   out_6528268115986572816[244] = 0;
   out_6528268115986572816[245] = 0;
   out_6528268115986572816[246] = 0;
   out_6528268115986572816[247] = 1;
   out_6528268115986572816[248] = 0;
   out_6528268115986572816[249] = 0;
   out_6528268115986572816[250] = 0;
   out_6528268115986572816[251] = 0;
   out_6528268115986572816[252] = 0;
   out_6528268115986572816[253] = 0;
   out_6528268115986572816[254] = 0;
   out_6528268115986572816[255] = 0;
   out_6528268115986572816[256] = 0;
   out_6528268115986572816[257] = 0;
   out_6528268115986572816[258] = 0;
   out_6528268115986572816[259] = 0;
   out_6528268115986572816[260] = 0;
   out_6528268115986572816[261] = 0;
   out_6528268115986572816[262] = 0;
   out_6528268115986572816[263] = 0;
   out_6528268115986572816[264] = 0;
   out_6528268115986572816[265] = 0;
   out_6528268115986572816[266] = 1;
   out_6528268115986572816[267] = 0;
   out_6528268115986572816[268] = 0;
   out_6528268115986572816[269] = 0;
   out_6528268115986572816[270] = 0;
   out_6528268115986572816[271] = 0;
   out_6528268115986572816[272] = 0;
   out_6528268115986572816[273] = 0;
   out_6528268115986572816[274] = 0;
   out_6528268115986572816[275] = 0;
   out_6528268115986572816[276] = 0;
   out_6528268115986572816[277] = 0;
   out_6528268115986572816[278] = 0;
   out_6528268115986572816[279] = 0;
   out_6528268115986572816[280] = 0;
   out_6528268115986572816[281] = 0;
   out_6528268115986572816[282] = 0;
   out_6528268115986572816[283] = 0;
   out_6528268115986572816[284] = 0;
   out_6528268115986572816[285] = 1;
   out_6528268115986572816[286] = 0;
   out_6528268115986572816[287] = 0;
   out_6528268115986572816[288] = 0;
   out_6528268115986572816[289] = 0;
   out_6528268115986572816[290] = 0;
   out_6528268115986572816[291] = 0;
   out_6528268115986572816[292] = 0;
   out_6528268115986572816[293] = 0;
   out_6528268115986572816[294] = 0;
   out_6528268115986572816[295] = 0;
   out_6528268115986572816[296] = 0;
   out_6528268115986572816[297] = 0;
   out_6528268115986572816[298] = 0;
   out_6528268115986572816[299] = 0;
   out_6528268115986572816[300] = 0;
   out_6528268115986572816[301] = 0;
   out_6528268115986572816[302] = 0;
   out_6528268115986572816[303] = 0;
   out_6528268115986572816[304] = 1;
   out_6528268115986572816[305] = 0;
   out_6528268115986572816[306] = 0;
   out_6528268115986572816[307] = 0;
   out_6528268115986572816[308] = 0;
   out_6528268115986572816[309] = 0;
   out_6528268115986572816[310] = 0;
   out_6528268115986572816[311] = 0;
   out_6528268115986572816[312] = 0;
   out_6528268115986572816[313] = 0;
   out_6528268115986572816[314] = 0;
   out_6528268115986572816[315] = 0;
   out_6528268115986572816[316] = 0;
   out_6528268115986572816[317] = 0;
   out_6528268115986572816[318] = 0;
   out_6528268115986572816[319] = 0;
   out_6528268115986572816[320] = 0;
   out_6528268115986572816[321] = 0;
   out_6528268115986572816[322] = 0;
   out_6528268115986572816[323] = 1;
}
void h_4(double *state, double *unused, double *out_5343842603147131320) {
   out_5343842603147131320[0] = state[6] + state[9];
   out_5343842603147131320[1] = state[7] + state[10];
   out_5343842603147131320[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_2816675321633418737) {
   out_2816675321633418737[0] = 0;
   out_2816675321633418737[1] = 0;
   out_2816675321633418737[2] = 0;
   out_2816675321633418737[3] = 0;
   out_2816675321633418737[4] = 0;
   out_2816675321633418737[5] = 0;
   out_2816675321633418737[6] = 1;
   out_2816675321633418737[7] = 0;
   out_2816675321633418737[8] = 0;
   out_2816675321633418737[9] = 1;
   out_2816675321633418737[10] = 0;
   out_2816675321633418737[11] = 0;
   out_2816675321633418737[12] = 0;
   out_2816675321633418737[13] = 0;
   out_2816675321633418737[14] = 0;
   out_2816675321633418737[15] = 0;
   out_2816675321633418737[16] = 0;
   out_2816675321633418737[17] = 0;
   out_2816675321633418737[18] = 0;
   out_2816675321633418737[19] = 0;
   out_2816675321633418737[20] = 0;
   out_2816675321633418737[21] = 0;
   out_2816675321633418737[22] = 0;
   out_2816675321633418737[23] = 0;
   out_2816675321633418737[24] = 0;
   out_2816675321633418737[25] = 1;
   out_2816675321633418737[26] = 0;
   out_2816675321633418737[27] = 0;
   out_2816675321633418737[28] = 1;
   out_2816675321633418737[29] = 0;
   out_2816675321633418737[30] = 0;
   out_2816675321633418737[31] = 0;
   out_2816675321633418737[32] = 0;
   out_2816675321633418737[33] = 0;
   out_2816675321633418737[34] = 0;
   out_2816675321633418737[35] = 0;
   out_2816675321633418737[36] = 0;
   out_2816675321633418737[37] = 0;
   out_2816675321633418737[38] = 0;
   out_2816675321633418737[39] = 0;
   out_2816675321633418737[40] = 0;
   out_2816675321633418737[41] = 0;
   out_2816675321633418737[42] = 0;
   out_2816675321633418737[43] = 0;
   out_2816675321633418737[44] = 1;
   out_2816675321633418737[45] = 0;
   out_2816675321633418737[46] = 0;
   out_2816675321633418737[47] = 1;
   out_2816675321633418737[48] = 0;
   out_2816675321633418737[49] = 0;
   out_2816675321633418737[50] = 0;
   out_2816675321633418737[51] = 0;
   out_2816675321633418737[52] = 0;
   out_2816675321633418737[53] = 0;
}
void h_10(double *state, double *unused, double *out_7530070331959391804) {
   out_7530070331959391804[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_7530070331959391804[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_7530070331959391804[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_4754513373611951421) {
   out_4754513373611951421[0] = 0;
   out_4754513373611951421[1] = 9.8100000000000005*cos(state[1]);
   out_4754513373611951421[2] = 0;
   out_4754513373611951421[3] = 0;
   out_4754513373611951421[4] = -state[8];
   out_4754513373611951421[5] = state[7];
   out_4754513373611951421[6] = 0;
   out_4754513373611951421[7] = state[5];
   out_4754513373611951421[8] = -state[4];
   out_4754513373611951421[9] = 0;
   out_4754513373611951421[10] = 0;
   out_4754513373611951421[11] = 0;
   out_4754513373611951421[12] = 1;
   out_4754513373611951421[13] = 0;
   out_4754513373611951421[14] = 0;
   out_4754513373611951421[15] = 1;
   out_4754513373611951421[16] = 0;
   out_4754513373611951421[17] = 0;
   out_4754513373611951421[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_4754513373611951421[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_4754513373611951421[20] = 0;
   out_4754513373611951421[21] = state[8];
   out_4754513373611951421[22] = 0;
   out_4754513373611951421[23] = -state[6];
   out_4754513373611951421[24] = -state[5];
   out_4754513373611951421[25] = 0;
   out_4754513373611951421[26] = state[3];
   out_4754513373611951421[27] = 0;
   out_4754513373611951421[28] = 0;
   out_4754513373611951421[29] = 0;
   out_4754513373611951421[30] = 0;
   out_4754513373611951421[31] = 1;
   out_4754513373611951421[32] = 0;
   out_4754513373611951421[33] = 0;
   out_4754513373611951421[34] = 1;
   out_4754513373611951421[35] = 0;
   out_4754513373611951421[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_4754513373611951421[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_4754513373611951421[38] = 0;
   out_4754513373611951421[39] = -state[7];
   out_4754513373611951421[40] = state[6];
   out_4754513373611951421[41] = 0;
   out_4754513373611951421[42] = state[4];
   out_4754513373611951421[43] = -state[3];
   out_4754513373611951421[44] = 0;
   out_4754513373611951421[45] = 0;
   out_4754513373611951421[46] = 0;
   out_4754513373611951421[47] = 0;
   out_4754513373611951421[48] = 0;
   out_4754513373611951421[49] = 0;
   out_4754513373611951421[50] = 1;
   out_4754513373611951421[51] = 0;
   out_4754513373611951421[52] = 0;
   out_4754513373611951421[53] = 1;
}
void h_13(double *state, double *unused, double *out_6551877495790919444) {
   out_6551877495790919444[0] = state[3];
   out_6551877495790919444[1] = state[4];
   out_6551877495790919444[2] = state[5];
}
void H_13(double *state, double *unused, double *out_6028949146965751538) {
   out_6028949146965751538[0] = 0;
   out_6028949146965751538[1] = 0;
   out_6028949146965751538[2] = 0;
   out_6028949146965751538[3] = 1;
   out_6028949146965751538[4] = 0;
   out_6028949146965751538[5] = 0;
   out_6028949146965751538[6] = 0;
   out_6028949146965751538[7] = 0;
   out_6028949146965751538[8] = 0;
   out_6028949146965751538[9] = 0;
   out_6028949146965751538[10] = 0;
   out_6028949146965751538[11] = 0;
   out_6028949146965751538[12] = 0;
   out_6028949146965751538[13] = 0;
   out_6028949146965751538[14] = 0;
   out_6028949146965751538[15] = 0;
   out_6028949146965751538[16] = 0;
   out_6028949146965751538[17] = 0;
   out_6028949146965751538[18] = 0;
   out_6028949146965751538[19] = 0;
   out_6028949146965751538[20] = 0;
   out_6028949146965751538[21] = 0;
   out_6028949146965751538[22] = 1;
   out_6028949146965751538[23] = 0;
   out_6028949146965751538[24] = 0;
   out_6028949146965751538[25] = 0;
   out_6028949146965751538[26] = 0;
   out_6028949146965751538[27] = 0;
   out_6028949146965751538[28] = 0;
   out_6028949146965751538[29] = 0;
   out_6028949146965751538[30] = 0;
   out_6028949146965751538[31] = 0;
   out_6028949146965751538[32] = 0;
   out_6028949146965751538[33] = 0;
   out_6028949146965751538[34] = 0;
   out_6028949146965751538[35] = 0;
   out_6028949146965751538[36] = 0;
   out_6028949146965751538[37] = 0;
   out_6028949146965751538[38] = 0;
   out_6028949146965751538[39] = 0;
   out_6028949146965751538[40] = 0;
   out_6028949146965751538[41] = 1;
   out_6028949146965751538[42] = 0;
   out_6028949146965751538[43] = 0;
   out_6028949146965751538[44] = 0;
   out_6028949146965751538[45] = 0;
   out_6028949146965751538[46] = 0;
   out_6028949146965751538[47] = 0;
   out_6028949146965751538[48] = 0;
   out_6028949146965751538[49] = 0;
   out_6028949146965751538[50] = 0;
   out_6028949146965751538[51] = 0;
   out_6028949146965751538[52] = 0;
   out_6028949146965751538[53] = 0;
}
void h_14(double *state, double *unused, double *out_1257067311262817417) {
   out_1257067311262817417[0] = state[6];
   out_1257067311262817417[1] = state[7];
   out_1257067311262817417[2] = state[8];
}
void H_14(double *state, double *unused, double *out_6779916177972903266) {
   out_6779916177972903266[0] = 0;
   out_6779916177972903266[1] = 0;
   out_6779916177972903266[2] = 0;
   out_6779916177972903266[3] = 0;
   out_6779916177972903266[4] = 0;
   out_6779916177972903266[5] = 0;
   out_6779916177972903266[6] = 1;
   out_6779916177972903266[7] = 0;
   out_6779916177972903266[8] = 0;
   out_6779916177972903266[9] = 0;
   out_6779916177972903266[10] = 0;
   out_6779916177972903266[11] = 0;
   out_6779916177972903266[12] = 0;
   out_6779916177972903266[13] = 0;
   out_6779916177972903266[14] = 0;
   out_6779916177972903266[15] = 0;
   out_6779916177972903266[16] = 0;
   out_6779916177972903266[17] = 0;
   out_6779916177972903266[18] = 0;
   out_6779916177972903266[19] = 0;
   out_6779916177972903266[20] = 0;
   out_6779916177972903266[21] = 0;
   out_6779916177972903266[22] = 0;
   out_6779916177972903266[23] = 0;
   out_6779916177972903266[24] = 0;
   out_6779916177972903266[25] = 1;
   out_6779916177972903266[26] = 0;
   out_6779916177972903266[27] = 0;
   out_6779916177972903266[28] = 0;
   out_6779916177972903266[29] = 0;
   out_6779916177972903266[30] = 0;
   out_6779916177972903266[31] = 0;
   out_6779916177972903266[32] = 0;
   out_6779916177972903266[33] = 0;
   out_6779916177972903266[34] = 0;
   out_6779916177972903266[35] = 0;
   out_6779916177972903266[36] = 0;
   out_6779916177972903266[37] = 0;
   out_6779916177972903266[38] = 0;
   out_6779916177972903266[39] = 0;
   out_6779916177972903266[40] = 0;
   out_6779916177972903266[41] = 0;
   out_6779916177972903266[42] = 0;
   out_6779916177972903266[43] = 0;
   out_6779916177972903266[44] = 1;
   out_6779916177972903266[45] = 0;
   out_6779916177972903266[46] = 0;
   out_6779916177972903266[47] = 0;
   out_6779916177972903266[48] = 0;
   out_6779916177972903266[49] = 0;
   out_6779916177972903266[50] = 0;
   out_6779916177972903266[51] = 0;
   out_6779916177972903266[52] = 0;
   out_6779916177972903266[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_1815425020230448845) {
  err_fun(nom_x, delta_x, out_1815425020230448845);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_554352355437978139) {
  inv_err_fun(nom_x, true_x, out_554352355437978139);
}
void pose_H_mod_fun(double *state, double *out_4710186225229194827) {
  H_mod_fun(state, out_4710186225229194827);
}
void pose_f_fun(double *state, double dt, double *out_6279824333378999346) {
  f_fun(state,  dt, out_6279824333378999346);
}
void pose_F_fun(double *state, double dt, double *out_6528268115986572816) {
  F_fun(state,  dt, out_6528268115986572816);
}
void pose_h_4(double *state, double *unused, double *out_5343842603147131320) {
  h_4(state, unused, out_5343842603147131320);
}
void pose_H_4(double *state, double *unused, double *out_2816675321633418737) {
  H_4(state, unused, out_2816675321633418737);
}
void pose_h_10(double *state, double *unused, double *out_7530070331959391804) {
  h_10(state, unused, out_7530070331959391804);
}
void pose_H_10(double *state, double *unused, double *out_4754513373611951421) {
  H_10(state, unused, out_4754513373611951421);
}
void pose_h_13(double *state, double *unused, double *out_6551877495790919444) {
  h_13(state, unused, out_6551877495790919444);
}
void pose_H_13(double *state, double *unused, double *out_6028949146965751538) {
  H_13(state, unused, out_6028949146965751538);
}
void pose_h_14(double *state, double *unused, double *out_1257067311262817417) {
  h_14(state, unused, out_1257067311262817417);
}
void pose_H_14(double *state, double *unused, double *out_6779916177972903266) {
  H_14(state, unused, out_6779916177972903266);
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
