#include "TienIch.h"

string lam_sach_chuoi_so_thuc(double gia_tri) {
    if (isinf(gia_tri)) return "Infinity";
    if (isnan(gia_tri)) return "NaN";

    if (gia_tri == (long long)gia_tri) {
        return to_string((long long)gia_tri);
    }
    stringstream ss;
    ss << fixed << setprecision(10) << gia_tri;
    string chuoi_kq = ss.str();

    chuoi_kq.erase(chuoi_kq.find_last_not_of('0') + 1, string::npos);
    if (chuoi_kq.back() == '.') chuoi_kq.pop_back();

    return chuoi_kq;
}