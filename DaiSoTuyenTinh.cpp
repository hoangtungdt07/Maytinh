#define _USE_MATH_DEFINES
#include "TienIch.h"
#include "DaiSoTuyenTinh.h"

const double EPS_DET = 1e-9;
const int MAX_MA_TRAN = 4;
vector<vector<vector<double>>> ma_tran(MAX_MA_TRAN);
int so_hang[MAX_MA_TRAN] = { 0 };
int so_cot[MAX_MA_TRAN] = { 0 };
//1 : Giải hệ phương trình


// Tính định thức 
double det_matrix(vector<vector<double>> mat) {
    int n = mat.size();
    double det = 1.0;
    for (int i = 0; i < n; ++i) {
        // tìm pivot
        int pivot = i;
        for (int r = i + 1; r < n; ++r)
            if (fabs(mat[r][i]) > fabs(mat[pivot][i])) pivot = r;
        if (fabs(mat[pivot][i]) < EPS_DET) {
            return 0.0; // pivot gần 0 => định thức = 0
        }
        if (pivot != i) {
            swap(mat[pivot], mat[i]);
            det = -det;
        }
        det *= mat[i][i];
        double inv = 1.0 / mat[i][i];
        for (int r = i + 1; r < n; ++r) {
            double factor = mat[r][i] * inv;
            for (int c = i; c < n; ++c) {
                mat[r][c] -= factor * mat[i][c];
            }
        }
    }
    return det;
}

// Hàm tạo ma trận A từ vector a (n x n) và vector b (n)
vector<vector<double>> build_matrix_A(const vector<double>& a, int n) {
    vector<vector<double>> A(n, vector<double>(n));
    int idx = 0;
    for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) A[i][j] = a[idx++];
    return A;
}

// Hàm thay cột j (0-based) bằng vector b và trả về ma trận mới
vector<vector<double>> replace_column(const vector<vector<double>>& A, const vector<double>& b, int j) {
    int n = A.size();
    vector<vector<double>> M = A;
    for (int i = 0; i < n; i++) M[i][j] = b[i];
    return M;
}

// Xử lý kết quả 
void print_solution_vars(const vector<double>& sol) {
    const char* names[] = { "x","y","z","t" };
    for (int i = 0; i < (int)sol.size(); ++i) {
        cout << names[i] << " = " << lam_sach_chuoi_so_thuc(sol[i]) << endl;
    }
    // Cập nhật màn hình chính
    if (!sol.empty()) {
        man_hinh_hien_tai = "x=" + lam_sach_chuoi_so_thuc(sol[0]);
        vua_tinh_xong = true;
    }
}

// Giải hệ n ẩn 
void giai_he_cramer(int n) {
    system("cls");
    cout << "Giải hệ " << n << " ẩn (nhập ma trận hệ số và vector b):\n";
    vector<double> a(n * n);
    vector<double> b(n);

    for (int i = 0; i < n; i++) {
        cout << "Nhập dòng " << i + 1 << " (";
        for (int j = 0; j < n; j++) {
            cout << "a" << i + 1 << j + 1;
            if (j < n - 1) cout << " ";
        }
        cout << " | b" << i + 1 << "): ";

        for (int j = 0; j < n; j++) cin >> a[i * n + j];
        cin >> b[i];
    }

    vector<vector<double>> A = build_matrix_A(a, n);
    double D = det_matrix(A);

    if (fabs(D) > EPS_DET) {
        vector<double> sol(n);
        for (int j = 0; j < n; j++) {
            vector<vector<double>> Aj = replace_column(A, b, j);
            double Dj = det_matrix(Aj);
            sol[j] = Dj / D;
        }
        cout << "Hệ có nghiệm duy nhất:\n";
        print_solution_vars(sol);
    }
    else {
        bool someNonZero = false;
        for (int j = 0; j < n; j++) {
            vector<vector<double>> Aj = replace_column(A, b, j);
            double Dj = det_matrix(Aj);
            if (fabs(Dj) > EPS_DET) someNonZero = true;
        }
        if (someNonZero)
            cout << "Hệ vô nghiệm.\n";
        else
            cout << "Hệ có vô số nghiệm.\n";
    }

    man_hinh_hien_tai = " ";
    vua_tinh_xong = true;
    system("pause");
}
void xu_ly_mode_3_giai_he() {
    system("cls");
    cout << "Giải hệ phương trình\n";
    cout << "1. Hệ 2 ẩn\n";
    cout << "2. Hệ 3 ẩn\n";
    cout << "3. Hệ 4 ẩn\n";
    cout << "Chọn: ";
    int chon;
    cin >> chon;
    if (chon == 1) {
        giai_he_cramer(2);
    }
    else if (chon == 2) {
        giai_he_cramer(3);
    }
    else if (chon == 3) {
        giai_he_cramer(4);
    }
    else {
        cout << "Lựa chonh không hợp lệ.\n";
        system("pause");
    }
}
//===============================================

//2 : Ma trận

//Nhập ma trận
void nhap_ma_tran(int idx) {
    if (idx < 0 || idx >= MAX_MA_TRAN) return;

    cout << "Nhập số hàng của ma trận " << idx + 1 << ": ";
    cin >> so_hang[idx];
    cout << "Nhập số cột của ma trận " << idx + 1 << ": ";
    cin >> so_cot[idx];

    ma_tran[idx] = vector<vector<double>>(so_hang[idx], vector<double>(so_cot[idx]));

    for (int i = 0; i < so_hang[idx]; i++) {
        for (int j = 0; j < so_cot[idx]; j++) {
            cout << "Ma trận " << idx + 1 << "[" << i << "][" << j << "] = ";
            cin >> ma_tran[idx][i][j];
        }
    }

    cout << "Ma trận " << idx + 1 << " vừa nhập:\n";
    for (int i = 0; i < so_hang[idx]; i++) {
        for (int j = 0; j < so_cot[idx]; j++)
            cout << setw(10) << ma_tran[idx][i][j] << " ";
        cout << endl;
    }

    system("pause");
}

//In ma trận
void in_ma_tran(const vector<vector<double>>& M) {
    for (const auto& row : M) {
        for (double val : row) cout << setw(10) << lam_sach_chuoi_so_thuc(val) << " ";
        cout << endl;
    }
}

//Menu chọn ma trận
void xu_ly_mode_4_ma_tran_full() {
    while (true) {
        system("cls");
        cout << "Bạn có thể tạo tối đa " << MAX_MA_TRAN << " ma trận.\n";
        cout << "Chức năng Ma trận:\n";
        cout << "1. Nhập ma trận\n";
        cout << "2. Cộng hai ma trận\n";
        cout << "3. Nhân hai ma trận\n";
        cout << "4. Nhân ma trận với số\n";
        cout << "5. Định thức ma trận (vuông)\n";
        cout << "6. Ma trận nghịch đảo (vuông)\n";
        cout << "0. Thoát Mode Ma trận\n";
        cout << "Chọn: ";
        int chon; cin >> chon;

        if (chon == 0) break;

        int idx1, idx2;
        double scalar;

        switch (chon) {

        case 1: { // Nhập ma trận
            cout << "Chọn ma trận (1-" << MAX_MA_TRAN << "): ";
            cin >> idx1; idx1--;

            if (idx1 < 0 || idx1 >= MAX_MA_TRAN) break;

            cout << "Nhập số hàng: ";
            cin >> so_hang[idx1];

            cout << "Nhập số cột: ";
            cin >> so_cot[idx1];

            ma_tran[idx1] = vector<vector<double>>(so_hang[idx1], vector<double>(so_cot[idx1]));

            for (int i = 0; i < so_hang[idx1]; i++) {
                cout << "Nhập dòng " << i + 1 << ": ";
                for (int j = 0; j < so_cot[idx1]; j++)
                    cin >> ma_tran[idx1][i][j];
            }

            cout << "Ma trận vừa nhập:\n";
            in_ma_tran(ma_tran[idx1]);

            system("pause");
            break;
        }

        case 2: { // Cộng hai ma trận
            cout << "Chọn ma trận 1: "; cin >> idx1; idx1--;
            cout << "Chọn ma trận 2: "; cin >> idx2; idx2--;

            if (idx1 < 0 || idx1 >= MAX_MA_TRAN || idx2 < 0 || idx2 >= MAX_MA_TRAN) break;
            if (ma_tran[idx1].empty() || ma_tran[idx2].empty()) break;
            if (so_hang[idx1] != so_hang[idx2] || so_cot[idx1] != so_cot[idx2]) break;

            vector<vector<double>> res(so_hang[idx1], vector<double>(so_cot[idx1]));

            for (int i = 0; i < so_hang[idx1]; i++)
                for (int j = 0; j < so_cot[idx1]; j++)
                    res[i][j] = ma_tran[idx1][i][j] + ma_tran[idx2][i][j];

            cout << "Kết quả cộng hai ma trận:\n";
            in_ma_tran(res);
            system("pause");
            break;
        }

        case 3: { // Nhân hai ma trận
            cout << "Chọn ma trận: "; cin >> idx1; idx1--;
            cout << "Chọn ma trận: "; cin >> idx2; idx2--;

            if (idx1 < 0 || idx1 >= MAX_MA_TRAN || idx2 < 0 || idx2 >= MAX_MA_TRAN) break;
            if (ma_tran[idx1].empty() || ma_tran[idx2].empty()) break;
            if (so_cot[idx1] != so_hang[idx2]) break;

            vector<vector<double>> res(so_hang[idx1], vector<double>(so_cot[idx2], 0));

            for (int i = 0; i < so_hang[idx1]; i++)
                for (int j = 0; j < so_cot[idx2]; j++)
                    for (int k = 0; k < so_cot[idx1]; k++)
                        res[i][j] += ma_tran[idx1][i][k] * ma_tran[idx2][k][j];

            cout << "Kết quả nhân hai ma trận:\n";
            in_ma_tran(res);
            system("pause");
            break;
        }

        case 4: { // Nhân ma trận với số
            cout << "Chọn ma trận: "; cin >> idx1; idx1--;

            if (idx1 < 0 || idx1 >= MAX_MA_TRAN) break;
            if (ma_tran[idx1].empty()) break;

            cout << "Nhập hệ số: ";
            cin >> scalar;

            vector<vector<double>> res = ma_tran[idx1];

            for (int i = 0; i < so_hang[idx1]; i++)
                for (int j = 0; j < so_cot[idx1]; j++)
                    res[i][j] *= scalar;

            cout << "Kết quả nhân ma trận với số:\n";
            in_ma_tran(res);

            system("pause");
            break;
        }

        case 5: { // Định thức
            cout << "Chọn ma trận (vuông): "; cin >> idx1; idx1--;

            if (idx1 < 0 || idx1 >= MAX_MA_TRAN) break;
            if (ma_tran[idx1].empty() || so_hang[idx1] != so_cot[idx1]) break;

            double d = det_matrix(ma_tran[idx1]);

            cout << "Dinh thuc = " << lam_sach_chuoi_so_thuc(d) << endl;
            system("pause");
            break;
        }

        case 6: { // Ma trận nghịch đảo
            cout << "Chọn ma trận (vuông): "; cin >> idx1; idx1--;

            if (idx1 < 0 || idx1 >= MAX_MA_TRAN) break;
            if (ma_tran[idx1].empty() || so_hang[idx1] != so_cot[idx1]) break;

            double D = det_matrix(ma_tran[idx1]);

            if (fabs(D) < EPS_DET) {
                cout << "Ma trận không có nghịch đảo!\n";
                system("pause");
                break;
            }

            int n = so_hang[idx1];
            vector<vector<double>> adj(n, vector<double>(n, 0));

            for (int i = 0; i < n; i++) {
                for (int j = 0; j < n; j++) {

                    vector<vector<double>> minor;

                    for (int r = 0; r < n; r++) {
                        if (r == i) continue;

                        vector<double> row;
                        for (int c = 0; c < n; c++) {
                            if (c == j) continue;
                            row.push_back(ma_tran[idx1][r][c]);
                        }

                        minor.push_back(row);
                    }

                    adj[j][i] = ((i + j) % 2 == 0 ? 1 : -1) * det_matrix(minor);
                }
            }

            vector<vector<double>> inv(n, vector<double>(n));

            for (int i = 0; i < n; i++)
                for (int j = 0; j < n; j++)
                    inv[i][j] = adj[i][j] / D;

            cout << "Ma trận nghịch đảo:\n";
            in_ma_tran(inv);

            system("pause");
            break;
        }

        default:
            break;
        }
    }
}