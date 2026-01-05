#include "GiaoDien.h"
#include "BienToanCuc.h"
#include <chrono>
#include <thread>
using namespace std::chrono_literals;

// Copy hàm mo_menu_mode và sửa nội dung
void mo_menu_mode() {
    system("cls");
    cout << "Lựa chọn tính năng để tiếp tục: \n ";
    cout << "1 : Đơn vị góc \n";
    cout << "2 : Tính tổng và tích chuỗi số \n";
    cout << "3 : Giải hệ phương trình \n";
    cout << "4 : Ma trận\n";
    cout << "5 : Giải phương trình \n";
    int chon;
    cin >> chon;

    if (chon == 1) {
        system("cls");
        cout << "1. Degree\n2. Radian\nChọn: ";
        int opt;
        cin >> opt;
        if (opt == 1) {
            don_vi_goc = 1;
            cout << "Đã chọn : Degree\n";
        }
        else if (opt == 2) {
            don_vi_goc = 2;
            cout << "Đã chọn : Radian\n";
        }
        else {
            cout << "Tính năng đang được phát triển!\n";
        }
        system("pause");
    }

    else if (chon == 2) {
        system("cls");
        cout << "Tính tổng và tích chuỗi số :\n";
        cout << "1. Tổng \n";
        cout << "2. Tích \n";
        cout << "Chọn: ";
        int lua;
        cin >> lua;

        string f;
        double a, b;
        cout << "Nhập biểu thức f(i): ";
        cin >> f;
        cout << "Nhập cận dưới a: ";
        cin >> a;
        cout << "Nhập cận trên b: ";
        cin >> b;

        auto thay = [&](string s, double gt) {
            string res;
            for (int i = 0; i < (int)s.size(); i++) {
                if (s[i] == 'i') res += "(" + to_string(gt) + ")";
                else res += s[i];
            }
            return res;
            };

        try {
            double kq;
            if (lua == 1) { // Tong
                kq = 0;
                for (int i = (int)a; i <= (int)b; i++)
                    kq += tinh_gia_tri(thay(f, i));
                cout << "Tổng f(i) với i từ " << a << "->" << b << " = " << lam_sach_chuoi_so_thuc(kq) << endl;
            }
            else if (lua == 2) { // Tich
                kq = 1;
                for (int i = (int)a; i <= (int)b; i++)
                    kq *= tinh_gia_tri(thay(f, i));
                cout << "Tích f(i) với i từ " << a << "->" << b << " = " << lam_sach_chuoi_so_thuc(kq) << endl;
            }
            else {
                cout << "Lựa chọn không hợp lệ!\n";
            }
        }
        catch (const exception& e) {
            cout << "Lỗi: " << e.what() << endl;
        }

        system("pause");
    }
    else if (chon == 3) xu_ly_mode_3_giai_he();
    else if (chon == 4) xu_ly_mode_4_ma_tran_full();
    else if (chon == 5) giai_pt();
}

void ve_giao_dien() {
    SetConsoleOutputCP(65001); // sử dụng UTF-8
    cout << "\033[H";
    Sleep(2);
    cout << "+--------------------------------------------+\n";
    string tieu_de = "CASIO fx-991VN PLUS";
    int do_rong = CHIEU_RONG_NOI_DUNG;
    int le_trai = (do_rong - (int)tieu_de.length()) / 2;
    cout << "|" << string(le_trai, ' ') << tieu_de
        << string(do_rong - le_trai - (int)tieu_de.length(), ' ') << "|\n";
    cout << "|--------------------------------------------|\n";

    string hien_bieu_thuc = bieu_thuc;
    string dong_thu_hai = "";

    if (dang_calc) {
        // Nếu đang CALC, dòng 1 hiện x=
        hien_bieu_thuc = "x=" + gia_tri_calc;
    }
    else {
        if (bieu_thuc.empty() && !vua_tinh_xong) hien_bieu_thuc = "0";
        if (hien_bieu_thuc.length() > CHIEU_RONG_MAN_HINH_NOI)
            hien_bieu_thuc = "..." + hien_bieu_thuc.substr(hien_bieu_thuc.length() - (CHIEU_RONG_MAN_HINH_NOI - 3));

        if (vua_tinh_xong) dong_thu_hai = man_hinh_hien_tai;
    }

    cout << "|  " << setw(CHIEU_RONG_MAN_HINH_NOI) << right << hien_bieu_thuc << "  |\n";
    cout << "|  " << setw(CHIEU_RONG_MAN_HINH_NOI) << right << dong_thu_hai << "  |\n";

    cout << "|--------------------------------------------|\n";

    for (int r = 0; r < SO_HANG; r++) {
        cout << "| ";
        for (int c = 0; c < SO_COT; c++) {
            string nhan = nut_bam[r][c];
            if (r == hang_dang_chon && c == cot_dang_chon)
                cout << "[" << setw(5) << nhan << "]";
            else
                cout << " " << setw(5) << nhan << " ";
        }
        cout << " |\n";
    }
    cout << "+--------------------------------------------+\n";
    cout << "Điều khiển bằng WASD, E hoặc Enter để chọn, Q hoặc Esc để thoát.\n";
    cout << "Hàm log xác định bởi log(a,b) với a là cơ số.\n";
    cout << "Hàm root xác định bởi root(a,b) nghĩa là căn bậc a của b.\n";

}


void xu_ly_nut_bam(const string& nut) {
    if (nut != "=") {
        if (vua_tinh_xong) {
            if (isdigit(nut[0]) || nut == "(") bieu_thuc = "";
        }
        vua_tinh_xong = false;
        if (bieu_thuc.find("Error") != string::npos) bieu_thuc = "";
    }

    if (nut == "ON") {}
    else if (nut == "AC") {
        man_hinh_hien_tai = "0";
        bieu_thuc = "";
        vua_tinh_xong = false;
        dang_calc = false;
        gia_tri_calc = "";
    }
    else if (nut == "C" || nut == "DEL") {
        if (!bieu_thuc.empty()) bieu_thuc.pop_back();
        vua_tinh_xong = false;
        if (dang_calc && !gia_tri_calc.empty()) gia_tri_calc.pop_back();
    }
    else if (nut == "MODE") {
        mo_menu_mode();
    }
}