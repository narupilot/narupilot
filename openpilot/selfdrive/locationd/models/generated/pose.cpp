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
void err_fun(double *nom_x, double *delta_x, double *out_7903346755016164896) {
   out_7903346755016164896[0] = delta_x[0] + nom_x[0];
   out_7903346755016164896[1] = delta_x[1] + nom_x[1];
   out_7903346755016164896[2] = delta_x[2] + nom_x[2];
   out_7903346755016164896[3] = delta_x[3] + nom_x[3];
   out_7903346755016164896[4] = delta_x[4] + nom_x[4];
   out_7903346755016164896[5] = delta_x[5] + nom_x[5];
   out_7903346755016164896[6] = delta_x[6] + nom_x[6];
   out_7903346755016164896[7] = delta_x[7] + nom_x[7];
   out_7903346755016164896[8] = delta_x[8] + nom_x[8];
   out_7903346755016164896[9] = delta_x[9] + nom_x[9];
   out_7903346755016164896[10] = delta_x[10] + nom_x[10];
   out_7903346755016164896[11] = delta_x[11] + nom_x[11];
   out_7903346755016164896[12] = delta_x[12] + nom_x[12];
   out_7903346755016164896[13] = delta_x[13] + nom_x[13];
   out_7903346755016164896[14] = delta_x[14] + nom_x[14];
   out_7903346755016164896[15] = delta_x[15] + nom_x[15];
   out_7903346755016164896[16] = delta_x[16] + nom_x[16];
   out_7903346755016164896[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_6715046022658457181) {
   out_6715046022658457181[0] = -nom_x[0] + true_x[0];
   out_6715046022658457181[1] = -nom_x[1] + true_x[1];
   out_6715046022658457181[2] = -nom_x[2] + true_x[2];
   out_6715046022658457181[3] = -nom_x[3] + true_x[3];
   out_6715046022658457181[4] = -nom_x[4] + true_x[4];
   out_6715046022658457181[5] = -nom_x[5] + true_x[5];
   out_6715046022658457181[6] = -nom_x[6] + true_x[6];
   out_6715046022658457181[7] = -nom_x[7] + true_x[7];
   out_6715046022658457181[8] = -nom_x[8] + true_x[8];
   out_6715046022658457181[9] = -nom_x[9] + true_x[9];
   out_6715046022658457181[10] = -nom_x[10] + true_x[10];
   out_6715046022658457181[11] = -nom_x[11] + true_x[11];
   out_6715046022658457181[12] = -nom_x[12] + true_x[12];
   out_6715046022658457181[13] = -nom_x[13] + true_x[13];
   out_6715046022658457181[14] = -nom_x[14] + true_x[14];
   out_6715046022658457181[15] = -nom_x[15] + true_x[15];
   out_6715046022658457181[16] = -nom_x[16] + true_x[16];
   out_6715046022658457181[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_2482477466230203495) {
   out_2482477466230203495[0] = 1.0;
   out_2482477466230203495[1] = 0.0;
   out_2482477466230203495[2] = 0.0;
   out_2482477466230203495[3] = 0.0;
   out_2482477466230203495[4] = 0.0;
   out_2482477466230203495[5] = 0.0;
   out_2482477466230203495[6] = 0.0;
   out_2482477466230203495[7] = 0.0;
   out_2482477466230203495[8] = 0.0;
   out_2482477466230203495[9] = 0.0;
   out_2482477466230203495[10] = 0.0;
   out_2482477466230203495[11] = 0.0;
   out_2482477466230203495[12] = 0.0;
   out_2482477466230203495[13] = 0.0;
   out_2482477466230203495[14] = 0.0;
   out_2482477466230203495[15] = 0.0;
   out_2482477466230203495[16] = 0.0;
   out_2482477466230203495[17] = 0.0;
   out_2482477466230203495[18] = 0.0;
   out_2482477466230203495[19] = 1.0;
   out_2482477466230203495[20] = 0.0;
   out_2482477466230203495[21] = 0.0;
   out_2482477466230203495[22] = 0.0;
   out_2482477466230203495[23] = 0.0;
   out_2482477466230203495[24] = 0.0;
   out_2482477466230203495[25] = 0.0;
   out_2482477466230203495[26] = 0.0;
   out_2482477466230203495[27] = 0.0;
   out_2482477466230203495[28] = 0.0;
   out_2482477466230203495[29] = 0.0;
   out_2482477466230203495[30] = 0.0;
   out_2482477466230203495[31] = 0.0;
   out_2482477466230203495[32] = 0.0;
   out_2482477466230203495[33] = 0.0;
   out_2482477466230203495[34] = 0.0;
   out_2482477466230203495[35] = 0.0;
   out_2482477466230203495[36] = 0.0;
   out_2482477466230203495[37] = 0.0;
   out_2482477466230203495[38] = 1.0;
   out_2482477466230203495[39] = 0.0;
   out_2482477466230203495[40] = 0.0;
   out_2482477466230203495[41] = 0.0;
   out_2482477466230203495[42] = 0.0;
   out_2482477466230203495[43] = 0.0;
   out_2482477466230203495[44] = 0.0;
   out_2482477466230203495[45] = 0.0;
   out_2482477466230203495[46] = 0.0;
   out_2482477466230203495[47] = 0.0;
   out_2482477466230203495[48] = 0.0;
   out_2482477466230203495[49] = 0.0;
   out_2482477466230203495[50] = 0.0;
   out_2482477466230203495[51] = 0.0;
   out_2482477466230203495[52] = 0.0;
   out_2482477466230203495[53] = 0.0;
   out_2482477466230203495[54] = 0.0;
   out_2482477466230203495[55] = 0.0;
   out_2482477466230203495[56] = 0.0;
   out_2482477466230203495[57] = 1.0;
   out_2482477466230203495[58] = 0.0;
   out_2482477466230203495[59] = 0.0;
   out_2482477466230203495[60] = 0.0;
   out_2482477466230203495[61] = 0.0;
   out_2482477466230203495[62] = 0.0;
   out_2482477466230203495[63] = 0.0;
   out_2482477466230203495[64] = 0.0;
   out_2482477466230203495[65] = 0.0;
   out_2482477466230203495[66] = 0.0;
   out_2482477466230203495[67] = 0.0;
   out_2482477466230203495[68] = 0.0;
   out_2482477466230203495[69] = 0.0;
   out_2482477466230203495[70] = 0.0;
   out_2482477466230203495[71] = 0.0;
   out_2482477466230203495[72] = 0.0;
   out_2482477466230203495[73] = 0.0;
   out_2482477466230203495[74] = 0.0;
   out_2482477466230203495[75] = 0.0;
   out_2482477466230203495[76] = 1.0;
   out_2482477466230203495[77] = 0.0;
   out_2482477466230203495[78] = 0.0;
   out_2482477466230203495[79] = 0.0;
   out_2482477466230203495[80] = 0.0;
   out_2482477466230203495[81] = 0.0;
   out_2482477466230203495[82] = 0.0;
   out_2482477466230203495[83] = 0.0;
   out_2482477466230203495[84] = 0.0;
   out_2482477466230203495[85] = 0.0;
   out_2482477466230203495[86] = 0.0;
   out_2482477466230203495[87] = 0.0;
   out_2482477466230203495[88] = 0.0;
   out_2482477466230203495[89] = 0.0;
   out_2482477466230203495[90] = 0.0;
   out_2482477466230203495[91] = 0.0;
   out_2482477466230203495[92] = 0.0;
   out_2482477466230203495[93] = 0.0;
   out_2482477466230203495[94] = 0.0;
   out_2482477466230203495[95] = 1.0;
   out_2482477466230203495[96] = 0.0;
   out_2482477466230203495[97] = 0.0;
   out_2482477466230203495[98] = 0.0;
   out_2482477466230203495[99] = 0.0;
   out_2482477466230203495[100] = 0.0;
   out_2482477466230203495[101] = 0.0;
   out_2482477466230203495[102] = 0.0;
   out_2482477466230203495[103] = 0.0;
   out_2482477466230203495[104] = 0.0;
   out_2482477466230203495[105] = 0.0;
   out_2482477466230203495[106] = 0.0;
   out_2482477466230203495[107] = 0.0;
   out_2482477466230203495[108] = 0.0;
   out_2482477466230203495[109] = 0.0;
   out_2482477466230203495[110] = 0.0;
   out_2482477466230203495[111] = 0.0;
   out_2482477466230203495[112] = 0.0;
   out_2482477466230203495[113] = 0.0;
   out_2482477466230203495[114] = 1.0;
   out_2482477466230203495[115] = 0.0;
   out_2482477466230203495[116] = 0.0;
   out_2482477466230203495[117] = 0.0;
   out_2482477466230203495[118] = 0.0;
   out_2482477466230203495[119] = 0.0;
   out_2482477466230203495[120] = 0.0;
   out_2482477466230203495[121] = 0.0;
   out_2482477466230203495[122] = 0.0;
   out_2482477466230203495[123] = 0.0;
   out_2482477466230203495[124] = 0.0;
   out_2482477466230203495[125] = 0.0;
   out_2482477466230203495[126] = 0.0;
   out_2482477466230203495[127] = 0.0;
   out_2482477466230203495[128] = 0.0;
   out_2482477466230203495[129] = 0.0;
   out_2482477466230203495[130] = 0.0;
   out_2482477466230203495[131] = 0.0;
   out_2482477466230203495[132] = 0.0;
   out_2482477466230203495[133] = 1.0;
   out_2482477466230203495[134] = 0.0;
   out_2482477466230203495[135] = 0.0;
   out_2482477466230203495[136] = 0.0;
   out_2482477466230203495[137] = 0.0;
   out_2482477466230203495[138] = 0.0;
   out_2482477466230203495[139] = 0.0;
   out_2482477466230203495[140] = 0.0;
   out_2482477466230203495[141] = 0.0;
   out_2482477466230203495[142] = 0.0;
   out_2482477466230203495[143] = 0.0;
   out_2482477466230203495[144] = 0.0;
   out_2482477466230203495[145] = 0.0;
   out_2482477466230203495[146] = 0.0;
   out_2482477466230203495[147] = 0.0;
   out_2482477466230203495[148] = 0.0;
   out_2482477466230203495[149] = 0.0;
   out_2482477466230203495[150] = 0.0;
   out_2482477466230203495[151] = 0.0;
   out_2482477466230203495[152] = 1.0;
   out_2482477466230203495[153] = 0.0;
   out_2482477466230203495[154] = 0.0;
   out_2482477466230203495[155] = 0.0;
   out_2482477466230203495[156] = 0.0;
   out_2482477466230203495[157] = 0.0;
   out_2482477466230203495[158] = 0.0;
   out_2482477466230203495[159] = 0.0;
   out_2482477466230203495[160] = 0.0;
   out_2482477466230203495[161] = 0.0;
   out_2482477466230203495[162] = 0.0;
   out_2482477466230203495[163] = 0.0;
   out_2482477466230203495[164] = 0.0;
   out_2482477466230203495[165] = 0.0;
   out_2482477466230203495[166] = 0.0;
   out_2482477466230203495[167] = 0.0;
   out_2482477466230203495[168] = 0.0;
   out_2482477466230203495[169] = 0.0;
   out_2482477466230203495[170] = 0.0;
   out_2482477466230203495[171] = 1.0;
   out_2482477466230203495[172] = 0.0;
   out_2482477466230203495[173] = 0.0;
   out_2482477466230203495[174] = 0.0;
   out_2482477466230203495[175] = 0.0;
   out_2482477466230203495[176] = 0.0;
   out_2482477466230203495[177] = 0.0;
   out_2482477466230203495[178] = 0.0;
   out_2482477466230203495[179] = 0.0;
   out_2482477466230203495[180] = 0.0;
   out_2482477466230203495[181] = 0.0;
   out_2482477466230203495[182] = 0.0;
   out_2482477466230203495[183] = 0.0;
   out_2482477466230203495[184] = 0.0;
   out_2482477466230203495[185] = 0.0;
   out_2482477466230203495[186] = 0.0;
   out_2482477466230203495[187] = 0.0;
   out_2482477466230203495[188] = 0.0;
   out_2482477466230203495[189] = 0.0;
   out_2482477466230203495[190] = 1.0;
   out_2482477466230203495[191] = 0.0;
   out_2482477466230203495[192] = 0.0;
   out_2482477466230203495[193] = 0.0;
   out_2482477466230203495[194] = 0.0;
   out_2482477466230203495[195] = 0.0;
   out_2482477466230203495[196] = 0.0;
   out_2482477466230203495[197] = 0.0;
   out_2482477466230203495[198] = 0.0;
   out_2482477466230203495[199] = 0.0;
   out_2482477466230203495[200] = 0.0;
   out_2482477466230203495[201] = 0.0;
   out_2482477466230203495[202] = 0.0;
   out_2482477466230203495[203] = 0.0;
   out_2482477466230203495[204] = 0.0;
   out_2482477466230203495[205] = 0.0;
   out_2482477466230203495[206] = 0.0;
   out_2482477466230203495[207] = 0.0;
   out_2482477466230203495[208] = 0.0;
   out_2482477466230203495[209] = 1.0;
   out_2482477466230203495[210] = 0.0;
   out_2482477466230203495[211] = 0.0;
   out_2482477466230203495[212] = 0.0;
   out_2482477466230203495[213] = 0.0;
   out_2482477466230203495[214] = 0.0;
   out_2482477466230203495[215] = 0.0;
   out_2482477466230203495[216] = 0.0;
   out_2482477466230203495[217] = 0.0;
   out_2482477466230203495[218] = 0.0;
   out_2482477466230203495[219] = 0.0;
   out_2482477466230203495[220] = 0.0;
   out_2482477466230203495[221] = 0.0;
   out_2482477466230203495[222] = 0.0;
   out_2482477466230203495[223] = 0.0;
   out_2482477466230203495[224] = 0.0;
   out_2482477466230203495[225] = 0.0;
   out_2482477466230203495[226] = 0.0;
   out_2482477466230203495[227] = 0.0;
   out_2482477466230203495[228] = 1.0;
   out_2482477466230203495[229] = 0.0;
   out_2482477466230203495[230] = 0.0;
   out_2482477466230203495[231] = 0.0;
   out_2482477466230203495[232] = 0.0;
   out_2482477466230203495[233] = 0.0;
   out_2482477466230203495[234] = 0.0;
   out_2482477466230203495[235] = 0.0;
   out_2482477466230203495[236] = 0.0;
   out_2482477466230203495[237] = 0.0;
   out_2482477466230203495[238] = 0.0;
   out_2482477466230203495[239] = 0.0;
   out_2482477466230203495[240] = 0.0;
   out_2482477466230203495[241] = 0.0;
   out_2482477466230203495[242] = 0.0;
   out_2482477466230203495[243] = 0.0;
   out_2482477466230203495[244] = 0.0;
   out_2482477466230203495[245] = 0.0;
   out_2482477466230203495[246] = 0.0;
   out_2482477466230203495[247] = 1.0;
   out_2482477466230203495[248] = 0.0;
   out_2482477466230203495[249] = 0.0;
   out_2482477466230203495[250] = 0.0;
   out_2482477466230203495[251] = 0.0;
   out_2482477466230203495[252] = 0.0;
   out_2482477466230203495[253] = 0.0;
   out_2482477466230203495[254] = 0.0;
   out_2482477466230203495[255] = 0.0;
   out_2482477466230203495[256] = 0.0;
   out_2482477466230203495[257] = 0.0;
   out_2482477466230203495[258] = 0.0;
   out_2482477466230203495[259] = 0.0;
   out_2482477466230203495[260] = 0.0;
   out_2482477466230203495[261] = 0.0;
   out_2482477466230203495[262] = 0.0;
   out_2482477466230203495[263] = 0.0;
   out_2482477466230203495[264] = 0.0;
   out_2482477466230203495[265] = 0.0;
   out_2482477466230203495[266] = 1.0;
   out_2482477466230203495[267] = 0.0;
   out_2482477466230203495[268] = 0.0;
   out_2482477466230203495[269] = 0.0;
   out_2482477466230203495[270] = 0.0;
   out_2482477466230203495[271] = 0.0;
   out_2482477466230203495[272] = 0.0;
   out_2482477466230203495[273] = 0.0;
   out_2482477466230203495[274] = 0.0;
   out_2482477466230203495[275] = 0.0;
   out_2482477466230203495[276] = 0.0;
   out_2482477466230203495[277] = 0.0;
   out_2482477466230203495[278] = 0.0;
   out_2482477466230203495[279] = 0.0;
   out_2482477466230203495[280] = 0.0;
   out_2482477466230203495[281] = 0.0;
   out_2482477466230203495[282] = 0.0;
   out_2482477466230203495[283] = 0.0;
   out_2482477466230203495[284] = 0.0;
   out_2482477466230203495[285] = 1.0;
   out_2482477466230203495[286] = 0.0;
   out_2482477466230203495[287] = 0.0;
   out_2482477466230203495[288] = 0.0;
   out_2482477466230203495[289] = 0.0;
   out_2482477466230203495[290] = 0.0;
   out_2482477466230203495[291] = 0.0;
   out_2482477466230203495[292] = 0.0;
   out_2482477466230203495[293] = 0.0;
   out_2482477466230203495[294] = 0.0;
   out_2482477466230203495[295] = 0.0;
   out_2482477466230203495[296] = 0.0;
   out_2482477466230203495[297] = 0.0;
   out_2482477466230203495[298] = 0.0;
   out_2482477466230203495[299] = 0.0;
   out_2482477466230203495[300] = 0.0;
   out_2482477466230203495[301] = 0.0;
   out_2482477466230203495[302] = 0.0;
   out_2482477466230203495[303] = 0.0;
   out_2482477466230203495[304] = 1.0;
   out_2482477466230203495[305] = 0.0;
   out_2482477466230203495[306] = 0.0;
   out_2482477466230203495[307] = 0.0;
   out_2482477466230203495[308] = 0.0;
   out_2482477466230203495[309] = 0.0;
   out_2482477466230203495[310] = 0.0;
   out_2482477466230203495[311] = 0.0;
   out_2482477466230203495[312] = 0.0;
   out_2482477466230203495[313] = 0.0;
   out_2482477466230203495[314] = 0.0;
   out_2482477466230203495[315] = 0.0;
   out_2482477466230203495[316] = 0.0;
   out_2482477466230203495[317] = 0.0;
   out_2482477466230203495[318] = 0.0;
   out_2482477466230203495[319] = 0.0;
   out_2482477466230203495[320] = 0.0;
   out_2482477466230203495[321] = 0.0;
   out_2482477466230203495[322] = 0.0;
   out_2482477466230203495[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_6111875696452436231) {
   out_6111875696452436231[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_6111875696452436231[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_6111875696452436231[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_6111875696452436231[3] = dt*state[12] + state[3];
   out_6111875696452436231[4] = dt*state[13] + state[4];
   out_6111875696452436231[5] = dt*state[14] + state[5];
   out_6111875696452436231[6] = state[6];
   out_6111875696452436231[7] = state[7];
   out_6111875696452436231[8] = state[8];
   out_6111875696452436231[9] = state[9];
   out_6111875696452436231[10] = state[10];
   out_6111875696452436231[11] = state[11];
   out_6111875696452436231[12] = state[12];
   out_6111875696452436231[13] = state[13];
   out_6111875696452436231[14] = state[14];
   out_6111875696452436231[15] = state[15];
   out_6111875696452436231[16] = state[16];
   out_6111875696452436231[17] = state[17];
}
void F_fun(double *state, double dt, double *out_1710485008141393867) {
   out_1710485008141393867[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_1710485008141393867[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_1710485008141393867[2] = 0;
   out_1710485008141393867[3] = 0;
   out_1710485008141393867[4] = 0;
   out_1710485008141393867[5] = 0;
   out_1710485008141393867[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_1710485008141393867[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_1710485008141393867[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_1710485008141393867[9] = 0;
   out_1710485008141393867[10] = 0;
   out_1710485008141393867[11] = 0;
   out_1710485008141393867[12] = 0;
   out_1710485008141393867[13] = 0;
   out_1710485008141393867[14] = 0;
   out_1710485008141393867[15] = 0;
   out_1710485008141393867[16] = 0;
   out_1710485008141393867[17] = 0;
   out_1710485008141393867[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_1710485008141393867[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_1710485008141393867[20] = 0;
   out_1710485008141393867[21] = 0;
   out_1710485008141393867[22] = 0;
   out_1710485008141393867[23] = 0;
   out_1710485008141393867[24] = 0;
   out_1710485008141393867[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_1710485008141393867[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_1710485008141393867[27] = 0;
   out_1710485008141393867[28] = 0;
   out_1710485008141393867[29] = 0;
   out_1710485008141393867[30] = 0;
   out_1710485008141393867[31] = 0;
   out_1710485008141393867[32] = 0;
   out_1710485008141393867[33] = 0;
   out_1710485008141393867[34] = 0;
   out_1710485008141393867[35] = 0;
   out_1710485008141393867[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_1710485008141393867[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_1710485008141393867[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_1710485008141393867[39] = 0;
   out_1710485008141393867[40] = 0;
   out_1710485008141393867[41] = 0;
   out_1710485008141393867[42] = 0;
   out_1710485008141393867[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_1710485008141393867[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_1710485008141393867[45] = 0;
   out_1710485008141393867[46] = 0;
   out_1710485008141393867[47] = 0;
   out_1710485008141393867[48] = 0;
   out_1710485008141393867[49] = 0;
   out_1710485008141393867[50] = 0;
   out_1710485008141393867[51] = 0;
   out_1710485008141393867[52] = 0;
   out_1710485008141393867[53] = 0;
   out_1710485008141393867[54] = 0;
   out_1710485008141393867[55] = 0;
   out_1710485008141393867[56] = 0;
   out_1710485008141393867[57] = 1;
   out_1710485008141393867[58] = 0;
   out_1710485008141393867[59] = 0;
   out_1710485008141393867[60] = 0;
   out_1710485008141393867[61] = 0;
   out_1710485008141393867[62] = 0;
   out_1710485008141393867[63] = 0;
   out_1710485008141393867[64] = 0;
   out_1710485008141393867[65] = 0;
   out_1710485008141393867[66] = dt;
   out_1710485008141393867[67] = 0;
   out_1710485008141393867[68] = 0;
   out_1710485008141393867[69] = 0;
   out_1710485008141393867[70] = 0;
   out_1710485008141393867[71] = 0;
   out_1710485008141393867[72] = 0;
   out_1710485008141393867[73] = 0;
   out_1710485008141393867[74] = 0;
   out_1710485008141393867[75] = 0;
   out_1710485008141393867[76] = 1;
   out_1710485008141393867[77] = 0;
   out_1710485008141393867[78] = 0;
   out_1710485008141393867[79] = 0;
   out_1710485008141393867[80] = 0;
   out_1710485008141393867[81] = 0;
   out_1710485008141393867[82] = 0;
   out_1710485008141393867[83] = 0;
   out_1710485008141393867[84] = 0;
   out_1710485008141393867[85] = dt;
   out_1710485008141393867[86] = 0;
   out_1710485008141393867[87] = 0;
   out_1710485008141393867[88] = 0;
   out_1710485008141393867[89] = 0;
   out_1710485008141393867[90] = 0;
   out_1710485008141393867[91] = 0;
   out_1710485008141393867[92] = 0;
   out_1710485008141393867[93] = 0;
   out_1710485008141393867[94] = 0;
   out_1710485008141393867[95] = 1;
   out_1710485008141393867[96] = 0;
   out_1710485008141393867[97] = 0;
   out_1710485008141393867[98] = 0;
   out_1710485008141393867[99] = 0;
   out_1710485008141393867[100] = 0;
   out_1710485008141393867[101] = 0;
   out_1710485008141393867[102] = 0;
   out_1710485008141393867[103] = 0;
   out_1710485008141393867[104] = dt;
   out_1710485008141393867[105] = 0;
   out_1710485008141393867[106] = 0;
   out_1710485008141393867[107] = 0;
   out_1710485008141393867[108] = 0;
   out_1710485008141393867[109] = 0;
   out_1710485008141393867[110] = 0;
   out_1710485008141393867[111] = 0;
   out_1710485008141393867[112] = 0;
   out_1710485008141393867[113] = 0;
   out_1710485008141393867[114] = 1;
   out_1710485008141393867[115] = 0;
   out_1710485008141393867[116] = 0;
   out_1710485008141393867[117] = 0;
   out_1710485008141393867[118] = 0;
   out_1710485008141393867[119] = 0;
   out_1710485008141393867[120] = 0;
   out_1710485008141393867[121] = 0;
   out_1710485008141393867[122] = 0;
   out_1710485008141393867[123] = 0;
   out_1710485008141393867[124] = 0;
   out_1710485008141393867[125] = 0;
   out_1710485008141393867[126] = 0;
   out_1710485008141393867[127] = 0;
   out_1710485008141393867[128] = 0;
   out_1710485008141393867[129] = 0;
   out_1710485008141393867[130] = 0;
   out_1710485008141393867[131] = 0;
   out_1710485008141393867[132] = 0;
   out_1710485008141393867[133] = 1;
   out_1710485008141393867[134] = 0;
   out_1710485008141393867[135] = 0;
   out_1710485008141393867[136] = 0;
   out_1710485008141393867[137] = 0;
   out_1710485008141393867[138] = 0;
   out_1710485008141393867[139] = 0;
   out_1710485008141393867[140] = 0;
   out_1710485008141393867[141] = 0;
   out_1710485008141393867[142] = 0;
   out_1710485008141393867[143] = 0;
   out_1710485008141393867[144] = 0;
   out_1710485008141393867[145] = 0;
   out_1710485008141393867[146] = 0;
   out_1710485008141393867[147] = 0;
   out_1710485008141393867[148] = 0;
   out_1710485008141393867[149] = 0;
   out_1710485008141393867[150] = 0;
   out_1710485008141393867[151] = 0;
   out_1710485008141393867[152] = 1;
   out_1710485008141393867[153] = 0;
   out_1710485008141393867[154] = 0;
   out_1710485008141393867[155] = 0;
   out_1710485008141393867[156] = 0;
   out_1710485008141393867[157] = 0;
   out_1710485008141393867[158] = 0;
   out_1710485008141393867[159] = 0;
   out_1710485008141393867[160] = 0;
   out_1710485008141393867[161] = 0;
   out_1710485008141393867[162] = 0;
   out_1710485008141393867[163] = 0;
   out_1710485008141393867[164] = 0;
   out_1710485008141393867[165] = 0;
   out_1710485008141393867[166] = 0;
   out_1710485008141393867[167] = 0;
   out_1710485008141393867[168] = 0;
   out_1710485008141393867[169] = 0;
   out_1710485008141393867[170] = 0;
   out_1710485008141393867[171] = 1;
   out_1710485008141393867[172] = 0;
   out_1710485008141393867[173] = 0;
   out_1710485008141393867[174] = 0;
   out_1710485008141393867[175] = 0;
   out_1710485008141393867[176] = 0;
   out_1710485008141393867[177] = 0;
   out_1710485008141393867[178] = 0;
   out_1710485008141393867[179] = 0;
   out_1710485008141393867[180] = 0;
   out_1710485008141393867[181] = 0;
   out_1710485008141393867[182] = 0;
   out_1710485008141393867[183] = 0;
   out_1710485008141393867[184] = 0;
   out_1710485008141393867[185] = 0;
   out_1710485008141393867[186] = 0;
   out_1710485008141393867[187] = 0;
   out_1710485008141393867[188] = 0;
   out_1710485008141393867[189] = 0;
   out_1710485008141393867[190] = 1;
   out_1710485008141393867[191] = 0;
   out_1710485008141393867[192] = 0;
   out_1710485008141393867[193] = 0;
   out_1710485008141393867[194] = 0;
   out_1710485008141393867[195] = 0;
   out_1710485008141393867[196] = 0;
   out_1710485008141393867[197] = 0;
   out_1710485008141393867[198] = 0;
   out_1710485008141393867[199] = 0;
   out_1710485008141393867[200] = 0;
   out_1710485008141393867[201] = 0;
   out_1710485008141393867[202] = 0;
   out_1710485008141393867[203] = 0;
   out_1710485008141393867[204] = 0;
   out_1710485008141393867[205] = 0;
   out_1710485008141393867[206] = 0;
   out_1710485008141393867[207] = 0;
   out_1710485008141393867[208] = 0;
   out_1710485008141393867[209] = 1;
   out_1710485008141393867[210] = 0;
   out_1710485008141393867[211] = 0;
   out_1710485008141393867[212] = 0;
   out_1710485008141393867[213] = 0;
   out_1710485008141393867[214] = 0;
   out_1710485008141393867[215] = 0;
   out_1710485008141393867[216] = 0;
   out_1710485008141393867[217] = 0;
   out_1710485008141393867[218] = 0;
   out_1710485008141393867[219] = 0;
   out_1710485008141393867[220] = 0;
   out_1710485008141393867[221] = 0;
   out_1710485008141393867[222] = 0;
   out_1710485008141393867[223] = 0;
   out_1710485008141393867[224] = 0;
   out_1710485008141393867[225] = 0;
   out_1710485008141393867[226] = 0;
   out_1710485008141393867[227] = 0;
   out_1710485008141393867[228] = 1;
   out_1710485008141393867[229] = 0;
   out_1710485008141393867[230] = 0;
   out_1710485008141393867[231] = 0;
   out_1710485008141393867[232] = 0;
   out_1710485008141393867[233] = 0;
   out_1710485008141393867[234] = 0;
   out_1710485008141393867[235] = 0;
   out_1710485008141393867[236] = 0;
   out_1710485008141393867[237] = 0;
   out_1710485008141393867[238] = 0;
   out_1710485008141393867[239] = 0;
   out_1710485008141393867[240] = 0;
   out_1710485008141393867[241] = 0;
   out_1710485008141393867[242] = 0;
   out_1710485008141393867[243] = 0;
   out_1710485008141393867[244] = 0;
   out_1710485008141393867[245] = 0;
   out_1710485008141393867[246] = 0;
   out_1710485008141393867[247] = 1;
   out_1710485008141393867[248] = 0;
   out_1710485008141393867[249] = 0;
   out_1710485008141393867[250] = 0;
   out_1710485008141393867[251] = 0;
   out_1710485008141393867[252] = 0;
   out_1710485008141393867[253] = 0;
   out_1710485008141393867[254] = 0;
   out_1710485008141393867[255] = 0;
   out_1710485008141393867[256] = 0;
   out_1710485008141393867[257] = 0;
   out_1710485008141393867[258] = 0;
   out_1710485008141393867[259] = 0;
   out_1710485008141393867[260] = 0;
   out_1710485008141393867[261] = 0;
   out_1710485008141393867[262] = 0;
   out_1710485008141393867[263] = 0;
   out_1710485008141393867[264] = 0;
   out_1710485008141393867[265] = 0;
   out_1710485008141393867[266] = 1;
   out_1710485008141393867[267] = 0;
   out_1710485008141393867[268] = 0;
   out_1710485008141393867[269] = 0;
   out_1710485008141393867[270] = 0;
   out_1710485008141393867[271] = 0;
   out_1710485008141393867[272] = 0;
   out_1710485008141393867[273] = 0;
   out_1710485008141393867[274] = 0;
   out_1710485008141393867[275] = 0;
   out_1710485008141393867[276] = 0;
   out_1710485008141393867[277] = 0;
   out_1710485008141393867[278] = 0;
   out_1710485008141393867[279] = 0;
   out_1710485008141393867[280] = 0;
   out_1710485008141393867[281] = 0;
   out_1710485008141393867[282] = 0;
   out_1710485008141393867[283] = 0;
   out_1710485008141393867[284] = 0;
   out_1710485008141393867[285] = 1;
   out_1710485008141393867[286] = 0;
   out_1710485008141393867[287] = 0;
   out_1710485008141393867[288] = 0;
   out_1710485008141393867[289] = 0;
   out_1710485008141393867[290] = 0;
   out_1710485008141393867[291] = 0;
   out_1710485008141393867[292] = 0;
   out_1710485008141393867[293] = 0;
   out_1710485008141393867[294] = 0;
   out_1710485008141393867[295] = 0;
   out_1710485008141393867[296] = 0;
   out_1710485008141393867[297] = 0;
   out_1710485008141393867[298] = 0;
   out_1710485008141393867[299] = 0;
   out_1710485008141393867[300] = 0;
   out_1710485008141393867[301] = 0;
   out_1710485008141393867[302] = 0;
   out_1710485008141393867[303] = 0;
   out_1710485008141393867[304] = 1;
   out_1710485008141393867[305] = 0;
   out_1710485008141393867[306] = 0;
   out_1710485008141393867[307] = 0;
   out_1710485008141393867[308] = 0;
   out_1710485008141393867[309] = 0;
   out_1710485008141393867[310] = 0;
   out_1710485008141393867[311] = 0;
   out_1710485008141393867[312] = 0;
   out_1710485008141393867[313] = 0;
   out_1710485008141393867[314] = 0;
   out_1710485008141393867[315] = 0;
   out_1710485008141393867[316] = 0;
   out_1710485008141393867[317] = 0;
   out_1710485008141393867[318] = 0;
   out_1710485008141393867[319] = 0;
   out_1710485008141393867[320] = 0;
   out_1710485008141393867[321] = 0;
   out_1710485008141393867[322] = 0;
   out_1710485008141393867[323] = 1;
}
void h_4(double *state, double *unused, double *out_3495588722712777571) {
   out_3495588722712777571[0] = state[6] + state[9];
   out_3495588722712777571[1] = state[7] + state[10];
   out_3495588722712777571[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_3809390820349940723) {
   out_3809390820349940723[0] = 0;
   out_3809390820349940723[1] = 0;
   out_3809390820349940723[2] = 0;
   out_3809390820349940723[3] = 0;
   out_3809390820349940723[4] = 0;
   out_3809390820349940723[5] = 0;
   out_3809390820349940723[6] = 1;
   out_3809390820349940723[7] = 0;
   out_3809390820349940723[8] = 0;
   out_3809390820349940723[9] = 1;
   out_3809390820349940723[10] = 0;
   out_3809390820349940723[11] = 0;
   out_3809390820349940723[12] = 0;
   out_3809390820349940723[13] = 0;
   out_3809390820349940723[14] = 0;
   out_3809390820349940723[15] = 0;
   out_3809390820349940723[16] = 0;
   out_3809390820349940723[17] = 0;
   out_3809390820349940723[18] = 0;
   out_3809390820349940723[19] = 0;
   out_3809390820349940723[20] = 0;
   out_3809390820349940723[21] = 0;
   out_3809390820349940723[22] = 0;
   out_3809390820349940723[23] = 0;
   out_3809390820349940723[24] = 0;
   out_3809390820349940723[25] = 1;
   out_3809390820349940723[26] = 0;
   out_3809390820349940723[27] = 0;
   out_3809390820349940723[28] = 1;
   out_3809390820349940723[29] = 0;
   out_3809390820349940723[30] = 0;
   out_3809390820349940723[31] = 0;
   out_3809390820349940723[32] = 0;
   out_3809390820349940723[33] = 0;
   out_3809390820349940723[34] = 0;
   out_3809390820349940723[35] = 0;
   out_3809390820349940723[36] = 0;
   out_3809390820349940723[37] = 0;
   out_3809390820349940723[38] = 0;
   out_3809390820349940723[39] = 0;
   out_3809390820349940723[40] = 0;
   out_3809390820349940723[41] = 0;
   out_3809390820349940723[42] = 0;
   out_3809390820349940723[43] = 0;
   out_3809390820349940723[44] = 1;
   out_3809390820349940723[45] = 0;
   out_3809390820349940723[46] = 0;
   out_3809390820349940723[47] = 1;
   out_3809390820349940723[48] = 0;
   out_3809390820349940723[49] = 0;
   out_3809390820349940723[50] = 0;
   out_3809390820349940723[51] = 0;
   out_3809390820349940723[52] = 0;
   out_3809390820349940723[53] = 0;
}
void h_10(double *state, double *unused, double *out_6014912245565201652) {
   out_6014912245565201652[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_6014912245565201652[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_6014912245565201652[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_8130427277184084409) {
   out_8130427277184084409[0] = 0;
   out_8130427277184084409[1] = 9.8100000000000005*cos(state[1]);
   out_8130427277184084409[2] = 0;
   out_8130427277184084409[3] = 0;
   out_8130427277184084409[4] = -state[8];
   out_8130427277184084409[5] = state[7];
   out_8130427277184084409[6] = 0;
   out_8130427277184084409[7] = state[5];
   out_8130427277184084409[8] = -state[4];
   out_8130427277184084409[9] = 0;
   out_8130427277184084409[10] = 0;
   out_8130427277184084409[11] = 0;
   out_8130427277184084409[12] = 1;
   out_8130427277184084409[13] = 0;
   out_8130427277184084409[14] = 0;
   out_8130427277184084409[15] = 1;
   out_8130427277184084409[16] = 0;
   out_8130427277184084409[17] = 0;
   out_8130427277184084409[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_8130427277184084409[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_8130427277184084409[20] = 0;
   out_8130427277184084409[21] = state[8];
   out_8130427277184084409[22] = 0;
   out_8130427277184084409[23] = -state[6];
   out_8130427277184084409[24] = -state[5];
   out_8130427277184084409[25] = 0;
   out_8130427277184084409[26] = state[3];
   out_8130427277184084409[27] = 0;
   out_8130427277184084409[28] = 0;
   out_8130427277184084409[29] = 0;
   out_8130427277184084409[30] = 0;
   out_8130427277184084409[31] = 1;
   out_8130427277184084409[32] = 0;
   out_8130427277184084409[33] = 0;
   out_8130427277184084409[34] = 1;
   out_8130427277184084409[35] = 0;
   out_8130427277184084409[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_8130427277184084409[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_8130427277184084409[38] = 0;
   out_8130427277184084409[39] = -state[7];
   out_8130427277184084409[40] = state[6];
   out_8130427277184084409[41] = 0;
   out_8130427277184084409[42] = state[4];
   out_8130427277184084409[43] = -state[3];
   out_8130427277184084409[44] = 0;
   out_8130427277184084409[45] = 0;
   out_8130427277184084409[46] = 0;
   out_8130427277184084409[47] = 0;
   out_8130427277184084409[48] = 0;
   out_8130427277184084409[49] = 0;
   out_8130427277184084409[50] = 1;
   out_8130427277184084409[51] = 0;
   out_8130427277184084409[52] = 0;
   out_8130427277184084409[53] = 1;
}
void h_13(double *state, double *unused, double *out_8708295660516134750) {
   out_8708295660516134750[0] = state[3];
   out_8708295660516134750[1] = state[4];
   out_8708295660516134750[2] = state[5];
}
void H_13(double *state, double *unused, double *out_597116995017607922) {
   out_597116995017607922[0] = 0;
   out_597116995017607922[1] = 0;
   out_597116995017607922[2] = 0;
   out_597116995017607922[3] = 1;
   out_597116995017607922[4] = 0;
   out_597116995017607922[5] = 0;
   out_597116995017607922[6] = 0;
   out_597116995017607922[7] = 0;
   out_597116995017607922[8] = 0;
   out_597116995017607922[9] = 0;
   out_597116995017607922[10] = 0;
   out_597116995017607922[11] = 0;
   out_597116995017607922[12] = 0;
   out_597116995017607922[13] = 0;
   out_597116995017607922[14] = 0;
   out_597116995017607922[15] = 0;
   out_597116995017607922[16] = 0;
   out_597116995017607922[17] = 0;
   out_597116995017607922[18] = 0;
   out_597116995017607922[19] = 0;
   out_597116995017607922[20] = 0;
   out_597116995017607922[21] = 0;
   out_597116995017607922[22] = 1;
   out_597116995017607922[23] = 0;
   out_597116995017607922[24] = 0;
   out_597116995017607922[25] = 0;
   out_597116995017607922[26] = 0;
   out_597116995017607922[27] = 0;
   out_597116995017607922[28] = 0;
   out_597116995017607922[29] = 0;
   out_597116995017607922[30] = 0;
   out_597116995017607922[31] = 0;
   out_597116995017607922[32] = 0;
   out_597116995017607922[33] = 0;
   out_597116995017607922[34] = 0;
   out_597116995017607922[35] = 0;
   out_597116995017607922[36] = 0;
   out_597116995017607922[37] = 0;
   out_597116995017607922[38] = 0;
   out_597116995017607922[39] = 0;
   out_597116995017607922[40] = 0;
   out_597116995017607922[41] = 1;
   out_597116995017607922[42] = 0;
   out_597116995017607922[43] = 0;
   out_597116995017607922[44] = 0;
   out_597116995017607922[45] = 0;
   out_597116995017607922[46] = 0;
   out_597116995017607922[47] = 0;
   out_597116995017607922[48] = 0;
   out_597116995017607922[49] = 0;
   out_597116995017607922[50] = 0;
   out_597116995017607922[51] = 0;
   out_597116995017607922[52] = 0;
   out_597116995017607922[53] = 0;
}
void h_14(double *state, double *unused, double *out_6170884841742085617) {
   out_6170884841742085617[0] = state[6];
   out_6170884841742085617[1] = state[7];
   out_6170884841742085617[2] = state[8];
}
void H_14(double *state, double *unused, double *out_153850035989543806) {
   out_153850035989543806[0] = 0;
   out_153850035989543806[1] = 0;
   out_153850035989543806[2] = 0;
   out_153850035989543806[3] = 0;
   out_153850035989543806[4] = 0;
   out_153850035989543806[5] = 0;
   out_153850035989543806[6] = 1;
   out_153850035989543806[7] = 0;
   out_153850035989543806[8] = 0;
   out_153850035989543806[9] = 0;
   out_153850035989543806[10] = 0;
   out_153850035989543806[11] = 0;
   out_153850035989543806[12] = 0;
   out_153850035989543806[13] = 0;
   out_153850035989543806[14] = 0;
   out_153850035989543806[15] = 0;
   out_153850035989543806[16] = 0;
   out_153850035989543806[17] = 0;
   out_153850035989543806[18] = 0;
   out_153850035989543806[19] = 0;
   out_153850035989543806[20] = 0;
   out_153850035989543806[21] = 0;
   out_153850035989543806[22] = 0;
   out_153850035989543806[23] = 0;
   out_153850035989543806[24] = 0;
   out_153850035989543806[25] = 1;
   out_153850035989543806[26] = 0;
   out_153850035989543806[27] = 0;
   out_153850035989543806[28] = 0;
   out_153850035989543806[29] = 0;
   out_153850035989543806[30] = 0;
   out_153850035989543806[31] = 0;
   out_153850035989543806[32] = 0;
   out_153850035989543806[33] = 0;
   out_153850035989543806[34] = 0;
   out_153850035989543806[35] = 0;
   out_153850035989543806[36] = 0;
   out_153850035989543806[37] = 0;
   out_153850035989543806[38] = 0;
   out_153850035989543806[39] = 0;
   out_153850035989543806[40] = 0;
   out_153850035989543806[41] = 0;
   out_153850035989543806[42] = 0;
   out_153850035989543806[43] = 0;
   out_153850035989543806[44] = 1;
   out_153850035989543806[45] = 0;
   out_153850035989543806[46] = 0;
   out_153850035989543806[47] = 0;
   out_153850035989543806[48] = 0;
   out_153850035989543806[49] = 0;
   out_153850035989543806[50] = 0;
   out_153850035989543806[51] = 0;
   out_153850035989543806[52] = 0;
   out_153850035989543806[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_7903346755016164896) {
  err_fun(nom_x, delta_x, out_7903346755016164896);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_6715046022658457181) {
  inv_err_fun(nom_x, true_x, out_6715046022658457181);
}
void pose_H_mod_fun(double *state, double *out_2482477466230203495) {
  H_mod_fun(state, out_2482477466230203495);
}
void pose_f_fun(double *state, double dt, double *out_6111875696452436231) {
  f_fun(state,  dt, out_6111875696452436231);
}
void pose_F_fun(double *state, double dt, double *out_1710485008141393867) {
  F_fun(state,  dt, out_1710485008141393867);
}
void pose_h_4(double *state, double *unused, double *out_3495588722712777571) {
  h_4(state, unused, out_3495588722712777571);
}
void pose_H_4(double *state, double *unused, double *out_3809390820349940723) {
  H_4(state, unused, out_3809390820349940723);
}
void pose_h_10(double *state, double *unused, double *out_6014912245565201652) {
  h_10(state, unused, out_6014912245565201652);
}
void pose_H_10(double *state, double *unused, double *out_8130427277184084409) {
  H_10(state, unused, out_8130427277184084409);
}
void pose_h_13(double *state, double *unused, double *out_8708295660516134750) {
  h_13(state, unused, out_8708295660516134750);
}
void pose_H_13(double *state, double *unused, double *out_597116995017607922) {
  H_13(state, unused, out_597116995017607922);
}
void pose_h_14(double *state, double *unused, double *out_6170884841742085617) {
  h_14(state, unused, out_6170884841742085617);
}
void pose_H_14(double *state, double *unused, double *out_153850035989543806) {
  H_14(state, unused, out_153850035989543806);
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
