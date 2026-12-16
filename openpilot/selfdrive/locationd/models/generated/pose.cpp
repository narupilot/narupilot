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
void err_fun(double *nom_x, double *delta_x, double *out_7127223549108107455) {
   out_7127223549108107455[0] = delta_x[0] + nom_x[0];
   out_7127223549108107455[1] = delta_x[1] + nom_x[1];
   out_7127223549108107455[2] = delta_x[2] + nom_x[2];
   out_7127223549108107455[3] = delta_x[3] + nom_x[3];
   out_7127223549108107455[4] = delta_x[4] + nom_x[4];
   out_7127223549108107455[5] = delta_x[5] + nom_x[5];
   out_7127223549108107455[6] = delta_x[6] + nom_x[6];
   out_7127223549108107455[7] = delta_x[7] + nom_x[7];
   out_7127223549108107455[8] = delta_x[8] + nom_x[8];
   out_7127223549108107455[9] = delta_x[9] + nom_x[9];
   out_7127223549108107455[10] = delta_x[10] + nom_x[10];
   out_7127223549108107455[11] = delta_x[11] + nom_x[11];
   out_7127223549108107455[12] = delta_x[12] + nom_x[12];
   out_7127223549108107455[13] = delta_x[13] + nom_x[13];
   out_7127223549108107455[14] = delta_x[14] + nom_x[14];
   out_7127223549108107455[15] = delta_x[15] + nom_x[15];
   out_7127223549108107455[16] = delta_x[16] + nom_x[16];
   out_7127223549108107455[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_6886611298692944914) {
   out_6886611298692944914[0] = -nom_x[0] + true_x[0];
   out_6886611298692944914[1] = -nom_x[1] + true_x[1];
   out_6886611298692944914[2] = -nom_x[2] + true_x[2];
   out_6886611298692944914[3] = -nom_x[3] + true_x[3];
   out_6886611298692944914[4] = -nom_x[4] + true_x[4];
   out_6886611298692944914[5] = -nom_x[5] + true_x[5];
   out_6886611298692944914[6] = -nom_x[6] + true_x[6];
   out_6886611298692944914[7] = -nom_x[7] + true_x[7];
   out_6886611298692944914[8] = -nom_x[8] + true_x[8];
   out_6886611298692944914[9] = -nom_x[9] + true_x[9];
   out_6886611298692944914[10] = -nom_x[10] + true_x[10];
   out_6886611298692944914[11] = -nom_x[11] + true_x[11];
   out_6886611298692944914[12] = -nom_x[12] + true_x[12];
   out_6886611298692944914[13] = -nom_x[13] + true_x[13];
   out_6886611298692944914[14] = -nom_x[14] + true_x[14];
   out_6886611298692944914[15] = -nom_x[15] + true_x[15];
   out_6886611298692944914[16] = -nom_x[16] + true_x[16];
   out_6886611298692944914[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_7485295890266503584) {
   out_7485295890266503584[0] = 1.0;
   out_7485295890266503584[1] = 0.0;
   out_7485295890266503584[2] = 0.0;
   out_7485295890266503584[3] = 0.0;
   out_7485295890266503584[4] = 0.0;
   out_7485295890266503584[5] = 0.0;
   out_7485295890266503584[6] = 0.0;
   out_7485295890266503584[7] = 0.0;
   out_7485295890266503584[8] = 0.0;
   out_7485295890266503584[9] = 0.0;
   out_7485295890266503584[10] = 0.0;
   out_7485295890266503584[11] = 0.0;
   out_7485295890266503584[12] = 0.0;
   out_7485295890266503584[13] = 0.0;
   out_7485295890266503584[14] = 0.0;
   out_7485295890266503584[15] = 0.0;
   out_7485295890266503584[16] = 0.0;
   out_7485295890266503584[17] = 0.0;
   out_7485295890266503584[18] = 0.0;
   out_7485295890266503584[19] = 1.0;
   out_7485295890266503584[20] = 0.0;
   out_7485295890266503584[21] = 0.0;
   out_7485295890266503584[22] = 0.0;
   out_7485295890266503584[23] = 0.0;
   out_7485295890266503584[24] = 0.0;
   out_7485295890266503584[25] = 0.0;
   out_7485295890266503584[26] = 0.0;
   out_7485295890266503584[27] = 0.0;
   out_7485295890266503584[28] = 0.0;
   out_7485295890266503584[29] = 0.0;
   out_7485295890266503584[30] = 0.0;
   out_7485295890266503584[31] = 0.0;
   out_7485295890266503584[32] = 0.0;
   out_7485295890266503584[33] = 0.0;
   out_7485295890266503584[34] = 0.0;
   out_7485295890266503584[35] = 0.0;
   out_7485295890266503584[36] = 0.0;
   out_7485295890266503584[37] = 0.0;
   out_7485295890266503584[38] = 1.0;
   out_7485295890266503584[39] = 0.0;
   out_7485295890266503584[40] = 0.0;
   out_7485295890266503584[41] = 0.0;
   out_7485295890266503584[42] = 0.0;
   out_7485295890266503584[43] = 0.0;
   out_7485295890266503584[44] = 0.0;
   out_7485295890266503584[45] = 0.0;
   out_7485295890266503584[46] = 0.0;
   out_7485295890266503584[47] = 0.0;
   out_7485295890266503584[48] = 0.0;
   out_7485295890266503584[49] = 0.0;
   out_7485295890266503584[50] = 0.0;
   out_7485295890266503584[51] = 0.0;
   out_7485295890266503584[52] = 0.0;
   out_7485295890266503584[53] = 0.0;
   out_7485295890266503584[54] = 0.0;
   out_7485295890266503584[55] = 0.0;
   out_7485295890266503584[56] = 0.0;
   out_7485295890266503584[57] = 1.0;
   out_7485295890266503584[58] = 0.0;
   out_7485295890266503584[59] = 0.0;
   out_7485295890266503584[60] = 0.0;
   out_7485295890266503584[61] = 0.0;
   out_7485295890266503584[62] = 0.0;
   out_7485295890266503584[63] = 0.0;
   out_7485295890266503584[64] = 0.0;
   out_7485295890266503584[65] = 0.0;
   out_7485295890266503584[66] = 0.0;
   out_7485295890266503584[67] = 0.0;
   out_7485295890266503584[68] = 0.0;
   out_7485295890266503584[69] = 0.0;
   out_7485295890266503584[70] = 0.0;
   out_7485295890266503584[71] = 0.0;
   out_7485295890266503584[72] = 0.0;
   out_7485295890266503584[73] = 0.0;
   out_7485295890266503584[74] = 0.0;
   out_7485295890266503584[75] = 0.0;
   out_7485295890266503584[76] = 1.0;
   out_7485295890266503584[77] = 0.0;
   out_7485295890266503584[78] = 0.0;
   out_7485295890266503584[79] = 0.0;
   out_7485295890266503584[80] = 0.0;
   out_7485295890266503584[81] = 0.0;
   out_7485295890266503584[82] = 0.0;
   out_7485295890266503584[83] = 0.0;
   out_7485295890266503584[84] = 0.0;
   out_7485295890266503584[85] = 0.0;
   out_7485295890266503584[86] = 0.0;
   out_7485295890266503584[87] = 0.0;
   out_7485295890266503584[88] = 0.0;
   out_7485295890266503584[89] = 0.0;
   out_7485295890266503584[90] = 0.0;
   out_7485295890266503584[91] = 0.0;
   out_7485295890266503584[92] = 0.0;
   out_7485295890266503584[93] = 0.0;
   out_7485295890266503584[94] = 0.0;
   out_7485295890266503584[95] = 1.0;
   out_7485295890266503584[96] = 0.0;
   out_7485295890266503584[97] = 0.0;
   out_7485295890266503584[98] = 0.0;
   out_7485295890266503584[99] = 0.0;
   out_7485295890266503584[100] = 0.0;
   out_7485295890266503584[101] = 0.0;
   out_7485295890266503584[102] = 0.0;
   out_7485295890266503584[103] = 0.0;
   out_7485295890266503584[104] = 0.0;
   out_7485295890266503584[105] = 0.0;
   out_7485295890266503584[106] = 0.0;
   out_7485295890266503584[107] = 0.0;
   out_7485295890266503584[108] = 0.0;
   out_7485295890266503584[109] = 0.0;
   out_7485295890266503584[110] = 0.0;
   out_7485295890266503584[111] = 0.0;
   out_7485295890266503584[112] = 0.0;
   out_7485295890266503584[113] = 0.0;
   out_7485295890266503584[114] = 1.0;
   out_7485295890266503584[115] = 0.0;
   out_7485295890266503584[116] = 0.0;
   out_7485295890266503584[117] = 0.0;
   out_7485295890266503584[118] = 0.0;
   out_7485295890266503584[119] = 0.0;
   out_7485295890266503584[120] = 0.0;
   out_7485295890266503584[121] = 0.0;
   out_7485295890266503584[122] = 0.0;
   out_7485295890266503584[123] = 0.0;
   out_7485295890266503584[124] = 0.0;
   out_7485295890266503584[125] = 0.0;
   out_7485295890266503584[126] = 0.0;
   out_7485295890266503584[127] = 0.0;
   out_7485295890266503584[128] = 0.0;
   out_7485295890266503584[129] = 0.0;
   out_7485295890266503584[130] = 0.0;
   out_7485295890266503584[131] = 0.0;
   out_7485295890266503584[132] = 0.0;
   out_7485295890266503584[133] = 1.0;
   out_7485295890266503584[134] = 0.0;
   out_7485295890266503584[135] = 0.0;
   out_7485295890266503584[136] = 0.0;
   out_7485295890266503584[137] = 0.0;
   out_7485295890266503584[138] = 0.0;
   out_7485295890266503584[139] = 0.0;
   out_7485295890266503584[140] = 0.0;
   out_7485295890266503584[141] = 0.0;
   out_7485295890266503584[142] = 0.0;
   out_7485295890266503584[143] = 0.0;
   out_7485295890266503584[144] = 0.0;
   out_7485295890266503584[145] = 0.0;
   out_7485295890266503584[146] = 0.0;
   out_7485295890266503584[147] = 0.0;
   out_7485295890266503584[148] = 0.0;
   out_7485295890266503584[149] = 0.0;
   out_7485295890266503584[150] = 0.0;
   out_7485295890266503584[151] = 0.0;
   out_7485295890266503584[152] = 1.0;
   out_7485295890266503584[153] = 0.0;
   out_7485295890266503584[154] = 0.0;
   out_7485295890266503584[155] = 0.0;
   out_7485295890266503584[156] = 0.0;
   out_7485295890266503584[157] = 0.0;
   out_7485295890266503584[158] = 0.0;
   out_7485295890266503584[159] = 0.0;
   out_7485295890266503584[160] = 0.0;
   out_7485295890266503584[161] = 0.0;
   out_7485295890266503584[162] = 0.0;
   out_7485295890266503584[163] = 0.0;
   out_7485295890266503584[164] = 0.0;
   out_7485295890266503584[165] = 0.0;
   out_7485295890266503584[166] = 0.0;
   out_7485295890266503584[167] = 0.0;
   out_7485295890266503584[168] = 0.0;
   out_7485295890266503584[169] = 0.0;
   out_7485295890266503584[170] = 0.0;
   out_7485295890266503584[171] = 1.0;
   out_7485295890266503584[172] = 0.0;
   out_7485295890266503584[173] = 0.0;
   out_7485295890266503584[174] = 0.0;
   out_7485295890266503584[175] = 0.0;
   out_7485295890266503584[176] = 0.0;
   out_7485295890266503584[177] = 0.0;
   out_7485295890266503584[178] = 0.0;
   out_7485295890266503584[179] = 0.0;
   out_7485295890266503584[180] = 0.0;
   out_7485295890266503584[181] = 0.0;
   out_7485295890266503584[182] = 0.0;
   out_7485295890266503584[183] = 0.0;
   out_7485295890266503584[184] = 0.0;
   out_7485295890266503584[185] = 0.0;
   out_7485295890266503584[186] = 0.0;
   out_7485295890266503584[187] = 0.0;
   out_7485295890266503584[188] = 0.0;
   out_7485295890266503584[189] = 0.0;
   out_7485295890266503584[190] = 1.0;
   out_7485295890266503584[191] = 0.0;
   out_7485295890266503584[192] = 0.0;
   out_7485295890266503584[193] = 0.0;
   out_7485295890266503584[194] = 0.0;
   out_7485295890266503584[195] = 0.0;
   out_7485295890266503584[196] = 0.0;
   out_7485295890266503584[197] = 0.0;
   out_7485295890266503584[198] = 0.0;
   out_7485295890266503584[199] = 0.0;
   out_7485295890266503584[200] = 0.0;
   out_7485295890266503584[201] = 0.0;
   out_7485295890266503584[202] = 0.0;
   out_7485295890266503584[203] = 0.0;
   out_7485295890266503584[204] = 0.0;
   out_7485295890266503584[205] = 0.0;
   out_7485295890266503584[206] = 0.0;
   out_7485295890266503584[207] = 0.0;
   out_7485295890266503584[208] = 0.0;
   out_7485295890266503584[209] = 1.0;
   out_7485295890266503584[210] = 0.0;
   out_7485295890266503584[211] = 0.0;
   out_7485295890266503584[212] = 0.0;
   out_7485295890266503584[213] = 0.0;
   out_7485295890266503584[214] = 0.0;
   out_7485295890266503584[215] = 0.0;
   out_7485295890266503584[216] = 0.0;
   out_7485295890266503584[217] = 0.0;
   out_7485295890266503584[218] = 0.0;
   out_7485295890266503584[219] = 0.0;
   out_7485295890266503584[220] = 0.0;
   out_7485295890266503584[221] = 0.0;
   out_7485295890266503584[222] = 0.0;
   out_7485295890266503584[223] = 0.0;
   out_7485295890266503584[224] = 0.0;
   out_7485295890266503584[225] = 0.0;
   out_7485295890266503584[226] = 0.0;
   out_7485295890266503584[227] = 0.0;
   out_7485295890266503584[228] = 1.0;
   out_7485295890266503584[229] = 0.0;
   out_7485295890266503584[230] = 0.0;
   out_7485295890266503584[231] = 0.0;
   out_7485295890266503584[232] = 0.0;
   out_7485295890266503584[233] = 0.0;
   out_7485295890266503584[234] = 0.0;
   out_7485295890266503584[235] = 0.0;
   out_7485295890266503584[236] = 0.0;
   out_7485295890266503584[237] = 0.0;
   out_7485295890266503584[238] = 0.0;
   out_7485295890266503584[239] = 0.0;
   out_7485295890266503584[240] = 0.0;
   out_7485295890266503584[241] = 0.0;
   out_7485295890266503584[242] = 0.0;
   out_7485295890266503584[243] = 0.0;
   out_7485295890266503584[244] = 0.0;
   out_7485295890266503584[245] = 0.0;
   out_7485295890266503584[246] = 0.0;
   out_7485295890266503584[247] = 1.0;
   out_7485295890266503584[248] = 0.0;
   out_7485295890266503584[249] = 0.0;
   out_7485295890266503584[250] = 0.0;
   out_7485295890266503584[251] = 0.0;
   out_7485295890266503584[252] = 0.0;
   out_7485295890266503584[253] = 0.0;
   out_7485295890266503584[254] = 0.0;
   out_7485295890266503584[255] = 0.0;
   out_7485295890266503584[256] = 0.0;
   out_7485295890266503584[257] = 0.0;
   out_7485295890266503584[258] = 0.0;
   out_7485295890266503584[259] = 0.0;
   out_7485295890266503584[260] = 0.0;
   out_7485295890266503584[261] = 0.0;
   out_7485295890266503584[262] = 0.0;
   out_7485295890266503584[263] = 0.0;
   out_7485295890266503584[264] = 0.0;
   out_7485295890266503584[265] = 0.0;
   out_7485295890266503584[266] = 1.0;
   out_7485295890266503584[267] = 0.0;
   out_7485295890266503584[268] = 0.0;
   out_7485295890266503584[269] = 0.0;
   out_7485295890266503584[270] = 0.0;
   out_7485295890266503584[271] = 0.0;
   out_7485295890266503584[272] = 0.0;
   out_7485295890266503584[273] = 0.0;
   out_7485295890266503584[274] = 0.0;
   out_7485295890266503584[275] = 0.0;
   out_7485295890266503584[276] = 0.0;
   out_7485295890266503584[277] = 0.0;
   out_7485295890266503584[278] = 0.0;
   out_7485295890266503584[279] = 0.0;
   out_7485295890266503584[280] = 0.0;
   out_7485295890266503584[281] = 0.0;
   out_7485295890266503584[282] = 0.0;
   out_7485295890266503584[283] = 0.0;
   out_7485295890266503584[284] = 0.0;
   out_7485295890266503584[285] = 1.0;
   out_7485295890266503584[286] = 0.0;
   out_7485295890266503584[287] = 0.0;
   out_7485295890266503584[288] = 0.0;
   out_7485295890266503584[289] = 0.0;
   out_7485295890266503584[290] = 0.0;
   out_7485295890266503584[291] = 0.0;
   out_7485295890266503584[292] = 0.0;
   out_7485295890266503584[293] = 0.0;
   out_7485295890266503584[294] = 0.0;
   out_7485295890266503584[295] = 0.0;
   out_7485295890266503584[296] = 0.0;
   out_7485295890266503584[297] = 0.0;
   out_7485295890266503584[298] = 0.0;
   out_7485295890266503584[299] = 0.0;
   out_7485295890266503584[300] = 0.0;
   out_7485295890266503584[301] = 0.0;
   out_7485295890266503584[302] = 0.0;
   out_7485295890266503584[303] = 0.0;
   out_7485295890266503584[304] = 1.0;
   out_7485295890266503584[305] = 0.0;
   out_7485295890266503584[306] = 0.0;
   out_7485295890266503584[307] = 0.0;
   out_7485295890266503584[308] = 0.0;
   out_7485295890266503584[309] = 0.0;
   out_7485295890266503584[310] = 0.0;
   out_7485295890266503584[311] = 0.0;
   out_7485295890266503584[312] = 0.0;
   out_7485295890266503584[313] = 0.0;
   out_7485295890266503584[314] = 0.0;
   out_7485295890266503584[315] = 0.0;
   out_7485295890266503584[316] = 0.0;
   out_7485295890266503584[317] = 0.0;
   out_7485295890266503584[318] = 0.0;
   out_7485295890266503584[319] = 0.0;
   out_7485295890266503584[320] = 0.0;
   out_7485295890266503584[321] = 0.0;
   out_7485295890266503584[322] = 0.0;
   out_7485295890266503584[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_4665036107216725204) {
   out_4665036107216725204[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_4665036107216725204[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_4665036107216725204[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_4665036107216725204[3] = dt*state[12] + state[3];
   out_4665036107216725204[4] = dt*state[13] + state[4];
   out_4665036107216725204[5] = dt*state[14] + state[5];
   out_4665036107216725204[6] = state[6];
   out_4665036107216725204[7] = state[7];
   out_4665036107216725204[8] = state[8];
   out_4665036107216725204[9] = state[9];
   out_4665036107216725204[10] = state[10];
   out_4665036107216725204[11] = state[11];
   out_4665036107216725204[12] = state[12];
   out_4665036107216725204[13] = state[13];
   out_4665036107216725204[14] = state[14];
   out_4665036107216725204[15] = state[15];
   out_4665036107216725204[16] = state[16];
   out_4665036107216725204[17] = state[17];
}
void F_fun(double *state, double dt, double *out_5283368177882046741) {
   out_5283368177882046741[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_5283368177882046741[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_5283368177882046741[2] = 0;
   out_5283368177882046741[3] = 0;
   out_5283368177882046741[4] = 0;
   out_5283368177882046741[5] = 0;
   out_5283368177882046741[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_5283368177882046741[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_5283368177882046741[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_5283368177882046741[9] = 0;
   out_5283368177882046741[10] = 0;
   out_5283368177882046741[11] = 0;
   out_5283368177882046741[12] = 0;
   out_5283368177882046741[13] = 0;
   out_5283368177882046741[14] = 0;
   out_5283368177882046741[15] = 0;
   out_5283368177882046741[16] = 0;
   out_5283368177882046741[17] = 0;
   out_5283368177882046741[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_5283368177882046741[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_5283368177882046741[20] = 0;
   out_5283368177882046741[21] = 0;
   out_5283368177882046741[22] = 0;
   out_5283368177882046741[23] = 0;
   out_5283368177882046741[24] = 0;
   out_5283368177882046741[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_5283368177882046741[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_5283368177882046741[27] = 0;
   out_5283368177882046741[28] = 0;
   out_5283368177882046741[29] = 0;
   out_5283368177882046741[30] = 0;
   out_5283368177882046741[31] = 0;
   out_5283368177882046741[32] = 0;
   out_5283368177882046741[33] = 0;
   out_5283368177882046741[34] = 0;
   out_5283368177882046741[35] = 0;
   out_5283368177882046741[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_5283368177882046741[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_5283368177882046741[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_5283368177882046741[39] = 0;
   out_5283368177882046741[40] = 0;
   out_5283368177882046741[41] = 0;
   out_5283368177882046741[42] = 0;
   out_5283368177882046741[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_5283368177882046741[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_5283368177882046741[45] = 0;
   out_5283368177882046741[46] = 0;
   out_5283368177882046741[47] = 0;
   out_5283368177882046741[48] = 0;
   out_5283368177882046741[49] = 0;
   out_5283368177882046741[50] = 0;
   out_5283368177882046741[51] = 0;
   out_5283368177882046741[52] = 0;
   out_5283368177882046741[53] = 0;
   out_5283368177882046741[54] = 0;
   out_5283368177882046741[55] = 0;
   out_5283368177882046741[56] = 0;
   out_5283368177882046741[57] = 1;
   out_5283368177882046741[58] = 0;
   out_5283368177882046741[59] = 0;
   out_5283368177882046741[60] = 0;
   out_5283368177882046741[61] = 0;
   out_5283368177882046741[62] = 0;
   out_5283368177882046741[63] = 0;
   out_5283368177882046741[64] = 0;
   out_5283368177882046741[65] = 0;
   out_5283368177882046741[66] = dt;
   out_5283368177882046741[67] = 0;
   out_5283368177882046741[68] = 0;
   out_5283368177882046741[69] = 0;
   out_5283368177882046741[70] = 0;
   out_5283368177882046741[71] = 0;
   out_5283368177882046741[72] = 0;
   out_5283368177882046741[73] = 0;
   out_5283368177882046741[74] = 0;
   out_5283368177882046741[75] = 0;
   out_5283368177882046741[76] = 1;
   out_5283368177882046741[77] = 0;
   out_5283368177882046741[78] = 0;
   out_5283368177882046741[79] = 0;
   out_5283368177882046741[80] = 0;
   out_5283368177882046741[81] = 0;
   out_5283368177882046741[82] = 0;
   out_5283368177882046741[83] = 0;
   out_5283368177882046741[84] = 0;
   out_5283368177882046741[85] = dt;
   out_5283368177882046741[86] = 0;
   out_5283368177882046741[87] = 0;
   out_5283368177882046741[88] = 0;
   out_5283368177882046741[89] = 0;
   out_5283368177882046741[90] = 0;
   out_5283368177882046741[91] = 0;
   out_5283368177882046741[92] = 0;
   out_5283368177882046741[93] = 0;
   out_5283368177882046741[94] = 0;
   out_5283368177882046741[95] = 1;
   out_5283368177882046741[96] = 0;
   out_5283368177882046741[97] = 0;
   out_5283368177882046741[98] = 0;
   out_5283368177882046741[99] = 0;
   out_5283368177882046741[100] = 0;
   out_5283368177882046741[101] = 0;
   out_5283368177882046741[102] = 0;
   out_5283368177882046741[103] = 0;
   out_5283368177882046741[104] = dt;
   out_5283368177882046741[105] = 0;
   out_5283368177882046741[106] = 0;
   out_5283368177882046741[107] = 0;
   out_5283368177882046741[108] = 0;
   out_5283368177882046741[109] = 0;
   out_5283368177882046741[110] = 0;
   out_5283368177882046741[111] = 0;
   out_5283368177882046741[112] = 0;
   out_5283368177882046741[113] = 0;
   out_5283368177882046741[114] = 1;
   out_5283368177882046741[115] = 0;
   out_5283368177882046741[116] = 0;
   out_5283368177882046741[117] = 0;
   out_5283368177882046741[118] = 0;
   out_5283368177882046741[119] = 0;
   out_5283368177882046741[120] = 0;
   out_5283368177882046741[121] = 0;
   out_5283368177882046741[122] = 0;
   out_5283368177882046741[123] = 0;
   out_5283368177882046741[124] = 0;
   out_5283368177882046741[125] = 0;
   out_5283368177882046741[126] = 0;
   out_5283368177882046741[127] = 0;
   out_5283368177882046741[128] = 0;
   out_5283368177882046741[129] = 0;
   out_5283368177882046741[130] = 0;
   out_5283368177882046741[131] = 0;
   out_5283368177882046741[132] = 0;
   out_5283368177882046741[133] = 1;
   out_5283368177882046741[134] = 0;
   out_5283368177882046741[135] = 0;
   out_5283368177882046741[136] = 0;
   out_5283368177882046741[137] = 0;
   out_5283368177882046741[138] = 0;
   out_5283368177882046741[139] = 0;
   out_5283368177882046741[140] = 0;
   out_5283368177882046741[141] = 0;
   out_5283368177882046741[142] = 0;
   out_5283368177882046741[143] = 0;
   out_5283368177882046741[144] = 0;
   out_5283368177882046741[145] = 0;
   out_5283368177882046741[146] = 0;
   out_5283368177882046741[147] = 0;
   out_5283368177882046741[148] = 0;
   out_5283368177882046741[149] = 0;
   out_5283368177882046741[150] = 0;
   out_5283368177882046741[151] = 0;
   out_5283368177882046741[152] = 1;
   out_5283368177882046741[153] = 0;
   out_5283368177882046741[154] = 0;
   out_5283368177882046741[155] = 0;
   out_5283368177882046741[156] = 0;
   out_5283368177882046741[157] = 0;
   out_5283368177882046741[158] = 0;
   out_5283368177882046741[159] = 0;
   out_5283368177882046741[160] = 0;
   out_5283368177882046741[161] = 0;
   out_5283368177882046741[162] = 0;
   out_5283368177882046741[163] = 0;
   out_5283368177882046741[164] = 0;
   out_5283368177882046741[165] = 0;
   out_5283368177882046741[166] = 0;
   out_5283368177882046741[167] = 0;
   out_5283368177882046741[168] = 0;
   out_5283368177882046741[169] = 0;
   out_5283368177882046741[170] = 0;
   out_5283368177882046741[171] = 1;
   out_5283368177882046741[172] = 0;
   out_5283368177882046741[173] = 0;
   out_5283368177882046741[174] = 0;
   out_5283368177882046741[175] = 0;
   out_5283368177882046741[176] = 0;
   out_5283368177882046741[177] = 0;
   out_5283368177882046741[178] = 0;
   out_5283368177882046741[179] = 0;
   out_5283368177882046741[180] = 0;
   out_5283368177882046741[181] = 0;
   out_5283368177882046741[182] = 0;
   out_5283368177882046741[183] = 0;
   out_5283368177882046741[184] = 0;
   out_5283368177882046741[185] = 0;
   out_5283368177882046741[186] = 0;
   out_5283368177882046741[187] = 0;
   out_5283368177882046741[188] = 0;
   out_5283368177882046741[189] = 0;
   out_5283368177882046741[190] = 1;
   out_5283368177882046741[191] = 0;
   out_5283368177882046741[192] = 0;
   out_5283368177882046741[193] = 0;
   out_5283368177882046741[194] = 0;
   out_5283368177882046741[195] = 0;
   out_5283368177882046741[196] = 0;
   out_5283368177882046741[197] = 0;
   out_5283368177882046741[198] = 0;
   out_5283368177882046741[199] = 0;
   out_5283368177882046741[200] = 0;
   out_5283368177882046741[201] = 0;
   out_5283368177882046741[202] = 0;
   out_5283368177882046741[203] = 0;
   out_5283368177882046741[204] = 0;
   out_5283368177882046741[205] = 0;
   out_5283368177882046741[206] = 0;
   out_5283368177882046741[207] = 0;
   out_5283368177882046741[208] = 0;
   out_5283368177882046741[209] = 1;
   out_5283368177882046741[210] = 0;
   out_5283368177882046741[211] = 0;
   out_5283368177882046741[212] = 0;
   out_5283368177882046741[213] = 0;
   out_5283368177882046741[214] = 0;
   out_5283368177882046741[215] = 0;
   out_5283368177882046741[216] = 0;
   out_5283368177882046741[217] = 0;
   out_5283368177882046741[218] = 0;
   out_5283368177882046741[219] = 0;
   out_5283368177882046741[220] = 0;
   out_5283368177882046741[221] = 0;
   out_5283368177882046741[222] = 0;
   out_5283368177882046741[223] = 0;
   out_5283368177882046741[224] = 0;
   out_5283368177882046741[225] = 0;
   out_5283368177882046741[226] = 0;
   out_5283368177882046741[227] = 0;
   out_5283368177882046741[228] = 1;
   out_5283368177882046741[229] = 0;
   out_5283368177882046741[230] = 0;
   out_5283368177882046741[231] = 0;
   out_5283368177882046741[232] = 0;
   out_5283368177882046741[233] = 0;
   out_5283368177882046741[234] = 0;
   out_5283368177882046741[235] = 0;
   out_5283368177882046741[236] = 0;
   out_5283368177882046741[237] = 0;
   out_5283368177882046741[238] = 0;
   out_5283368177882046741[239] = 0;
   out_5283368177882046741[240] = 0;
   out_5283368177882046741[241] = 0;
   out_5283368177882046741[242] = 0;
   out_5283368177882046741[243] = 0;
   out_5283368177882046741[244] = 0;
   out_5283368177882046741[245] = 0;
   out_5283368177882046741[246] = 0;
   out_5283368177882046741[247] = 1;
   out_5283368177882046741[248] = 0;
   out_5283368177882046741[249] = 0;
   out_5283368177882046741[250] = 0;
   out_5283368177882046741[251] = 0;
   out_5283368177882046741[252] = 0;
   out_5283368177882046741[253] = 0;
   out_5283368177882046741[254] = 0;
   out_5283368177882046741[255] = 0;
   out_5283368177882046741[256] = 0;
   out_5283368177882046741[257] = 0;
   out_5283368177882046741[258] = 0;
   out_5283368177882046741[259] = 0;
   out_5283368177882046741[260] = 0;
   out_5283368177882046741[261] = 0;
   out_5283368177882046741[262] = 0;
   out_5283368177882046741[263] = 0;
   out_5283368177882046741[264] = 0;
   out_5283368177882046741[265] = 0;
   out_5283368177882046741[266] = 1;
   out_5283368177882046741[267] = 0;
   out_5283368177882046741[268] = 0;
   out_5283368177882046741[269] = 0;
   out_5283368177882046741[270] = 0;
   out_5283368177882046741[271] = 0;
   out_5283368177882046741[272] = 0;
   out_5283368177882046741[273] = 0;
   out_5283368177882046741[274] = 0;
   out_5283368177882046741[275] = 0;
   out_5283368177882046741[276] = 0;
   out_5283368177882046741[277] = 0;
   out_5283368177882046741[278] = 0;
   out_5283368177882046741[279] = 0;
   out_5283368177882046741[280] = 0;
   out_5283368177882046741[281] = 0;
   out_5283368177882046741[282] = 0;
   out_5283368177882046741[283] = 0;
   out_5283368177882046741[284] = 0;
   out_5283368177882046741[285] = 1;
   out_5283368177882046741[286] = 0;
   out_5283368177882046741[287] = 0;
   out_5283368177882046741[288] = 0;
   out_5283368177882046741[289] = 0;
   out_5283368177882046741[290] = 0;
   out_5283368177882046741[291] = 0;
   out_5283368177882046741[292] = 0;
   out_5283368177882046741[293] = 0;
   out_5283368177882046741[294] = 0;
   out_5283368177882046741[295] = 0;
   out_5283368177882046741[296] = 0;
   out_5283368177882046741[297] = 0;
   out_5283368177882046741[298] = 0;
   out_5283368177882046741[299] = 0;
   out_5283368177882046741[300] = 0;
   out_5283368177882046741[301] = 0;
   out_5283368177882046741[302] = 0;
   out_5283368177882046741[303] = 0;
   out_5283368177882046741[304] = 1;
   out_5283368177882046741[305] = 0;
   out_5283368177882046741[306] = 0;
   out_5283368177882046741[307] = 0;
   out_5283368177882046741[308] = 0;
   out_5283368177882046741[309] = 0;
   out_5283368177882046741[310] = 0;
   out_5283368177882046741[311] = 0;
   out_5283368177882046741[312] = 0;
   out_5283368177882046741[313] = 0;
   out_5283368177882046741[314] = 0;
   out_5283368177882046741[315] = 0;
   out_5283368177882046741[316] = 0;
   out_5283368177882046741[317] = 0;
   out_5283368177882046741[318] = 0;
   out_5283368177882046741[319] = 0;
   out_5283368177882046741[320] = 0;
   out_5283368177882046741[321] = 0;
   out_5283368177882046741[322] = 0;
   out_5283368177882046741[323] = 1;
}
void h_4(double *state, double *unused, double *out_3836760809185555226) {
   out_3836760809185555226[0] = state[6] + state[9];
   out_3836760809185555226[1] = state[7] + state[10];
   out_3836760809185555226[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_1637214083514544863) {
   out_1637214083514544863[0] = 0;
   out_1637214083514544863[1] = 0;
   out_1637214083514544863[2] = 0;
   out_1637214083514544863[3] = 0;
   out_1637214083514544863[4] = 0;
   out_1637214083514544863[5] = 0;
   out_1637214083514544863[6] = 1;
   out_1637214083514544863[7] = 0;
   out_1637214083514544863[8] = 0;
   out_1637214083514544863[9] = 1;
   out_1637214083514544863[10] = 0;
   out_1637214083514544863[11] = 0;
   out_1637214083514544863[12] = 0;
   out_1637214083514544863[13] = 0;
   out_1637214083514544863[14] = 0;
   out_1637214083514544863[15] = 0;
   out_1637214083514544863[16] = 0;
   out_1637214083514544863[17] = 0;
   out_1637214083514544863[18] = 0;
   out_1637214083514544863[19] = 0;
   out_1637214083514544863[20] = 0;
   out_1637214083514544863[21] = 0;
   out_1637214083514544863[22] = 0;
   out_1637214083514544863[23] = 0;
   out_1637214083514544863[24] = 0;
   out_1637214083514544863[25] = 1;
   out_1637214083514544863[26] = 0;
   out_1637214083514544863[27] = 0;
   out_1637214083514544863[28] = 1;
   out_1637214083514544863[29] = 0;
   out_1637214083514544863[30] = 0;
   out_1637214083514544863[31] = 0;
   out_1637214083514544863[32] = 0;
   out_1637214083514544863[33] = 0;
   out_1637214083514544863[34] = 0;
   out_1637214083514544863[35] = 0;
   out_1637214083514544863[36] = 0;
   out_1637214083514544863[37] = 0;
   out_1637214083514544863[38] = 0;
   out_1637214083514544863[39] = 0;
   out_1637214083514544863[40] = 0;
   out_1637214083514544863[41] = 0;
   out_1637214083514544863[42] = 0;
   out_1637214083514544863[43] = 0;
   out_1637214083514544863[44] = 1;
   out_1637214083514544863[45] = 0;
   out_1637214083514544863[46] = 0;
   out_1637214083514544863[47] = 1;
   out_1637214083514544863[48] = 0;
   out_1637214083514544863[49] = 0;
   out_1637214083514544863[50] = 0;
   out_1637214083514544863[51] = 0;
   out_1637214083514544863[52] = 0;
   out_1637214083514544863[53] = 0;
}
void h_10(double *state, double *unused, double *out_8145883059547437443) {
   out_8145883059547437443[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_8145883059547437443[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_8145883059547437443[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_7328903073300028279) {
   out_7328903073300028279[0] = 0;
   out_7328903073300028279[1] = 9.8100000000000005*cos(state[1]);
   out_7328903073300028279[2] = 0;
   out_7328903073300028279[3] = 0;
   out_7328903073300028279[4] = -state[8];
   out_7328903073300028279[5] = state[7];
   out_7328903073300028279[6] = 0;
   out_7328903073300028279[7] = state[5];
   out_7328903073300028279[8] = -state[4];
   out_7328903073300028279[9] = 0;
   out_7328903073300028279[10] = 0;
   out_7328903073300028279[11] = 0;
   out_7328903073300028279[12] = 1;
   out_7328903073300028279[13] = 0;
   out_7328903073300028279[14] = 0;
   out_7328903073300028279[15] = 1;
   out_7328903073300028279[16] = 0;
   out_7328903073300028279[17] = 0;
   out_7328903073300028279[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_7328903073300028279[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_7328903073300028279[20] = 0;
   out_7328903073300028279[21] = state[8];
   out_7328903073300028279[22] = 0;
   out_7328903073300028279[23] = -state[6];
   out_7328903073300028279[24] = -state[5];
   out_7328903073300028279[25] = 0;
   out_7328903073300028279[26] = state[3];
   out_7328903073300028279[27] = 0;
   out_7328903073300028279[28] = 0;
   out_7328903073300028279[29] = 0;
   out_7328903073300028279[30] = 0;
   out_7328903073300028279[31] = 1;
   out_7328903073300028279[32] = 0;
   out_7328903073300028279[33] = 0;
   out_7328903073300028279[34] = 1;
   out_7328903073300028279[35] = 0;
   out_7328903073300028279[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_7328903073300028279[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_7328903073300028279[38] = 0;
   out_7328903073300028279[39] = -state[7];
   out_7328903073300028279[40] = state[6];
   out_7328903073300028279[41] = 0;
   out_7328903073300028279[42] = state[4];
   out_7328903073300028279[43] = -state[3];
   out_7328903073300028279[44] = 0;
   out_7328903073300028279[45] = 0;
   out_7328903073300028279[46] = 0;
   out_7328903073300028279[47] = 0;
   out_7328903073300028279[48] = 0;
   out_7328903073300028279[49] = 0;
   out_7328903073300028279[50] = 1;
   out_7328903073300028279[51] = 0;
   out_7328903073300028279[52] = 0;
   out_7328903073300028279[53] = 1;
}
void h_13(double *state, double *unused, double *out_7956156380536800283) {
   out_7956156380536800283[0] = state[3];
   out_7956156380536800283[1] = state[4];
   out_7956156380536800283[2] = state[5];
}
void H_13(double *state, double *unused, double *out_4849487908846877664) {
   out_4849487908846877664[0] = 0;
   out_4849487908846877664[1] = 0;
   out_4849487908846877664[2] = 0;
   out_4849487908846877664[3] = 1;
   out_4849487908846877664[4] = 0;
   out_4849487908846877664[5] = 0;
   out_4849487908846877664[6] = 0;
   out_4849487908846877664[7] = 0;
   out_4849487908846877664[8] = 0;
   out_4849487908846877664[9] = 0;
   out_4849487908846877664[10] = 0;
   out_4849487908846877664[11] = 0;
   out_4849487908846877664[12] = 0;
   out_4849487908846877664[13] = 0;
   out_4849487908846877664[14] = 0;
   out_4849487908846877664[15] = 0;
   out_4849487908846877664[16] = 0;
   out_4849487908846877664[17] = 0;
   out_4849487908846877664[18] = 0;
   out_4849487908846877664[19] = 0;
   out_4849487908846877664[20] = 0;
   out_4849487908846877664[21] = 0;
   out_4849487908846877664[22] = 1;
   out_4849487908846877664[23] = 0;
   out_4849487908846877664[24] = 0;
   out_4849487908846877664[25] = 0;
   out_4849487908846877664[26] = 0;
   out_4849487908846877664[27] = 0;
   out_4849487908846877664[28] = 0;
   out_4849487908846877664[29] = 0;
   out_4849487908846877664[30] = 0;
   out_4849487908846877664[31] = 0;
   out_4849487908846877664[32] = 0;
   out_4849487908846877664[33] = 0;
   out_4849487908846877664[34] = 0;
   out_4849487908846877664[35] = 0;
   out_4849487908846877664[36] = 0;
   out_4849487908846877664[37] = 0;
   out_4849487908846877664[38] = 0;
   out_4849487908846877664[39] = 0;
   out_4849487908846877664[40] = 0;
   out_4849487908846877664[41] = 1;
   out_4849487908846877664[42] = 0;
   out_4849487908846877664[43] = 0;
   out_4849487908846877664[44] = 0;
   out_4849487908846877664[45] = 0;
   out_4849487908846877664[46] = 0;
   out_4849487908846877664[47] = 0;
   out_4849487908846877664[48] = 0;
   out_4849487908846877664[49] = 0;
   out_4849487908846877664[50] = 0;
   out_4849487908846877664[51] = 0;
   out_4849487908846877664[52] = 0;
   out_4849487908846877664[53] = 0;
}
void h_14(double *state, double *unused, double *out_1896178452111237841) {
   out_1896178452111237841[0] = state[6];
   out_1896178452111237841[1] = state[7];
   out_1896178452111237841[2] = state[8];
}
void H_14(double *state, double *unused, double *out_5600454939854029392) {
   out_5600454939854029392[0] = 0;
   out_5600454939854029392[1] = 0;
   out_5600454939854029392[2] = 0;
   out_5600454939854029392[3] = 0;
   out_5600454939854029392[4] = 0;
   out_5600454939854029392[5] = 0;
   out_5600454939854029392[6] = 1;
   out_5600454939854029392[7] = 0;
   out_5600454939854029392[8] = 0;
   out_5600454939854029392[9] = 0;
   out_5600454939854029392[10] = 0;
   out_5600454939854029392[11] = 0;
   out_5600454939854029392[12] = 0;
   out_5600454939854029392[13] = 0;
   out_5600454939854029392[14] = 0;
   out_5600454939854029392[15] = 0;
   out_5600454939854029392[16] = 0;
   out_5600454939854029392[17] = 0;
   out_5600454939854029392[18] = 0;
   out_5600454939854029392[19] = 0;
   out_5600454939854029392[20] = 0;
   out_5600454939854029392[21] = 0;
   out_5600454939854029392[22] = 0;
   out_5600454939854029392[23] = 0;
   out_5600454939854029392[24] = 0;
   out_5600454939854029392[25] = 1;
   out_5600454939854029392[26] = 0;
   out_5600454939854029392[27] = 0;
   out_5600454939854029392[28] = 0;
   out_5600454939854029392[29] = 0;
   out_5600454939854029392[30] = 0;
   out_5600454939854029392[31] = 0;
   out_5600454939854029392[32] = 0;
   out_5600454939854029392[33] = 0;
   out_5600454939854029392[34] = 0;
   out_5600454939854029392[35] = 0;
   out_5600454939854029392[36] = 0;
   out_5600454939854029392[37] = 0;
   out_5600454939854029392[38] = 0;
   out_5600454939854029392[39] = 0;
   out_5600454939854029392[40] = 0;
   out_5600454939854029392[41] = 0;
   out_5600454939854029392[42] = 0;
   out_5600454939854029392[43] = 0;
   out_5600454939854029392[44] = 1;
   out_5600454939854029392[45] = 0;
   out_5600454939854029392[46] = 0;
   out_5600454939854029392[47] = 0;
   out_5600454939854029392[48] = 0;
   out_5600454939854029392[49] = 0;
   out_5600454939854029392[50] = 0;
   out_5600454939854029392[51] = 0;
   out_5600454939854029392[52] = 0;
   out_5600454939854029392[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_7127223549108107455) {
  err_fun(nom_x, delta_x, out_7127223549108107455);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_6886611298692944914) {
  inv_err_fun(nom_x, true_x, out_6886611298692944914);
}
void pose_H_mod_fun(double *state, double *out_7485295890266503584) {
  H_mod_fun(state, out_7485295890266503584);
}
void pose_f_fun(double *state, double dt, double *out_4665036107216725204) {
  f_fun(state,  dt, out_4665036107216725204);
}
void pose_F_fun(double *state, double dt, double *out_5283368177882046741) {
  F_fun(state,  dt, out_5283368177882046741);
}
void pose_h_4(double *state, double *unused, double *out_3836760809185555226) {
  h_4(state, unused, out_3836760809185555226);
}
void pose_H_4(double *state, double *unused, double *out_1637214083514544863) {
  H_4(state, unused, out_1637214083514544863);
}
void pose_h_10(double *state, double *unused, double *out_8145883059547437443) {
  h_10(state, unused, out_8145883059547437443);
}
void pose_H_10(double *state, double *unused, double *out_7328903073300028279) {
  H_10(state, unused, out_7328903073300028279);
}
void pose_h_13(double *state, double *unused, double *out_7956156380536800283) {
  h_13(state, unused, out_7956156380536800283);
}
void pose_H_13(double *state, double *unused, double *out_4849487908846877664) {
  H_13(state, unused, out_4849487908846877664);
}
void pose_h_14(double *state, double *unused, double *out_1896178452111237841) {
  h_14(state, unused, out_1896178452111237841);
}
void pose_H_14(double *state, double *unused, double *out_5600454939854029392) {
  H_14(state, unused, out_5600454939854029392);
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
