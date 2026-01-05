#define _USE_MATH_DEFINES
#include "GiaiTich.h"

double dao_ham(string f, double x0) {
    double h = 1e-6;
    auto thay = [&](string s, double gt) {
        string res;
        for (int i = 0; i < s.size(); i++) {
            if (s[i] == 'x') res += "(" + to_string(gt) + ")";
            else res += s[i];
        }
        return res;
        };

    double fx2 = tinh_gia_tri(thay(f, x0 + 2 * h));
    double fx1 = tinh_gia_tri(thay(f, x0 + h));
    double fx_1 = tinh_gia_tri(thay(f, x0 - h));
    double fx_2 = tinh_gia_tri(thay(f, x0 - 2 * h));

    return (-fx2 + 8 * fx1 - 8 * fx_1 + fx_2) / (12 * h);
}

double tich_phan(string f, double a, double b) {
    int n = 100000;
    if (a == b) return 0;
    bool neg = false;
    if (a > b) { neg = true; swap(a, b); }
    double h = (b - a) / n;
    double tong = 0.0;
    auto thay = [&](string s, double gt) {
        string res;
        for (int i = 0; i < (int)s.size(); i++) {
            if (s[i] == 'x') res += "(" + to_string(gt) + ")";
            else res += s[i];
        }
        return res;
        };
    for (int i = 0; i <= n; i++) {
        double x = a + i * h;
        double fx = tinh_gia_tri(thay(f, x));
        tong += (i == 0 || i == n) ? fx : 2 * fx;
    }
    double kq = (h / 2) * tong;
    return neg ? -kq : kq;
}