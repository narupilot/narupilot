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
void err_fun(double *nom_x, double *delta_x, double *out_1820184599928121934) {
   out_1820184599928121934[0] = delta_x[0] + nom_x[0];
   out_1820184599928121934[1] = delta_x[1] + nom_x[1];
   out_1820184599928121934[2] = delta_x[2] + nom_x[2];
   out_1820184599928121934[3] = delta_x[3] + nom_x[3];
   out_1820184599928121934[4] = delta_x[4] + nom_x[4];
   out_1820184599928121934[5] = delta_x[5] + nom_x[5];
   out_1820184599928121934[6] = delta_x[6] + nom_x[6];
   out_1820184599928121934[7] = delta_x[7] + nom_x[7];
   out_1820184599928121934[8] = delta_x[8] + nom_x[8];
   out_1820184599928121934[9] = delta_x[9] + nom_x[9];
   out_1820184599928121934[10] = delta_x[10] + nom_x[10];
   out_1820184599928121934[11] = delta_x[11] + nom_x[11];
   out_1820184599928121934[12] = delta_x[12] + nom_x[12];
   out_1820184599928121934[13] = delta_x[13] + nom_x[13];
   out_1820184599928121934[14] = delta_x[14] + nom_x[14];
   out_1820184599928121934[15] = delta_x[15] + nom_x[15];
   out_1820184599928121934[16] = delta_x[16] + nom_x[16];
   out_1820184599928121934[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_6843856137643336165) {
   out_6843856137643336165[0] = -nom_x[0] + true_x[0];
   out_6843856137643336165[1] = -nom_x[1] + true_x[1];
   out_6843856137643336165[2] = -nom_x[2] + true_x[2];
   out_6843856137643336165[3] = -nom_x[3] + true_x[3];
   out_6843856137643336165[4] = -nom_x[4] + true_x[4];
   out_6843856137643336165[5] = -nom_x[5] + true_x[5];
   out_6843856137643336165[6] = -nom_x[6] + true_x[6];
   out_6843856137643336165[7] = -nom_x[7] + true_x[7];
   out_6843856137643336165[8] = -nom_x[8] + true_x[8];
   out_6843856137643336165[9] = -nom_x[9] + true_x[9];
   out_6843856137643336165[10] = -nom_x[10] + true_x[10];
   out_6843856137643336165[11] = -nom_x[11] + true_x[11];
   out_6843856137643336165[12] = -nom_x[12] + true_x[12];
   out_6843856137643336165[13] = -nom_x[13] + true_x[13];
   out_6843856137643336165[14] = -nom_x[14] + true_x[14];
   out_6843856137643336165[15] = -nom_x[15] + true_x[15];
   out_6843856137643336165[16] = -nom_x[16] + true_x[16];
   out_6843856137643336165[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_8475367882937907780) {
   out_8475367882937907780[0] = 1.0;
   out_8475367882937907780[1] = 0.0;
   out_8475367882937907780[2] = 0.0;
   out_8475367882937907780[3] = 0.0;
   out_8475367882937907780[4] = 0.0;
   out_8475367882937907780[5] = 0.0;
   out_8475367882937907780[6] = 0.0;
   out_8475367882937907780[7] = 0.0;
   out_8475367882937907780[8] = 0.0;
   out_8475367882937907780[9] = 0.0;
   out_8475367882937907780[10] = 0.0;
   out_8475367882937907780[11] = 0.0;
   out_8475367882937907780[12] = 0.0;
   out_8475367882937907780[13] = 0.0;
   out_8475367882937907780[14] = 0.0;
   out_8475367882937907780[15] = 0.0;
   out_8475367882937907780[16] = 0.0;
   out_8475367882937907780[17] = 0.0;
   out_8475367882937907780[18] = 0.0;
   out_8475367882937907780[19] = 1.0;
   out_8475367882937907780[20] = 0.0;
   out_8475367882937907780[21] = 0.0;
   out_8475367882937907780[22] = 0.0;
   out_8475367882937907780[23] = 0.0;
   out_8475367882937907780[24] = 0.0;
   out_8475367882937907780[25] = 0.0;
   out_8475367882937907780[26] = 0.0;
   out_8475367882937907780[27] = 0.0;
   out_8475367882937907780[28] = 0.0;
   out_8475367882937907780[29] = 0.0;
   out_8475367882937907780[30] = 0.0;
   out_8475367882937907780[31] = 0.0;
   out_8475367882937907780[32] = 0.0;
   out_8475367882937907780[33] = 0.0;
   out_8475367882937907780[34] = 0.0;
   out_8475367882937907780[35] = 0.0;
   out_8475367882937907780[36] = 0.0;
   out_8475367882937907780[37] = 0.0;
   out_8475367882937907780[38] = 1.0;
   out_8475367882937907780[39] = 0.0;
   out_8475367882937907780[40] = 0.0;
   out_8475367882937907780[41] = 0.0;
   out_8475367882937907780[42] = 0.0;
   out_8475367882937907780[43] = 0.0;
   out_8475367882937907780[44] = 0.0;
   out_8475367882937907780[45] = 0.0;
   out_8475367882937907780[46] = 0.0;
   out_8475367882937907780[47] = 0.0;
   out_8475367882937907780[48] = 0.0;
   out_8475367882937907780[49] = 0.0;
   out_8475367882937907780[50] = 0.0;
   out_8475367882937907780[51] = 0.0;
   out_8475367882937907780[52] = 0.0;
   out_8475367882937907780[53] = 0.0;
   out_8475367882937907780[54] = 0.0;
   out_8475367882937907780[55] = 0.0;
   out_8475367882937907780[56] = 0.0;
   out_8475367882937907780[57] = 1.0;
   out_8475367882937907780[58] = 0.0;
   out_8475367882937907780[59] = 0.0;
   out_8475367882937907780[60] = 0.0;
   out_8475367882937907780[61] = 0.0;
   out_8475367882937907780[62] = 0.0;
   out_8475367882937907780[63] = 0.0;
   out_8475367882937907780[64] = 0.0;
   out_8475367882937907780[65] = 0.0;
   out_8475367882937907780[66] = 0.0;
   out_8475367882937907780[67] = 0.0;
   out_8475367882937907780[68] = 0.0;
   out_8475367882937907780[69] = 0.0;
   out_8475367882937907780[70] = 0.0;
   out_8475367882937907780[71] = 0.0;
   out_8475367882937907780[72] = 0.0;
   out_8475367882937907780[73] = 0.0;
   out_8475367882937907780[74] = 0.0;
   out_8475367882937907780[75] = 0.0;
   out_8475367882937907780[76] = 1.0;
   out_8475367882937907780[77] = 0.0;
   out_8475367882937907780[78] = 0.0;
   out_8475367882937907780[79] = 0.0;
   out_8475367882937907780[80] = 0.0;
   out_8475367882937907780[81] = 0.0;
   out_8475367882937907780[82] = 0.0;
   out_8475367882937907780[83] = 0.0;
   out_8475367882937907780[84] = 0.0;
   out_8475367882937907780[85] = 0.0;
   out_8475367882937907780[86] = 0.0;
   out_8475367882937907780[87] = 0.0;
   out_8475367882937907780[88] = 0.0;
   out_8475367882937907780[89] = 0.0;
   out_8475367882937907780[90] = 0.0;
   out_8475367882937907780[91] = 0.0;
   out_8475367882937907780[92] = 0.0;
   out_8475367882937907780[93] = 0.0;
   out_8475367882937907780[94] = 0.0;
   out_8475367882937907780[95] = 1.0;
   out_8475367882937907780[96] = 0.0;
   out_8475367882937907780[97] = 0.0;
   out_8475367882937907780[98] = 0.0;
   out_8475367882937907780[99] = 0.0;
   out_8475367882937907780[100] = 0.0;
   out_8475367882937907780[101] = 0.0;
   out_8475367882937907780[102] = 0.0;
   out_8475367882937907780[103] = 0.0;
   out_8475367882937907780[104] = 0.0;
   out_8475367882937907780[105] = 0.0;
   out_8475367882937907780[106] = 0.0;
   out_8475367882937907780[107] = 0.0;
   out_8475367882937907780[108] = 0.0;
   out_8475367882937907780[109] = 0.0;
   out_8475367882937907780[110] = 0.0;
   out_8475367882937907780[111] = 0.0;
   out_8475367882937907780[112] = 0.0;
   out_8475367882937907780[113] = 0.0;
   out_8475367882937907780[114] = 1.0;
   out_8475367882937907780[115] = 0.0;
   out_8475367882937907780[116] = 0.0;
   out_8475367882937907780[117] = 0.0;
   out_8475367882937907780[118] = 0.0;
   out_8475367882937907780[119] = 0.0;
   out_8475367882937907780[120] = 0.0;
   out_8475367882937907780[121] = 0.0;
   out_8475367882937907780[122] = 0.0;
   out_8475367882937907780[123] = 0.0;
   out_8475367882937907780[124] = 0.0;
   out_8475367882937907780[125] = 0.0;
   out_8475367882937907780[126] = 0.0;
   out_8475367882937907780[127] = 0.0;
   out_8475367882937907780[128] = 0.0;
   out_8475367882937907780[129] = 0.0;
   out_8475367882937907780[130] = 0.0;
   out_8475367882937907780[131] = 0.0;
   out_8475367882937907780[132] = 0.0;
   out_8475367882937907780[133] = 1.0;
   out_8475367882937907780[134] = 0.0;
   out_8475367882937907780[135] = 0.0;
   out_8475367882937907780[136] = 0.0;
   out_8475367882937907780[137] = 0.0;
   out_8475367882937907780[138] = 0.0;
   out_8475367882937907780[139] = 0.0;
   out_8475367882937907780[140] = 0.0;
   out_8475367882937907780[141] = 0.0;
   out_8475367882937907780[142] = 0.0;
   out_8475367882937907780[143] = 0.0;
   out_8475367882937907780[144] = 0.0;
   out_8475367882937907780[145] = 0.0;
   out_8475367882937907780[146] = 0.0;
   out_8475367882937907780[147] = 0.0;
   out_8475367882937907780[148] = 0.0;
   out_8475367882937907780[149] = 0.0;
   out_8475367882937907780[150] = 0.0;
   out_8475367882937907780[151] = 0.0;
   out_8475367882937907780[152] = 1.0;
   out_8475367882937907780[153] = 0.0;
   out_8475367882937907780[154] = 0.0;
   out_8475367882937907780[155] = 0.0;
   out_8475367882937907780[156] = 0.0;
   out_8475367882937907780[157] = 0.0;
   out_8475367882937907780[158] = 0.0;
   out_8475367882937907780[159] = 0.0;
   out_8475367882937907780[160] = 0.0;
   out_8475367882937907780[161] = 0.0;
   out_8475367882937907780[162] = 0.0;
   out_8475367882937907780[163] = 0.0;
   out_8475367882937907780[164] = 0.0;
   out_8475367882937907780[165] = 0.0;
   out_8475367882937907780[166] = 0.0;
   out_8475367882937907780[167] = 0.0;
   out_8475367882937907780[168] = 0.0;
   out_8475367882937907780[169] = 0.0;
   out_8475367882937907780[170] = 0.0;
   out_8475367882937907780[171] = 1.0;
   out_8475367882937907780[172] = 0.0;
   out_8475367882937907780[173] = 0.0;
   out_8475367882937907780[174] = 0.0;
   out_8475367882937907780[175] = 0.0;
   out_8475367882937907780[176] = 0.0;
   out_8475367882937907780[177] = 0.0;
   out_8475367882937907780[178] = 0.0;
   out_8475367882937907780[179] = 0.0;
   out_8475367882937907780[180] = 0.0;
   out_8475367882937907780[181] = 0.0;
   out_8475367882937907780[182] = 0.0;
   out_8475367882937907780[183] = 0.0;
   out_8475367882937907780[184] = 0.0;
   out_8475367882937907780[185] = 0.0;
   out_8475367882937907780[186] = 0.0;
   out_8475367882937907780[187] = 0.0;
   out_8475367882937907780[188] = 0.0;
   out_8475367882937907780[189] = 0.0;
   out_8475367882937907780[190] = 1.0;
   out_8475367882937907780[191] = 0.0;
   out_8475367882937907780[192] = 0.0;
   out_8475367882937907780[193] = 0.0;
   out_8475367882937907780[194] = 0.0;
   out_8475367882937907780[195] = 0.0;
   out_8475367882937907780[196] = 0.0;
   out_8475367882937907780[197] = 0.0;
   out_8475367882937907780[198] = 0.0;
   out_8475367882937907780[199] = 0.0;
   out_8475367882937907780[200] = 0.0;
   out_8475367882937907780[201] = 0.0;
   out_8475367882937907780[202] = 0.0;
   out_8475367882937907780[203] = 0.0;
   out_8475367882937907780[204] = 0.0;
   out_8475367882937907780[205] = 0.0;
   out_8475367882937907780[206] = 0.0;
   out_8475367882937907780[207] = 0.0;
   out_8475367882937907780[208] = 0.0;
   out_8475367882937907780[209] = 1.0;
   out_8475367882937907780[210] = 0.0;
   out_8475367882937907780[211] = 0.0;
   out_8475367882937907780[212] = 0.0;
   out_8475367882937907780[213] = 0.0;
   out_8475367882937907780[214] = 0.0;
   out_8475367882937907780[215] = 0.0;
   out_8475367882937907780[216] = 0.0;
   out_8475367882937907780[217] = 0.0;
   out_8475367882937907780[218] = 0.0;
   out_8475367882937907780[219] = 0.0;
   out_8475367882937907780[220] = 0.0;
   out_8475367882937907780[221] = 0.0;
   out_8475367882937907780[222] = 0.0;
   out_8475367882937907780[223] = 0.0;
   out_8475367882937907780[224] = 0.0;
   out_8475367882937907780[225] = 0.0;
   out_8475367882937907780[226] = 0.0;
   out_8475367882937907780[227] = 0.0;
   out_8475367882937907780[228] = 1.0;
   out_8475367882937907780[229] = 0.0;
   out_8475367882937907780[230] = 0.0;
   out_8475367882937907780[231] = 0.0;
   out_8475367882937907780[232] = 0.0;
   out_8475367882937907780[233] = 0.0;
   out_8475367882937907780[234] = 0.0;
   out_8475367882937907780[235] = 0.0;
   out_8475367882937907780[236] = 0.0;
   out_8475367882937907780[237] = 0.0;
   out_8475367882937907780[238] = 0.0;
   out_8475367882937907780[239] = 0.0;
   out_8475367882937907780[240] = 0.0;
   out_8475367882937907780[241] = 0.0;
   out_8475367882937907780[242] = 0.0;
   out_8475367882937907780[243] = 0.0;
   out_8475367882937907780[244] = 0.0;
   out_8475367882937907780[245] = 0.0;
   out_8475367882937907780[246] = 0.0;
   out_8475367882937907780[247] = 1.0;
   out_8475367882937907780[248] = 0.0;
   out_8475367882937907780[249] = 0.0;
   out_8475367882937907780[250] = 0.0;
   out_8475367882937907780[251] = 0.0;
   out_8475367882937907780[252] = 0.0;
   out_8475367882937907780[253] = 0.0;
   out_8475367882937907780[254] = 0.0;
   out_8475367882937907780[255] = 0.0;
   out_8475367882937907780[256] = 0.0;
   out_8475367882937907780[257] = 0.0;
   out_8475367882937907780[258] = 0.0;
   out_8475367882937907780[259] = 0.0;
   out_8475367882937907780[260] = 0.0;
   out_8475367882937907780[261] = 0.0;
   out_8475367882937907780[262] = 0.0;
   out_8475367882937907780[263] = 0.0;
   out_8475367882937907780[264] = 0.0;
   out_8475367882937907780[265] = 0.0;
   out_8475367882937907780[266] = 1.0;
   out_8475367882937907780[267] = 0.0;
   out_8475367882937907780[268] = 0.0;
   out_8475367882937907780[269] = 0.0;
   out_8475367882937907780[270] = 0.0;
   out_8475367882937907780[271] = 0.0;
   out_8475367882937907780[272] = 0.0;
   out_8475367882937907780[273] = 0.0;
   out_8475367882937907780[274] = 0.0;
   out_8475367882937907780[275] = 0.0;
   out_8475367882937907780[276] = 0.0;
   out_8475367882937907780[277] = 0.0;
   out_8475367882937907780[278] = 0.0;
   out_8475367882937907780[279] = 0.0;
   out_8475367882937907780[280] = 0.0;
   out_8475367882937907780[281] = 0.0;
   out_8475367882937907780[282] = 0.0;
   out_8475367882937907780[283] = 0.0;
   out_8475367882937907780[284] = 0.0;
   out_8475367882937907780[285] = 1.0;
   out_8475367882937907780[286] = 0.0;
   out_8475367882937907780[287] = 0.0;
   out_8475367882937907780[288] = 0.0;
   out_8475367882937907780[289] = 0.0;
   out_8475367882937907780[290] = 0.0;
   out_8475367882937907780[291] = 0.0;
   out_8475367882937907780[292] = 0.0;
   out_8475367882937907780[293] = 0.0;
   out_8475367882937907780[294] = 0.0;
   out_8475367882937907780[295] = 0.0;
   out_8475367882937907780[296] = 0.0;
   out_8475367882937907780[297] = 0.0;
   out_8475367882937907780[298] = 0.0;
   out_8475367882937907780[299] = 0.0;
   out_8475367882937907780[300] = 0.0;
   out_8475367882937907780[301] = 0.0;
   out_8475367882937907780[302] = 0.0;
   out_8475367882937907780[303] = 0.0;
   out_8475367882937907780[304] = 1.0;
   out_8475367882937907780[305] = 0.0;
   out_8475367882937907780[306] = 0.0;
   out_8475367882937907780[307] = 0.0;
   out_8475367882937907780[308] = 0.0;
   out_8475367882937907780[309] = 0.0;
   out_8475367882937907780[310] = 0.0;
   out_8475367882937907780[311] = 0.0;
   out_8475367882937907780[312] = 0.0;
   out_8475367882937907780[313] = 0.0;
   out_8475367882937907780[314] = 0.0;
   out_8475367882937907780[315] = 0.0;
   out_8475367882937907780[316] = 0.0;
   out_8475367882937907780[317] = 0.0;
   out_8475367882937907780[318] = 0.0;
   out_8475367882937907780[319] = 0.0;
   out_8475367882937907780[320] = 0.0;
   out_8475367882937907780[321] = 0.0;
   out_8475367882937907780[322] = 0.0;
   out_8475367882937907780[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_4395367096955574907) {
   out_4395367096955574907[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_4395367096955574907[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_4395367096955574907[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_4395367096955574907[3] = dt*state[12] + state[3];
   out_4395367096955574907[4] = dt*state[13] + state[4];
   out_4395367096955574907[5] = dt*state[14] + state[5];
   out_4395367096955574907[6] = state[6];
   out_4395367096955574907[7] = state[7];
   out_4395367096955574907[8] = state[8];
   out_4395367096955574907[9] = state[9];
   out_4395367096955574907[10] = state[10];
   out_4395367096955574907[11] = state[11];
   out_4395367096955574907[12] = state[12];
   out_4395367096955574907[13] = state[13];
   out_4395367096955574907[14] = state[14];
   out_4395367096955574907[15] = state[15];
   out_4395367096955574907[16] = state[16];
   out_4395367096955574907[17] = state[17];
}
void F_fun(double *state, double dt, double *out_416192970212671719) {
   out_416192970212671719[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_416192970212671719[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_416192970212671719[2] = 0;
   out_416192970212671719[3] = 0;
   out_416192970212671719[4] = 0;
   out_416192970212671719[5] = 0;
   out_416192970212671719[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_416192970212671719[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_416192970212671719[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_416192970212671719[9] = 0;
   out_416192970212671719[10] = 0;
   out_416192970212671719[11] = 0;
   out_416192970212671719[12] = 0;
   out_416192970212671719[13] = 0;
   out_416192970212671719[14] = 0;
   out_416192970212671719[15] = 0;
   out_416192970212671719[16] = 0;
   out_416192970212671719[17] = 0;
   out_416192970212671719[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_416192970212671719[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_416192970212671719[20] = 0;
   out_416192970212671719[21] = 0;
   out_416192970212671719[22] = 0;
   out_416192970212671719[23] = 0;
   out_416192970212671719[24] = 0;
   out_416192970212671719[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_416192970212671719[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_416192970212671719[27] = 0;
   out_416192970212671719[28] = 0;
   out_416192970212671719[29] = 0;
   out_416192970212671719[30] = 0;
   out_416192970212671719[31] = 0;
   out_416192970212671719[32] = 0;
   out_416192970212671719[33] = 0;
   out_416192970212671719[34] = 0;
   out_416192970212671719[35] = 0;
   out_416192970212671719[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_416192970212671719[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_416192970212671719[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_416192970212671719[39] = 0;
   out_416192970212671719[40] = 0;
   out_416192970212671719[41] = 0;
   out_416192970212671719[42] = 0;
   out_416192970212671719[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_416192970212671719[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_416192970212671719[45] = 0;
   out_416192970212671719[46] = 0;
   out_416192970212671719[47] = 0;
   out_416192970212671719[48] = 0;
   out_416192970212671719[49] = 0;
   out_416192970212671719[50] = 0;
   out_416192970212671719[51] = 0;
   out_416192970212671719[52] = 0;
   out_416192970212671719[53] = 0;
   out_416192970212671719[54] = 0;
   out_416192970212671719[55] = 0;
   out_416192970212671719[56] = 0;
   out_416192970212671719[57] = 1;
   out_416192970212671719[58] = 0;
   out_416192970212671719[59] = 0;
   out_416192970212671719[60] = 0;
   out_416192970212671719[61] = 0;
   out_416192970212671719[62] = 0;
   out_416192970212671719[63] = 0;
   out_416192970212671719[64] = 0;
   out_416192970212671719[65] = 0;
   out_416192970212671719[66] = dt;
   out_416192970212671719[67] = 0;
   out_416192970212671719[68] = 0;
   out_416192970212671719[69] = 0;
   out_416192970212671719[70] = 0;
   out_416192970212671719[71] = 0;
   out_416192970212671719[72] = 0;
   out_416192970212671719[73] = 0;
   out_416192970212671719[74] = 0;
   out_416192970212671719[75] = 0;
   out_416192970212671719[76] = 1;
   out_416192970212671719[77] = 0;
   out_416192970212671719[78] = 0;
   out_416192970212671719[79] = 0;
   out_416192970212671719[80] = 0;
   out_416192970212671719[81] = 0;
   out_416192970212671719[82] = 0;
   out_416192970212671719[83] = 0;
   out_416192970212671719[84] = 0;
   out_416192970212671719[85] = dt;
   out_416192970212671719[86] = 0;
   out_416192970212671719[87] = 0;
   out_416192970212671719[88] = 0;
   out_416192970212671719[89] = 0;
   out_416192970212671719[90] = 0;
   out_416192970212671719[91] = 0;
   out_416192970212671719[92] = 0;
   out_416192970212671719[93] = 0;
   out_416192970212671719[94] = 0;
   out_416192970212671719[95] = 1;
   out_416192970212671719[96] = 0;
   out_416192970212671719[97] = 0;
   out_416192970212671719[98] = 0;
   out_416192970212671719[99] = 0;
   out_416192970212671719[100] = 0;
   out_416192970212671719[101] = 0;
   out_416192970212671719[102] = 0;
   out_416192970212671719[103] = 0;
   out_416192970212671719[104] = dt;
   out_416192970212671719[105] = 0;
   out_416192970212671719[106] = 0;
   out_416192970212671719[107] = 0;
   out_416192970212671719[108] = 0;
   out_416192970212671719[109] = 0;
   out_416192970212671719[110] = 0;
   out_416192970212671719[111] = 0;
   out_416192970212671719[112] = 0;
   out_416192970212671719[113] = 0;
   out_416192970212671719[114] = 1;
   out_416192970212671719[115] = 0;
   out_416192970212671719[116] = 0;
   out_416192970212671719[117] = 0;
   out_416192970212671719[118] = 0;
   out_416192970212671719[119] = 0;
   out_416192970212671719[120] = 0;
   out_416192970212671719[121] = 0;
   out_416192970212671719[122] = 0;
   out_416192970212671719[123] = 0;
   out_416192970212671719[124] = 0;
   out_416192970212671719[125] = 0;
   out_416192970212671719[126] = 0;
   out_416192970212671719[127] = 0;
   out_416192970212671719[128] = 0;
   out_416192970212671719[129] = 0;
   out_416192970212671719[130] = 0;
   out_416192970212671719[131] = 0;
   out_416192970212671719[132] = 0;
   out_416192970212671719[133] = 1;
   out_416192970212671719[134] = 0;
   out_416192970212671719[135] = 0;
   out_416192970212671719[136] = 0;
   out_416192970212671719[137] = 0;
   out_416192970212671719[138] = 0;
   out_416192970212671719[139] = 0;
   out_416192970212671719[140] = 0;
   out_416192970212671719[141] = 0;
   out_416192970212671719[142] = 0;
   out_416192970212671719[143] = 0;
   out_416192970212671719[144] = 0;
   out_416192970212671719[145] = 0;
   out_416192970212671719[146] = 0;
   out_416192970212671719[147] = 0;
   out_416192970212671719[148] = 0;
   out_416192970212671719[149] = 0;
   out_416192970212671719[150] = 0;
   out_416192970212671719[151] = 0;
   out_416192970212671719[152] = 1;
   out_416192970212671719[153] = 0;
   out_416192970212671719[154] = 0;
   out_416192970212671719[155] = 0;
   out_416192970212671719[156] = 0;
   out_416192970212671719[157] = 0;
   out_416192970212671719[158] = 0;
   out_416192970212671719[159] = 0;
   out_416192970212671719[160] = 0;
   out_416192970212671719[161] = 0;
   out_416192970212671719[162] = 0;
   out_416192970212671719[163] = 0;
   out_416192970212671719[164] = 0;
   out_416192970212671719[165] = 0;
   out_416192970212671719[166] = 0;
   out_416192970212671719[167] = 0;
   out_416192970212671719[168] = 0;
   out_416192970212671719[169] = 0;
   out_416192970212671719[170] = 0;
   out_416192970212671719[171] = 1;
   out_416192970212671719[172] = 0;
   out_416192970212671719[173] = 0;
   out_416192970212671719[174] = 0;
   out_416192970212671719[175] = 0;
   out_416192970212671719[176] = 0;
   out_416192970212671719[177] = 0;
   out_416192970212671719[178] = 0;
   out_416192970212671719[179] = 0;
   out_416192970212671719[180] = 0;
   out_416192970212671719[181] = 0;
   out_416192970212671719[182] = 0;
   out_416192970212671719[183] = 0;
   out_416192970212671719[184] = 0;
   out_416192970212671719[185] = 0;
   out_416192970212671719[186] = 0;
   out_416192970212671719[187] = 0;
   out_416192970212671719[188] = 0;
   out_416192970212671719[189] = 0;
   out_416192970212671719[190] = 1;
   out_416192970212671719[191] = 0;
   out_416192970212671719[192] = 0;
   out_416192970212671719[193] = 0;
   out_416192970212671719[194] = 0;
   out_416192970212671719[195] = 0;
   out_416192970212671719[196] = 0;
   out_416192970212671719[197] = 0;
   out_416192970212671719[198] = 0;
   out_416192970212671719[199] = 0;
   out_416192970212671719[200] = 0;
   out_416192970212671719[201] = 0;
   out_416192970212671719[202] = 0;
   out_416192970212671719[203] = 0;
   out_416192970212671719[204] = 0;
   out_416192970212671719[205] = 0;
   out_416192970212671719[206] = 0;
   out_416192970212671719[207] = 0;
   out_416192970212671719[208] = 0;
   out_416192970212671719[209] = 1;
   out_416192970212671719[210] = 0;
   out_416192970212671719[211] = 0;
   out_416192970212671719[212] = 0;
   out_416192970212671719[213] = 0;
   out_416192970212671719[214] = 0;
   out_416192970212671719[215] = 0;
   out_416192970212671719[216] = 0;
   out_416192970212671719[217] = 0;
   out_416192970212671719[218] = 0;
   out_416192970212671719[219] = 0;
   out_416192970212671719[220] = 0;
   out_416192970212671719[221] = 0;
   out_416192970212671719[222] = 0;
   out_416192970212671719[223] = 0;
   out_416192970212671719[224] = 0;
   out_416192970212671719[225] = 0;
   out_416192970212671719[226] = 0;
   out_416192970212671719[227] = 0;
   out_416192970212671719[228] = 1;
   out_416192970212671719[229] = 0;
   out_416192970212671719[230] = 0;
   out_416192970212671719[231] = 0;
   out_416192970212671719[232] = 0;
   out_416192970212671719[233] = 0;
   out_416192970212671719[234] = 0;
   out_416192970212671719[235] = 0;
   out_416192970212671719[236] = 0;
   out_416192970212671719[237] = 0;
   out_416192970212671719[238] = 0;
   out_416192970212671719[239] = 0;
   out_416192970212671719[240] = 0;
   out_416192970212671719[241] = 0;
   out_416192970212671719[242] = 0;
   out_416192970212671719[243] = 0;
   out_416192970212671719[244] = 0;
   out_416192970212671719[245] = 0;
   out_416192970212671719[246] = 0;
   out_416192970212671719[247] = 1;
   out_416192970212671719[248] = 0;
   out_416192970212671719[249] = 0;
   out_416192970212671719[250] = 0;
   out_416192970212671719[251] = 0;
   out_416192970212671719[252] = 0;
   out_416192970212671719[253] = 0;
   out_416192970212671719[254] = 0;
   out_416192970212671719[255] = 0;
   out_416192970212671719[256] = 0;
   out_416192970212671719[257] = 0;
   out_416192970212671719[258] = 0;
   out_416192970212671719[259] = 0;
   out_416192970212671719[260] = 0;
   out_416192970212671719[261] = 0;
   out_416192970212671719[262] = 0;
   out_416192970212671719[263] = 0;
   out_416192970212671719[264] = 0;
   out_416192970212671719[265] = 0;
   out_416192970212671719[266] = 1;
   out_416192970212671719[267] = 0;
   out_416192970212671719[268] = 0;
   out_416192970212671719[269] = 0;
   out_416192970212671719[270] = 0;
   out_416192970212671719[271] = 0;
   out_416192970212671719[272] = 0;
   out_416192970212671719[273] = 0;
   out_416192970212671719[274] = 0;
   out_416192970212671719[275] = 0;
   out_416192970212671719[276] = 0;
   out_416192970212671719[277] = 0;
   out_416192970212671719[278] = 0;
   out_416192970212671719[279] = 0;
   out_416192970212671719[280] = 0;
   out_416192970212671719[281] = 0;
   out_416192970212671719[282] = 0;
   out_416192970212671719[283] = 0;
   out_416192970212671719[284] = 0;
   out_416192970212671719[285] = 1;
   out_416192970212671719[286] = 0;
   out_416192970212671719[287] = 0;
   out_416192970212671719[288] = 0;
   out_416192970212671719[289] = 0;
   out_416192970212671719[290] = 0;
   out_416192970212671719[291] = 0;
   out_416192970212671719[292] = 0;
   out_416192970212671719[293] = 0;
   out_416192970212671719[294] = 0;
   out_416192970212671719[295] = 0;
   out_416192970212671719[296] = 0;
   out_416192970212671719[297] = 0;
   out_416192970212671719[298] = 0;
   out_416192970212671719[299] = 0;
   out_416192970212671719[300] = 0;
   out_416192970212671719[301] = 0;
   out_416192970212671719[302] = 0;
   out_416192970212671719[303] = 0;
   out_416192970212671719[304] = 1;
   out_416192970212671719[305] = 0;
   out_416192970212671719[306] = 0;
   out_416192970212671719[307] = 0;
   out_416192970212671719[308] = 0;
   out_416192970212671719[309] = 0;
   out_416192970212671719[310] = 0;
   out_416192970212671719[311] = 0;
   out_416192970212671719[312] = 0;
   out_416192970212671719[313] = 0;
   out_416192970212671719[314] = 0;
   out_416192970212671719[315] = 0;
   out_416192970212671719[316] = 0;
   out_416192970212671719[317] = 0;
   out_416192970212671719[318] = 0;
   out_416192970212671719[319] = 0;
   out_416192970212671719[320] = 0;
   out_416192970212671719[321] = 0;
   out_416192970212671719[322] = 0;
   out_416192970212671719[323] = 1;
}
void h_4(double *state, double *unused, double *out_7610439611422936558) {
   out_7610439611422936558[0] = state[6] + state[9];
   out_7610439611422936558[1] = state[7] + state[10];
   out_7610439611422936558[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_6963755156496477400) {
   out_6963755156496477400[0] = 0;
   out_6963755156496477400[1] = 0;
   out_6963755156496477400[2] = 0;
   out_6963755156496477400[3] = 0;
   out_6963755156496477400[4] = 0;
   out_6963755156496477400[5] = 0;
   out_6963755156496477400[6] = 1;
   out_6963755156496477400[7] = 0;
   out_6963755156496477400[8] = 0;
   out_6963755156496477400[9] = 1;
   out_6963755156496477400[10] = 0;
   out_6963755156496477400[11] = 0;
   out_6963755156496477400[12] = 0;
   out_6963755156496477400[13] = 0;
   out_6963755156496477400[14] = 0;
   out_6963755156496477400[15] = 0;
   out_6963755156496477400[16] = 0;
   out_6963755156496477400[17] = 0;
   out_6963755156496477400[18] = 0;
   out_6963755156496477400[19] = 0;
   out_6963755156496477400[20] = 0;
   out_6963755156496477400[21] = 0;
   out_6963755156496477400[22] = 0;
   out_6963755156496477400[23] = 0;
   out_6963755156496477400[24] = 0;
   out_6963755156496477400[25] = 1;
   out_6963755156496477400[26] = 0;
   out_6963755156496477400[27] = 0;
   out_6963755156496477400[28] = 1;
   out_6963755156496477400[29] = 0;
   out_6963755156496477400[30] = 0;
   out_6963755156496477400[31] = 0;
   out_6963755156496477400[32] = 0;
   out_6963755156496477400[33] = 0;
   out_6963755156496477400[34] = 0;
   out_6963755156496477400[35] = 0;
   out_6963755156496477400[36] = 0;
   out_6963755156496477400[37] = 0;
   out_6963755156496477400[38] = 0;
   out_6963755156496477400[39] = 0;
   out_6963755156496477400[40] = 0;
   out_6963755156496477400[41] = 0;
   out_6963755156496477400[42] = 0;
   out_6963755156496477400[43] = 0;
   out_6963755156496477400[44] = 1;
   out_6963755156496477400[45] = 0;
   out_6963755156496477400[46] = 0;
   out_6963755156496477400[47] = 1;
   out_6963755156496477400[48] = 0;
   out_6963755156496477400[49] = 0;
   out_6963755156496477400[50] = 0;
   out_6963755156496477400[51] = 0;
   out_6963755156496477400[52] = 0;
   out_6963755156496477400[53] = 0;
}
void h_10(double *state, double *unused, double *out_7692679118672069640) {
   out_7692679118672069640[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_7692679118672069640[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_7692679118672069640[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_9025795012627721225) {
   out_9025795012627721225[0] = 0;
   out_9025795012627721225[1] = 9.8100000000000005*cos(state[1]);
   out_9025795012627721225[2] = 0;
   out_9025795012627721225[3] = 0;
   out_9025795012627721225[4] = -state[8];
   out_9025795012627721225[5] = state[7];
   out_9025795012627721225[6] = 0;
   out_9025795012627721225[7] = state[5];
   out_9025795012627721225[8] = -state[4];
   out_9025795012627721225[9] = 0;
   out_9025795012627721225[10] = 0;
   out_9025795012627721225[11] = 0;
   out_9025795012627721225[12] = 1;
   out_9025795012627721225[13] = 0;
   out_9025795012627721225[14] = 0;
   out_9025795012627721225[15] = 1;
   out_9025795012627721225[16] = 0;
   out_9025795012627721225[17] = 0;
   out_9025795012627721225[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_9025795012627721225[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_9025795012627721225[20] = 0;
   out_9025795012627721225[21] = state[8];
   out_9025795012627721225[22] = 0;
   out_9025795012627721225[23] = -state[6];
   out_9025795012627721225[24] = -state[5];
   out_9025795012627721225[25] = 0;
   out_9025795012627721225[26] = state[3];
   out_9025795012627721225[27] = 0;
   out_9025795012627721225[28] = 0;
   out_9025795012627721225[29] = 0;
   out_9025795012627721225[30] = 0;
   out_9025795012627721225[31] = 1;
   out_9025795012627721225[32] = 0;
   out_9025795012627721225[33] = 0;
   out_9025795012627721225[34] = 1;
   out_9025795012627721225[35] = 0;
   out_9025795012627721225[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_9025795012627721225[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_9025795012627721225[38] = 0;
   out_9025795012627721225[39] = -state[7];
   out_9025795012627721225[40] = state[6];
   out_9025795012627721225[41] = 0;
   out_9025795012627721225[42] = state[4];
   out_9025795012627721225[43] = -state[3];
   out_9025795012627721225[44] = 0;
   out_9025795012627721225[45] = 0;
   out_9025795012627721225[46] = 0;
   out_9025795012627721225[47] = 0;
   out_9025795012627721225[48] = 0;
   out_9025795012627721225[49] = 0;
   out_9025795012627721225[50] = 1;
   out_9025795012627721225[51] = 0;
   out_9025795012627721225[52] = 0;
   out_9025795012627721225[53] = 1;
}
void h_13(double *state, double *unused, double *out_3024280882074947862) {
   out_3024280882074947862[0] = state[3];
   out_3024280882074947862[1] = state[4];
   out_3024280882074947862[2] = state[5];
}
void H_13(double *state, double *unused, double *out_646876051820223529) {
   out_646876051820223529[0] = 0;
   out_646876051820223529[1] = 0;
   out_646876051820223529[2] = 0;
   out_646876051820223529[3] = 1;
   out_646876051820223529[4] = 0;
   out_646876051820223529[5] = 0;
   out_646876051820223529[6] = 0;
   out_646876051820223529[7] = 0;
   out_646876051820223529[8] = 0;
   out_646876051820223529[9] = 0;
   out_646876051820223529[10] = 0;
   out_646876051820223529[11] = 0;
   out_646876051820223529[12] = 0;
   out_646876051820223529[13] = 0;
   out_646876051820223529[14] = 0;
   out_646876051820223529[15] = 0;
   out_646876051820223529[16] = 0;
   out_646876051820223529[17] = 0;
   out_646876051820223529[18] = 0;
   out_646876051820223529[19] = 0;
   out_646876051820223529[20] = 0;
   out_646876051820223529[21] = 0;
   out_646876051820223529[22] = 1;
   out_646876051820223529[23] = 0;
   out_646876051820223529[24] = 0;
   out_646876051820223529[25] = 0;
   out_646876051820223529[26] = 0;
   out_646876051820223529[27] = 0;
   out_646876051820223529[28] = 0;
   out_646876051820223529[29] = 0;
   out_646876051820223529[30] = 0;
   out_646876051820223529[31] = 0;
   out_646876051820223529[32] = 0;
   out_646876051820223529[33] = 0;
   out_646876051820223529[34] = 0;
   out_646876051820223529[35] = 0;
   out_646876051820223529[36] = 0;
   out_646876051820223529[37] = 0;
   out_646876051820223529[38] = 0;
   out_646876051820223529[39] = 0;
   out_646876051820223529[40] = 0;
   out_646876051820223529[41] = 1;
   out_646876051820223529[42] = 0;
   out_646876051820223529[43] = 0;
   out_646876051820223529[44] = 0;
   out_646876051820223529[45] = 0;
   out_646876051820223529[46] = 0;
   out_646876051820223529[47] = 0;
   out_646876051820223529[48] = 0;
   out_646876051820223529[49] = 0;
   out_646876051820223529[50] = 0;
   out_646876051820223529[51] = 0;
   out_646876051820223529[52] = 0;
   out_646876051820223529[53] = 0;
}
void h_14(double *state, double *unused, double *out_3538186461269376237) {
   out_3538186461269376237[0] = state[6];
   out_3538186461269376237[1] = state[7];
   out_3538186461269376237[2] = state[8];
}
void H_14(double *state, double *unused, double *out_3000514300156992871) {
   out_3000514300156992871[0] = 0;
   out_3000514300156992871[1] = 0;
   out_3000514300156992871[2] = 0;
   out_3000514300156992871[3] = 0;
   out_3000514300156992871[4] = 0;
   out_3000514300156992871[5] = 0;
   out_3000514300156992871[6] = 1;
   out_3000514300156992871[7] = 0;
   out_3000514300156992871[8] = 0;
   out_3000514300156992871[9] = 0;
   out_3000514300156992871[10] = 0;
   out_3000514300156992871[11] = 0;
   out_3000514300156992871[12] = 0;
   out_3000514300156992871[13] = 0;
   out_3000514300156992871[14] = 0;
   out_3000514300156992871[15] = 0;
   out_3000514300156992871[16] = 0;
   out_3000514300156992871[17] = 0;
   out_3000514300156992871[18] = 0;
   out_3000514300156992871[19] = 0;
   out_3000514300156992871[20] = 0;
   out_3000514300156992871[21] = 0;
   out_3000514300156992871[22] = 0;
   out_3000514300156992871[23] = 0;
   out_3000514300156992871[24] = 0;
   out_3000514300156992871[25] = 1;
   out_3000514300156992871[26] = 0;
   out_3000514300156992871[27] = 0;
   out_3000514300156992871[28] = 0;
   out_3000514300156992871[29] = 0;
   out_3000514300156992871[30] = 0;
   out_3000514300156992871[31] = 0;
   out_3000514300156992871[32] = 0;
   out_3000514300156992871[33] = 0;
   out_3000514300156992871[34] = 0;
   out_3000514300156992871[35] = 0;
   out_3000514300156992871[36] = 0;
   out_3000514300156992871[37] = 0;
   out_3000514300156992871[38] = 0;
   out_3000514300156992871[39] = 0;
   out_3000514300156992871[40] = 0;
   out_3000514300156992871[41] = 0;
   out_3000514300156992871[42] = 0;
   out_3000514300156992871[43] = 0;
   out_3000514300156992871[44] = 1;
   out_3000514300156992871[45] = 0;
   out_3000514300156992871[46] = 0;
   out_3000514300156992871[47] = 0;
   out_3000514300156992871[48] = 0;
   out_3000514300156992871[49] = 0;
   out_3000514300156992871[50] = 0;
   out_3000514300156992871[51] = 0;
   out_3000514300156992871[52] = 0;
   out_3000514300156992871[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_1820184599928121934) {
  err_fun(nom_x, delta_x, out_1820184599928121934);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_6843856137643336165) {
  inv_err_fun(nom_x, true_x, out_6843856137643336165);
}
void pose_H_mod_fun(double *state, double *out_8475367882937907780) {
  H_mod_fun(state, out_8475367882937907780);
}
void pose_f_fun(double *state, double dt, double *out_4395367096955574907) {
  f_fun(state,  dt, out_4395367096955574907);
}
void pose_F_fun(double *state, double dt, double *out_416192970212671719) {
  F_fun(state,  dt, out_416192970212671719);
}
void pose_h_4(double *state, double *unused, double *out_7610439611422936558) {
  h_4(state, unused, out_7610439611422936558);
}
void pose_H_4(double *state, double *unused, double *out_6963755156496477400) {
  H_4(state, unused, out_6963755156496477400);
}
void pose_h_10(double *state, double *unused, double *out_7692679118672069640) {
  h_10(state, unused, out_7692679118672069640);
}
void pose_H_10(double *state, double *unused, double *out_9025795012627721225) {
  H_10(state, unused, out_9025795012627721225);
}
void pose_h_13(double *state, double *unused, double *out_3024280882074947862) {
  h_13(state, unused, out_3024280882074947862);
}
void pose_H_13(double *state, double *unused, double *out_646876051820223529) {
  H_13(state, unused, out_646876051820223529);
}
void pose_h_14(double *state, double *unused, double *out_3538186461269376237) {
  h_14(state, unused, out_3538186461269376237);
}
void pose_H_14(double *state, double *unused, double *out_3000514300156992871) {
  H_14(state, unused, out_3000514300156992871);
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
