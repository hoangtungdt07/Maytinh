#include "BienToanCuc.h"

// KHỞI TẠO GIÁ TRỊ (Definition)
const int SO_HANG = 9;
const int SO_COT = 6;
const int CHIEU_RONG_NOI_DUNG = 44;
const int CHIEU_RONG_MAN_HINH_NOI = 40;

string nut_bam[9][6] = {
    {"SHIFT", "CALC", "MODE", "ON", "AC", "DEL"},
    {"sin", "cos", "tan", "log", "ln", "C"},
    {"(", ")", "^", "x^2", "sqrt", "%"},
    {"pi", "e", ",", "root", "d/dx", "x"},
    {"Int", "sinh", "cosh", "tanh", "asin", "acos"},
    {"atan", "abs", "", "", "", ""},
    {"7", "8", "9", "*", "/", "Ans"},
    {"4", "5", "6", "+", "-", "E"},
    {"1", "2", "3", "0", ".", "="}
};

int hang_dang_chon = 0;
int cot_dang_chon = 0;
bool vua_tinh_xong = false;
string man_hinh_hien_tai = "0";
string bieu_thuc = "";
bool dang_calc = false;
string gia_tri_calc = "";
int don_vi_goc = 1;