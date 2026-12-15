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
void err_fun(double *nom_x, double *delta_x, double *out_8910608859228771614) {
   out_8910608859228771614[0] = delta_x[0] + nom_x[0];
   out_8910608859228771614[1] = delta_x[1] + nom_x[1];
   out_8910608859228771614[2] = delta_x[2] + nom_x[2];
   out_8910608859228771614[3] = delta_x[3] + nom_x[3];
   out_8910608859228771614[4] = delta_x[4] + nom_x[4];
   out_8910608859228771614[5] = delta_x[5] + nom_x[5];
   out_8910608859228771614[6] = delta_x[6] + nom_x[6];
   out_8910608859228771614[7] = delta_x[7] + nom_x[7];
   out_8910608859228771614[8] = delta_x[8] + nom_x[8];
   out_8910608859228771614[9] = delta_x[9] + nom_x[9];
   out_8910608859228771614[10] = delta_x[10] + nom_x[10];
   out_8910608859228771614[11] = delta_x[11] + nom_x[11];
   out_8910608859228771614[12] = delta_x[12] + nom_x[12];
   out_8910608859228771614[13] = delta_x[13] + nom_x[13];
   out_8910608859228771614[14] = delta_x[14] + nom_x[14];
   out_8910608859228771614[15] = delta_x[15] + nom_x[15];
   out_8910608859228771614[16] = delta_x[16] + nom_x[16];
   out_8910608859228771614[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_8687137488372292916) {
   out_8687137488372292916[0] = -nom_x[0] + true_x[0];
   out_8687137488372292916[1] = -nom_x[1] + true_x[1];
   out_8687137488372292916[2] = -nom_x[2] + true_x[2];
   out_8687137488372292916[3] = -nom_x[3] + true_x[3];
   out_8687137488372292916[4] = -nom_x[4] + true_x[4];
   out_8687137488372292916[5] = -nom_x[5] + true_x[5];
   out_8687137488372292916[6] = -nom_x[6] + true_x[6];
   out_8687137488372292916[7] = -nom_x[7] + true_x[7];
   out_8687137488372292916[8] = -nom_x[8] + true_x[8];
   out_8687137488372292916[9] = -nom_x[9] + true_x[9];
   out_8687137488372292916[10] = -nom_x[10] + true_x[10];
   out_8687137488372292916[11] = -nom_x[11] + true_x[11];
   out_8687137488372292916[12] = -nom_x[12] + true_x[12];
   out_8687137488372292916[13] = -nom_x[13] + true_x[13];
   out_8687137488372292916[14] = -nom_x[14] + true_x[14];
   out_8687137488372292916[15] = -nom_x[15] + true_x[15];
   out_8687137488372292916[16] = -nom_x[16] + true_x[16];
   out_8687137488372292916[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_617853756814449547) {
   out_617853756814449547[0] = 1.0;
   out_617853756814449547[1] = 0.0;
   out_617853756814449547[2] = 0.0;
   out_617853756814449547[3] = 0.0;
   out_617853756814449547[4] = 0.0;
   out_617853756814449547[5] = 0.0;
   out_617853756814449547[6] = 0.0;
   out_617853756814449547[7] = 0.0;
   out_617853756814449547[8] = 0.0;
   out_617853756814449547[9] = 0.0;
   out_617853756814449547[10] = 0.0;
   out_617853756814449547[11] = 0.0;
   out_617853756814449547[12] = 0.0;
   out_617853756814449547[13] = 0.0;
   out_617853756814449547[14] = 0.0;
   out_617853756814449547[15] = 0.0;
   out_617853756814449547[16] = 0.0;
   out_617853756814449547[17] = 0.0;
   out_617853756814449547[18] = 0.0;
   out_617853756814449547[19] = 1.0;
   out_617853756814449547[20] = 0.0;
   out_617853756814449547[21] = 0.0;
   out_617853756814449547[22] = 0.0;
   out_617853756814449547[23] = 0.0;
   out_617853756814449547[24] = 0.0;
   out_617853756814449547[25] = 0.0;
   out_617853756814449547[26] = 0.0;
   out_617853756814449547[27] = 0.0;
   out_617853756814449547[28] = 0.0;
   out_617853756814449547[29] = 0.0;
   out_617853756814449547[30] = 0.0;
   out_617853756814449547[31] = 0.0;
   out_617853756814449547[32] = 0.0;
   out_617853756814449547[33] = 0.0;
   out_617853756814449547[34] = 0.0;
   out_617853756814449547[35] = 0.0;
   out_617853756814449547[36] = 0.0;
   out_617853756814449547[37] = 0.0;
   out_617853756814449547[38] = 1.0;
   out_617853756814449547[39] = 0.0;
   out_617853756814449547[40] = 0.0;
   out_617853756814449547[41] = 0.0;
   out_617853756814449547[42] = 0.0;
   out_617853756814449547[43] = 0.0;
   out_617853756814449547[44] = 0.0;
   out_617853756814449547[45] = 0.0;
   out_617853756814449547[46] = 0.0;
   out_617853756814449547[47] = 0.0;
   out_617853756814449547[48] = 0.0;
   out_617853756814449547[49] = 0.0;
   out_617853756814449547[50] = 0.0;
   out_617853756814449547[51] = 0.0;
   out_617853756814449547[52] = 0.0;
   out_617853756814449547[53] = 0.0;
   out_617853756814449547[54] = 0.0;
   out_617853756814449547[55] = 0.0;
   out_617853756814449547[56] = 0.0;
   out_617853756814449547[57] = 1.0;
   out_617853756814449547[58] = 0.0;
   out_617853756814449547[59] = 0.0;
   out_617853756814449547[60] = 0.0;
   out_617853756814449547[61] = 0.0;
   out_617853756814449547[62] = 0.0;
   out_617853756814449547[63] = 0.0;
   out_617853756814449547[64] = 0.0;
   out_617853756814449547[65] = 0.0;
   out_617853756814449547[66] = 0.0;
   out_617853756814449547[67] = 0.0;
   out_617853756814449547[68] = 0.0;
   out_617853756814449547[69] = 0.0;
   out_617853756814449547[70] = 0.0;
   out_617853756814449547[71] = 0.0;
   out_617853756814449547[72] = 0.0;
   out_617853756814449547[73] = 0.0;
   out_617853756814449547[74] = 0.0;
   out_617853756814449547[75] = 0.0;
   out_617853756814449547[76] = 1.0;
   out_617853756814449547[77] = 0.0;
   out_617853756814449547[78] = 0.0;
   out_617853756814449547[79] = 0.0;
   out_617853756814449547[80] = 0.0;
   out_617853756814449547[81] = 0.0;
   out_617853756814449547[82] = 0.0;
   out_617853756814449547[83] = 0.0;
   out_617853756814449547[84] = 0.0;
   out_617853756814449547[85] = 0.0;
   out_617853756814449547[86] = 0.0;
   out_617853756814449547[87] = 0.0;
   out_617853756814449547[88] = 0.0;
   out_617853756814449547[89] = 0.0;
   out_617853756814449547[90] = 0.0;
   out_617853756814449547[91] = 0.0;
   out_617853756814449547[92] = 0.0;
   out_617853756814449547[93] = 0.0;
   out_617853756814449547[94] = 0.0;
   out_617853756814449547[95] = 1.0;
   out_617853756814449547[96] = 0.0;
   out_617853756814449547[97] = 0.0;
   out_617853756814449547[98] = 0.0;
   out_617853756814449547[99] = 0.0;
   out_617853756814449547[100] = 0.0;
   out_617853756814449547[101] = 0.0;
   out_617853756814449547[102] = 0.0;
   out_617853756814449547[103] = 0.0;
   out_617853756814449547[104] = 0.0;
   out_617853756814449547[105] = 0.0;
   out_617853756814449547[106] = 0.0;
   out_617853756814449547[107] = 0.0;
   out_617853756814449547[108] = 0.0;
   out_617853756814449547[109] = 0.0;
   out_617853756814449547[110] = 0.0;
   out_617853756814449547[111] = 0.0;
   out_617853756814449547[112] = 0.0;
   out_617853756814449547[113] = 0.0;
   out_617853756814449547[114] = 1.0;
   out_617853756814449547[115] = 0.0;
   out_617853756814449547[116] = 0.0;
   out_617853756814449547[117] = 0.0;
   out_617853756814449547[118] = 0.0;
   out_617853756814449547[119] = 0.0;
   out_617853756814449547[120] = 0.0;
   out_617853756814449547[121] = 0.0;
   out_617853756814449547[122] = 0.0;
   out_617853756814449547[123] = 0.0;
   out_617853756814449547[124] = 0.0;
   out_617853756814449547[125] = 0.0;
   out_617853756814449547[126] = 0.0;
   out_617853756814449547[127] = 0.0;
   out_617853756814449547[128] = 0.0;
   out_617853756814449547[129] = 0.0;
   out_617853756814449547[130] = 0.0;
   out_617853756814449547[131] = 0.0;
   out_617853756814449547[132] = 0.0;
   out_617853756814449547[133] = 1.0;
   out_617853756814449547[134] = 0.0;
   out_617853756814449547[135] = 0.0;
   out_617853756814449547[136] = 0.0;
   out_617853756814449547[137] = 0.0;
   out_617853756814449547[138] = 0.0;
   out_617853756814449547[139] = 0.0;
   out_617853756814449547[140] = 0.0;
   out_617853756814449547[141] = 0.0;
   out_617853756814449547[142] = 0.0;
   out_617853756814449547[143] = 0.0;
   out_617853756814449547[144] = 0.0;
   out_617853756814449547[145] = 0.0;
   out_617853756814449547[146] = 0.0;
   out_617853756814449547[147] = 0.0;
   out_617853756814449547[148] = 0.0;
   out_617853756814449547[149] = 0.0;
   out_617853756814449547[150] = 0.0;
   out_617853756814449547[151] = 0.0;
   out_617853756814449547[152] = 1.0;
   out_617853756814449547[153] = 0.0;
   out_617853756814449547[154] = 0.0;
   out_617853756814449547[155] = 0.0;
   out_617853756814449547[156] = 0.0;
   out_617853756814449547[157] = 0.0;
   out_617853756814449547[158] = 0.0;
   out_617853756814449547[159] = 0.0;
   out_617853756814449547[160] = 0.0;
   out_617853756814449547[161] = 0.0;
   out_617853756814449547[162] = 0.0;
   out_617853756814449547[163] = 0.0;
   out_617853756814449547[164] = 0.0;
   out_617853756814449547[165] = 0.0;
   out_617853756814449547[166] = 0.0;
   out_617853756814449547[167] = 0.0;
   out_617853756814449547[168] = 0.0;
   out_617853756814449547[169] = 0.0;
   out_617853756814449547[170] = 0.0;
   out_617853756814449547[171] = 1.0;
   out_617853756814449547[172] = 0.0;
   out_617853756814449547[173] = 0.0;
   out_617853756814449547[174] = 0.0;
   out_617853756814449547[175] = 0.0;
   out_617853756814449547[176] = 0.0;
   out_617853756814449547[177] = 0.0;
   out_617853756814449547[178] = 0.0;
   out_617853756814449547[179] = 0.0;
   out_617853756814449547[180] = 0.0;
   out_617853756814449547[181] = 0.0;
   out_617853756814449547[182] = 0.0;
   out_617853756814449547[183] = 0.0;
   out_617853756814449547[184] = 0.0;
   out_617853756814449547[185] = 0.0;
   out_617853756814449547[186] = 0.0;
   out_617853756814449547[187] = 0.0;
   out_617853756814449547[188] = 0.0;
   out_617853756814449547[189] = 0.0;
   out_617853756814449547[190] = 1.0;
   out_617853756814449547[191] = 0.0;
   out_617853756814449547[192] = 0.0;
   out_617853756814449547[193] = 0.0;
   out_617853756814449547[194] = 0.0;
   out_617853756814449547[195] = 0.0;
   out_617853756814449547[196] = 0.0;
   out_617853756814449547[197] = 0.0;
   out_617853756814449547[198] = 0.0;
   out_617853756814449547[199] = 0.0;
   out_617853756814449547[200] = 0.0;
   out_617853756814449547[201] = 0.0;
   out_617853756814449547[202] = 0.0;
   out_617853756814449547[203] = 0.0;
   out_617853756814449547[204] = 0.0;
   out_617853756814449547[205] = 0.0;
   out_617853756814449547[206] = 0.0;
   out_617853756814449547[207] = 0.0;
   out_617853756814449547[208] = 0.0;
   out_617853756814449547[209] = 1.0;
   out_617853756814449547[210] = 0.0;
   out_617853756814449547[211] = 0.0;
   out_617853756814449547[212] = 0.0;
   out_617853756814449547[213] = 0.0;
   out_617853756814449547[214] = 0.0;
   out_617853756814449547[215] = 0.0;
   out_617853756814449547[216] = 0.0;
   out_617853756814449547[217] = 0.0;
   out_617853756814449547[218] = 0.0;
   out_617853756814449547[219] = 0.0;
   out_617853756814449547[220] = 0.0;
   out_617853756814449547[221] = 0.0;
   out_617853756814449547[222] = 0.0;
   out_617853756814449547[223] = 0.0;
   out_617853756814449547[224] = 0.0;
   out_617853756814449547[225] = 0.0;
   out_617853756814449547[226] = 0.0;
   out_617853756814449547[227] = 0.0;
   out_617853756814449547[228] = 1.0;
   out_617853756814449547[229] = 0.0;
   out_617853756814449547[230] = 0.0;
   out_617853756814449547[231] = 0.0;
   out_617853756814449547[232] = 0.0;
   out_617853756814449547[233] = 0.0;
   out_617853756814449547[234] = 0.0;
   out_617853756814449547[235] = 0.0;
   out_617853756814449547[236] = 0.0;
   out_617853756814449547[237] = 0.0;
   out_617853756814449547[238] = 0.0;
   out_617853756814449547[239] = 0.0;
   out_617853756814449547[240] = 0.0;
   out_617853756814449547[241] = 0.0;
   out_617853756814449547[242] = 0.0;
   out_617853756814449547[243] = 0.0;
   out_617853756814449547[244] = 0.0;
   out_617853756814449547[245] = 0.0;
   out_617853756814449547[246] = 0.0;
   out_617853756814449547[247] = 1.0;
   out_617853756814449547[248] = 0.0;
   out_617853756814449547[249] = 0.0;
   out_617853756814449547[250] = 0.0;
   out_617853756814449547[251] = 0.0;
   out_617853756814449547[252] = 0.0;
   out_617853756814449547[253] = 0.0;
   out_617853756814449547[254] = 0.0;
   out_617853756814449547[255] = 0.0;
   out_617853756814449547[256] = 0.0;
   out_617853756814449547[257] = 0.0;
   out_617853756814449547[258] = 0.0;
   out_617853756814449547[259] = 0.0;
   out_617853756814449547[260] = 0.0;
   out_617853756814449547[261] = 0.0;
   out_617853756814449547[262] = 0.0;
   out_617853756814449547[263] = 0.0;
   out_617853756814449547[264] = 0.0;
   out_617853756814449547[265] = 0.0;
   out_617853756814449547[266] = 1.0;
   out_617853756814449547[267] = 0.0;
   out_617853756814449547[268] = 0.0;
   out_617853756814449547[269] = 0.0;
   out_617853756814449547[270] = 0.0;
   out_617853756814449547[271] = 0.0;
   out_617853756814449547[272] = 0.0;
   out_617853756814449547[273] = 0.0;
   out_617853756814449547[274] = 0.0;
   out_617853756814449547[275] = 0.0;
   out_617853756814449547[276] = 0.0;
   out_617853756814449547[277] = 0.0;
   out_617853756814449547[278] = 0.0;
   out_617853756814449547[279] = 0.0;
   out_617853756814449547[280] = 0.0;
   out_617853756814449547[281] = 0.0;
   out_617853756814449547[282] = 0.0;
   out_617853756814449547[283] = 0.0;
   out_617853756814449547[284] = 0.0;
   out_617853756814449547[285] = 1.0;
   out_617853756814449547[286] = 0.0;
   out_617853756814449547[287] = 0.0;
   out_617853756814449547[288] = 0.0;
   out_617853756814449547[289] = 0.0;
   out_617853756814449547[290] = 0.0;
   out_617853756814449547[291] = 0.0;
   out_617853756814449547[292] = 0.0;
   out_617853756814449547[293] = 0.0;
   out_617853756814449547[294] = 0.0;
   out_617853756814449547[295] = 0.0;
   out_617853756814449547[296] = 0.0;
   out_617853756814449547[297] = 0.0;
   out_617853756814449547[298] = 0.0;
   out_617853756814449547[299] = 0.0;
   out_617853756814449547[300] = 0.0;
   out_617853756814449547[301] = 0.0;
   out_617853756814449547[302] = 0.0;
   out_617853756814449547[303] = 0.0;
   out_617853756814449547[304] = 1.0;
   out_617853756814449547[305] = 0.0;
   out_617853756814449547[306] = 0.0;
   out_617853756814449547[307] = 0.0;
   out_617853756814449547[308] = 0.0;
   out_617853756814449547[309] = 0.0;
   out_617853756814449547[310] = 0.0;
   out_617853756814449547[311] = 0.0;
   out_617853756814449547[312] = 0.0;
   out_617853756814449547[313] = 0.0;
   out_617853756814449547[314] = 0.0;
   out_617853756814449547[315] = 0.0;
   out_617853756814449547[316] = 0.0;
   out_617853756814449547[317] = 0.0;
   out_617853756814449547[318] = 0.0;
   out_617853756814449547[319] = 0.0;
   out_617853756814449547[320] = 0.0;
   out_617853756814449547[321] = 0.0;
   out_617853756814449547[322] = 0.0;
   out_617853756814449547[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_4170047847073633431) {
   out_4170047847073633431[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_4170047847073633431[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_4170047847073633431[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_4170047847073633431[3] = dt*state[12] + state[3];
   out_4170047847073633431[4] = dt*state[13] + state[4];
   out_4170047847073633431[5] = dt*state[14] + state[5];
   out_4170047847073633431[6] = state[6];
   out_4170047847073633431[7] = state[7];
   out_4170047847073633431[8] = state[8];
   out_4170047847073633431[9] = state[9];
   out_4170047847073633431[10] = state[10];
   out_4170047847073633431[11] = state[11];
   out_4170047847073633431[12] = state[12];
   out_4170047847073633431[13] = state[13];
   out_4170047847073633431[14] = state[14];
   out_4170047847073633431[15] = state[15];
   out_4170047847073633431[16] = state[16];
   out_4170047847073633431[17] = state[17];
}
void F_fun(double *state, double dt, double *out_6017131485704821305) {
   out_6017131485704821305[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6017131485704821305[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6017131485704821305[2] = 0;
   out_6017131485704821305[3] = 0;
   out_6017131485704821305[4] = 0;
   out_6017131485704821305[5] = 0;
   out_6017131485704821305[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6017131485704821305[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6017131485704821305[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_6017131485704821305[9] = 0;
   out_6017131485704821305[10] = 0;
   out_6017131485704821305[11] = 0;
   out_6017131485704821305[12] = 0;
   out_6017131485704821305[13] = 0;
   out_6017131485704821305[14] = 0;
   out_6017131485704821305[15] = 0;
   out_6017131485704821305[16] = 0;
   out_6017131485704821305[17] = 0;
   out_6017131485704821305[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_6017131485704821305[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_6017131485704821305[20] = 0;
   out_6017131485704821305[21] = 0;
   out_6017131485704821305[22] = 0;
   out_6017131485704821305[23] = 0;
   out_6017131485704821305[24] = 0;
   out_6017131485704821305[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_6017131485704821305[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_6017131485704821305[27] = 0;
   out_6017131485704821305[28] = 0;
   out_6017131485704821305[29] = 0;
   out_6017131485704821305[30] = 0;
   out_6017131485704821305[31] = 0;
   out_6017131485704821305[32] = 0;
   out_6017131485704821305[33] = 0;
   out_6017131485704821305[34] = 0;
   out_6017131485704821305[35] = 0;
   out_6017131485704821305[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6017131485704821305[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6017131485704821305[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6017131485704821305[39] = 0;
   out_6017131485704821305[40] = 0;
   out_6017131485704821305[41] = 0;
   out_6017131485704821305[42] = 0;
   out_6017131485704821305[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6017131485704821305[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_6017131485704821305[45] = 0;
   out_6017131485704821305[46] = 0;
   out_6017131485704821305[47] = 0;
   out_6017131485704821305[48] = 0;
   out_6017131485704821305[49] = 0;
   out_6017131485704821305[50] = 0;
   out_6017131485704821305[51] = 0;
   out_6017131485704821305[52] = 0;
   out_6017131485704821305[53] = 0;
   out_6017131485704821305[54] = 0;
   out_6017131485704821305[55] = 0;
   out_6017131485704821305[56] = 0;
   out_6017131485704821305[57] = 1;
   out_6017131485704821305[58] = 0;
   out_6017131485704821305[59] = 0;
   out_6017131485704821305[60] = 0;
   out_6017131485704821305[61] = 0;
   out_6017131485704821305[62] = 0;
   out_6017131485704821305[63] = 0;
   out_6017131485704821305[64] = 0;
   out_6017131485704821305[65] = 0;
   out_6017131485704821305[66] = dt;
   out_6017131485704821305[67] = 0;
   out_6017131485704821305[68] = 0;
   out_6017131485704821305[69] = 0;
   out_6017131485704821305[70] = 0;
   out_6017131485704821305[71] = 0;
   out_6017131485704821305[72] = 0;
   out_6017131485704821305[73] = 0;
   out_6017131485704821305[74] = 0;
   out_6017131485704821305[75] = 0;
   out_6017131485704821305[76] = 1;
   out_6017131485704821305[77] = 0;
   out_6017131485704821305[78] = 0;
   out_6017131485704821305[79] = 0;
   out_6017131485704821305[80] = 0;
   out_6017131485704821305[81] = 0;
   out_6017131485704821305[82] = 0;
   out_6017131485704821305[83] = 0;
   out_6017131485704821305[84] = 0;
   out_6017131485704821305[85] = dt;
   out_6017131485704821305[86] = 0;
   out_6017131485704821305[87] = 0;
   out_6017131485704821305[88] = 0;
   out_6017131485704821305[89] = 0;
   out_6017131485704821305[90] = 0;
   out_6017131485704821305[91] = 0;
   out_6017131485704821305[92] = 0;
   out_6017131485704821305[93] = 0;
   out_6017131485704821305[94] = 0;
   out_6017131485704821305[95] = 1;
   out_6017131485704821305[96] = 0;
   out_6017131485704821305[97] = 0;
   out_6017131485704821305[98] = 0;
   out_6017131485704821305[99] = 0;
   out_6017131485704821305[100] = 0;
   out_6017131485704821305[101] = 0;
   out_6017131485704821305[102] = 0;
   out_6017131485704821305[103] = 0;
   out_6017131485704821305[104] = dt;
   out_6017131485704821305[105] = 0;
   out_6017131485704821305[106] = 0;
   out_6017131485704821305[107] = 0;
   out_6017131485704821305[108] = 0;
   out_6017131485704821305[109] = 0;
   out_6017131485704821305[110] = 0;
   out_6017131485704821305[111] = 0;
   out_6017131485704821305[112] = 0;
   out_6017131485704821305[113] = 0;
   out_6017131485704821305[114] = 1;
   out_6017131485704821305[115] = 0;
   out_6017131485704821305[116] = 0;
   out_6017131485704821305[117] = 0;
   out_6017131485704821305[118] = 0;
   out_6017131485704821305[119] = 0;
   out_6017131485704821305[120] = 0;
   out_6017131485704821305[121] = 0;
   out_6017131485704821305[122] = 0;
   out_6017131485704821305[123] = 0;
   out_6017131485704821305[124] = 0;
   out_6017131485704821305[125] = 0;
   out_6017131485704821305[126] = 0;
   out_6017131485704821305[127] = 0;
   out_6017131485704821305[128] = 0;
   out_6017131485704821305[129] = 0;
   out_6017131485704821305[130] = 0;
   out_6017131485704821305[131] = 0;
   out_6017131485704821305[132] = 0;
   out_6017131485704821305[133] = 1;
   out_6017131485704821305[134] = 0;
   out_6017131485704821305[135] = 0;
   out_6017131485704821305[136] = 0;
   out_6017131485704821305[137] = 0;
   out_6017131485704821305[138] = 0;
   out_6017131485704821305[139] = 0;
   out_6017131485704821305[140] = 0;
   out_6017131485704821305[141] = 0;
   out_6017131485704821305[142] = 0;
   out_6017131485704821305[143] = 0;
   out_6017131485704821305[144] = 0;
   out_6017131485704821305[145] = 0;
   out_6017131485704821305[146] = 0;
   out_6017131485704821305[147] = 0;
   out_6017131485704821305[148] = 0;
   out_6017131485704821305[149] = 0;
   out_6017131485704821305[150] = 0;
   out_6017131485704821305[151] = 0;
   out_6017131485704821305[152] = 1;
   out_6017131485704821305[153] = 0;
   out_6017131485704821305[154] = 0;
   out_6017131485704821305[155] = 0;
   out_6017131485704821305[156] = 0;
   out_6017131485704821305[157] = 0;
   out_6017131485704821305[158] = 0;
   out_6017131485704821305[159] = 0;
   out_6017131485704821305[160] = 0;
   out_6017131485704821305[161] = 0;
   out_6017131485704821305[162] = 0;
   out_6017131485704821305[163] = 0;
   out_6017131485704821305[164] = 0;
   out_6017131485704821305[165] = 0;
   out_6017131485704821305[166] = 0;
   out_6017131485704821305[167] = 0;
   out_6017131485704821305[168] = 0;
   out_6017131485704821305[169] = 0;
   out_6017131485704821305[170] = 0;
   out_6017131485704821305[171] = 1;
   out_6017131485704821305[172] = 0;
   out_6017131485704821305[173] = 0;
   out_6017131485704821305[174] = 0;
   out_6017131485704821305[175] = 0;
   out_6017131485704821305[176] = 0;
   out_6017131485704821305[177] = 0;
   out_6017131485704821305[178] = 0;
   out_6017131485704821305[179] = 0;
   out_6017131485704821305[180] = 0;
   out_6017131485704821305[181] = 0;
   out_6017131485704821305[182] = 0;
   out_6017131485704821305[183] = 0;
   out_6017131485704821305[184] = 0;
   out_6017131485704821305[185] = 0;
   out_6017131485704821305[186] = 0;
   out_6017131485704821305[187] = 0;
   out_6017131485704821305[188] = 0;
   out_6017131485704821305[189] = 0;
   out_6017131485704821305[190] = 1;
   out_6017131485704821305[191] = 0;
   out_6017131485704821305[192] = 0;
   out_6017131485704821305[193] = 0;
   out_6017131485704821305[194] = 0;
   out_6017131485704821305[195] = 0;
   out_6017131485704821305[196] = 0;
   out_6017131485704821305[197] = 0;
   out_6017131485704821305[198] = 0;
   out_6017131485704821305[199] = 0;
   out_6017131485704821305[200] = 0;
   out_6017131485704821305[201] = 0;
   out_6017131485704821305[202] = 0;
   out_6017131485704821305[203] = 0;
   out_6017131485704821305[204] = 0;
   out_6017131485704821305[205] = 0;
   out_6017131485704821305[206] = 0;
   out_6017131485704821305[207] = 0;
   out_6017131485704821305[208] = 0;
   out_6017131485704821305[209] = 1;
   out_6017131485704821305[210] = 0;
   out_6017131485704821305[211] = 0;
   out_6017131485704821305[212] = 0;
   out_6017131485704821305[213] = 0;
   out_6017131485704821305[214] = 0;
   out_6017131485704821305[215] = 0;
   out_6017131485704821305[216] = 0;
   out_6017131485704821305[217] = 0;
   out_6017131485704821305[218] = 0;
   out_6017131485704821305[219] = 0;
   out_6017131485704821305[220] = 0;
   out_6017131485704821305[221] = 0;
   out_6017131485704821305[222] = 0;
   out_6017131485704821305[223] = 0;
   out_6017131485704821305[224] = 0;
   out_6017131485704821305[225] = 0;
   out_6017131485704821305[226] = 0;
   out_6017131485704821305[227] = 0;
   out_6017131485704821305[228] = 1;
   out_6017131485704821305[229] = 0;
   out_6017131485704821305[230] = 0;
   out_6017131485704821305[231] = 0;
   out_6017131485704821305[232] = 0;
   out_6017131485704821305[233] = 0;
   out_6017131485704821305[234] = 0;
   out_6017131485704821305[235] = 0;
   out_6017131485704821305[236] = 0;
   out_6017131485704821305[237] = 0;
   out_6017131485704821305[238] = 0;
   out_6017131485704821305[239] = 0;
   out_6017131485704821305[240] = 0;
   out_6017131485704821305[241] = 0;
   out_6017131485704821305[242] = 0;
   out_6017131485704821305[243] = 0;
   out_6017131485704821305[244] = 0;
   out_6017131485704821305[245] = 0;
   out_6017131485704821305[246] = 0;
   out_6017131485704821305[247] = 1;
   out_6017131485704821305[248] = 0;
   out_6017131485704821305[249] = 0;
   out_6017131485704821305[250] = 0;
   out_6017131485704821305[251] = 0;
   out_6017131485704821305[252] = 0;
   out_6017131485704821305[253] = 0;
   out_6017131485704821305[254] = 0;
   out_6017131485704821305[255] = 0;
   out_6017131485704821305[256] = 0;
   out_6017131485704821305[257] = 0;
   out_6017131485704821305[258] = 0;
   out_6017131485704821305[259] = 0;
   out_6017131485704821305[260] = 0;
   out_6017131485704821305[261] = 0;
   out_6017131485704821305[262] = 0;
   out_6017131485704821305[263] = 0;
   out_6017131485704821305[264] = 0;
   out_6017131485704821305[265] = 0;
   out_6017131485704821305[266] = 1;
   out_6017131485704821305[267] = 0;
   out_6017131485704821305[268] = 0;
   out_6017131485704821305[269] = 0;
   out_6017131485704821305[270] = 0;
   out_6017131485704821305[271] = 0;
   out_6017131485704821305[272] = 0;
   out_6017131485704821305[273] = 0;
   out_6017131485704821305[274] = 0;
   out_6017131485704821305[275] = 0;
   out_6017131485704821305[276] = 0;
   out_6017131485704821305[277] = 0;
   out_6017131485704821305[278] = 0;
   out_6017131485704821305[279] = 0;
   out_6017131485704821305[280] = 0;
   out_6017131485704821305[281] = 0;
   out_6017131485704821305[282] = 0;
   out_6017131485704821305[283] = 0;
   out_6017131485704821305[284] = 0;
   out_6017131485704821305[285] = 1;
   out_6017131485704821305[286] = 0;
   out_6017131485704821305[287] = 0;
   out_6017131485704821305[288] = 0;
   out_6017131485704821305[289] = 0;
   out_6017131485704821305[290] = 0;
   out_6017131485704821305[291] = 0;
   out_6017131485704821305[292] = 0;
   out_6017131485704821305[293] = 0;
   out_6017131485704821305[294] = 0;
   out_6017131485704821305[295] = 0;
   out_6017131485704821305[296] = 0;
   out_6017131485704821305[297] = 0;
   out_6017131485704821305[298] = 0;
   out_6017131485704821305[299] = 0;
   out_6017131485704821305[300] = 0;
   out_6017131485704821305[301] = 0;
   out_6017131485704821305[302] = 0;
   out_6017131485704821305[303] = 0;
   out_6017131485704821305[304] = 1;
   out_6017131485704821305[305] = 0;
   out_6017131485704821305[306] = 0;
   out_6017131485704821305[307] = 0;
   out_6017131485704821305[308] = 0;
   out_6017131485704821305[309] = 0;
   out_6017131485704821305[310] = 0;
   out_6017131485704821305[311] = 0;
   out_6017131485704821305[312] = 0;
   out_6017131485704821305[313] = 0;
   out_6017131485704821305[314] = 0;
   out_6017131485704821305[315] = 0;
   out_6017131485704821305[316] = 0;
   out_6017131485704821305[317] = 0;
   out_6017131485704821305[318] = 0;
   out_6017131485704821305[319] = 0;
   out_6017131485704821305[320] = 0;
   out_6017131485704821305[321] = 0;
   out_6017131485704821305[322] = 0;
   out_6017131485704821305[323] = 1;
}
void h_4(double *state, double *unused, double *out_3037492560973354732) {
   out_3037492560973354732[0] = state[6] + state[9];
   out_3037492560973354732[1] = state[7] + state[10];
   out_3037492560973354732[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_5230228049937509174) {
   out_5230228049937509174[0] = 0;
   out_5230228049937509174[1] = 0;
   out_5230228049937509174[2] = 0;
   out_5230228049937509174[3] = 0;
   out_5230228049937509174[4] = 0;
   out_5230228049937509174[5] = 0;
   out_5230228049937509174[6] = 1;
   out_5230228049937509174[7] = 0;
   out_5230228049937509174[8] = 0;
   out_5230228049937509174[9] = 1;
   out_5230228049937509174[10] = 0;
   out_5230228049937509174[11] = 0;
   out_5230228049937509174[12] = 0;
   out_5230228049937509174[13] = 0;
   out_5230228049937509174[14] = 0;
   out_5230228049937509174[15] = 0;
   out_5230228049937509174[16] = 0;
   out_5230228049937509174[17] = 0;
   out_5230228049937509174[18] = 0;
   out_5230228049937509174[19] = 0;
   out_5230228049937509174[20] = 0;
   out_5230228049937509174[21] = 0;
   out_5230228049937509174[22] = 0;
   out_5230228049937509174[23] = 0;
   out_5230228049937509174[24] = 0;
   out_5230228049937509174[25] = 1;
   out_5230228049937509174[26] = 0;
   out_5230228049937509174[27] = 0;
   out_5230228049937509174[28] = 1;
   out_5230228049937509174[29] = 0;
   out_5230228049937509174[30] = 0;
   out_5230228049937509174[31] = 0;
   out_5230228049937509174[32] = 0;
   out_5230228049937509174[33] = 0;
   out_5230228049937509174[34] = 0;
   out_5230228049937509174[35] = 0;
   out_5230228049937509174[36] = 0;
   out_5230228049937509174[37] = 0;
   out_5230228049937509174[38] = 0;
   out_5230228049937509174[39] = 0;
   out_5230228049937509174[40] = 0;
   out_5230228049937509174[41] = 0;
   out_5230228049937509174[42] = 0;
   out_5230228049937509174[43] = 0;
   out_5230228049937509174[44] = 1;
   out_5230228049937509174[45] = 0;
   out_5230228049937509174[46] = 0;
   out_5230228049937509174[47] = 1;
   out_5230228049937509174[48] = 0;
   out_5230228049937509174[49] = 0;
   out_5230228049937509174[50] = 0;
   out_5230228049937509174[51] = 0;
   out_5230228049937509174[52] = 0;
   out_5230228049937509174[53] = 0;
}
void h_10(double *state, double *unused, double *out_8591364972271128512) {
   out_8591364972271128512[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_8591364972271128512[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_8591364972271128512[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_1434457605498907319) {
   out_1434457605498907319[0] = 0;
   out_1434457605498907319[1] = 9.8100000000000005*cos(state[1]);
   out_1434457605498907319[2] = 0;
   out_1434457605498907319[3] = 0;
   out_1434457605498907319[4] = -state[8];
   out_1434457605498907319[5] = state[7];
   out_1434457605498907319[6] = 0;
   out_1434457605498907319[7] = state[5];
   out_1434457605498907319[8] = -state[4];
   out_1434457605498907319[9] = 0;
   out_1434457605498907319[10] = 0;
   out_1434457605498907319[11] = 0;
   out_1434457605498907319[12] = 1;
   out_1434457605498907319[13] = 0;
   out_1434457605498907319[14] = 0;
   out_1434457605498907319[15] = 1;
   out_1434457605498907319[16] = 0;
   out_1434457605498907319[17] = 0;
   out_1434457605498907319[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_1434457605498907319[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_1434457605498907319[20] = 0;
   out_1434457605498907319[21] = state[8];
   out_1434457605498907319[22] = 0;
   out_1434457605498907319[23] = -state[6];
   out_1434457605498907319[24] = -state[5];
   out_1434457605498907319[25] = 0;
   out_1434457605498907319[26] = state[3];
   out_1434457605498907319[27] = 0;
   out_1434457605498907319[28] = 0;
   out_1434457605498907319[29] = 0;
   out_1434457605498907319[30] = 0;
   out_1434457605498907319[31] = 1;
   out_1434457605498907319[32] = 0;
   out_1434457605498907319[33] = 0;
   out_1434457605498907319[34] = 1;
   out_1434457605498907319[35] = 0;
   out_1434457605498907319[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_1434457605498907319[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_1434457605498907319[38] = 0;
   out_1434457605498907319[39] = -state[7];
   out_1434457605498907319[40] = state[6];
   out_1434457605498907319[41] = 0;
   out_1434457605498907319[42] = state[4];
   out_1434457605498907319[43] = -state[3];
   out_1434457605498907319[44] = 0;
   out_1434457605498907319[45] = 0;
   out_1434457605498907319[46] = 0;
   out_1434457605498907319[47] = 0;
   out_1434457605498907319[48] = 0;
   out_1434457605498907319[49] = 0;
   out_1434457605498907319[50] = 1;
   out_1434457605498907319[51] = 0;
   out_1434457605498907319[52] = 0;
   out_1434457605498907319[53] = 1;
}
void h_13(double *state, double *unused, double *out_2618454718850776065) {
   out_2618454718850776065[0] = state[3];
   out_2618454718850776065[1] = state[4];
   out_2618454718850776065[2] = state[5];
}
void H_13(double *state, double *unused, double *out_2017954224605176373) {
   out_2017954224605176373[0] = 0;
   out_2017954224605176373[1] = 0;
   out_2017954224605176373[2] = 0;
   out_2017954224605176373[3] = 1;
   out_2017954224605176373[4] = 0;
   out_2017954224605176373[5] = 0;
   out_2017954224605176373[6] = 0;
   out_2017954224605176373[7] = 0;
   out_2017954224605176373[8] = 0;
   out_2017954224605176373[9] = 0;
   out_2017954224605176373[10] = 0;
   out_2017954224605176373[11] = 0;
   out_2017954224605176373[12] = 0;
   out_2017954224605176373[13] = 0;
   out_2017954224605176373[14] = 0;
   out_2017954224605176373[15] = 0;
   out_2017954224605176373[16] = 0;
   out_2017954224605176373[17] = 0;
   out_2017954224605176373[18] = 0;
   out_2017954224605176373[19] = 0;
   out_2017954224605176373[20] = 0;
   out_2017954224605176373[21] = 0;
   out_2017954224605176373[22] = 1;
   out_2017954224605176373[23] = 0;
   out_2017954224605176373[24] = 0;
   out_2017954224605176373[25] = 0;
   out_2017954224605176373[26] = 0;
   out_2017954224605176373[27] = 0;
   out_2017954224605176373[28] = 0;
   out_2017954224605176373[29] = 0;
   out_2017954224605176373[30] = 0;
   out_2017954224605176373[31] = 0;
   out_2017954224605176373[32] = 0;
   out_2017954224605176373[33] = 0;
   out_2017954224605176373[34] = 0;
   out_2017954224605176373[35] = 0;
   out_2017954224605176373[36] = 0;
   out_2017954224605176373[37] = 0;
   out_2017954224605176373[38] = 0;
   out_2017954224605176373[39] = 0;
   out_2017954224605176373[40] = 0;
   out_2017954224605176373[41] = 1;
   out_2017954224605176373[42] = 0;
   out_2017954224605176373[43] = 0;
   out_2017954224605176373[44] = 0;
   out_2017954224605176373[45] = 0;
   out_2017954224605176373[46] = 0;
   out_2017954224605176373[47] = 0;
   out_2017954224605176373[48] = 0;
   out_2017954224605176373[49] = 0;
   out_2017954224605176373[50] = 0;
   out_2017954224605176373[51] = 0;
   out_2017954224605176373[52] = 0;
   out_2017954224605176373[53] = 0;
}
void h_14(double *state, double *unused, double *out_1551342955337979390) {
   out_1551342955337979390[0] = state[6];
   out_1551342955337979390[1] = state[7];
   out_1551342955337979390[2] = state[8];
}
void H_14(double *state, double *unused, double *out_1266987193598024645) {
   out_1266987193598024645[0] = 0;
   out_1266987193598024645[1] = 0;
   out_1266987193598024645[2] = 0;
   out_1266987193598024645[3] = 0;
   out_1266987193598024645[4] = 0;
   out_1266987193598024645[5] = 0;
   out_1266987193598024645[6] = 1;
   out_1266987193598024645[7] = 0;
   out_1266987193598024645[8] = 0;
   out_1266987193598024645[9] = 0;
   out_1266987193598024645[10] = 0;
   out_1266987193598024645[11] = 0;
   out_1266987193598024645[12] = 0;
   out_1266987193598024645[13] = 0;
   out_1266987193598024645[14] = 0;
   out_1266987193598024645[15] = 0;
   out_1266987193598024645[16] = 0;
   out_1266987193598024645[17] = 0;
   out_1266987193598024645[18] = 0;
   out_1266987193598024645[19] = 0;
   out_1266987193598024645[20] = 0;
   out_1266987193598024645[21] = 0;
   out_1266987193598024645[22] = 0;
   out_1266987193598024645[23] = 0;
   out_1266987193598024645[24] = 0;
   out_1266987193598024645[25] = 1;
   out_1266987193598024645[26] = 0;
   out_1266987193598024645[27] = 0;
   out_1266987193598024645[28] = 0;
   out_1266987193598024645[29] = 0;
   out_1266987193598024645[30] = 0;
   out_1266987193598024645[31] = 0;
   out_1266987193598024645[32] = 0;
   out_1266987193598024645[33] = 0;
   out_1266987193598024645[34] = 0;
   out_1266987193598024645[35] = 0;
   out_1266987193598024645[36] = 0;
   out_1266987193598024645[37] = 0;
   out_1266987193598024645[38] = 0;
   out_1266987193598024645[39] = 0;
   out_1266987193598024645[40] = 0;
   out_1266987193598024645[41] = 0;
   out_1266987193598024645[42] = 0;
   out_1266987193598024645[43] = 0;
   out_1266987193598024645[44] = 1;
   out_1266987193598024645[45] = 0;
   out_1266987193598024645[46] = 0;
   out_1266987193598024645[47] = 0;
   out_1266987193598024645[48] = 0;
   out_1266987193598024645[49] = 0;
   out_1266987193598024645[50] = 0;
   out_1266987193598024645[51] = 0;
   out_1266987193598024645[52] = 0;
   out_1266987193598024645[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_8910608859228771614) {
  err_fun(nom_x, delta_x, out_8910608859228771614);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_8687137488372292916) {
  inv_err_fun(nom_x, true_x, out_8687137488372292916);
}
void pose_H_mod_fun(double *state, double *out_617853756814449547) {
  H_mod_fun(state, out_617853756814449547);
}
void pose_f_fun(double *state, double dt, double *out_4170047847073633431) {
  f_fun(state,  dt, out_4170047847073633431);
}
void pose_F_fun(double *state, double dt, double *out_6017131485704821305) {
  F_fun(state,  dt, out_6017131485704821305);
}
void pose_h_4(double *state, double *unused, double *out_3037492560973354732) {
  h_4(state, unused, out_3037492560973354732);
}
void pose_H_4(double *state, double *unused, double *out_5230228049937509174) {
  H_4(state, unused, out_5230228049937509174);
}
void pose_h_10(double *state, double *unused, double *out_8591364972271128512) {
  h_10(state, unused, out_8591364972271128512);
}
void pose_H_10(double *state, double *unused, double *out_1434457605498907319) {
  H_10(state, unused, out_1434457605498907319);
}
void pose_h_13(double *state, double *unused, double *out_2618454718850776065) {
  h_13(state, unused, out_2618454718850776065);
}
void pose_H_13(double *state, double *unused, double *out_2017954224605176373) {
  H_13(state, unused, out_2017954224605176373);
}
void pose_h_14(double *state, double *unused, double *out_1551342955337979390) {
  h_14(state, unused, out_1551342955337979390);
}
void pose_H_14(double *state, double *unused, double *out_1266987193598024645) {
  H_14(state, unused, out_1266987193598024645);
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
