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
void err_fun(double *nom_x, double *delta_x, double *out_4613210162036569257) {
   out_4613210162036569257[0] = delta_x[0] + nom_x[0];
   out_4613210162036569257[1] = delta_x[1] + nom_x[1];
   out_4613210162036569257[2] = delta_x[2] + nom_x[2];
   out_4613210162036569257[3] = delta_x[3] + nom_x[3];
   out_4613210162036569257[4] = delta_x[4] + nom_x[4];
   out_4613210162036569257[5] = delta_x[5] + nom_x[5];
   out_4613210162036569257[6] = delta_x[6] + nom_x[6];
   out_4613210162036569257[7] = delta_x[7] + nom_x[7];
   out_4613210162036569257[8] = delta_x[8] + nom_x[8];
   out_4613210162036569257[9] = delta_x[9] + nom_x[9];
   out_4613210162036569257[10] = delta_x[10] + nom_x[10];
   out_4613210162036569257[11] = delta_x[11] + nom_x[11];
   out_4613210162036569257[12] = delta_x[12] + nom_x[12];
   out_4613210162036569257[13] = delta_x[13] + nom_x[13];
   out_4613210162036569257[14] = delta_x[14] + nom_x[14];
   out_4613210162036569257[15] = delta_x[15] + nom_x[15];
   out_4613210162036569257[16] = delta_x[16] + nom_x[16];
   out_4613210162036569257[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_7447749999087069054) {
   out_7447749999087069054[0] = -nom_x[0] + true_x[0];
   out_7447749999087069054[1] = -nom_x[1] + true_x[1];
   out_7447749999087069054[2] = -nom_x[2] + true_x[2];
   out_7447749999087069054[3] = -nom_x[3] + true_x[3];
   out_7447749999087069054[4] = -nom_x[4] + true_x[4];
   out_7447749999087069054[5] = -nom_x[5] + true_x[5];
   out_7447749999087069054[6] = -nom_x[6] + true_x[6];
   out_7447749999087069054[7] = -nom_x[7] + true_x[7];
   out_7447749999087069054[8] = -nom_x[8] + true_x[8];
   out_7447749999087069054[9] = -nom_x[9] + true_x[9];
   out_7447749999087069054[10] = -nom_x[10] + true_x[10];
   out_7447749999087069054[11] = -nom_x[11] + true_x[11];
   out_7447749999087069054[12] = -nom_x[12] + true_x[12];
   out_7447749999087069054[13] = -nom_x[13] + true_x[13];
   out_7447749999087069054[14] = -nom_x[14] + true_x[14];
   out_7447749999087069054[15] = -nom_x[15] + true_x[15];
   out_7447749999087069054[16] = -nom_x[16] + true_x[16];
   out_7447749999087069054[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_4128614604960497918) {
   out_4128614604960497918[0] = 1.0;
   out_4128614604960497918[1] = 0.0;
   out_4128614604960497918[2] = 0.0;
   out_4128614604960497918[3] = 0.0;
   out_4128614604960497918[4] = 0.0;
   out_4128614604960497918[5] = 0.0;
   out_4128614604960497918[6] = 0.0;
   out_4128614604960497918[7] = 0.0;
   out_4128614604960497918[8] = 0.0;
   out_4128614604960497918[9] = 0.0;
   out_4128614604960497918[10] = 0.0;
   out_4128614604960497918[11] = 0.0;
   out_4128614604960497918[12] = 0.0;
   out_4128614604960497918[13] = 0.0;
   out_4128614604960497918[14] = 0.0;
   out_4128614604960497918[15] = 0.0;
   out_4128614604960497918[16] = 0.0;
   out_4128614604960497918[17] = 0.0;
   out_4128614604960497918[18] = 0.0;
   out_4128614604960497918[19] = 1.0;
   out_4128614604960497918[20] = 0.0;
   out_4128614604960497918[21] = 0.0;
   out_4128614604960497918[22] = 0.0;
   out_4128614604960497918[23] = 0.0;
   out_4128614604960497918[24] = 0.0;
   out_4128614604960497918[25] = 0.0;
   out_4128614604960497918[26] = 0.0;
   out_4128614604960497918[27] = 0.0;
   out_4128614604960497918[28] = 0.0;
   out_4128614604960497918[29] = 0.0;
   out_4128614604960497918[30] = 0.0;
   out_4128614604960497918[31] = 0.0;
   out_4128614604960497918[32] = 0.0;
   out_4128614604960497918[33] = 0.0;
   out_4128614604960497918[34] = 0.0;
   out_4128614604960497918[35] = 0.0;
   out_4128614604960497918[36] = 0.0;
   out_4128614604960497918[37] = 0.0;
   out_4128614604960497918[38] = 1.0;
   out_4128614604960497918[39] = 0.0;
   out_4128614604960497918[40] = 0.0;
   out_4128614604960497918[41] = 0.0;
   out_4128614604960497918[42] = 0.0;
   out_4128614604960497918[43] = 0.0;
   out_4128614604960497918[44] = 0.0;
   out_4128614604960497918[45] = 0.0;
   out_4128614604960497918[46] = 0.0;
   out_4128614604960497918[47] = 0.0;
   out_4128614604960497918[48] = 0.0;
   out_4128614604960497918[49] = 0.0;
   out_4128614604960497918[50] = 0.0;
   out_4128614604960497918[51] = 0.0;
   out_4128614604960497918[52] = 0.0;
   out_4128614604960497918[53] = 0.0;
   out_4128614604960497918[54] = 0.0;
   out_4128614604960497918[55] = 0.0;
   out_4128614604960497918[56] = 0.0;
   out_4128614604960497918[57] = 1.0;
   out_4128614604960497918[58] = 0.0;
   out_4128614604960497918[59] = 0.0;
   out_4128614604960497918[60] = 0.0;
   out_4128614604960497918[61] = 0.0;
   out_4128614604960497918[62] = 0.0;
   out_4128614604960497918[63] = 0.0;
   out_4128614604960497918[64] = 0.0;
   out_4128614604960497918[65] = 0.0;
   out_4128614604960497918[66] = 0.0;
   out_4128614604960497918[67] = 0.0;
   out_4128614604960497918[68] = 0.0;
   out_4128614604960497918[69] = 0.0;
   out_4128614604960497918[70] = 0.0;
   out_4128614604960497918[71] = 0.0;
   out_4128614604960497918[72] = 0.0;
   out_4128614604960497918[73] = 0.0;
   out_4128614604960497918[74] = 0.0;
   out_4128614604960497918[75] = 0.0;
   out_4128614604960497918[76] = 1.0;
   out_4128614604960497918[77] = 0.0;
   out_4128614604960497918[78] = 0.0;
   out_4128614604960497918[79] = 0.0;
   out_4128614604960497918[80] = 0.0;
   out_4128614604960497918[81] = 0.0;
   out_4128614604960497918[82] = 0.0;
   out_4128614604960497918[83] = 0.0;
   out_4128614604960497918[84] = 0.0;
   out_4128614604960497918[85] = 0.0;
   out_4128614604960497918[86] = 0.0;
   out_4128614604960497918[87] = 0.0;
   out_4128614604960497918[88] = 0.0;
   out_4128614604960497918[89] = 0.0;
   out_4128614604960497918[90] = 0.0;
   out_4128614604960497918[91] = 0.0;
   out_4128614604960497918[92] = 0.0;
   out_4128614604960497918[93] = 0.0;
   out_4128614604960497918[94] = 0.0;
   out_4128614604960497918[95] = 1.0;
   out_4128614604960497918[96] = 0.0;
   out_4128614604960497918[97] = 0.0;
   out_4128614604960497918[98] = 0.0;
   out_4128614604960497918[99] = 0.0;
   out_4128614604960497918[100] = 0.0;
   out_4128614604960497918[101] = 0.0;
   out_4128614604960497918[102] = 0.0;
   out_4128614604960497918[103] = 0.0;
   out_4128614604960497918[104] = 0.0;
   out_4128614604960497918[105] = 0.0;
   out_4128614604960497918[106] = 0.0;
   out_4128614604960497918[107] = 0.0;
   out_4128614604960497918[108] = 0.0;
   out_4128614604960497918[109] = 0.0;
   out_4128614604960497918[110] = 0.0;
   out_4128614604960497918[111] = 0.0;
   out_4128614604960497918[112] = 0.0;
   out_4128614604960497918[113] = 0.0;
   out_4128614604960497918[114] = 1.0;
   out_4128614604960497918[115] = 0.0;
   out_4128614604960497918[116] = 0.0;
   out_4128614604960497918[117] = 0.0;
   out_4128614604960497918[118] = 0.0;
   out_4128614604960497918[119] = 0.0;
   out_4128614604960497918[120] = 0.0;
   out_4128614604960497918[121] = 0.0;
   out_4128614604960497918[122] = 0.0;
   out_4128614604960497918[123] = 0.0;
   out_4128614604960497918[124] = 0.0;
   out_4128614604960497918[125] = 0.0;
   out_4128614604960497918[126] = 0.0;
   out_4128614604960497918[127] = 0.0;
   out_4128614604960497918[128] = 0.0;
   out_4128614604960497918[129] = 0.0;
   out_4128614604960497918[130] = 0.0;
   out_4128614604960497918[131] = 0.0;
   out_4128614604960497918[132] = 0.0;
   out_4128614604960497918[133] = 1.0;
   out_4128614604960497918[134] = 0.0;
   out_4128614604960497918[135] = 0.0;
   out_4128614604960497918[136] = 0.0;
   out_4128614604960497918[137] = 0.0;
   out_4128614604960497918[138] = 0.0;
   out_4128614604960497918[139] = 0.0;
   out_4128614604960497918[140] = 0.0;
   out_4128614604960497918[141] = 0.0;
   out_4128614604960497918[142] = 0.0;
   out_4128614604960497918[143] = 0.0;
   out_4128614604960497918[144] = 0.0;
   out_4128614604960497918[145] = 0.0;
   out_4128614604960497918[146] = 0.0;
   out_4128614604960497918[147] = 0.0;
   out_4128614604960497918[148] = 0.0;
   out_4128614604960497918[149] = 0.0;
   out_4128614604960497918[150] = 0.0;
   out_4128614604960497918[151] = 0.0;
   out_4128614604960497918[152] = 1.0;
   out_4128614604960497918[153] = 0.0;
   out_4128614604960497918[154] = 0.0;
   out_4128614604960497918[155] = 0.0;
   out_4128614604960497918[156] = 0.0;
   out_4128614604960497918[157] = 0.0;
   out_4128614604960497918[158] = 0.0;
   out_4128614604960497918[159] = 0.0;
   out_4128614604960497918[160] = 0.0;
   out_4128614604960497918[161] = 0.0;
   out_4128614604960497918[162] = 0.0;
   out_4128614604960497918[163] = 0.0;
   out_4128614604960497918[164] = 0.0;
   out_4128614604960497918[165] = 0.0;
   out_4128614604960497918[166] = 0.0;
   out_4128614604960497918[167] = 0.0;
   out_4128614604960497918[168] = 0.0;
   out_4128614604960497918[169] = 0.0;
   out_4128614604960497918[170] = 0.0;
   out_4128614604960497918[171] = 1.0;
   out_4128614604960497918[172] = 0.0;
   out_4128614604960497918[173] = 0.0;
   out_4128614604960497918[174] = 0.0;
   out_4128614604960497918[175] = 0.0;
   out_4128614604960497918[176] = 0.0;
   out_4128614604960497918[177] = 0.0;
   out_4128614604960497918[178] = 0.0;
   out_4128614604960497918[179] = 0.0;
   out_4128614604960497918[180] = 0.0;
   out_4128614604960497918[181] = 0.0;
   out_4128614604960497918[182] = 0.0;
   out_4128614604960497918[183] = 0.0;
   out_4128614604960497918[184] = 0.0;
   out_4128614604960497918[185] = 0.0;
   out_4128614604960497918[186] = 0.0;
   out_4128614604960497918[187] = 0.0;
   out_4128614604960497918[188] = 0.0;
   out_4128614604960497918[189] = 0.0;
   out_4128614604960497918[190] = 1.0;
   out_4128614604960497918[191] = 0.0;
   out_4128614604960497918[192] = 0.0;
   out_4128614604960497918[193] = 0.0;
   out_4128614604960497918[194] = 0.0;
   out_4128614604960497918[195] = 0.0;
   out_4128614604960497918[196] = 0.0;
   out_4128614604960497918[197] = 0.0;
   out_4128614604960497918[198] = 0.0;
   out_4128614604960497918[199] = 0.0;
   out_4128614604960497918[200] = 0.0;
   out_4128614604960497918[201] = 0.0;
   out_4128614604960497918[202] = 0.0;
   out_4128614604960497918[203] = 0.0;
   out_4128614604960497918[204] = 0.0;
   out_4128614604960497918[205] = 0.0;
   out_4128614604960497918[206] = 0.0;
   out_4128614604960497918[207] = 0.0;
   out_4128614604960497918[208] = 0.0;
   out_4128614604960497918[209] = 1.0;
   out_4128614604960497918[210] = 0.0;
   out_4128614604960497918[211] = 0.0;
   out_4128614604960497918[212] = 0.0;
   out_4128614604960497918[213] = 0.0;
   out_4128614604960497918[214] = 0.0;
   out_4128614604960497918[215] = 0.0;
   out_4128614604960497918[216] = 0.0;
   out_4128614604960497918[217] = 0.0;
   out_4128614604960497918[218] = 0.0;
   out_4128614604960497918[219] = 0.0;
   out_4128614604960497918[220] = 0.0;
   out_4128614604960497918[221] = 0.0;
   out_4128614604960497918[222] = 0.0;
   out_4128614604960497918[223] = 0.0;
   out_4128614604960497918[224] = 0.0;
   out_4128614604960497918[225] = 0.0;
   out_4128614604960497918[226] = 0.0;
   out_4128614604960497918[227] = 0.0;
   out_4128614604960497918[228] = 1.0;
   out_4128614604960497918[229] = 0.0;
   out_4128614604960497918[230] = 0.0;
   out_4128614604960497918[231] = 0.0;
   out_4128614604960497918[232] = 0.0;
   out_4128614604960497918[233] = 0.0;
   out_4128614604960497918[234] = 0.0;
   out_4128614604960497918[235] = 0.0;
   out_4128614604960497918[236] = 0.0;
   out_4128614604960497918[237] = 0.0;
   out_4128614604960497918[238] = 0.0;
   out_4128614604960497918[239] = 0.0;
   out_4128614604960497918[240] = 0.0;
   out_4128614604960497918[241] = 0.0;
   out_4128614604960497918[242] = 0.0;
   out_4128614604960497918[243] = 0.0;
   out_4128614604960497918[244] = 0.0;
   out_4128614604960497918[245] = 0.0;
   out_4128614604960497918[246] = 0.0;
   out_4128614604960497918[247] = 1.0;
   out_4128614604960497918[248] = 0.0;
   out_4128614604960497918[249] = 0.0;
   out_4128614604960497918[250] = 0.0;
   out_4128614604960497918[251] = 0.0;
   out_4128614604960497918[252] = 0.0;
   out_4128614604960497918[253] = 0.0;
   out_4128614604960497918[254] = 0.0;
   out_4128614604960497918[255] = 0.0;
   out_4128614604960497918[256] = 0.0;
   out_4128614604960497918[257] = 0.0;
   out_4128614604960497918[258] = 0.0;
   out_4128614604960497918[259] = 0.0;
   out_4128614604960497918[260] = 0.0;
   out_4128614604960497918[261] = 0.0;
   out_4128614604960497918[262] = 0.0;
   out_4128614604960497918[263] = 0.0;
   out_4128614604960497918[264] = 0.0;
   out_4128614604960497918[265] = 0.0;
   out_4128614604960497918[266] = 1.0;
   out_4128614604960497918[267] = 0.0;
   out_4128614604960497918[268] = 0.0;
   out_4128614604960497918[269] = 0.0;
   out_4128614604960497918[270] = 0.0;
   out_4128614604960497918[271] = 0.0;
   out_4128614604960497918[272] = 0.0;
   out_4128614604960497918[273] = 0.0;
   out_4128614604960497918[274] = 0.0;
   out_4128614604960497918[275] = 0.0;
   out_4128614604960497918[276] = 0.0;
   out_4128614604960497918[277] = 0.0;
   out_4128614604960497918[278] = 0.0;
   out_4128614604960497918[279] = 0.0;
   out_4128614604960497918[280] = 0.0;
   out_4128614604960497918[281] = 0.0;
   out_4128614604960497918[282] = 0.0;
   out_4128614604960497918[283] = 0.0;
   out_4128614604960497918[284] = 0.0;
   out_4128614604960497918[285] = 1.0;
   out_4128614604960497918[286] = 0.0;
   out_4128614604960497918[287] = 0.0;
   out_4128614604960497918[288] = 0.0;
   out_4128614604960497918[289] = 0.0;
   out_4128614604960497918[290] = 0.0;
   out_4128614604960497918[291] = 0.0;
   out_4128614604960497918[292] = 0.0;
   out_4128614604960497918[293] = 0.0;
   out_4128614604960497918[294] = 0.0;
   out_4128614604960497918[295] = 0.0;
   out_4128614604960497918[296] = 0.0;
   out_4128614604960497918[297] = 0.0;
   out_4128614604960497918[298] = 0.0;
   out_4128614604960497918[299] = 0.0;
   out_4128614604960497918[300] = 0.0;
   out_4128614604960497918[301] = 0.0;
   out_4128614604960497918[302] = 0.0;
   out_4128614604960497918[303] = 0.0;
   out_4128614604960497918[304] = 1.0;
   out_4128614604960497918[305] = 0.0;
   out_4128614604960497918[306] = 0.0;
   out_4128614604960497918[307] = 0.0;
   out_4128614604960497918[308] = 0.0;
   out_4128614604960497918[309] = 0.0;
   out_4128614604960497918[310] = 0.0;
   out_4128614604960497918[311] = 0.0;
   out_4128614604960497918[312] = 0.0;
   out_4128614604960497918[313] = 0.0;
   out_4128614604960497918[314] = 0.0;
   out_4128614604960497918[315] = 0.0;
   out_4128614604960497918[316] = 0.0;
   out_4128614604960497918[317] = 0.0;
   out_4128614604960497918[318] = 0.0;
   out_4128614604960497918[319] = 0.0;
   out_4128614604960497918[320] = 0.0;
   out_4128614604960497918[321] = 0.0;
   out_4128614604960497918[322] = 0.0;
   out_4128614604960497918[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_5988790790535860293) {
   out_5988790790535860293[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_5988790790535860293[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_5988790790535860293[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_5988790790535860293[3] = dt*state[12] + state[3];
   out_5988790790535860293[4] = dt*state[13] + state[4];
   out_5988790790535860293[5] = dt*state[14] + state[5];
   out_5988790790535860293[6] = state[6];
   out_5988790790535860293[7] = state[7];
   out_5988790790535860293[8] = state[8];
   out_5988790790535860293[9] = state[9];
   out_5988790790535860293[10] = state[10];
   out_5988790790535860293[11] = state[11];
   out_5988790790535860293[12] = state[12];
   out_5988790790535860293[13] = state[13];
   out_5988790790535860293[14] = state[14];
   out_5988790790535860293[15] = state[15];
   out_5988790790535860293[16] = state[16];
   out_5988790790535860293[17] = state[17];
}
void F_fun(double *state, double dt, double *out_2172268469831557481) {
   out_2172268469831557481[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_2172268469831557481[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_2172268469831557481[2] = 0;
   out_2172268469831557481[3] = 0;
   out_2172268469831557481[4] = 0;
   out_2172268469831557481[5] = 0;
   out_2172268469831557481[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_2172268469831557481[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_2172268469831557481[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_2172268469831557481[9] = 0;
   out_2172268469831557481[10] = 0;
   out_2172268469831557481[11] = 0;
   out_2172268469831557481[12] = 0;
   out_2172268469831557481[13] = 0;
   out_2172268469831557481[14] = 0;
   out_2172268469831557481[15] = 0;
   out_2172268469831557481[16] = 0;
   out_2172268469831557481[17] = 0;
   out_2172268469831557481[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_2172268469831557481[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_2172268469831557481[20] = 0;
   out_2172268469831557481[21] = 0;
   out_2172268469831557481[22] = 0;
   out_2172268469831557481[23] = 0;
   out_2172268469831557481[24] = 0;
   out_2172268469831557481[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_2172268469831557481[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_2172268469831557481[27] = 0;
   out_2172268469831557481[28] = 0;
   out_2172268469831557481[29] = 0;
   out_2172268469831557481[30] = 0;
   out_2172268469831557481[31] = 0;
   out_2172268469831557481[32] = 0;
   out_2172268469831557481[33] = 0;
   out_2172268469831557481[34] = 0;
   out_2172268469831557481[35] = 0;
   out_2172268469831557481[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_2172268469831557481[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_2172268469831557481[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_2172268469831557481[39] = 0;
   out_2172268469831557481[40] = 0;
   out_2172268469831557481[41] = 0;
   out_2172268469831557481[42] = 0;
   out_2172268469831557481[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_2172268469831557481[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_2172268469831557481[45] = 0;
   out_2172268469831557481[46] = 0;
   out_2172268469831557481[47] = 0;
   out_2172268469831557481[48] = 0;
   out_2172268469831557481[49] = 0;
   out_2172268469831557481[50] = 0;
   out_2172268469831557481[51] = 0;
   out_2172268469831557481[52] = 0;
   out_2172268469831557481[53] = 0;
   out_2172268469831557481[54] = 0;
   out_2172268469831557481[55] = 0;
   out_2172268469831557481[56] = 0;
   out_2172268469831557481[57] = 1;
   out_2172268469831557481[58] = 0;
   out_2172268469831557481[59] = 0;
   out_2172268469831557481[60] = 0;
   out_2172268469831557481[61] = 0;
   out_2172268469831557481[62] = 0;
   out_2172268469831557481[63] = 0;
   out_2172268469831557481[64] = 0;
   out_2172268469831557481[65] = 0;
   out_2172268469831557481[66] = dt;
   out_2172268469831557481[67] = 0;
   out_2172268469831557481[68] = 0;
   out_2172268469831557481[69] = 0;
   out_2172268469831557481[70] = 0;
   out_2172268469831557481[71] = 0;
   out_2172268469831557481[72] = 0;
   out_2172268469831557481[73] = 0;
   out_2172268469831557481[74] = 0;
   out_2172268469831557481[75] = 0;
   out_2172268469831557481[76] = 1;
   out_2172268469831557481[77] = 0;
   out_2172268469831557481[78] = 0;
   out_2172268469831557481[79] = 0;
   out_2172268469831557481[80] = 0;
   out_2172268469831557481[81] = 0;
   out_2172268469831557481[82] = 0;
   out_2172268469831557481[83] = 0;
   out_2172268469831557481[84] = 0;
   out_2172268469831557481[85] = dt;
   out_2172268469831557481[86] = 0;
   out_2172268469831557481[87] = 0;
   out_2172268469831557481[88] = 0;
   out_2172268469831557481[89] = 0;
   out_2172268469831557481[90] = 0;
   out_2172268469831557481[91] = 0;
   out_2172268469831557481[92] = 0;
   out_2172268469831557481[93] = 0;
   out_2172268469831557481[94] = 0;
   out_2172268469831557481[95] = 1;
   out_2172268469831557481[96] = 0;
   out_2172268469831557481[97] = 0;
   out_2172268469831557481[98] = 0;
   out_2172268469831557481[99] = 0;
   out_2172268469831557481[100] = 0;
   out_2172268469831557481[101] = 0;
   out_2172268469831557481[102] = 0;
   out_2172268469831557481[103] = 0;
   out_2172268469831557481[104] = dt;
   out_2172268469831557481[105] = 0;
   out_2172268469831557481[106] = 0;
   out_2172268469831557481[107] = 0;
   out_2172268469831557481[108] = 0;
   out_2172268469831557481[109] = 0;
   out_2172268469831557481[110] = 0;
   out_2172268469831557481[111] = 0;
   out_2172268469831557481[112] = 0;
   out_2172268469831557481[113] = 0;
   out_2172268469831557481[114] = 1;
   out_2172268469831557481[115] = 0;
   out_2172268469831557481[116] = 0;
   out_2172268469831557481[117] = 0;
   out_2172268469831557481[118] = 0;
   out_2172268469831557481[119] = 0;
   out_2172268469831557481[120] = 0;
   out_2172268469831557481[121] = 0;
   out_2172268469831557481[122] = 0;
   out_2172268469831557481[123] = 0;
   out_2172268469831557481[124] = 0;
   out_2172268469831557481[125] = 0;
   out_2172268469831557481[126] = 0;
   out_2172268469831557481[127] = 0;
   out_2172268469831557481[128] = 0;
   out_2172268469831557481[129] = 0;
   out_2172268469831557481[130] = 0;
   out_2172268469831557481[131] = 0;
   out_2172268469831557481[132] = 0;
   out_2172268469831557481[133] = 1;
   out_2172268469831557481[134] = 0;
   out_2172268469831557481[135] = 0;
   out_2172268469831557481[136] = 0;
   out_2172268469831557481[137] = 0;
   out_2172268469831557481[138] = 0;
   out_2172268469831557481[139] = 0;
   out_2172268469831557481[140] = 0;
   out_2172268469831557481[141] = 0;
   out_2172268469831557481[142] = 0;
   out_2172268469831557481[143] = 0;
   out_2172268469831557481[144] = 0;
   out_2172268469831557481[145] = 0;
   out_2172268469831557481[146] = 0;
   out_2172268469831557481[147] = 0;
   out_2172268469831557481[148] = 0;
   out_2172268469831557481[149] = 0;
   out_2172268469831557481[150] = 0;
   out_2172268469831557481[151] = 0;
   out_2172268469831557481[152] = 1;
   out_2172268469831557481[153] = 0;
   out_2172268469831557481[154] = 0;
   out_2172268469831557481[155] = 0;
   out_2172268469831557481[156] = 0;
   out_2172268469831557481[157] = 0;
   out_2172268469831557481[158] = 0;
   out_2172268469831557481[159] = 0;
   out_2172268469831557481[160] = 0;
   out_2172268469831557481[161] = 0;
   out_2172268469831557481[162] = 0;
   out_2172268469831557481[163] = 0;
   out_2172268469831557481[164] = 0;
   out_2172268469831557481[165] = 0;
   out_2172268469831557481[166] = 0;
   out_2172268469831557481[167] = 0;
   out_2172268469831557481[168] = 0;
   out_2172268469831557481[169] = 0;
   out_2172268469831557481[170] = 0;
   out_2172268469831557481[171] = 1;
   out_2172268469831557481[172] = 0;
   out_2172268469831557481[173] = 0;
   out_2172268469831557481[174] = 0;
   out_2172268469831557481[175] = 0;
   out_2172268469831557481[176] = 0;
   out_2172268469831557481[177] = 0;
   out_2172268469831557481[178] = 0;
   out_2172268469831557481[179] = 0;
   out_2172268469831557481[180] = 0;
   out_2172268469831557481[181] = 0;
   out_2172268469831557481[182] = 0;
   out_2172268469831557481[183] = 0;
   out_2172268469831557481[184] = 0;
   out_2172268469831557481[185] = 0;
   out_2172268469831557481[186] = 0;
   out_2172268469831557481[187] = 0;
   out_2172268469831557481[188] = 0;
   out_2172268469831557481[189] = 0;
   out_2172268469831557481[190] = 1;
   out_2172268469831557481[191] = 0;
   out_2172268469831557481[192] = 0;
   out_2172268469831557481[193] = 0;
   out_2172268469831557481[194] = 0;
   out_2172268469831557481[195] = 0;
   out_2172268469831557481[196] = 0;
   out_2172268469831557481[197] = 0;
   out_2172268469831557481[198] = 0;
   out_2172268469831557481[199] = 0;
   out_2172268469831557481[200] = 0;
   out_2172268469831557481[201] = 0;
   out_2172268469831557481[202] = 0;
   out_2172268469831557481[203] = 0;
   out_2172268469831557481[204] = 0;
   out_2172268469831557481[205] = 0;
   out_2172268469831557481[206] = 0;
   out_2172268469831557481[207] = 0;
   out_2172268469831557481[208] = 0;
   out_2172268469831557481[209] = 1;
   out_2172268469831557481[210] = 0;
   out_2172268469831557481[211] = 0;
   out_2172268469831557481[212] = 0;
   out_2172268469831557481[213] = 0;
   out_2172268469831557481[214] = 0;
   out_2172268469831557481[215] = 0;
   out_2172268469831557481[216] = 0;
   out_2172268469831557481[217] = 0;
   out_2172268469831557481[218] = 0;
   out_2172268469831557481[219] = 0;
   out_2172268469831557481[220] = 0;
   out_2172268469831557481[221] = 0;
   out_2172268469831557481[222] = 0;
   out_2172268469831557481[223] = 0;
   out_2172268469831557481[224] = 0;
   out_2172268469831557481[225] = 0;
   out_2172268469831557481[226] = 0;
   out_2172268469831557481[227] = 0;
   out_2172268469831557481[228] = 1;
   out_2172268469831557481[229] = 0;
   out_2172268469831557481[230] = 0;
   out_2172268469831557481[231] = 0;
   out_2172268469831557481[232] = 0;
   out_2172268469831557481[233] = 0;
   out_2172268469831557481[234] = 0;
   out_2172268469831557481[235] = 0;
   out_2172268469831557481[236] = 0;
   out_2172268469831557481[237] = 0;
   out_2172268469831557481[238] = 0;
   out_2172268469831557481[239] = 0;
   out_2172268469831557481[240] = 0;
   out_2172268469831557481[241] = 0;
   out_2172268469831557481[242] = 0;
   out_2172268469831557481[243] = 0;
   out_2172268469831557481[244] = 0;
   out_2172268469831557481[245] = 0;
   out_2172268469831557481[246] = 0;
   out_2172268469831557481[247] = 1;
   out_2172268469831557481[248] = 0;
   out_2172268469831557481[249] = 0;
   out_2172268469831557481[250] = 0;
   out_2172268469831557481[251] = 0;
   out_2172268469831557481[252] = 0;
   out_2172268469831557481[253] = 0;
   out_2172268469831557481[254] = 0;
   out_2172268469831557481[255] = 0;
   out_2172268469831557481[256] = 0;
   out_2172268469831557481[257] = 0;
   out_2172268469831557481[258] = 0;
   out_2172268469831557481[259] = 0;
   out_2172268469831557481[260] = 0;
   out_2172268469831557481[261] = 0;
   out_2172268469831557481[262] = 0;
   out_2172268469831557481[263] = 0;
   out_2172268469831557481[264] = 0;
   out_2172268469831557481[265] = 0;
   out_2172268469831557481[266] = 1;
   out_2172268469831557481[267] = 0;
   out_2172268469831557481[268] = 0;
   out_2172268469831557481[269] = 0;
   out_2172268469831557481[270] = 0;
   out_2172268469831557481[271] = 0;
   out_2172268469831557481[272] = 0;
   out_2172268469831557481[273] = 0;
   out_2172268469831557481[274] = 0;
   out_2172268469831557481[275] = 0;
   out_2172268469831557481[276] = 0;
   out_2172268469831557481[277] = 0;
   out_2172268469831557481[278] = 0;
   out_2172268469831557481[279] = 0;
   out_2172268469831557481[280] = 0;
   out_2172268469831557481[281] = 0;
   out_2172268469831557481[282] = 0;
   out_2172268469831557481[283] = 0;
   out_2172268469831557481[284] = 0;
   out_2172268469831557481[285] = 1;
   out_2172268469831557481[286] = 0;
   out_2172268469831557481[287] = 0;
   out_2172268469831557481[288] = 0;
   out_2172268469831557481[289] = 0;
   out_2172268469831557481[290] = 0;
   out_2172268469831557481[291] = 0;
   out_2172268469831557481[292] = 0;
   out_2172268469831557481[293] = 0;
   out_2172268469831557481[294] = 0;
   out_2172268469831557481[295] = 0;
   out_2172268469831557481[296] = 0;
   out_2172268469831557481[297] = 0;
   out_2172268469831557481[298] = 0;
   out_2172268469831557481[299] = 0;
   out_2172268469831557481[300] = 0;
   out_2172268469831557481[301] = 0;
   out_2172268469831557481[302] = 0;
   out_2172268469831557481[303] = 0;
   out_2172268469831557481[304] = 1;
   out_2172268469831557481[305] = 0;
   out_2172268469831557481[306] = 0;
   out_2172268469831557481[307] = 0;
   out_2172268469831557481[308] = 0;
   out_2172268469831557481[309] = 0;
   out_2172268469831557481[310] = 0;
   out_2172268469831557481[311] = 0;
   out_2172268469831557481[312] = 0;
   out_2172268469831557481[313] = 0;
   out_2172268469831557481[314] = 0;
   out_2172268469831557481[315] = 0;
   out_2172268469831557481[316] = 0;
   out_2172268469831557481[317] = 0;
   out_2172268469831557481[318] = 0;
   out_2172268469831557481[319] = 0;
   out_2172268469831557481[320] = 0;
   out_2172268469831557481[321] = 0;
   out_2172268469831557481[322] = 0;
   out_2172268469831557481[323] = 1;
}
void h_4(double *state, double *unused, double *out_2368109395889333198) {
   out_2368109395889333198[0] = state[6] + state[9];
   out_2368109395889333198[1] = state[7] + state[10];
   out_2368109395889333198[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_4884369814953186574) {
   out_4884369814953186574[0] = 0;
   out_4884369814953186574[1] = 0;
   out_4884369814953186574[2] = 0;
   out_4884369814953186574[3] = 0;
   out_4884369814953186574[4] = 0;
   out_4884369814953186574[5] = 0;
   out_4884369814953186574[6] = 1;
   out_4884369814953186574[7] = 0;
   out_4884369814953186574[8] = 0;
   out_4884369814953186574[9] = 1;
   out_4884369814953186574[10] = 0;
   out_4884369814953186574[11] = 0;
   out_4884369814953186574[12] = 0;
   out_4884369814953186574[13] = 0;
   out_4884369814953186574[14] = 0;
   out_4884369814953186574[15] = 0;
   out_4884369814953186574[16] = 0;
   out_4884369814953186574[17] = 0;
   out_4884369814953186574[18] = 0;
   out_4884369814953186574[19] = 0;
   out_4884369814953186574[20] = 0;
   out_4884369814953186574[21] = 0;
   out_4884369814953186574[22] = 0;
   out_4884369814953186574[23] = 0;
   out_4884369814953186574[24] = 0;
   out_4884369814953186574[25] = 1;
   out_4884369814953186574[26] = 0;
   out_4884369814953186574[27] = 0;
   out_4884369814953186574[28] = 1;
   out_4884369814953186574[29] = 0;
   out_4884369814953186574[30] = 0;
   out_4884369814953186574[31] = 0;
   out_4884369814953186574[32] = 0;
   out_4884369814953186574[33] = 0;
   out_4884369814953186574[34] = 0;
   out_4884369814953186574[35] = 0;
   out_4884369814953186574[36] = 0;
   out_4884369814953186574[37] = 0;
   out_4884369814953186574[38] = 0;
   out_4884369814953186574[39] = 0;
   out_4884369814953186574[40] = 0;
   out_4884369814953186574[41] = 0;
   out_4884369814953186574[42] = 0;
   out_4884369814953186574[43] = 0;
   out_4884369814953186574[44] = 1;
   out_4884369814953186574[45] = 0;
   out_4884369814953186574[46] = 0;
   out_4884369814953186574[47] = 1;
   out_4884369814953186574[48] = 0;
   out_4884369814953186574[49] = 0;
   out_4884369814953186574[50] = 0;
   out_4884369814953186574[51] = 0;
   out_4884369814953186574[52] = 0;
   out_4884369814953186574[53] = 0;
}
void h_10(double *state, double *unused, double *out_8131447758466526908) {
   out_8131447758466526908[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_8131447758466526908[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_8131447758466526908[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_6049438623309071577) {
   out_6049438623309071577[0] = 0;
   out_6049438623309071577[1] = 9.8100000000000005*cos(state[1]);
   out_6049438623309071577[2] = 0;
   out_6049438623309071577[3] = 0;
   out_6049438623309071577[4] = -state[8];
   out_6049438623309071577[5] = state[7];
   out_6049438623309071577[6] = 0;
   out_6049438623309071577[7] = state[5];
   out_6049438623309071577[8] = -state[4];
   out_6049438623309071577[9] = 0;
   out_6049438623309071577[10] = 0;
   out_6049438623309071577[11] = 0;
   out_6049438623309071577[12] = 1;
   out_6049438623309071577[13] = 0;
   out_6049438623309071577[14] = 0;
   out_6049438623309071577[15] = 1;
   out_6049438623309071577[16] = 0;
   out_6049438623309071577[17] = 0;
   out_6049438623309071577[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_6049438623309071577[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_6049438623309071577[20] = 0;
   out_6049438623309071577[21] = state[8];
   out_6049438623309071577[22] = 0;
   out_6049438623309071577[23] = -state[6];
   out_6049438623309071577[24] = -state[5];
   out_6049438623309071577[25] = 0;
   out_6049438623309071577[26] = state[3];
   out_6049438623309071577[27] = 0;
   out_6049438623309071577[28] = 0;
   out_6049438623309071577[29] = 0;
   out_6049438623309071577[30] = 0;
   out_6049438623309071577[31] = 1;
   out_6049438623309071577[32] = 0;
   out_6049438623309071577[33] = 0;
   out_6049438623309071577[34] = 1;
   out_6049438623309071577[35] = 0;
   out_6049438623309071577[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_6049438623309071577[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_6049438623309071577[38] = 0;
   out_6049438623309071577[39] = -state[7];
   out_6049438623309071577[40] = state[6];
   out_6049438623309071577[41] = 0;
   out_6049438623309071577[42] = state[4];
   out_6049438623309071577[43] = -state[3];
   out_6049438623309071577[44] = 0;
   out_6049438623309071577[45] = 0;
   out_6049438623309071577[46] = 0;
   out_6049438623309071577[47] = 0;
   out_6049438623309071577[48] = 0;
   out_6049438623309071577[49] = 0;
   out_6049438623309071577[50] = 1;
   out_6049438623309071577[51] = 0;
   out_6049438623309071577[52] = 0;
   out_6049438623309071577[53] = 1;
}
void h_13(double *state, double *unused, double *out_77039546014042536) {
   out_77039546014042536[0] = state[3];
   out_77039546014042536[1] = state[4];
   out_77039546014042536[2] = state[5];
}
void H_13(double *state, double *unused, double *out_8096643640285519375) {
   out_8096643640285519375[0] = 0;
   out_8096643640285519375[1] = 0;
   out_8096643640285519375[2] = 0;
   out_8096643640285519375[3] = 1;
   out_8096643640285519375[4] = 0;
   out_8096643640285519375[5] = 0;
   out_8096643640285519375[6] = 0;
   out_8096643640285519375[7] = 0;
   out_8096643640285519375[8] = 0;
   out_8096643640285519375[9] = 0;
   out_8096643640285519375[10] = 0;
   out_8096643640285519375[11] = 0;
   out_8096643640285519375[12] = 0;
   out_8096643640285519375[13] = 0;
   out_8096643640285519375[14] = 0;
   out_8096643640285519375[15] = 0;
   out_8096643640285519375[16] = 0;
   out_8096643640285519375[17] = 0;
   out_8096643640285519375[18] = 0;
   out_8096643640285519375[19] = 0;
   out_8096643640285519375[20] = 0;
   out_8096643640285519375[21] = 0;
   out_8096643640285519375[22] = 1;
   out_8096643640285519375[23] = 0;
   out_8096643640285519375[24] = 0;
   out_8096643640285519375[25] = 0;
   out_8096643640285519375[26] = 0;
   out_8096643640285519375[27] = 0;
   out_8096643640285519375[28] = 0;
   out_8096643640285519375[29] = 0;
   out_8096643640285519375[30] = 0;
   out_8096643640285519375[31] = 0;
   out_8096643640285519375[32] = 0;
   out_8096643640285519375[33] = 0;
   out_8096643640285519375[34] = 0;
   out_8096643640285519375[35] = 0;
   out_8096643640285519375[36] = 0;
   out_8096643640285519375[37] = 0;
   out_8096643640285519375[38] = 0;
   out_8096643640285519375[39] = 0;
   out_8096643640285519375[40] = 0;
   out_8096643640285519375[41] = 1;
   out_8096643640285519375[42] = 0;
   out_8096643640285519375[43] = 0;
   out_8096643640285519375[44] = 0;
   out_8096643640285519375[45] = 0;
   out_8096643640285519375[46] = 0;
   out_8096643640285519375[47] = 0;
   out_8096643640285519375[48] = 0;
   out_8096643640285519375[49] = 0;
   out_8096643640285519375[50] = 0;
   out_8096643640285519375[51] = 0;
   out_8096643640285519375[52] = 0;
   out_8096643640285519375[53] = 0;
}
void h_14(double *state, double *unused, double *out_547629921559867843) {
   out_547629921559867843[0] = state[6];
   out_547629921559867843[1] = state[7];
   out_547629921559867843[2] = state[8];
}
void H_14(double *state, double *unused, double *out_8847610671292671103) {
   out_8847610671292671103[0] = 0;
   out_8847610671292671103[1] = 0;
   out_8847610671292671103[2] = 0;
   out_8847610671292671103[3] = 0;
   out_8847610671292671103[4] = 0;
   out_8847610671292671103[5] = 0;
   out_8847610671292671103[6] = 1;
   out_8847610671292671103[7] = 0;
   out_8847610671292671103[8] = 0;
   out_8847610671292671103[9] = 0;
   out_8847610671292671103[10] = 0;
   out_8847610671292671103[11] = 0;
   out_8847610671292671103[12] = 0;
   out_8847610671292671103[13] = 0;
   out_8847610671292671103[14] = 0;
   out_8847610671292671103[15] = 0;
   out_8847610671292671103[16] = 0;
   out_8847610671292671103[17] = 0;
   out_8847610671292671103[18] = 0;
   out_8847610671292671103[19] = 0;
   out_8847610671292671103[20] = 0;
   out_8847610671292671103[21] = 0;
   out_8847610671292671103[22] = 0;
   out_8847610671292671103[23] = 0;
   out_8847610671292671103[24] = 0;
   out_8847610671292671103[25] = 1;
   out_8847610671292671103[26] = 0;
   out_8847610671292671103[27] = 0;
   out_8847610671292671103[28] = 0;
   out_8847610671292671103[29] = 0;
   out_8847610671292671103[30] = 0;
   out_8847610671292671103[31] = 0;
   out_8847610671292671103[32] = 0;
   out_8847610671292671103[33] = 0;
   out_8847610671292671103[34] = 0;
   out_8847610671292671103[35] = 0;
   out_8847610671292671103[36] = 0;
   out_8847610671292671103[37] = 0;
   out_8847610671292671103[38] = 0;
   out_8847610671292671103[39] = 0;
   out_8847610671292671103[40] = 0;
   out_8847610671292671103[41] = 0;
   out_8847610671292671103[42] = 0;
   out_8847610671292671103[43] = 0;
   out_8847610671292671103[44] = 1;
   out_8847610671292671103[45] = 0;
   out_8847610671292671103[46] = 0;
   out_8847610671292671103[47] = 0;
   out_8847610671292671103[48] = 0;
   out_8847610671292671103[49] = 0;
   out_8847610671292671103[50] = 0;
   out_8847610671292671103[51] = 0;
   out_8847610671292671103[52] = 0;
   out_8847610671292671103[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_4613210162036569257) {
  err_fun(nom_x, delta_x, out_4613210162036569257);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_7447749999087069054) {
  inv_err_fun(nom_x, true_x, out_7447749999087069054);
}
void pose_H_mod_fun(double *state, double *out_4128614604960497918) {
  H_mod_fun(state, out_4128614604960497918);
}
void pose_f_fun(double *state, double dt, double *out_5988790790535860293) {
  f_fun(state,  dt, out_5988790790535860293);
}
void pose_F_fun(double *state, double dt, double *out_2172268469831557481) {
  F_fun(state,  dt, out_2172268469831557481);
}
void pose_h_4(double *state, double *unused, double *out_2368109395889333198) {
  h_4(state, unused, out_2368109395889333198);
}
void pose_H_4(double *state, double *unused, double *out_4884369814953186574) {
  H_4(state, unused, out_4884369814953186574);
}
void pose_h_10(double *state, double *unused, double *out_8131447758466526908) {
  h_10(state, unused, out_8131447758466526908);
}
void pose_H_10(double *state, double *unused, double *out_6049438623309071577) {
  H_10(state, unused, out_6049438623309071577);
}
void pose_h_13(double *state, double *unused, double *out_77039546014042536) {
  h_13(state, unused, out_77039546014042536);
}
void pose_H_13(double *state, double *unused, double *out_8096643640285519375) {
  H_13(state, unused, out_8096643640285519375);
}
void pose_h_14(double *state, double *unused, double *out_547629921559867843) {
  h_14(state, unused, out_547629921559867843);
}
void pose_H_14(double *state, double *unused, double *out_8847610671292671103) {
  H_14(state, unused, out_8847610671292671103);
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
