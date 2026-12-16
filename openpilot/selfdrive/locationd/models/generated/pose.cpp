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
void err_fun(double *nom_x, double *delta_x, double *out_8836267823777294652) {
   out_8836267823777294652[0] = delta_x[0] + nom_x[0];
   out_8836267823777294652[1] = delta_x[1] + nom_x[1];
   out_8836267823777294652[2] = delta_x[2] + nom_x[2];
   out_8836267823777294652[3] = delta_x[3] + nom_x[3];
   out_8836267823777294652[4] = delta_x[4] + nom_x[4];
   out_8836267823777294652[5] = delta_x[5] + nom_x[5];
   out_8836267823777294652[6] = delta_x[6] + nom_x[6];
   out_8836267823777294652[7] = delta_x[7] + nom_x[7];
   out_8836267823777294652[8] = delta_x[8] + nom_x[8];
   out_8836267823777294652[9] = delta_x[9] + nom_x[9];
   out_8836267823777294652[10] = delta_x[10] + nom_x[10];
   out_8836267823777294652[11] = delta_x[11] + nom_x[11];
   out_8836267823777294652[12] = delta_x[12] + nom_x[12];
   out_8836267823777294652[13] = delta_x[13] + nom_x[13];
   out_8836267823777294652[14] = delta_x[14] + nom_x[14];
   out_8836267823777294652[15] = delta_x[15] + nom_x[15];
   out_8836267823777294652[16] = delta_x[16] + nom_x[16];
   out_8836267823777294652[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_8510600172715604024) {
   out_8510600172715604024[0] = -nom_x[0] + true_x[0];
   out_8510600172715604024[1] = -nom_x[1] + true_x[1];
   out_8510600172715604024[2] = -nom_x[2] + true_x[2];
   out_8510600172715604024[3] = -nom_x[3] + true_x[3];
   out_8510600172715604024[4] = -nom_x[4] + true_x[4];
   out_8510600172715604024[5] = -nom_x[5] + true_x[5];
   out_8510600172715604024[6] = -nom_x[6] + true_x[6];
   out_8510600172715604024[7] = -nom_x[7] + true_x[7];
   out_8510600172715604024[8] = -nom_x[8] + true_x[8];
   out_8510600172715604024[9] = -nom_x[9] + true_x[9];
   out_8510600172715604024[10] = -nom_x[10] + true_x[10];
   out_8510600172715604024[11] = -nom_x[11] + true_x[11];
   out_8510600172715604024[12] = -nom_x[12] + true_x[12];
   out_8510600172715604024[13] = -nom_x[13] + true_x[13];
   out_8510600172715604024[14] = -nom_x[14] + true_x[14];
   out_8510600172715604024[15] = -nom_x[15] + true_x[15];
   out_8510600172715604024[16] = -nom_x[16] + true_x[16];
   out_8510600172715604024[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_1910080218988305774) {
   out_1910080218988305774[0] = 1.0;
   out_1910080218988305774[1] = 0.0;
   out_1910080218988305774[2] = 0.0;
   out_1910080218988305774[3] = 0.0;
   out_1910080218988305774[4] = 0.0;
   out_1910080218988305774[5] = 0.0;
   out_1910080218988305774[6] = 0.0;
   out_1910080218988305774[7] = 0.0;
   out_1910080218988305774[8] = 0.0;
   out_1910080218988305774[9] = 0.0;
   out_1910080218988305774[10] = 0.0;
   out_1910080218988305774[11] = 0.0;
   out_1910080218988305774[12] = 0.0;
   out_1910080218988305774[13] = 0.0;
   out_1910080218988305774[14] = 0.0;
   out_1910080218988305774[15] = 0.0;
   out_1910080218988305774[16] = 0.0;
   out_1910080218988305774[17] = 0.0;
   out_1910080218988305774[18] = 0.0;
   out_1910080218988305774[19] = 1.0;
   out_1910080218988305774[20] = 0.0;
   out_1910080218988305774[21] = 0.0;
   out_1910080218988305774[22] = 0.0;
   out_1910080218988305774[23] = 0.0;
   out_1910080218988305774[24] = 0.0;
   out_1910080218988305774[25] = 0.0;
   out_1910080218988305774[26] = 0.0;
   out_1910080218988305774[27] = 0.0;
   out_1910080218988305774[28] = 0.0;
   out_1910080218988305774[29] = 0.0;
   out_1910080218988305774[30] = 0.0;
   out_1910080218988305774[31] = 0.0;
   out_1910080218988305774[32] = 0.0;
   out_1910080218988305774[33] = 0.0;
   out_1910080218988305774[34] = 0.0;
   out_1910080218988305774[35] = 0.0;
   out_1910080218988305774[36] = 0.0;
   out_1910080218988305774[37] = 0.0;
   out_1910080218988305774[38] = 1.0;
   out_1910080218988305774[39] = 0.0;
   out_1910080218988305774[40] = 0.0;
   out_1910080218988305774[41] = 0.0;
   out_1910080218988305774[42] = 0.0;
   out_1910080218988305774[43] = 0.0;
   out_1910080218988305774[44] = 0.0;
   out_1910080218988305774[45] = 0.0;
   out_1910080218988305774[46] = 0.0;
   out_1910080218988305774[47] = 0.0;
   out_1910080218988305774[48] = 0.0;
   out_1910080218988305774[49] = 0.0;
   out_1910080218988305774[50] = 0.0;
   out_1910080218988305774[51] = 0.0;
   out_1910080218988305774[52] = 0.0;
   out_1910080218988305774[53] = 0.0;
   out_1910080218988305774[54] = 0.0;
   out_1910080218988305774[55] = 0.0;
   out_1910080218988305774[56] = 0.0;
   out_1910080218988305774[57] = 1.0;
   out_1910080218988305774[58] = 0.0;
   out_1910080218988305774[59] = 0.0;
   out_1910080218988305774[60] = 0.0;
   out_1910080218988305774[61] = 0.0;
   out_1910080218988305774[62] = 0.0;
   out_1910080218988305774[63] = 0.0;
   out_1910080218988305774[64] = 0.0;
   out_1910080218988305774[65] = 0.0;
   out_1910080218988305774[66] = 0.0;
   out_1910080218988305774[67] = 0.0;
   out_1910080218988305774[68] = 0.0;
   out_1910080218988305774[69] = 0.0;
   out_1910080218988305774[70] = 0.0;
   out_1910080218988305774[71] = 0.0;
   out_1910080218988305774[72] = 0.0;
   out_1910080218988305774[73] = 0.0;
   out_1910080218988305774[74] = 0.0;
   out_1910080218988305774[75] = 0.0;
   out_1910080218988305774[76] = 1.0;
   out_1910080218988305774[77] = 0.0;
   out_1910080218988305774[78] = 0.0;
   out_1910080218988305774[79] = 0.0;
   out_1910080218988305774[80] = 0.0;
   out_1910080218988305774[81] = 0.0;
   out_1910080218988305774[82] = 0.0;
   out_1910080218988305774[83] = 0.0;
   out_1910080218988305774[84] = 0.0;
   out_1910080218988305774[85] = 0.0;
   out_1910080218988305774[86] = 0.0;
   out_1910080218988305774[87] = 0.0;
   out_1910080218988305774[88] = 0.0;
   out_1910080218988305774[89] = 0.0;
   out_1910080218988305774[90] = 0.0;
   out_1910080218988305774[91] = 0.0;
   out_1910080218988305774[92] = 0.0;
   out_1910080218988305774[93] = 0.0;
   out_1910080218988305774[94] = 0.0;
   out_1910080218988305774[95] = 1.0;
   out_1910080218988305774[96] = 0.0;
   out_1910080218988305774[97] = 0.0;
   out_1910080218988305774[98] = 0.0;
   out_1910080218988305774[99] = 0.0;
   out_1910080218988305774[100] = 0.0;
   out_1910080218988305774[101] = 0.0;
   out_1910080218988305774[102] = 0.0;
   out_1910080218988305774[103] = 0.0;
   out_1910080218988305774[104] = 0.0;
   out_1910080218988305774[105] = 0.0;
   out_1910080218988305774[106] = 0.0;
   out_1910080218988305774[107] = 0.0;
   out_1910080218988305774[108] = 0.0;
   out_1910080218988305774[109] = 0.0;
   out_1910080218988305774[110] = 0.0;
   out_1910080218988305774[111] = 0.0;
   out_1910080218988305774[112] = 0.0;
   out_1910080218988305774[113] = 0.0;
   out_1910080218988305774[114] = 1.0;
   out_1910080218988305774[115] = 0.0;
   out_1910080218988305774[116] = 0.0;
   out_1910080218988305774[117] = 0.0;
   out_1910080218988305774[118] = 0.0;
   out_1910080218988305774[119] = 0.0;
   out_1910080218988305774[120] = 0.0;
   out_1910080218988305774[121] = 0.0;
   out_1910080218988305774[122] = 0.0;
   out_1910080218988305774[123] = 0.0;
   out_1910080218988305774[124] = 0.0;
   out_1910080218988305774[125] = 0.0;
   out_1910080218988305774[126] = 0.0;
   out_1910080218988305774[127] = 0.0;
   out_1910080218988305774[128] = 0.0;
   out_1910080218988305774[129] = 0.0;
   out_1910080218988305774[130] = 0.0;
   out_1910080218988305774[131] = 0.0;
   out_1910080218988305774[132] = 0.0;
   out_1910080218988305774[133] = 1.0;
   out_1910080218988305774[134] = 0.0;
   out_1910080218988305774[135] = 0.0;
   out_1910080218988305774[136] = 0.0;
   out_1910080218988305774[137] = 0.0;
   out_1910080218988305774[138] = 0.0;
   out_1910080218988305774[139] = 0.0;
   out_1910080218988305774[140] = 0.0;
   out_1910080218988305774[141] = 0.0;
   out_1910080218988305774[142] = 0.0;
   out_1910080218988305774[143] = 0.0;
   out_1910080218988305774[144] = 0.0;
   out_1910080218988305774[145] = 0.0;
   out_1910080218988305774[146] = 0.0;
   out_1910080218988305774[147] = 0.0;
   out_1910080218988305774[148] = 0.0;
   out_1910080218988305774[149] = 0.0;
   out_1910080218988305774[150] = 0.0;
   out_1910080218988305774[151] = 0.0;
   out_1910080218988305774[152] = 1.0;
   out_1910080218988305774[153] = 0.0;
   out_1910080218988305774[154] = 0.0;
   out_1910080218988305774[155] = 0.0;
   out_1910080218988305774[156] = 0.0;
   out_1910080218988305774[157] = 0.0;
   out_1910080218988305774[158] = 0.0;
   out_1910080218988305774[159] = 0.0;
   out_1910080218988305774[160] = 0.0;
   out_1910080218988305774[161] = 0.0;
   out_1910080218988305774[162] = 0.0;
   out_1910080218988305774[163] = 0.0;
   out_1910080218988305774[164] = 0.0;
   out_1910080218988305774[165] = 0.0;
   out_1910080218988305774[166] = 0.0;
   out_1910080218988305774[167] = 0.0;
   out_1910080218988305774[168] = 0.0;
   out_1910080218988305774[169] = 0.0;
   out_1910080218988305774[170] = 0.0;
   out_1910080218988305774[171] = 1.0;
   out_1910080218988305774[172] = 0.0;
   out_1910080218988305774[173] = 0.0;
   out_1910080218988305774[174] = 0.0;
   out_1910080218988305774[175] = 0.0;
   out_1910080218988305774[176] = 0.0;
   out_1910080218988305774[177] = 0.0;
   out_1910080218988305774[178] = 0.0;
   out_1910080218988305774[179] = 0.0;
   out_1910080218988305774[180] = 0.0;
   out_1910080218988305774[181] = 0.0;
   out_1910080218988305774[182] = 0.0;
   out_1910080218988305774[183] = 0.0;
   out_1910080218988305774[184] = 0.0;
   out_1910080218988305774[185] = 0.0;
   out_1910080218988305774[186] = 0.0;
   out_1910080218988305774[187] = 0.0;
   out_1910080218988305774[188] = 0.0;
   out_1910080218988305774[189] = 0.0;
   out_1910080218988305774[190] = 1.0;
   out_1910080218988305774[191] = 0.0;
   out_1910080218988305774[192] = 0.0;
   out_1910080218988305774[193] = 0.0;
   out_1910080218988305774[194] = 0.0;
   out_1910080218988305774[195] = 0.0;
   out_1910080218988305774[196] = 0.0;
   out_1910080218988305774[197] = 0.0;
   out_1910080218988305774[198] = 0.0;
   out_1910080218988305774[199] = 0.0;
   out_1910080218988305774[200] = 0.0;
   out_1910080218988305774[201] = 0.0;
   out_1910080218988305774[202] = 0.0;
   out_1910080218988305774[203] = 0.0;
   out_1910080218988305774[204] = 0.0;
   out_1910080218988305774[205] = 0.0;
   out_1910080218988305774[206] = 0.0;
   out_1910080218988305774[207] = 0.0;
   out_1910080218988305774[208] = 0.0;
   out_1910080218988305774[209] = 1.0;
   out_1910080218988305774[210] = 0.0;
   out_1910080218988305774[211] = 0.0;
   out_1910080218988305774[212] = 0.0;
   out_1910080218988305774[213] = 0.0;
   out_1910080218988305774[214] = 0.0;
   out_1910080218988305774[215] = 0.0;
   out_1910080218988305774[216] = 0.0;
   out_1910080218988305774[217] = 0.0;
   out_1910080218988305774[218] = 0.0;
   out_1910080218988305774[219] = 0.0;
   out_1910080218988305774[220] = 0.0;
   out_1910080218988305774[221] = 0.0;
   out_1910080218988305774[222] = 0.0;
   out_1910080218988305774[223] = 0.0;
   out_1910080218988305774[224] = 0.0;
   out_1910080218988305774[225] = 0.0;
   out_1910080218988305774[226] = 0.0;
   out_1910080218988305774[227] = 0.0;
   out_1910080218988305774[228] = 1.0;
   out_1910080218988305774[229] = 0.0;
   out_1910080218988305774[230] = 0.0;
   out_1910080218988305774[231] = 0.0;
   out_1910080218988305774[232] = 0.0;
   out_1910080218988305774[233] = 0.0;
   out_1910080218988305774[234] = 0.0;
   out_1910080218988305774[235] = 0.0;
   out_1910080218988305774[236] = 0.0;
   out_1910080218988305774[237] = 0.0;
   out_1910080218988305774[238] = 0.0;
   out_1910080218988305774[239] = 0.0;
   out_1910080218988305774[240] = 0.0;
   out_1910080218988305774[241] = 0.0;
   out_1910080218988305774[242] = 0.0;
   out_1910080218988305774[243] = 0.0;
   out_1910080218988305774[244] = 0.0;
   out_1910080218988305774[245] = 0.0;
   out_1910080218988305774[246] = 0.0;
   out_1910080218988305774[247] = 1.0;
   out_1910080218988305774[248] = 0.0;
   out_1910080218988305774[249] = 0.0;
   out_1910080218988305774[250] = 0.0;
   out_1910080218988305774[251] = 0.0;
   out_1910080218988305774[252] = 0.0;
   out_1910080218988305774[253] = 0.0;
   out_1910080218988305774[254] = 0.0;
   out_1910080218988305774[255] = 0.0;
   out_1910080218988305774[256] = 0.0;
   out_1910080218988305774[257] = 0.0;
   out_1910080218988305774[258] = 0.0;
   out_1910080218988305774[259] = 0.0;
   out_1910080218988305774[260] = 0.0;
   out_1910080218988305774[261] = 0.0;
   out_1910080218988305774[262] = 0.0;
   out_1910080218988305774[263] = 0.0;
   out_1910080218988305774[264] = 0.0;
   out_1910080218988305774[265] = 0.0;
   out_1910080218988305774[266] = 1.0;
   out_1910080218988305774[267] = 0.0;
   out_1910080218988305774[268] = 0.0;
   out_1910080218988305774[269] = 0.0;
   out_1910080218988305774[270] = 0.0;
   out_1910080218988305774[271] = 0.0;
   out_1910080218988305774[272] = 0.0;
   out_1910080218988305774[273] = 0.0;
   out_1910080218988305774[274] = 0.0;
   out_1910080218988305774[275] = 0.0;
   out_1910080218988305774[276] = 0.0;
   out_1910080218988305774[277] = 0.0;
   out_1910080218988305774[278] = 0.0;
   out_1910080218988305774[279] = 0.0;
   out_1910080218988305774[280] = 0.0;
   out_1910080218988305774[281] = 0.0;
   out_1910080218988305774[282] = 0.0;
   out_1910080218988305774[283] = 0.0;
   out_1910080218988305774[284] = 0.0;
   out_1910080218988305774[285] = 1.0;
   out_1910080218988305774[286] = 0.0;
   out_1910080218988305774[287] = 0.0;
   out_1910080218988305774[288] = 0.0;
   out_1910080218988305774[289] = 0.0;
   out_1910080218988305774[290] = 0.0;
   out_1910080218988305774[291] = 0.0;
   out_1910080218988305774[292] = 0.0;
   out_1910080218988305774[293] = 0.0;
   out_1910080218988305774[294] = 0.0;
   out_1910080218988305774[295] = 0.0;
   out_1910080218988305774[296] = 0.0;
   out_1910080218988305774[297] = 0.0;
   out_1910080218988305774[298] = 0.0;
   out_1910080218988305774[299] = 0.0;
   out_1910080218988305774[300] = 0.0;
   out_1910080218988305774[301] = 0.0;
   out_1910080218988305774[302] = 0.0;
   out_1910080218988305774[303] = 0.0;
   out_1910080218988305774[304] = 1.0;
   out_1910080218988305774[305] = 0.0;
   out_1910080218988305774[306] = 0.0;
   out_1910080218988305774[307] = 0.0;
   out_1910080218988305774[308] = 0.0;
   out_1910080218988305774[309] = 0.0;
   out_1910080218988305774[310] = 0.0;
   out_1910080218988305774[311] = 0.0;
   out_1910080218988305774[312] = 0.0;
   out_1910080218988305774[313] = 0.0;
   out_1910080218988305774[314] = 0.0;
   out_1910080218988305774[315] = 0.0;
   out_1910080218988305774[316] = 0.0;
   out_1910080218988305774[317] = 0.0;
   out_1910080218988305774[318] = 0.0;
   out_1910080218988305774[319] = 0.0;
   out_1910080218988305774[320] = 0.0;
   out_1910080218988305774[321] = 0.0;
   out_1910080218988305774[322] = 0.0;
   out_1910080218988305774[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_5557128831516604694) {
   out_5557128831516604694[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_5557128831516604694[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_5557128831516604694[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_5557128831516604694[3] = dt*state[12] + state[3];
   out_5557128831516604694[4] = dt*state[13] + state[4];
   out_5557128831516604694[5] = dt*state[14] + state[5];
   out_5557128831516604694[6] = state[6];
   out_5557128831516604694[7] = state[7];
   out_5557128831516604694[8] = state[8];
   out_5557128831516604694[9] = state[9];
   out_5557128831516604694[10] = state[10];
   out_5557128831516604694[11] = state[11];
   out_5557128831516604694[12] = state[12];
   out_5557128831516604694[13] = state[13];
   out_5557128831516604694[14] = state[14];
   out_5557128831516604694[15] = state[15];
   out_5557128831516604694[16] = state[16];
   out_5557128831516604694[17] = state[17];
}
void F_fun(double *state, double dt, double *out_4022285813374726247) {
   out_4022285813374726247[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4022285813374726247[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4022285813374726247[2] = 0;
   out_4022285813374726247[3] = 0;
   out_4022285813374726247[4] = 0;
   out_4022285813374726247[5] = 0;
   out_4022285813374726247[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4022285813374726247[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4022285813374726247[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4022285813374726247[9] = 0;
   out_4022285813374726247[10] = 0;
   out_4022285813374726247[11] = 0;
   out_4022285813374726247[12] = 0;
   out_4022285813374726247[13] = 0;
   out_4022285813374726247[14] = 0;
   out_4022285813374726247[15] = 0;
   out_4022285813374726247[16] = 0;
   out_4022285813374726247[17] = 0;
   out_4022285813374726247[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4022285813374726247[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4022285813374726247[20] = 0;
   out_4022285813374726247[21] = 0;
   out_4022285813374726247[22] = 0;
   out_4022285813374726247[23] = 0;
   out_4022285813374726247[24] = 0;
   out_4022285813374726247[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4022285813374726247[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4022285813374726247[27] = 0;
   out_4022285813374726247[28] = 0;
   out_4022285813374726247[29] = 0;
   out_4022285813374726247[30] = 0;
   out_4022285813374726247[31] = 0;
   out_4022285813374726247[32] = 0;
   out_4022285813374726247[33] = 0;
   out_4022285813374726247[34] = 0;
   out_4022285813374726247[35] = 0;
   out_4022285813374726247[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4022285813374726247[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4022285813374726247[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4022285813374726247[39] = 0;
   out_4022285813374726247[40] = 0;
   out_4022285813374726247[41] = 0;
   out_4022285813374726247[42] = 0;
   out_4022285813374726247[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4022285813374726247[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4022285813374726247[45] = 0;
   out_4022285813374726247[46] = 0;
   out_4022285813374726247[47] = 0;
   out_4022285813374726247[48] = 0;
   out_4022285813374726247[49] = 0;
   out_4022285813374726247[50] = 0;
   out_4022285813374726247[51] = 0;
   out_4022285813374726247[52] = 0;
   out_4022285813374726247[53] = 0;
   out_4022285813374726247[54] = 0;
   out_4022285813374726247[55] = 0;
   out_4022285813374726247[56] = 0;
   out_4022285813374726247[57] = 1;
   out_4022285813374726247[58] = 0;
   out_4022285813374726247[59] = 0;
   out_4022285813374726247[60] = 0;
   out_4022285813374726247[61] = 0;
   out_4022285813374726247[62] = 0;
   out_4022285813374726247[63] = 0;
   out_4022285813374726247[64] = 0;
   out_4022285813374726247[65] = 0;
   out_4022285813374726247[66] = dt;
   out_4022285813374726247[67] = 0;
   out_4022285813374726247[68] = 0;
   out_4022285813374726247[69] = 0;
   out_4022285813374726247[70] = 0;
   out_4022285813374726247[71] = 0;
   out_4022285813374726247[72] = 0;
   out_4022285813374726247[73] = 0;
   out_4022285813374726247[74] = 0;
   out_4022285813374726247[75] = 0;
   out_4022285813374726247[76] = 1;
   out_4022285813374726247[77] = 0;
   out_4022285813374726247[78] = 0;
   out_4022285813374726247[79] = 0;
   out_4022285813374726247[80] = 0;
   out_4022285813374726247[81] = 0;
   out_4022285813374726247[82] = 0;
   out_4022285813374726247[83] = 0;
   out_4022285813374726247[84] = 0;
   out_4022285813374726247[85] = dt;
   out_4022285813374726247[86] = 0;
   out_4022285813374726247[87] = 0;
   out_4022285813374726247[88] = 0;
   out_4022285813374726247[89] = 0;
   out_4022285813374726247[90] = 0;
   out_4022285813374726247[91] = 0;
   out_4022285813374726247[92] = 0;
   out_4022285813374726247[93] = 0;
   out_4022285813374726247[94] = 0;
   out_4022285813374726247[95] = 1;
   out_4022285813374726247[96] = 0;
   out_4022285813374726247[97] = 0;
   out_4022285813374726247[98] = 0;
   out_4022285813374726247[99] = 0;
   out_4022285813374726247[100] = 0;
   out_4022285813374726247[101] = 0;
   out_4022285813374726247[102] = 0;
   out_4022285813374726247[103] = 0;
   out_4022285813374726247[104] = dt;
   out_4022285813374726247[105] = 0;
   out_4022285813374726247[106] = 0;
   out_4022285813374726247[107] = 0;
   out_4022285813374726247[108] = 0;
   out_4022285813374726247[109] = 0;
   out_4022285813374726247[110] = 0;
   out_4022285813374726247[111] = 0;
   out_4022285813374726247[112] = 0;
   out_4022285813374726247[113] = 0;
   out_4022285813374726247[114] = 1;
   out_4022285813374726247[115] = 0;
   out_4022285813374726247[116] = 0;
   out_4022285813374726247[117] = 0;
   out_4022285813374726247[118] = 0;
   out_4022285813374726247[119] = 0;
   out_4022285813374726247[120] = 0;
   out_4022285813374726247[121] = 0;
   out_4022285813374726247[122] = 0;
   out_4022285813374726247[123] = 0;
   out_4022285813374726247[124] = 0;
   out_4022285813374726247[125] = 0;
   out_4022285813374726247[126] = 0;
   out_4022285813374726247[127] = 0;
   out_4022285813374726247[128] = 0;
   out_4022285813374726247[129] = 0;
   out_4022285813374726247[130] = 0;
   out_4022285813374726247[131] = 0;
   out_4022285813374726247[132] = 0;
   out_4022285813374726247[133] = 1;
   out_4022285813374726247[134] = 0;
   out_4022285813374726247[135] = 0;
   out_4022285813374726247[136] = 0;
   out_4022285813374726247[137] = 0;
   out_4022285813374726247[138] = 0;
   out_4022285813374726247[139] = 0;
   out_4022285813374726247[140] = 0;
   out_4022285813374726247[141] = 0;
   out_4022285813374726247[142] = 0;
   out_4022285813374726247[143] = 0;
   out_4022285813374726247[144] = 0;
   out_4022285813374726247[145] = 0;
   out_4022285813374726247[146] = 0;
   out_4022285813374726247[147] = 0;
   out_4022285813374726247[148] = 0;
   out_4022285813374726247[149] = 0;
   out_4022285813374726247[150] = 0;
   out_4022285813374726247[151] = 0;
   out_4022285813374726247[152] = 1;
   out_4022285813374726247[153] = 0;
   out_4022285813374726247[154] = 0;
   out_4022285813374726247[155] = 0;
   out_4022285813374726247[156] = 0;
   out_4022285813374726247[157] = 0;
   out_4022285813374726247[158] = 0;
   out_4022285813374726247[159] = 0;
   out_4022285813374726247[160] = 0;
   out_4022285813374726247[161] = 0;
   out_4022285813374726247[162] = 0;
   out_4022285813374726247[163] = 0;
   out_4022285813374726247[164] = 0;
   out_4022285813374726247[165] = 0;
   out_4022285813374726247[166] = 0;
   out_4022285813374726247[167] = 0;
   out_4022285813374726247[168] = 0;
   out_4022285813374726247[169] = 0;
   out_4022285813374726247[170] = 0;
   out_4022285813374726247[171] = 1;
   out_4022285813374726247[172] = 0;
   out_4022285813374726247[173] = 0;
   out_4022285813374726247[174] = 0;
   out_4022285813374726247[175] = 0;
   out_4022285813374726247[176] = 0;
   out_4022285813374726247[177] = 0;
   out_4022285813374726247[178] = 0;
   out_4022285813374726247[179] = 0;
   out_4022285813374726247[180] = 0;
   out_4022285813374726247[181] = 0;
   out_4022285813374726247[182] = 0;
   out_4022285813374726247[183] = 0;
   out_4022285813374726247[184] = 0;
   out_4022285813374726247[185] = 0;
   out_4022285813374726247[186] = 0;
   out_4022285813374726247[187] = 0;
   out_4022285813374726247[188] = 0;
   out_4022285813374726247[189] = 0;
   out_4022285813374726247[190] = 1;
   out_4022285813374726247[191] = 0;
   out_4022285813374726247[192] = 0;
   out_4022285813374726247[193] = 0;
   out_4022285813374726247[194] = 0;
   out_4022285813374726247[195] = 0;
   out_4022285813374726247[196] = 0;
   out_4022285813374726247[197] = 0;
   out_4022285813374726247[198] = 0;
   out_4022285813374726247[199] = 0;
   out_4022285813374726247[200] = 0;
   out_4022285813374726247[201] = 0;
   out_4022285813374726247[202] = 0;
   out_4022285813374726247[203] = 0;
   out_4022285813374726247[204] = 0;
   out_4022285813374726247[205] = 0;
   out_4022285813374726247[206] = 0;
   out_4022285813374726247[207] = 0;
   out_4022285813374726247[208] = 0;
   out_4022285813374726247[209] = 1;
   out_4022285813374726247[210] = 0;
   out_4022285813374726247[211] = 0;
   out_4022285813374726247[212] = 0;
   out_4022285813374726247[213] = 0;
   out_4022285813374726247[214] = 0;
   out_4022285813374726247[215] = 0;
   out_4022285813374726247[216] = 0;
   out_4022285813374726247[217] = 0;
   out_4022285813374726247[218] = 0;
   out_4022285813374726247[219] = 0;
   out_4022285813374726247[220] = 0;
   out_4022285813374726247[221] = 0;
   out_4022285813374726247[222] = 0;
   out_4022285813374726247[223] = 0;
   out_4022285813374726247[224] = 0;
   out_4022285813374726247[225] = 0;
   out_4022285813374726247[226] = 0;
   out_4022285813374726247[227] = 0;
   out_4022285813374726247[228] = 1;
   out_4022285813374726247[229] = 0;
   out_4022285813374726247[230] = 0;
   out_4022285813374726247[231] = 0;
   out_4022285813374726247[232] = 0;
   out_4022285813374726247[233] = 0;
   out_4022285813374726247[234] = 0;
   out_4022285813374726247[235] = 0;
   out_4022285813374726247[236] = 0;
   out_4022285813374726247[237] = 0;
   out_4022285813374726247[238] = 0;
   out_4022285813374726247[239] = 0;
   out_4022285813374726247[240] = 0;
   out_4022285813374726247[241] = 0;
   out_4022285813374726247[242] = 0;
   out_4022285813374726247[243] = 0;
   out_4022285813374726247[244] = 0;
   out_4022285813374726247[245] = 0;
   out_4022285813374726247[246] = 0;
   out_4022285813374726247[247] = 1;
   out_4022285813374726247[248] = 0;
   out_4022285813374726247[249] = 0;
   out_4022285813374726247[250] = 0;
   out_4022285813374726247[251] = 0;
   out_4022285813374726247[252] = 0;
   out_4022285813374726247[253] = 0;
   out_4022285813374726247[254] = 0;
   out_4022285813374726247[255] = 0;
   out_4022285813374726247[256] = 0;
   out_4022285813374726247[257] = 0;
   out_4022285813374726247[258] = 0;
   out_4022285813374726247[259] = 0;
   out_4022285813374726247[260] = 0;
   out_4022285813374726247[261] = 0;
   out_4022285813374726247[262] = 0;
   out_4022285813374726247[263] = 0;
   out_4022285813374726247[264] = 0;
   out_4022285813374726247[265] = 0;
   out_4022285813374726247[266] = 1;
   out_4022285813374726247[267] = 0;
   out_4022285813374726247[268] = 0;
   out_4022285813374726247[269] = 0;
   out_4022285813374726247[270] = 0;
   out_4022285813374726247[271] = 0;
   out_4022285813374726247[272] = 0;
   out_4022285813374726247[273] = 0;
   out_4022285813374726247[274] = 0;
   out_4022285813374726247[275] = 0;
   out_4022285813374726247[276] = 0;
   out_4022285813374726247[277] = 0;
   out_4022285813374726247[278] = 0;
   out_4022285813374726247[279] = 0;
   out_4022285813374726247[280] = 0;
   out_4022285813374726247[281] = 0;
   out_4022285813374726247[282] = 0;
   out_4022285813374726247[283] = 0;
   out_4022285813374726247[284] = 0;
   out_4022285813374726247[285] = 1;
   out_4022285813374726247[286] = 0;
   out_4022285813374726247[287] = 0;
   out_4022285813374726247[288] = 0;
   out_4022285813374726247[289] = 0;
   out_4022285813374726247[290] = 0;
   out_4022285813374726247[291] = 0;
   out_4022285813374726247[292] = 0;
   out_4022285813374726247[293] = 0;
   out_4022285813374726247[294] = 0;
   out_4022285813374726247[295] = 0;
   out_4022285813374726247[296] = 0;
   out_4022285813374726247[297] = 0;
   out_4022285813374726247[298] = 0;
   out_4022285813374726247[299] = 0;
   out_4022285813374726247[300] = 0;
   out_4022285813374726247[301] = 0;
   out_4022285813374726247[302] = 0;
   out_4022285813374726247[303] = 0;
   out_4022285813374726247[304] = 1;
   out_4022285813374726247[305] = 0;
   out_4022285813374726247[306] = 0;
   out_4022285813374726247[307] = 0;
   out_4022285813374726247[308] = 0;
   out_4022285813374726247[309] = 0;
   out_4022285813374726247[310] = 0;
   out_4022285813374726247[311] = 0;
   out_4022285813374726247[312] = 0;
   out_4022285813374726247[313] = 0;
   out_4022285813374726247[314] = 0;
   out_4022285813374726247[315] = 0;
   out_4022285813374726247[316] = 0;
   out_4022285813374726247[317] = 0;
   out_4022285813374726247[318] = 0;
   out_4022285813374726247[319] = 0;
   out_4022285813374726247[320] = 0;
   out_4022285813374726247[321] = 0;
   out_4022285813374726247[322] = 0;
   out_4022285813374726247[323] = 1;
}
void h_4(double *state, double *unused, double *out_4549683365654769465) {
   out_4549683365654769465[0] = state[6] + state[9];
   out_4549683365654769465[1] = state[7] + state[10];
   out_4549683365654769465[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_7523679434807561350) {
   out_7523679434807561350[0] = 0;
   out_7523679434807561350[1] = 0;
   out_7523679434807561350[2] = 0;
   out_7523679434807561350[3] = 0;
   out_7523679434807561350[4] = 0;
   out_7523679434807561350[5] = 0;
   out_7523679434807561350[6] = 1;
   out_7523679434807561350[7] = 0;
   out_7523679434807561350[8] = 0;
   out_7523679434807561350[9] = 1;
   out_7523679434807561350[10] = 0;
   out_7523679434807561350[11] = 0;
   out_7523679434807561350[12] = 0;
   out_7523679434807561350[13] = 0;
   out_7523679434807561350[14] = 0;
   out_7523679434807561350[15] = 0;
   out_7523679434807561350[16] = 0;
   out_7523679434807561350[17] = 0;
   out_7523679434807561350[18] = 0;
   out_7523679434807561350[19] = 0;
   out_7523679434807561350[20] = 0;
   out_7523679434807561350[21] = 0;
   out_7523679434807561350[22] = 0;
   out_7523679434807561350[23] = 0;
   out_7523679434807561350[24] = 0;
   out_7523679434807561350[25] = 1;
   out_7523679434807561350[26] = 0;
   out_7523679434807561350[27] = 0;
   out_7523679434807561350[28] = 1;
   out_7523679434807561350[29] = 0;
   out_7523679434807561350[30] = 0;
   out_7523679434807561350[31] = 0;
   out_7523679434807561350[32] = 0;
   out_7523679434807561350[33] = 0;
   out_7523679434807561350[34] = 0;
   out_7523679434807561350[35] = 0;
   out_7523679434807561350[36] = 0;
   out_7523679434807561350[37] = 0;
   out_7523679434807561350[38] = 0;
   out_7523679434807561350[39] = 0;
   out_7523679434807561350[40] = 0;
   out_7523679434807561350[41] = 0;
   out_7523679434807561350[42] = 0;
   out_7523679434807561350[43] = 0;
   out_7523679434807561350[44] = 1;
   out_7523679434807561350[45] = 0;
   out_7523679434807561350[46] = 0;
   out_7523679434807561350[47] = 1;
   out_7523679434807561350[48] = 0;
   out_7523679434807561350[49] = 0;
   out_7523679434807561350[50] = 0;
   out_7523679434807561350[51] = 0;
   out_7523679434807561350[52] = 0;
   out_7523679434807561350[53] = 0;
}
void h_10(double *state, double *unused, double *out_1888263685558288539) {
   out_1888263685558288539[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_1888263685558288539[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_1888263685558288539[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_6760192383215279875) {
   out_6760192383215279875[0] = 0;
   out_6760192383215279875[1] = 9.8100000000000005*cos(state[1]);
   out_6760192383215279875[2] = 0;
   out_6760192383215279875[3] = 0;
   out_6760192383215279875[4] = -state[8];
   out_6760192383215279875[5] = state[7];
   out_6760192383215279875[6] = 0;
   out_6760192383215279875[7] = state[5];
   out_6760192383215279875[8] = -state[4];
   out_6760192383215279875[9] = 0;
   out_6760192383215279875[10] = 0;
   out_6760192383215279875[11] = 0;
   out_6760192383215279875[12] = 1;
   out_6760192383215279875[13] = 0;
   out_6760192383215279875[14] = 0;
   out_6760192383215279875[15] = 1;
   out_6760192383215279875[16] = 0;
   out_6760192383215279875[17] = 0;
   out_6760192383215279875[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_6760192383215279875[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_6760192383215279875[20] = 0;
   out_6760192383215279875[21] = state[8];
   out_6760192383215279875[22] = 0;
   out_6760192383215279875[23] = -state[6];
   out_6760192383215279875[24] = -state[5];
   out_6760192383215279875[25] = 0;
   out_6760192383215279875[26] = state[3];
   out_6760192383215279875[27] = 0;
   out_6760192383215279875[28] = 0;
   out_6760192383215279875[29] = 0;
   out_6760192383215279875[30] = 0;
   out_6760192383215279875[31] = 1;
   out_6760192383215279875[32] = 0;
   out_6760192383215279875[33] = 0;
   out_6760192383215279875[34] = 1;
   out_6760192383215279875[35] = 0;
   out_6760192383215279875[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_6760192383215279875[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_6760192383215279875[38] = 0;
   out_6760192383215279875[39] = -state[7];
   out_6760192383215279875[40] = state[6];
   out_6760192383215279875[41] = 0;
   out_6760192383215279875[42] = state[4];
   out_6760192383215279875[43] = -state[3];
   out_6760192383215279875[44] = 0;
   out_6760192383215279875[45] = 0;
   out_6760192383215279875[46] = 0;
   out_6760192383215279875[47] = 0;
   out_6760192383215279875[48] = 0;
   out_6760192383215279875[49] = 0;
   out_6760192383215279875[50] = 1;
   out_6760192383215279875[51] = 0;
   out_6760192383215279875[52] = 0;
   out_6760192383215279875[53] = 1;
}
void h_13(double *state, double *unused, double *out_7273120736712960615) {
   out_7273120736712960615[0] = state[3];
   out_7273120736712960615[1] = state[4];
   out_7273120736712960615[2] = state[5];
}
void H_13(double *state, double *unused, double *out_4311405609475228549) {
   out_4311405609475228549[0] = 0;
   out_4311405609475228549[1] = 0;
   out_4311405609475228549[2] = 0;
   out_4311405609475228549[3] = 1;
   out_4311405609475228549[4] = 0;
   out_4311405609475228549[5] = 0;
   out_4311405609475228549[6] = 0;
   out_4311405609475228549[7] = 0;
   out_4311405609475228549[8] = 0;
   out_4311405609475228549[9] = 0;
   out_4311405609475228549[10] = 0;
   out_4311405609475228549[11] = 0;
   out_4311405609475228549[12] = 0;
   out_4311405609475228549[13] = 0;
   out_4311405609475228549[14] = 0;
   out_4311405609475228549[15] = 0;
   out_4311405609475228549[16] = 0;
   out_4311405609475228549[17] = 0;
   out_4311405609475228549[18] = 0;
   out_4311405609475228549[19] = 0;
   out_4311405609475228549[20] = 0;
   out_4311405609475228549[21] = 0;
   out_4311405609475228549[22] = 1;
   out_4311405609475228549[23] = 0;
   out_4311405609475228549[24] = 0;
   out_4311405609475228549[25] = 0;
   out_4311405609475228549[26] = 0;
   out_4311405609475228549[27] = 0;
   out_4311405609475228549[28] = 0;
   out_4311405609475228549[29] = 0;
   out_4311405609475228549[30] = 0;
   out_4311405609475228549[31] = 0;
   out_4311405609475228549[32] = 0;
   out_4311405609475228549[33] = 0;
   out_4311405609475228549[34] = 0;
   out_4311405609475228549[35] = 0;
   out_4311405609475228549[36] = 0;
   out_4311405609475228549[37] = 0;
   out_4311405609475228549[38] = 0;
   out_4311405609475228549[39] = 0;
   out_4311405609475228549[40] = 0;
   out_4311405609475228549[41] = 1;
   out_4311405609475228549[42] = 0;
   out_4311405609475228549[43] = 0;
   out_4311405609475228549[44] = 0;
   out_4311405609475228549[45] = 0;
   out_4311405609475228549[46] = 0;
   out_4311405609475228549[47] = 0;
   out_4311405609475228549[48] = 0;
   out_4311405609475228549[49] = 0;
   out_4311405609475228549[50] = 0;
   out_4311405609475228549[51] = 0;
   out_4311405609475228549[52] = 0;
   out_4311405609475228549[53] = 0;
}
void h_14(double *state, double *unused, double *out_6386865286358338515) {
   out_6386865286358338515[0] = state[6];
   out_6386865286358338515[1] = state[7];
   out_6386865286358338515[2] = state[8];
}
void H_14(double *state, double *unused, double *out_3560438578468076821) {
   out_3560438578468076821[0] = 0;
   out_3560438578468076821[1] = 0;
   out_3560438578468076821[2] = 0;
   out_3560438578468076821[3] = 0;
   out_3560438578468076821[4] = 0;
   out_3560438578468076821[5] = 0;
   out_3560438578468076821[6] = 1;
   out_3560438578468076821[7] = 0;
   out_3560438578468076821[8] = 0;
   out_3560438578468076821[9] = 0;
   out_3560438578468076821[10] = 0;
   out_3560438578468076821[11] = 0;
   out_3560438578468076821[12] = 0;
   out_3560438578468076821[13] = 0;
   out_3560438578468076821[14] = 0;
   out_3560438578468076821[15] = 0;
   out_3560438578468076821[16] = 0;
   out_3560438578468076821[17] = 0;
   out_3560438578468076821[18] = 0;
   out_3560438578468076821[19] = 0;
   out_3560438578468076821[20] = 0;
   out_3560438578468076821[21] = 0;
   out_3560438578468076821[22] = 0;
   out_3560438578468076821[23] = 0;
   out_3560438578468076821[24] = 0;
   out_3560438578468076821[25] = 1;
   out_3560438578468076821[26] = 0;
   out_3560438578468076821[27] = 0;
   out_3560438578468076821[28] = 0;
   out_3560438578468076821[29] = 0;
   out_3560438578468076821[30] = 0;
   out_3560438578468076821[31] = 0;
   out_3560438578468076821[32] = 0;
   out_3560438578468076821[33] = 0;
   out_3560438578468076821[34] = 0;
   out_3560438578468076821[35] = 0;
   out_3560438578468076821[36] = 0;
   out_3560438578468076821[37] = 0;
   out_3560438578468076821[38] = 0;
   out_3560438578468076821[39] = 0;
   out_3560438578468076821[40] = 0;
   out_3560438578468076821[41] = 0;
   out_3560438578468076821[42] = 0;
   out_3560438578468076821[43] = 0;
   out_3560438578468076821[44] = 1;
   out_3560438578468076821[45] = 0;
   out_3560438578468076821[46] = 0;
   out_3560438578468076821[47] = 0;
   out_3560438578468076821[48] = 0;
   out_3560438578468076821[49] = 0;
   out_3560438578468076821[50] = 0;
   out_3560438578468076821[51] = 0;
   out_3560438578468076821[52] = 0;
   out_3560438578468076821[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_8836267823777294652) {
  err_fun(nom_x, delta_x, out_8836267823777294652);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_8510600172715604024) {
  inv_err_fun(nom_x, true_x, out_8510600172715604024);
}
void pose_H_mod_fun(double *state, double *out_1910080218988305774) {
  H_mod_fun(state, out_1910080218988305774);
}
void pose_f_fun(double *state, double dt, double *out_5557128831516604694) {
  f_fun(state,  dt, out_5557128831516604694);
}
void pose_F_fun(double *state, double dt, double *out_4022285813374726247) {
  F_fun(state,  dt, out_4022285813374726247);
}
void pose_h_4(double *state, double *unused, double *out_4549683365654769465) {
  h_4(state, unused, out_4549683365654769465);
}
void pose_H_4(double *state, double *unused, double *out_7523679434807561350) {
  H_4(state, unused, out_7523679434807561350);
}
void pose_h_10(double *state, double *unused, double *out_1888263685558288539) {
  h_10(state, unused, out_1888263685558288539);
}
void pose_H_10(double *state, double *unused, double *out_6760192383215279875) {
  H_10(state, unused, out_6760192383215279875);
}
void pose_h_13(double *state, double *unused, double *out_7273120736712960615) {
  h_13(state, unused, out_7273120736712960615);
}
void pose_H_13(double *state, double *unused, double *out_4311405609475228549) {
  H_13(state, unused, out_4311405609475228549);
}
void pose_h_14(double *state, double *unused, double *out_6386865286358338515) {
  h_14(state, unused, out_6386865286358338515);
}
void pose_H_14(double *state, double *unused, double *out_3560438578468076821) {
  H_14(state, unused, out_3560438578468076821);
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
