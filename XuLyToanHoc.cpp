#include "XuLyToanHoc.h"

// Hàm nội bộ: Độ ưu tiên
int thu_tu_uu_tien(const string& toan_tu) {
    if (toan_tu == "+" || toan_tu == "-") return 1;
    if (toan_tu == "*" || toan_tu == "/" || toan_tu == "%") return 2;
    if (toan_tu == "^") return 3;
    if (toan_tu == "neg") return 4;
    return 0;
}

// Hàm nội bộ: Áp dụng toán tử
void ap_dung_toan_tu(stack<double>& ngan_gia_tri, const string& toan_tu) {
    if (toan_tu == "neg") {
        if (ngan_gia_tri.empty()) throw runtime_error("Invalid syntax for unary minus");
        double gt = ngan_gia_tri.top();
        ngan_gia_tri.pop();
        ngan_gia_tri.push(-gt);
        return;
    }

    if (toan_tu == "sin" || toan_tu == "cos" || toan_tu == "tan" || toan_tu == "ln" || toan_tu == "sqrt" ||
        toan_tu == "sinh" || toan_tu == "abs" || toan_tu == "cosh" || toan_tu == "tanh" || toan_tu == "asin" || toan_tu == "acos" || toan_tu == "atan") {
        if (ngan_gia_tri.empty()) throw runtime_error("Argument missing for function " + toan_tu);
        double gt = ngan_gia_tri.top(); ngan_gia_tri.pop();

        // Sử dụng biến don_vi_goc từ BienToanCuc.h
        if (toan_tu == "sin") ngan_gia_tri.push(sin(don_vi_goc == 1 ? gt * M_PI / 180.0 : gt));
        else if (toan_tu == "cos") ngan_gia_tri.push(cos(don_vi_goc == 1 ? gt * M_PI / 180.0 : gt));
        else if (toan_tu == "tan") ngan_gia_tri.push(tan(don_vi_goc == 1 ? gt * M_PI / 180.0 : gt));
        else if (toan_tu == "ln") ngan_gia_tri.push(log(gt));
        else if (toan_tu == "sqrt") ngan_gia_tri.push(sqrt(gt));
        else if (toan_tu == "sinh") ngan_gia_tri.push(sinh(gt));
        else if (toan_tu == "cosh") ngan_gia_tri.push(cosh(gt));
        else if (toan_tu == "tanh") ngan_gia_tri.push(tanh(gt));
        else if (toan_tu == "asin") ngan_gia_tri.push(don_vi_goc == 1 ? asin(gt) * 180.0 / M_PI : asin(gt));
        else if (toan_tu == "acos") ngan_gia_tri.push(don_vi_goc == 1 ? acos(gt) * 180.0 / M_PI : acos(gt));
        else if (toan_tu == "abs") ngan_gia_tri.push(fabs(gt));
        else if (toan_tu == "atan") ngan_gia_tri.push(don_vi_goc == 1 ? atan(gt) * 180.0 / M_PI : atan(gt));
        return;
    }

    if (toan_tu == "log") {
        if (ngan_gia_tri.size() < 2) throw runtime_error("Missing arguments for log(a,b)");
        double so = ngan_gia_tri.top(); ngan_gia_tri.pop();
        double co_so = ngan_gia_tri.top(); ngan_gia_tri.pop();
        if (so <= 0 || co_so <= 0 || co_so == 1) throw runtime_error("Invalid arguments for log(a,b)");
        ngan_gia_tri.push(log(so) / log(co_so));
        return;
    }

    if (toan_tu == "root") {
        if (ngan_gia_tri.size() < 2) throw runtime_error("Missing arguments for root(a,b)");
        double b = ngan_gia_tri.top(); ngan_gia_tri.pop();
        double a = ngan_gia_tri.top(); ngan_gia_tri.pop();
        if (b < 0 && (int)a % 2 == 0) throw runtime_error("Invalid arguments for root(a,b)");
        ngan_gia_tri.push(pow(b, 1.0 / a));
        return;
    }

    if (ngan_gia_tri.size() < 2) throw runtime_error("Invalid syntax");
    double b = ngan_gia_tri.top(); ngan_gia_tri.pop();
    double a = ngan_gia_tri.top(); ngan_gia_tri.pop();

    if (toan_tu == "+") ngan_gia_tri.push(a + b);
    else if (toan_tu == "-") ngan_gia_tri.push(a - b);
    else if (toan_tu == "*") ngan_gia_tri.push(a * b);
    else if (toan_tu == "/") {
        if (b == 0) throw runtime_error("Division by 0");
        ngan_gia_tri.push(a / b);
    }
    else if (toan_tu == "^") ngan_gia_tri.push(pow(a, b));
    else if (toan_tu == "%") ngan_gia_tri.push(fmod(a, b));
}

double tinh_gia_tri(string bieu_thuc_vao) {
    bieu_thuc_vao.erase(remove(bieu_thuc_vao.begin(), bieu_thuc_vao.end(), ' '), bieu_thuc_vao.end());
    if (bieu_thuc_vao.empty()) return 0;

    while (bieu_thuc_vao.find("pi") != string::npos)
        bieu_thuc_vao.replace(bieu_thuc_vao.find("pi"), 2, "3.141592653589793");
    while (bieu_thuc_vao.find("e") != string::npos)
        bieu_thuc_vao.replace(bieu_thuc_vao.find("e"), 1, "2.718281828459045");

    stack<double> ngan_gia_tri;
    stack<string> ngan_toan_tu;

    for (int i = 0; i < bieu_thuc_vao.length(); i++) {
        if (isdigit(bieu_thuc_vao[i]) || bieu_thuc_vao[i] == '.') {
            string chuoi_so;
            while (i < bieu_thuc_vao.length() && (isdigit(bieu_thuc_vao[i]) || bieu_thuc_vao[i] == '.')) {
                chuoi_so += bieu_thuc_vao[i++];
            }
            ngan_gia_tri.push(stod(chuoi_so));
            i--;
        }
        else if (isalpha(bieu_thuc_vao[i])) {
            string ham;
            while (i < bieu_thuc_vao.length() && isalpha(bieu_thuc_vao[i])) {
                ham += bieu_thuc_vao[i++];
            }
            ngan_toan_tu.push(ham);
            i--;
        }
        else if (bieu_thuc_vao[i] == '(') {
            ngan_toan_tu.push("(");
        }
        else if (bieu_thuc_vao[i] == ')') {
            while (!ngan_toan_tu.empty() && ngan_toan_tu.top() != "(") {
                ap_dung_toan_tu(ngan_gia_tri, ngan_toan_tu.top());
                ngan_toan_tu.pop();
            }
            if (ngan_toan_tu.empty() || ngan_toan_tu.top() != "(") throw runtime_error("Mismatched parentheses");
            ngan_toan_tu.pop();
            if (!ngan_toan_tu.empty() &&
                (ngan_toan_tu.top() == "sin" || ngan_toan_tu.top() == "abs" || ngan_toan_tu.top() == "cos" || ngan_toan_tu.top() == "tan" ||
                    ngan_toan_tu.top() == "log" || ngan_toan_tu.top() == "ln" || ngan_toan_tu.top() == "sqrt" ||
                    ngan_toan_tu.top() == "root")) {
                ap_dung_toan_tu(ngan_gia_tri, ngan_toan_tu.top());
                ngan_toan_tu.pop();
            }
        }
        else if (bieu_thuc_vao[i] == ',') {
            while (!ngan_toan_tu.empty() && ngan_toan_tu.top() != "(") {
                ap_dung_toan_tu(ngan_gia_tri, ngan_toan_tu.top());
                ngan_toan_tu.pop();
            }
        }
        else {
            string toan_tu_hien_tai(1, bieu_thuc_vao[i]);
            bool la_toan_tu_don = (i == 0 || bieu_thuc_vao[i - 1] == '(' || bieu_thuc_vao[i - 1] == '+' || bieu_thuc_vao[i - 1] == '-' ||
                bieu_thuc_vao[i - 1] == '*' || bieu_thuc_vao[i - 1] == '/' || bieu_thuc_vao[i - 1] == '^');
            if (toan_tu_hien_tai == "-" && la_toan_tu_don) {
                toan_tu_hien_tai = "neg";
            }

            while (!ngan_toan_tu.empty() && ngan_toan_tu.top() != "(" &&
                thu_tu_uu_tien(ngan_toan_tu.top()) >= thu_tu_uu_tien(toan_tu_hien_tai)) {
                ap_dung_toan_tu(ngan_gia_tri, ngan_toan_tu.top());
                ngan_toan_tu.pop();
            }
            ngan_toan_tu.push(toan_tu_hien_tai);
        }
    }

    while (!ngan_toan_tu.empty()) {
        if (ngan_toan_tu.top() == "(") throw runtime_error("Mismatched parentheses");
        ap_dung_toan_tu(ngan_gia_tri, ngan_toan_tu.top());
        ngan_toan_tu.pop();
    }

    if (ngan_gia_tri.size() != 1) throw runtime_error("Invalid syntax");
    return ngan_gia_tri.top();
}