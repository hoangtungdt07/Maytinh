#define _USE_MATH_DEFINES
#include "GiaiPhuongTrinh.h"
//3 : Giải phương trình
const double EPS = 1e-8;
//In nghiệm
void in_nghiem(const vector<double>& nghiem) {
    if (nghiem.empty()) {
        cout << "Phương trình vô nghiệm.\n";
        return;
    }

    vector<double> nghiem_rutgon;
    for (double x : nghiem) {
        bool trung = false;
        for (double y : nghiem_rutgon) {
            if (fabs(x - y) < EPS) {
                trung = true;
                break;
            }
        }
        if (!trung) nghiem_rutgon.push_back(x);
    }

    int n = nghiem_rutgon.size();
    cout << "Phương trình có " << n << " nghiệm thực:\n";
    for (int i = 0; i < n; i++)
        cout << "x" << i + 1 << " = " << fixed << setprecision(6) << nghiem_rutgon[i] << "\n";
}
// Giải phương trình bậc 2 
vector<double> giai_bac2(double a, double b, double c) {
    vector<double> nghiem;
    if (fabs(a) < EPS) {
        if (fabs(b) < EPS) return nghiem; // vô nghiệm
        nghiem.push_back(-c / b);
        return nghiem;
    }
    double delta = b * b - 4 * a * c;
    if (delta < -EPS) return nghiem;
    if (fabs(delta) < EPS) nghiem.push_back(-b / (2 * a));
    else {
        nghiem.push_back((-b + sqrt(delta)) / (2 * a));
        nghiem.push_back((-b - sqrt(delta)) / (2 * a));
    }
    return nghiem;
}

// Giải phương trình bậc 3 
vector<double> giai_bac3(double a, double b, double c, double d) {
    vector<double> nghiem;
    if (fabs(a) < EPS) return giai_bac2(b, c, d);

    double p = (3 * a * c - b * b) / (3 * a * a);
    double q = (2 * b * b * b - 9 * a * b * c + 27 * a * a * d) / (27 * a * a * a);
    double delta = q * q / 4 + p * p * p / 27;

    if (delta >= -EPS) {
        double u = cbrt(-q / 2 + sqrt(max(0.0, delta)));
        double v = cbrt(-q / 2 - sqrt(max(0.0, delta)));
        nghiem.push_back(u + v - b / (3 * a));
    }
    else {
        double r = sqrt(-p * p * p / 27);
        double phi = acos(-q / (2 * r));
        double x1 = 2 * pow(r, 1.0 / 3) * cos(phi / 3) - b / (3 * a);
        double x2 = 2 * pow(r, 1.0 / 3) * cos((phi + 2 * M_PI) / 3) - b / (3 * a);
        double x3 = 2 * pow(r, 1.0 / 3) * cos((phi + 4 * M_PI) / 3) - b / (3 * a);
        nghiem.push_back(x1); nghiem.push_back(x2); nghiem.push_back(x3);
    }
    return nghiem;
}

// Giải phương trình bậc 4 
vector<double> giai_bac4(double a, double b, double c, double d, double e) {
    vector<double> nghiem;
    if (fabs(a) < EPS) return giai_bac3(b, c, d, e);

    // Chuyển sang dạng x^4 + px^3 + qx^2 + rx + s = 0
    double p = b / a;
    double q = c / a;
    double r = d / a;
    double s = e / a;

    double alpha = -3 * p * p / 8 + q;
    double beta = p * p * p / 8 - p * q / 2 + r;
    double gamma = -3 * p * p * p * p / 256 + p * p * q / 16 - p * r / 4 + s;

    double P = -alpha * alpha / 12 - gamma;
    double Q = -alpha * alpha * alpha / 108 + alpha * gamma / 3 - beta * beta / 8;
    double R = -Q / 2 + sqrt(Q * Q / 4 + P * P * P / 27);

    double U = cbrt(R);
    double y = -5 * alpha / 6 + U;
    if (fabs(U) > EPS) y -= P / (3 * U);

    double W = sqrt(alpha + 2 * y);

    auto add_nghiem = [&](double x) { nghiem.push_back(x); };

    if (fabs(W) < EPS) {
        double D1 = y * y - 4 * gamma;
        if (D1 >= 0) {
            add_nghiem(-p / 4 + (y + sqrt(D1)) / 2);
            add_nghiem(-p / 4 + (y - sqrt(D1)) / 2);
        }
    }
    else {
        double D1 = -(3 * alpha + 2 * y + 2 * beta / W);
        double D2 = -(3 * alpha + 2 * y - 2 * beta / W);
        if (D1 >= 0) {
            add_nghiem(-p / 4 + (W + sqrt(D1)) / 2);
            add_nghiem(-p / 4 + (W - sqrt(D1)) / 2);
        }
        if (D2 >= 0) {
            add_nghiem(-p / 4 + (-W + sqrt(D2)) / 2);
            add_nghiem(-p / 4 + (-W - sqrt(D2)) / 2);
        }
    }
    return nghiem;
}

void giai_pt() {
    system("cls");
    int bac;
    cout << "Chọn bậc phương trình (2,3,4): ";
    cin >> bac;
    if (bac == 2) {
        double a, b, c;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Nhập hệ số a b c: ";
        cin >> a >> b >> c;
        vector<double> x = giai_bac2(a, b, c);
        in_nghiem(x);
        system("pause");
    }
    else if (bac == 3) {
        double a, b, c, d;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Nhập hệ số a b c d: ";
        cin >> a >> b >> c >> d;
        vector<double> x = giai_bac3(a, b, c, d);
        in_nghiem(x);
        system("pause");
    }
    else if (bac == 4) {
        double a, b, c, d, e;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Nhập hệ số a b c d e: ";
        cin >> a >> b >> c >> d >> e;
        vector<double> x = giai_bac4(a, b, c, d, e);
        in_nghiem(x);
        system("pause");
    }
    else {
        cout << "Không hỗ trợ.\n";
    }
}