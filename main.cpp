#include <iostream>
#include <conio.h>
#include <windows.h>
#include "GiaoDien.h"
#include "BienToanCuc.h"

using namespace std;

int main() {
    SetConsoleOutputCP(65001);

    cout << "\033[2J";
    ve_giao_dien();

    while (true) {
        char phim = _getch();
        if (phim == 'q' || phim == 'Q' || phim == '\x1b') break;

        switch (phim) {
        case 'w': case 'W': if (hang_dang_chon > 0) hang_dang_chon--; break;
        case 's': case 'S': if (hang_dang_chon < SO_HANG - 1) hang_dang_chon++; break;
        case 'a': case 'A': if (cot_dang_chon > 0) cot_dang_chon--; break;
        case 'd': case 'D': if (cot_dang_chon < SO_COT - 1) cot_dang_chon++; break;
        case 'e': case 'E': case '\r':
            xu_ly_nut_bam(nut_bam[hang_dang_chon][cot_dang_chon]);
            break;
        }

        ve_giao_dien();
    }

    return 0;
}