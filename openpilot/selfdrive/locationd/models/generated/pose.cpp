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
void err_fun(double *nom_x, double *delta_x, double *out_1228029917312513661) {
   out_1228029917312513661[0] = delta_x[0] + nom_x[0];
   out_1228029917312513661[1] = delta_x[1] + nom_x[1];
   out_1228029917312513661[2] = delta_x[2] + nom_x[2];
   out_1228029917312513661[3] = delta_x[3] + nom_x[3];
   out_1228029917312513661[4] = delta_x[4] + nom_x[4];
   out_1228029917312513661[5] = delta_x[5] + nom_x[5];
   out_1228029917312513661[6] = delta_x[6] + nom_x[6];
   out_1228029917312513661[7] = delta_x[7] + nom_x[7];
   out_1228029917312513661[8] = delta_x[8] + nom_x[8];
   out_1228029917312513661[9] = delta_x[9] + nom_x[9];
   out_1228029917312513661[10] = delta_x[10] + nom_x[10];
   out_1228029917312513661[11] = delta_x[11] + nom_x[11];
   out_1228029917312513661[12] = delta_x[12] + nom_x[12];
   out_1228029917312513661[13] = delta_x[13] + nom_x[13];
   out_1228029917312513661[14] = delta_x[14] + nom_x[14];
   out_1228029917312513661[15] = delta_x[15] + nom_x[15];
   out_1228029917312513661[16] = delta_x[16] + nom_x[16];
   out_1228029917312513661[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_5797681368415840645) {
   out_5797681368415840645[0] = -nom_x[0] + true_x[0];
   out_5797681368415840645[1] = -nom_x[1] + true_x[1];
   out_5797681368415840645[2] = -nom_x[2] + true_x[2];
   out_5797681368415840645[3] = -nom_x[3] + true_x[3];
   out_5797681368415840645[4] = -nom_x[4] + true_x[4];
   out_5797681368415840645[5] = -nom_x[5] + true_x[5];
   out_5797681368415840645[6] = -nom_x[6] + true_x[6];
   out_5797681368415840645[7] = -nom_x[7] + true_x[7];
   out_5797681368415840645[8] = -nom_x[8] + true_x[8];
   out_5797681368415840645[9] = -nom_x[9] + true_x[9];
   out_5797681368415840645[10] = -nom_x[10] + true_x[10];
   out_5797681368415840645[11] = -nom_x[11] + true_x[11];
   out_5797681368415840645[12] = -nom_x[12] + true_x[12];
   out_5797681368415840645[13] = -nom_x[13] + true_x[13];
   out_5797681368415840645[14] = -nom_x[14] + true_x[14];
   out_5797681368415840645[15] = -nom_x[15] + true_x[15];
   out_5797681368415840645[16] = -nom_x[16] + true_x[16];
   out_5797681368415840645[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_4339840105360460524) {
   out_4339840105360460524[0] = 1.0;
   out_4339840105360460524[1] = 0.0;
   out_4339840105360460524[2] = 0.0;
   out_4339840105360460524[3] = 0.0;
   out_4339840105360460524[4] = 0.0;
   out_4339840105360460524[5] = 0.0;
   out_4339840105360460524[6] = 0.0;
   out_4339840105360460524[7] = 0.0;
   out_4339840105360460524[8] = 0.0;
   out_4339840105360460524[9] = 0.0;
   out_4339840105360460524[10] = 0.0;
   out_4339840105360460524[11] = 0.0;
   out_4339840105360460524[12] = 0.0;
   out_4339840105360460524[13] = 0.0;
   out_4339840105360460524[14] = 0.0;
   out_4339840105360460524[15] = 0.0;
   out_4339840105360460524[16] = 0.0;
   out_4339840105360460524[17] = 0.0;
   out_4339840105360460524[18] = 0.0;
   out_4339840105360460524[19] = 1.0;
   out_4339840105360460524[20] = 0.0;
   out_4339840105360460524[21] = 0.0;
   out_4339840105360460524[22] = 0.0;
   out_4339840105360460524[23] = 0.0;
   out_4339840105360460524[24] = 0.0;
   out_4339840105360460524[25] = 0.0;
   out_4339840105360460524[26] = 0.0;
   out_4339840105360460524[27] = 0.0;
   out_4339840105360460524[28] = 0.0;
   out_4339840105360460524[29] = 0.0;
   out_4339840105360460524[30] = 0.0;
   out_4339840105360460524[31] = 0.0;
   out_4339840105360460524[32] = 0.0;
   out_4339840105360460524[33] = 0.0;
   out_4339840105360460524[34] = 0.0;
   out_4339840105360460524[35] = 0.0;
   out_4339840105360460524[36] = 0.0;
   out_4339840105360460524[37] = 0.0;
   out_4339840105360460524[38] = 1.0;
   out_4339840105360460524[39] = 0.0;
   out_4339840105360460524[40] = 0.0;
   out_4339840105360460524[41] = 0.0;
   out_4339840105360460524[42] = 0.0;
   out_4339840105360460524[43] = 0.0;
   out_4339840105360460524[44] = 0.0;
   out_4339840105360460524[45] = 0.0;
   out_4339840105360460524[46] = 0.0;
   out_4339840105360460524[47] = 0.0;
   out_4339840105360460524[48] = 0.0;
   out_4339840105360460524[49] = 0.0;
   out_4339840105360460524[50] = 0.0;
   out_4339840105360460524[51] = 0.0;
   out_4339840105360460524[52] = 0.0;
   out_4339840105360460524[53] = 0.0;
   out_4339840105360460524[54] = 0.0;
   out_4339840105360460524[55] = 0.0;
   out_4339840105360460524[56] = 0.0;
   out_4339840105360460524[57] = 1.0;
   out_4339840105360460524[58] = 0.0;
   out_4339840105360460524[59] = 0.0;
   out_4339840105360460524[60] = 0.0;
   out_4339840105360460524[61] = 0.0;
   out_4339840105360460524[62] = 0.0;
   out_4339840105360460524[63] = 0.0;
   out_4339840105360460524[64] = 0.0;
   out_4339840105360460524[65] = 0.0;
   out_4339840105360460524[66] = 0.0;
   out_4339840105360460524[67] = 0.0;
   out_4339840105360460524[68] = 0.0;
   out_4339840105360460524[69] = 0.0;
   out_4339840105360460524[70] = 0.0;
   out_4339840105360460524[71] = 0.0;
   out_4339840105360460524[72] = 0.0;
   out_4339840105360460524[73] = 0.0;
   out_4339840105360460524[74] = 0.0;
   out_4339840105360460524[75] = 0.0;
   out_4339840105360460524[76] = 1.0;
   out_4339840105360460524[77] = 0.0;
   out_4339840105360460524[78] = 0.0;
   out_4339840105360460524[79] = 0.0;
   out_4339840105360460524[80] = 0.0;
   out_4339840105360460524[81] = 0.0;
   out_4339840105360460524[82] = 0.0;
   out_4339840105360460524[83] = 0.0;
   out_4339840105360460524[84] = 0.0;
   out_4339840105360460524[85] = 0.0;
   out_4339840105360460524[86] = 0.0;
   out_4339840105360460524[87] = 0.0;
   out_4339840105360460524[88] = 0.0;
   out_4339840105360460524[89] = 0.0;
   out_4339840105360460524[90] = 0.0;
   out_4339840105360460524[91] = 0.0;
   out_4339840105360460524[92] = 0.0;
   out_4339840105360460524[93] = 0.0;
   out_4339840105360460524[94] = 0.0;
   out_4339840105360460524[95] = 1.0;
   out_4339840105360460524[96] = 0.0;
   out_4339840105360460524[97] = 0.0;
   out_4339840105360460524[98] = 0.0;
   out_4339840105360460524[99] = 0.0;
   out_4339840105360460524[100] = 0.0;
   out_4339840105360460524[101] = 0.0;
   out_4339840105360460524[102] = 0.0;
   out_4339840105360460524[103] = 0.0;
   out_4339840105360460524[104] = 0.0;
   out_4339840105360460524[105] = 0.0;
   out_4339840105360460524[106] = 0.0;
   out_4339840105360460524[107] = 0.0;
   out_4339840105360460524[108] = 0.0;
   out_4339840105360460524[109] = 0.0;
   out_4339840105360460524[110] = 0.0;
   out_4339840105360460524[111] = 0.0;
   out_4339840105360460524[112] = 0.0;
   out_4339840105360460524[113] = 0.0;
   out_4339840105360460524[114] = 1.0;
   out_4339840105360460524[115] = 0.0;
   out_4339840105360460524[116] = 0.0;
   out_4339840105360460524[117] = 0.0;
   out_4339840105360460524[118] = 0.0;
   out_4339840105360460524[119] = 0.0;
   out_4339840105360460524[120] = 0.0;
   out_4339840105360460524[121] = 0.0;
   out_4339840105360460524[122] = 0.0;
   out_4339840105360460524[123] = 0.0;
   out_4339840105360460524[124] = 0.0;
   out_4339840105360460524[125] = 0.0;
   out_4339840105360460524[126] = 0.0;
   out_4339840105360460524[127] = 0.0;
   out_4339840105360460524[128] = 0.0;
   out_4339840105360460524[129] = 0.0;
   out_4339840105360460524[130] = 0.0;
   out_4339840105360460524[131] = 0.0;
   out_4339840105360460524[132] = 0.0;
   out_4339840105360460524[133] = 1.0;
   out_4339840105360460524[134] = 0.0;
   out_4339840105360460524[135] = 0.0;
   out_4339840105360460524[136] = 0.0;
   out_4339840105360460524[137] = 0.0;
   out_4339840105360460524[138] = 0.0;
   out_4339840105360460524[139] = 0.0;
   out_4339840105360460524[140] = 0.0;
   out_4339840105360460524[141] = 0.0;
   out_4339840105360460524[142] = 0.0;
   out_4339840105360460524[143] = 0.0;
   out_4339840105360460524[144] = 0.0;
   out_4339840105360460524[145] = 0.0;
   out_4339840105360460524[146] = 0.0;
   out_4339840105360460524[147] = 0.0;
   out_4339840105360460524[148] = 0.0;
   out_4339840105360460524[149] = 0.0;
   out_4339840105360460524[150] = 0.0;
   out_4339840105360460524[151] = 0.0;
   out_4339840105360460524[152] = 1.0;
   out_4339840105360460524[153] = 0.0;
   out_4339840105360460524[154] = 0.0;
   out_4339840105360460524[155] = 0.0;
   out_4339840105360460524[156] = 0.0;
   out_4339840105360460524[157] = 0.0;
   out_4339840105360460524[158] = 0.0;
   out_4339840105360460524[159] = 0.0;
   out_4339840105360460524[160] = 0.0;
   out_4339840105360460524[161] = 0.0;
   out_4339840105360460524[162] = 0.0;
   out_4339840105360460524[163] = 0.0;
   out_4339840105360460524[164] = 0.0;
   out_4339840105360460524[165] = 0.0;
   out_4339840105360460524[166] = 0.0;
   out_4339840105360460524[167] = 0.0;
   out_4339840105360460524[168] = 0.0;
   out_4339840105360460524[169] = 0.0;
   out_4339840105360460524[170] = 0.0;
   out_4339840105360460524[171] = 1.0;
   out_4339840105360460524[172] = 0.0;
   out_4339840105360460524[173] = 0.0;
   out_4339840105360460524[174] = 0.0;
   out_4339840105360460524[175] = 0.0;
   out_4339840105360460524[176] = 0.0;
   out_4339840105360460524[177] = 0.0;
   out_4339840105360460524[178] = 0.0;
   out_4339840105360460524[179] = 0.0;
   out_4339840105360460524[180] = 0.0;
   out_4339840105360460524[181] = 0.0;
   out_4339840105360460524[182] = 0.0;
   out_4339840105360460524[183] = 0.0;
   out_4339840105360460524[184] = 0.0;
   out_4339840105360460524[185] = 0.0;
   out_4339840105360460524[186] = 0.0;
   out_4339840105360460524[187] = 0.0;
   out_4339840105360460524[188] = 0.0;
   out_4339840105360460524[189] = 0.0;
   out_4339840105360460524[190] = 1.0;
   out_4339840105360460524[191] = 0.0;
   out_4339840105360460524[192] = 0.0;
   out_4339840105360460524[193] = 0.0;
   out_4339840105360460524[194] = 0.0;
   out_4339840105360460524[195] = 0.0;
   out_4339840105360460524[196] = 0.0;
   out_4339840105360460524[197] = 0.0;
   out_4339840105360460524[198] = 0.0;
   out_4339840105360460524[199] = 0.0;
   out_4339840105360460524[200] = 0.0;
   out_4339840105360460524[201] = 0.0;
   out_4339840105360460524[202] = 0.0;
   out_4339840105360460524[203] = 0.0;
   out_4339840105360460524[204] = 0.0;
   out_4339840105360460524[205] = 0.0;
   out_4339840105360460524[206] = 0.0;
   out_4339840105360460524[207] = 0.0;
   out_4339840105360460524[208] = 0.0;
   out_4339840105360460524[209] = 1.0;
   out_4339840105360460524[210] = 0.0;
   out_4339840105360460524[211] = 0.0;
   out_4339840105360460524[212] = 0.0;
   out_4339840105360460524[213] = 0.0;
   out_4339840105360460524[214] = 0.0;
   out_4339840105360460524[215] = 0.0;
   out_4339840105360460524[216] = 0.0;
   out_4339840105360460524[217] = 0.0;
   out_4339840105360460524[218] = 0.0;
   out_4339840105360460524[219] = 0.0;
   out_4339840105360460524[220] = 0.0;
   out_4339840105360460524[221] = 0.0;
   out_4339840105360460524[222] = 0.0;
   out_4339840105360460524[223] = 0.0;
   out_4339840105360460524[224] = 0.0;
   out_4339840105360460524[225] = 0.0;
   out_4339840105360460524[226] = 0.0;
   out_4339840105360460524[227] = 0.0;
   out_4339840105360460524[228] = 1.0;
   out_4339840105360460524[229] = 0.0;
   out_4339840105360460524[230] = 0.0;
   out_4339840105360460524[231] = 0.0;
   out_4339840105360460524[232] = 0.0;
   out_4339840105360460524[233] = 0.0;
   out_4339840105360460524[234] = 0.0;
   out_4339840105360460524[235] = 0.0;
   out_4339840105360460524[236] = 0.0;
   out_4339840105360460524[237] = 0.0;
   out_4339840105360460524[238] = 0.0;
   out_4339840105360460524[239] = 0.0;
   out_4339840105360460524[240] = 0.0;
   out_4339840105360460524[241] = 0.0;
   out_4339840105360460524[242] = 0.0;
   out_4339840105360460524[243] = 0.0;
   out_4339840105360460524[244] = 0.0;
   out_4339840105360460524[245] = 0.0;
   out_4339840105360460524[246] = 0.0;
   out_4339840105360460524[247] = 1.0;
   out_4339840105360460524[248] = 0.0;
   out_4339840105360460524[249] = 0.0;
   out_4339840105360460524[250] = 0.0;
   out_4339840105360460524[251] = 0.0;
   out_4339840105360460524[252] = 0.0;
   out_4339840105360460524[253] = 0.0;
   out_4339840105360460524[254] = 0.0;
   out_4339840105360460524[255] = 0.0;
   out_4339840105360460524[256] = 0.0;
   out_4339840105360460524[257] = 0.0;
   out_4339840105360460524[258] = 0.0;
   out_4339840105360460524[259] = 0.0;
   out_4339840105360460524[260] = 0.0;
   out_4339840105360460524[261] = 0.0;
   out_4339840105360460524[262] = 0.0;
   out_4339840105360460524[263] = 0.0;
   out_4339840105360460524[264] = 0.0;
   out_4339840105360460524[265] = 0.0;
   out_4339840105360460524[266] = 1.0;
   out_4339840105360460524[267] = 0.0;
   out_4339840105360460524[268] = 0.0;
   out_4339840105360460524[269] = 0.0;
   out_4339840105360460524[270] = 0.0;
   out_4339840105360460524[271] = 0.0;
   out_4339840105360460524[272] = 0.0;
   out_4339840105360460524[273] = 0.0;
   out_4339840105360460524[274] = 0.0;
   out_4339840105360460524[275] = 0.0;
   out_4339840105360460524[276] = 0.0;
   out_4339840105360460524[277] = 0.0;
   out_4339840105360460524[278] = 0.0;
   out_4339840105360460524[279] = 0.0;
   out_4339840105360460524[280] = 0.0;
   out_4339840105360460524[281] = 0.0;
   out_4339840105360460524[282] = 0.0;
   out_4339840105360460524[283] = 0.0;
   out_4339840105360460524[284] = 0.0;
   out_4339840105360460524[285] = 1.0;
   out_4339840105360460524[286] = 0.0;
   out_4339840105360460524[287] = 0.0;
   out_4339840105360460524[288] = 0.0;
   out_4339840105360460524[289] = 0.0;
   out_4339840105360460524[290] = 0.0;
   out_4339840105360460524[291] = 0.0;
   out_4339840105360460524[292] = 0.0;
   out_4339840105360460524[293] = 0.0;
   out_4339840105360460524[294] = 0.0;
   out_4339840105360460524[295] = 0.0;
   out_4339840105360460524[296] = 0.0;
   out_4339840105360460524[297] = 0.0;
   out_4339840105360460524[298] = 0.0;
   out_4339840105360460524[299] = 0.0;
   out_4339840105360460524[300] = 0.0;
   out_4339840105360460524[301] = 0.0;
   out_4339840105360460524[302] = 0.0;
   out_4339840105360460524[303] = 0.0;
   out_4339840105360460524[304] = 1.0;
   out_4339840105360460524[305] = 0.0;
   out_4339840105360460524[306] = 0.0;
   out_4339840105360460524[307] = 0.0;
   out_4339840105360460524[308] = 0.0;
   out_4339840105360460524[309] = 0.0;
   out_4339840105360460524[310] = 0.0;
   out_4339840105360460524[311] = 0.0;
   out_4339840105360460524[312] = 0.0;
   out_4339840105360460524[313] = 0.0;
   out_4339840105360460524[314] = 0.0;
   out_4339840105360460524[315] = 0.0;
   out_4339840105360460524[316] = 0.0;
   out_4339840105360460524[317] = 0.0;
   out_4339840105360460524[318] = 0.0;
   out_4339840105360460524[319] = 0.0;
   out_4339840105360460524[320] = 0.0;
   out_4339840105360460524[321] = 0.0;
   out_4339840105360460524[322] = 0.0;
   out_4339840105360460524[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_2409366203922984952) {
   out_2409366203922984952[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_2409366203922984952[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_2409366203922984952[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_2409366203922984952[3] = dt*state[12] + state[3];
   out_2409366203922984952[4] = dt*state[13] + state[4];
   out_2409366203922984952[5] = dt*state[14] + state[5];
   out_2409366203922984952[6] = state[6];
   out_2409366203922984952[7] = state[7];
   out_2409366203922984952[8] = state[8];
   out_2409366203922984952[9] = state[9];
   out_2409366203922984952[10] = state[10];
   out_2409366203922984952[11] = state[11];
   out_2409366203922984952[12] = state[12];
   out_2409366203922984952[13] = state[13];
   out_2409366203922984952[14] = state[14];
   out_2409366203922984952[15] = state[15];
   out_2409366203922984952[16] = state[16];
   out_2409366203922984952[17] = state[17];
}
void F_fun(double *state, double dt, double *out_5195421205735266431) {
   out_5195421205735266431[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_5195421205735266431[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_5195421205735266431[2] = 0;
   out_5195421205735266431[3] = 0;
   out_5195421205735266431[4] = 0;
   out_5195421205735266431[5] = 0;
   out_5195421205735266431[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_5195421205735266431[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_5195421205735266431[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_5195421205735266431[9] = 0;
   out_5195421205735266431[10] = 0;
   out_5195421205735266431[11] = 0;
   out_5195421205735266431[12] = 0;
   out_5195421205735266431[13] = 0;
   out_5195421205735266431[14] = 0;
   out_5195421205735266431[15] = 0;
   out_5195421205735266431[16] = 0;
   out_5195421205735266431[17] = 0;
   out_5195421205735266431[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_5195421205735266431[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_5195421205735266431[20] = 0;
   out_5195421205735266431[21] = 0;
   out_5195421205735266431[22] = 0;
   out_5195421205735266431[23] = 0;
   out_5195421205735266431[24] = 0;
   out_5195421205735266431[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_5195421205735266431[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_5195421205735266431[27] = 0;
   out_5195421205735266431[28] = 0;
   out_5195421205735266431[29] = 0;
   out_5195421205735266431[30] = 0;
   out_5195421205735266431[31] = 0;
   out_5195421205735266431[32] = 0;
   out_5195421205735266431[33] = 0;
   out_5195421205735266431[34] = 0;
   out_5195421205735266431[35] = 0;
   out_5195421205735266431[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_5195421205735266431[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_5195421205735266431[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_5195421205735266431[39] = 0;
   out_5195421205735266431[40] = 0;
   out_5195421205735266431[41] = 0;
   out_5195421205735266431[42] = 0;
   out_5195421205735266431[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_5195421205735266431[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_5195421205735266431[45] = 0;
   out_5195421205735266431[46] = 0;
   out_5195421205735266431[47] = 0;
   out_5195421205735266431[48] = 0;
   out_5195421205735266431[49] = 0;
   out_5195421205735266431[50] = 0;
   out_5195421205735266431[51] = 0;
   out_5195421205735266431[52] = 0;
   out_5195421205735266431[53] = 0;
   out_5195421205735266431[54] = 0;
   out_5195421205735266431[55] = 0;
   out_5195421205735266431[56] = 0;
   out_5195421205735266431[57] = 1;
   out_5195421205735266431[58] = 0;
   out_5195421205735266431[59] = 0;
   out_5195421205735266431[60] = 0;
   out_5195421205735266431[61] = 0;
   out_5195421205735266431[62] = 0;
   out_5195421205735266431[63] = 0;
   out_5195421205735266431[64] = 0;
   out_5195421205735266431[65] = 0;
   out_5195421205735266431[66] = dt;
   out_5195421205735266431[67] = 0;
   out_5195421205735266431[68] = 0;
   out_5195421205735266431[69] = 0;
   out_5195421205735266431[70] = 0;
   out_5195421205735266431[71] = 0;
   out_5195421205735266431[72] = 0;
   out_5195421205735266431[73] = 0;
   out_5195421205735266431[74] = 0;
   out_5195421205735266431[75] = 0;
   out_5195421205735266431[76] = 1;
   out_5195421205735266431[77] = 0;
   out_5195421205735266431[78] = 0;
   out_5195421205735266431[79] = 0;
   out_5195421205735266431[80] = 0;
   out_5195421205735266431[81] = 0;
   out_5195421205735266431[82] = 0;
   out_5195421205735266431[83] = 0;
   out_5195421205735266431[84] = 0;
   out_5195421205735266431[85] = dt;
   out_5195421205735266431[86] = 0;
   out_5195421205735266431[87] = 0;
   out_5195421205735266431[88] = 0;
   out_5195421205735266431[89] = 0;
   out_5195421205735266431[90] = 0;
   out_5195421205735266431[91] = 0;
   out_5195421205735266431[92] = 0;
   out_5195421205735266431[93] = 0;
   out_5195421205735266431[94] = 0;
   out_5195421205735266431[95] = 1;
   out_5195421205735266431[96] = 0;
   out_5195421205735266431[97] = 0;
   out_5195421205735266431[98] = 0;
   out_5195421205735266431[99] = 0;
   out_5195421205735266431[100] = 0;
   out_5195421205735266431[101] = 0;
   out_5195421205735266431[102] = 0;
   out_5195421205735266431[103] = 0;
   out_5195421205735266431[104] = dt;
   out_5195421205735266431[105] = 0;
   out_5195421205735266431[106] = 0;
   out_5195421205735266431[107] = 0;
   out_5195421205735266431[108] = 0;
   out_5195421205735266431[109] = 0;
   out_5195421205735266431[110] = 0;
   out_5195421205735266431[111] = 0;
   out_5195421205735266431[112] = 0;
   out_5195421205735266431[113] = 0;
   out_5195421205735266431[114] = 1;
   out_5195421205735266431[115] = 0;
   out_5195421205735266431[116] = 0;
   out_5195421205735266431[117] = 0;
   out_5195421205735266431[118] = 0;
   out_5195421205735266431[119] = 0;
   out_5195421205735266431[120] = 0;
   out_5195421205735266431[121] = 0;
   out_5195421205735266431[122] = 0;
   out_5195421205735266431[123] = 0;
   out_5195421205735266431[124] = 0;
   out_5195421205735266431[125] = 0;
   out_5195421205735266431[126] = 0;
   out_5195421205735266431[127] = 0;
   out_5195421205735266431[128] = 0;
   out_5195421205735266431[129] = 0;
   out_5195421205735266431[130] = 0;
   out_5195421205735266431[131] = 0;
   out_5195421205735266431[132] = 0;
   out_5195421205735266431[133] = 1;
   out_5195421205735266431[134] = 0;
   out_5195421205735266431[135] = 0;
   out_5195421205735266431[136] = 0;
   out_5195421205735266431[137] = 0;
   out_5195421205735266431[138] = 0;
   out_5195421205735266431[139] = 0;
   out_5195421205735266431[140] = 0;
   out_5195421205735266431[141] = 0;
   out_5195421205735266431[142] = 0;
   out_5195421205735266431[143] = 0;
   out_5195421205735266431[144] = 0;
   out_5195421205735266431[145] = 0;
   out_5195421205735266431[146] = 0;
   out_5195421205735266431[147] = 0;
   out_5195421205735266431[148] = 0;
   out_5195421205735266431[149] = 0;
   out_5195421205735266431[150] = 0;
   out_5195421205735266431[151] = 0;
   out_5195421205735266431[152] = 1;
   out_5195421205735266431[153] = 0;
   out_5195421205735266431[154] = 0;
   out_5195421205735266431[155] = 0;
   out_5195421205735266431[156] = 0;
   out_5195421205735266431[157] = 0;
   out_5195421205735266431[158] = 0;
   out_5195421205735266431[159] = 0;
   out_5195421205735266431[160] = 0;
   out_5195421205735266431[161] = 0;
   out_5195421205735266431[162] = 0;
   out_5195421205735266431[163] = 0;
   out_5195421205735266431[164] = 0;
   out_5195421205735266431[165] = 0;
   out_5195421205735266431[166] = 0;
   out_5195421205735266431[167] = 0;
   out_5195421205735266431[168] = 0;
   out_5195421205735266431[169] = 0;
   out_5195421205735266431[170] = 0;
   out_5195421205735266431[171] = 1;
   out_5195421205735266431[172] = 0;
   out_5195421205735266431[173] = 0;
   out_5195421205735266431[174] = 0;
   out_5195421205735266431[175] = 0;
   out_5195421205735266431[176] = 0;
   out_5195421205735266431[177] = 0;
   out_5195421205735266431[178] = 0;
   out_5195421205735266431[179] = 0;
   out_5195421205735266431[180] = 0;
   out_5195421205735266431[181] = 0;
   out_5195421205735266431[182] = 0;
   out_5195421205735266431[183] = 0;
   out_5195421205735266431[184] = 0;
   out_5195421205735266431[185] = 0;
   out_5195421205735266431[186] = 0;
   out_5195421205735266431[187] = 0;
   out_5195421205735266431[188] = 0;
   out_5195421205735266431[189] = 0;
   out_5195421205735266431[190] = 1;
   out_5195421205735266431[191] = 0;
   out_5195421205735266431[192] = 0;
   out_5195421205735266431[193] = 0;
   out_5195421205735266431[194] = 0;
   out_5195421205735266431[195] = 0;
   out_5195421205735266431[196] = 0;
   out_5195421205735266431[197] = 0;
   out_5195421205735266431[198] = 0;
   out_5195421205735266431[199] = 0;
   out_5195421205735266431[200] = 0;
   out_5195421205735266431[201] = 0;
   out_5195421205735266431[202] = 0;
   out_5195421205735266431[203] = 0;
   out_5195421205735266431[204] = 0;
   out_5195421205735266431[205] = 0;
   out_5195421205735266431[206] = 0;
   out_5195421205735266431[207] = 0;
   out_5195421205735266431[208] = 0;
   out_5195421205735266431[209] = 1;
   out_5195421205735266431[210] = 0;
   out_5195421205735266431[211] = 0;
   out_5195421205735266431[212] = 0;
   out_5195421205735266431[213] = 0;
   out_5195421205735266431[214] = 0;
   out_5195421205735266431[215] = 0;
   out_5195421205735266431[216] = 0;
   out_5195421205735266431[217] = 0;
   out_5195421205735266431[218] = 0;
   out_5195421205735266431[219] = 0;
   out_5195421205735266431[220] = 0;
   out_5195421205735266431[221] = 0;
   out_5195421205735266431[222] = 0;
   out_5195421205735266431[223] = 0;
   out_5195421205735266431[224] = 0;
   out_5195421205735266431[225] = 0;
   out_5195421205735266431[226] = 0;
   out_5195421205735266431[227] = 0;
   out_5195421205735266431[228] = 1;
   out_5195421205735266431[229] = 0;
   out_5195421205735266431[230] = 0;
   out_5195421205735266431[231] = 0;
   out_5195421205735266431[232] = 0;
   out_5195421205735266431[233] = 0;
   out_5195421205735266431[234] = 0;
   out_5195421205735266431[235] = 0;
   out_5195421205735266431[236] = 0;
   out_5195421205735266431[237] = 0;
   out_5195421205735266431[238] = 0;
   out_5195421205735266431[239] = 0;
   out_5195421205735266431[240] = 0;
   out_5195421205735266431[241] = 0;
   out_5195421205735266431[242] = 0;
   out_5195421205735266431[243] = 0;
   out_5195421205735266431[244] = 0;
   out_5195421205735266431[245] = 0;
   out_5195421205735266431[246] = 0;
   out_5195421205735266431[247] = 1;
   out_5195421205735266431[248] = 0;
   out_5195421205735266431[249] = 0;
   out_5195421205735266431[250] = 0;
   out_5195421205735266431[251] = 0;
   out_5195421205735266431[252] = 0;
   out_5195421205735266431[253] = 0;
   out_5195421205735266431[254] = 0;
   out_5195421205735266431[255] = 0;
   out_5195421205735266431[256] = 0;
   out_5195421205735266431[257] = 0;
   out_5195421205735266431[258] = 0;
   out_5195421205735266431[259] = 0;
   out_5195421205735266431[260] = 0;
   out_5195421205735266431[261] = 0;
   out_5195421205735266431[262] = 0;
   out_5195421205735266431[263] = 0;
   out_5195421205735266431[264] = 0;
   out_5195421205735266431[265] = 0;
   out_5195421205735266431[266] = 1;
   out_5195421205735266431[267] = 0;
   out_5195421205735266431[268] = 0;
   out_5195421205735266431[269] = 0;
   out_5195421205735266431[270] = 0;
   out_5195421205735266431[271] = 0;
   out_5195421205735266431[272] = 0;
   out_5195421205735266431[273] = 0;
   out_5195421205735266431[274] = 0;
   out_5195421205735266431[275] = 0;
   out_5195421205735266431[276] = 0;
   out_5195421205735266431[277] = 0;
   out_5195421205735266431[278] = 0;
   out_5195421205735266431[279] = 0;
   out_5195421205735266431[280] = 0;
   out_5195421205735266431[281] = 0;
   out_5195421205735266431[282] = 0;
   out_5195421205735266431[283] = 0;
   out_5195421205735266431[284] = 0;
   out_5195421205735266431[285] = 1;
   out_5195421205735266431[286] = 0;
   out_5195421205735266431[287] = 0;
   out_5195421205735266431[288] = 0;
   out_5195421205735266431[289] = 0;
   out_5195421205735266431[290] = 0;
   out_5195421205735266431[291] = 0;
   out_5195421205735266431[292] = 0;
   out_5195421205735266431[293] = 0;
   out_5195421205735266431[294] = 0;
   out_5195421205735266431[295] = 0;
   out_5195421205735266431[296] = 0;
   out_5195421205735266431[297] = 0;
   out_5195421205735266431[298] = 0;
   out_5195421205735266431[299] = 0;
   out_5195421205735266431[300] = 0;
   out_5195421205735266431[301] = 0;
   out_5195421205735266431[302] = 0;
   out_5195421205735266431[303] = 0;
   out_5195421205735266431[304] = 1;
   out_5195421205735266431[305] = 0;
   out_5195421205735266431[306] = 0;
   out_5195421205735266431[307] = 0;
   out_5195421205735266431[308] = 0;
   out_5195421205735266431[309] = 0;
   out_5195421205735266431[310] = 0;
   out_5195421205735266431[311] = 0;
   out_5195421205735266431[312] = 0;
   out_5195421205735266431[313] = 0;
   out_5195421205735266431[314] = 0;
   out_5195421205735266431[315] = 0;
   out_5195421205735266431[316] = 0;
   out_5195421205735266431[317] = 0;
   out_5195421205735266431[318] = 0;
   out_5195421205735266431[319] = 0;
   out_5195421205735266431[320] = 0;
   out_5195421205735266431[321] = 0;
   out_5195421205735266431[322] = 0;
   out_5195421205735266431[323] = 1;
}
void h_4(double *state, double *unused, double *out_1786236727973920695) {
   out_1786236727973920695[0] = state[6] + state[9];
   out_1786236727973920695[1] = state[7] + state[10];
   out_1786236727973920695[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_8954385583310010357) {
   out_8954385583310010357[0] = 0;
   out_8954385583310010357[1] = 0;
   out_8954385583310010357[2] = 0;
   out_8954385583310010357[3] = 0;
   out_8954385583310010357[4] = 0;
   out_8954385583310010357[5] = 0;
   out_8954385583310010357[6] = 1;
   out_8954385583310010357[7] = 0;
   out_8954385583310010357[8] = 0;
   out_8954385583310010357[9] = 1;
   out_8954385583310010357[10] = 0;
   out_8954385583310010357[11] = 0;
   out_8954385583310010357[12] = 0;
   out_8954385583310010357[13] = 0;
   out_8954385583310010357[14] = 0;
   out_8954385583310010357[15] = 0;
   out_8954385583310010357[16] = 0;
   out_8954385583310010357[17] = 0;
   out_8954385583310010357[18] = 0;
   out_8954385583310010357[19] = 0;
   out_8954385583310010357[20] = 0;
   out_8954385583310010357[21] = 0;
   out_8954385583310010357[22] = 0;
   out_8954385583310010357[23] = 0;
   out_8954385583310010357[24] = 0;
   out_8954385583310010357[25] = 1;
   out_8954385583310010357[26] = 0;
   out_8954385583310010357[27] = 0;
   out_8954385583310010357[28] = 1;
   out_8954385583310010357[29] = 0;
   out_8954385583310010357[30] = 0;
   out_8954385583310010357[31] = 0;
   out_8954385583310010357[32] = 0;
   out_8954385583310010357[33] = 0;
   out_8954385583310010357[34] = 0;
   out_8954385583310010357[35] = 0;
   out_8954385583310010357[36] = 0;
   out_8954385583310010357[37] = 0;
   out_8954385583310010357[38] = 0;
   out_8954385583310010357[39] = 0;
   out_8954385583310010357[40] = 0;
   out_8954385583310010357[41] = 0;
   out_8954385583310010357[42] = 0;
   out_8954385583310010357[43] = 0;
   out_8954385583310010357[44] = 1;
   out_8954385583310010357[45] = 0;
   out_8954385583310010357[46] = 0;
   out_8954385583310010357[47] = 1;
   out_8954385583310010357[48] = 0;
   out_8954385583310010357[49] = 0;
   out_8954385583310010357[50] = 0;
   out_8954385583310010357[51] = 0;
   out_8954385583310010357[52] = 0;
   out_8954385583310010357[53] = 0;
}
void h_10(double *state, double *unused, double *out_7143053268540141775) {
   out_7143053268540141775[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_7143053268540141775[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_7143053268540141775[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_5993477435300446600) {
   out_5993477435300446600[0] = 0;
   out_5993477435300446600[1] = 9.8100000000000005*cos(state[1]);
   out_5993477435300446600[2] = 0;
   out_5993477435300446600[3] = 0;
   out_5993477435300446600[4] = -state[8];
   out_5993477435300446600[5] = state[7];
   out_5993477435300446600[6] = 0;
   out_5993477435300446600[7] = state[5];
   out_5993477435300446600[8] = -state[4];
   out_5993477435300446600[9] = 0;
   out_5993477435300446600[10] = 0;
   out_5993477435300446600[11] = 0;
   out_5993477435300446600[12] = 1;
   out_5993477435300446600[13] = 0;
   out_5993477435300446600[14] = 0;
   out_5993477435300446600[15] = 1;
   out_5993477435300446600[16] = 0;
   out_5993477435300446600[17] = 0;
   out_5993477435300446600[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_5993477435300446600[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_5993477435300446600[20] = 0;
   out_5993477435300446600[21] = state[8];
   out_5993477435300446600[22] = 0;
   out_5993477435300446600[23] = -state[6];
   out_5993477435300446600[24] = -state[5];
   out_5993477435300446600[25] = 0;
   out_5993477435300446600[26] = state[3];
   out_5993477435300446600[27] = 0;
   out_5993477435300446600[28] = 0;
   out_5993477435300446600[29] = 0;
   out_5993477435300446600[30] = 0;
   out_5993477435300446600[31] = 1;
   out_5993477435300446600[32] = 0;
   out_5993477435300446600[33] = 0;
   out_5993477435300446600[34] = 1;
   out_5993477435300446600[35] = 0;
   out_5993477435300446600[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_5993477435300446600[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_5993477435300446600[38] = 0;
   out_5993477435300446600[39] = -state[7];
   out_5993477435300446600[40] = state[6];
   out_5993477435300446600[41] = 0;
   out_5993477435300446600[42] = state[4];
   out_5993477435300446600[43] = -state[3];
   out_5993477435300446600[44] = 0;
   out_5993477435300446600[45] = 0;
   out_5993477435300446600[46] = 0;
   out_5993477435300446600[47] = 0;
   out_5993477435300446600[48] = 0;
   out_5993477435300446600[49] = 0;
   out_5993477435300446600[50] = 1;
   out_5993477435300446600[51] = 0;
   out_5993477435300446600[52] = 0;
   out_5993477435300446600[53] = 1;
}
void h_13(double *state, double *unused, double *out_496758055709492925) {
   out_496758055709492925[0] = state[3];
   out_496758055709492925[1] = state[4];
   out_496758055709492925[2] = state[5];
}
void H_13(double *state, double *unused, double *out_5742111757977677556) {
   out_5742111757977677556[0] = 0;
   out_5742111757977677556[1] = 0;
   out_5742111757977677556[2] = 0;
   out_5742111757977677556[3] = 1;
   out_5742111757977677556[4] = 0;
   out_5742111757977677556[5] = 0;
   out_5742111757977677556[6] = 0;
   out_5742111757977677556[7] = 0;
   out_5742111757977677556[8] = 0;
   out_5742111757977677556[9] = 0;
   out_5742111757977677556[10] = 0;
   out_5742111757977677556[11] = 0;
   out_5742111757977677556[12] = 0;
   out_5742111757977677556[13] = 0;
   out_5742111757977677556[14] = 0;
   out_5742111757977677556[15] = 0;
   out_5742111757977677556[16] = 0;
   out_5742111757977677556[17] = 0;
   out_5742111757977677556[18] = 0;
   out_5742111757977677556[19] = 0;
   out_5742111757977677556[20] = 0;
   out_5742111757977677556[21] = 0;
   out_5742111757977677556[22] = 1;
   out_5742111757977677556[23] = 0;
   out_5742111757977677556[24] = 0;
   out_5742111757977677556[25] = 0;
   out_5742111757977677556[26] = 0;
   out_5742111757977677556[27] = 0;
   out_5742111757977677556[28] = 0;
   out_5742111757977677556[29] = 0;
   out_5742111757977677556[30] = 0;
   out_5742111757977677556[31] = 0;
   out_5742111757977677556[32] = 0;
   out_5742111757977677556[33] = 0;
   out_5742111757977677556[34] = 0;
   out_5742111757977677556[35] = 0;
   out_5742111757977677556[36] = 0;
   out_5742111757977677556[37] = 0;
   out_5742111757977677556[38] = 0;
   out_5742111757977677556[39] = 0;
   out_5742111757977677556[40] = 0;
   out_5742111757977677556[41] = 1;
   out_5742111757977677556[42] = 0;
   out_5742111757977677556[43] = 0;
   out_5742111757977677556[44] = 0;
   out_5742111757977677556[45] = 0;
   out_5742111757977677556[46] = 0;
   out_5742111757977677556[47] = 0;
   out_5742111757977677556[48] = 0;
   out_5742111757977677556[49] = 0;
   out_5742111757977677556[50] = 0;
   out_5742111757977677556[51] = 0;
   out_5742111757977677556[52] = 0;
   out_5742111757977677556[53] = 0;
}
void h_14(double *state, double *unused, double *out_5913871176754086513) {
   out_5913871176754086513[0] = state[6];
   out_5913871176754086513[1] = state[7];
   out_5913871176754086513[2] = state[8];
}
void H_14(double *state, double *unused, double *out_4991144726970525828) {
   out_4991144726970525828[0] = 0;
   out_4991144726970525828[1] = 0;
   out_4991144726970525828[2] = 0;
   out_4991144726970525828[3] = 0;
   out_4991144726970525828[4] = 0;
   out_4991144726970525828[5] = 0;
   out_4991144726970525828[6] = 1;
   out_4991144726970525828[7] = 0;
   out_4991144726970525828[8] = 0;
   out_4991144726970525828[9] = 0;
   out_4991144726970525828[10] = 0;
   out_4991144726970525828[11] = 0;
   out_4991144726970525828[12] = 0;
   out_4991144726970525828[13] = 0;
   out_4991144726970525828[14] = 0;
   out_4991144726970525828[15] = 0;
   out_4991144726970525828[16] = 0;
   out_4991144726970525828[17] = 0;
   out_4991144726970525828[18] = 0;
   out_4991144726970525828[19] = 0;
   out_4991144726970525828[20] = 0;
   out_4991144726970525828[21] = 0;
   out_4991144726970525828[22] = 0;
   out_4991144726970525828[23] = 0;
   out_4991144726970525828[24] = 0;
   out_4991144726970525828[25] = 1;
   out_4991144726970525828[26] = 0;
   out_4991144726970525828[27] = 0;
   out_4991144726970525828[28] = 0;
   out_4991144726970525828[29] = 0;
   out_4991144726970525828[30] = 0;
   out_4991144726970525828[31] = 0;
   out_4991144726970525828[32] = 0;
   out_4991144726970525828[33] = 0;
   out_4991144726970525828[34] = 0;
   out_4991144726970525828[35] = 0;
   out_4991144726970525828[36] = 0;
   out_4991144726970525828[37] = 0;
   out_4991144726970525828[38] = 0;
   out_4991144726970525828[39] = 0;
   out_4991144726970525828[40] = 0;
   out_4991144726970525828[41] = 0;
   out_4991144726970525828[42] = 0;
   out_4991144726970525828[43] = 0;
   out_4991144726970525828[44] = 1;
   out_4991144726970525828[45] = 0;
   out_4991144726970525828[46] = 0;
   out_4991144726970525828[47] = 0;
   out_4991144726970525828[48] = 0;
   out_4991144726970525828[49] = 0;
   out_4991144726970525828[50] = 0;
   out_4991144726970525828[51] = 0;
   out_4991144726970525828[52] = 0;
   out_4991144726970525828[53] = 0;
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
void pose_err_fun(double *nom_x, double *delta_x, double *out_1228029917312513661) {
  err_fun(nom_x, delta_x, out_1228029917312513661);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_5797681368415840645) {
  inv_err_fun(nom_x, true_x, out_5797681368415840645);
}
void pose_H_mod_fun(double *state, double *out_4339840105360460524) {
  H_mod_fun(state, out_4339840105360460524);
}
void pose_f_fun(double *state, double dt, double *out_2409366203922984952) {
  f_fun(state,  dt, out_2409366203922984952);
}
void pose_F_fun(double *state, double dt, double *out_5195421205735266431) {
  F_fun(state,  dt, out_5195421205735266431);
}
void pose_h_4(double *state, double *unused, double *out_1786236727973920695) {
  h_4(state, unused, out_1786236727973920695);
}
void pose_H_4(double *state, double *unused, double *out_8954385583310010357) {
  H_4(state, unused, out_8954385583310010357);
}
void pose_h_10(double *state, double *unused, double *out_7143053268540141775) {
  h_10(state, unused, out_7143053268540141775);
}
void pose_H_10(double *state, double *unused, double *out_5993477435300446600) {
  H_10(state, unused, out_5993477435300446600);
}
void pose_h_13(double *state, double *unused, double *out_496758055709492925) {
  h_13(state, unused, out_496758055709492925);
}
void pose_H_13(double *state, double *unused, double *out_5742111757977677556) {
  H_13(state, unused, out_5742111757977677556);
}
void pose_h_14(double *state, double *unused, double *out_5913871176754086513) {
  h_14(state, unused, out_5913871176754086513);
}
void pose_H_14(double *state, double *unused, double *out_4991144726970525828) {
  H_14(state, unused, out_4991144726970525828);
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
