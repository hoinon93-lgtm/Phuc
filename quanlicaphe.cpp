
#include "QuanLyQuanCaPhe.h"
#include <iostream>
#include <iomanip>
#include <list>
#include <fstream>
using namespace std;

// ============================
// 1. Clear screen
// ============================
void ClearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

// ============================
// 2. Header điều hướng (breadcrumb)
// ============================
void TieuDeChucNang(const string& title) {
    ClearScreen();
    cout << "==============================\n";
    cout << "   " << title << "\n";
    cout << "==============================\n\n";
}

// ============================
// 3. Cho phép thoát giữa chừng
// ============================
bool KiemTraThoat(const string& input) {
    return (input == "0" || input == "q" || input == "Q");
}

void DungManHinh() {
    cout << "\nNhan Enter de tiep tuc...";
    cin.ignore();
}

// Điều khiển phân trang
void XuatDanhSachTheoTrang(int soLuong, int& trang, int tongTrang) {
    cout << "\nTrang " << trang << "/" << tongTrang;
    cout << "  |  (N)ext   (P)revious   (Q)uit";
    cout << "\nNhap lua chon: ";
}



// ============================
//   Lớp Đồ Uống
// ============================
CDoUong::CDoUong() : GiaBan(0), SoLuong(0) {}
CDoUong::CDoUong(string ma, string ten, string loai, double gia, int sl)
    : MaDoUong(ma), TenDoUong(ten), LoaiDoUong(loai), GiaBan(gia), SoLuong(sl) {
}

void CDoUong::Nhap() {
    string tmp;

    cout << "Nhap ma do uong (0 de thoat): ";
    getline(cin, tmp);
    if (KiemTraThoat(tmp)) return;
    MaDoUong = tmp;

    cout << "Nhap ten: ";
    getline(cin, TenDoUong);

    cout << "Nhap loai: ";
    getline(cin, LoaiDoUong);

    cout << "Nhap gia: "; cin >> GiaBan;
    cout << "Nhap so luong: "; cin >> SoLuong;
    cin.ignore();
}

void CDoUong::Xuat() const {
    cout << left << setw(10) << MaDoUong
        << setw(25) << TenDoUong
        << setw(15) << LoaiDoUong
        << setw(10) << GiaBan
        << setw(10) << SoLuong << endl;
}

bool CDoUong::KiemTraTonKho(int soLuongYeuCau) const {
    return SoLuong >= soLuongYeuCau;
}
void CDoUong::CapNhatSoLuong(int thayDoi) { SoLuong += thayDoi; }

string CDoUong::GetMaDoUong() const { return MaDoUong; }
string CDoUong::GetTenDoUong() const { return TenDoUong; }
string CDoUong::GetLoaiDoUong() const { return LoaiDoUong; }
double CDoUong::GetGiaBan() const { return GiaBan; }
int CDoUong::GetSoLuong() const { return SoLuong; }

void CDoUong::SetTenDoUong(string ten) { TenDoUong = ten; }
void CDoUong::SetLoaiDoUong(string loai) { LoaiDoUong = loai; }
void CDoUong::SetGiaBan(double gia) { GiaBan = gia; }
void CDoUong::SetSoLuong(int sl) { SoLuong = sl; }

// ============================
//   DS Đồ Uống (có phân trang + bảng)
// ============================
void CDanhSachDoUong::XuatDanhSachTheoTrang() const {
    const int perPage = 5;
    int tong = ds.size();
    if (tong == 0) {
        cout << "Danh sach rong!";
        return;
    }

    int tongTrang = (tong + perPage - 1) / perPage;
    int trang = 1;

    list<CDoUong>::const_iterator it;

    while (true) {
        ClearScreen();
        cout << "===== DANH SACH DO UONG =====\n";
        cout << left << setw(10) << "Ma"
            << setw(25) << "Ten"
            << setw(15) << "Loai"
            << setw(10) << "Gia"
            << setw(10) << "SL" << endl;
        cout << string(70, '-') << endl;

        int start = (trang - 1) * perPage;
        int index = 0;

        for (it = ds.begin(); it != ds.end(); ++it) {
            if (index >= start && index < start + perPage)
                it->Xuat();
            index++;
        }

        XuatDanhSachTheoTrang(tong, trang, tongTrang);

        char ch; cin >> ch; cin.ignore();
        if (ch == 'N' || ch == 'n') { if (trang < tongTrang) trang++; }
        else if (ch == 'P' || ch == 'p') { if (trang > 1) trang--; }
        else if (ch == 'Q' || ch == 'q') break;
    }
}

// ============================
//   Khách hàng
// ============================
CKhachHang::CKhachHang() {}
CKhachHang::CKhachHang(string ma, string ten, string sdt)
    : MaKH(ma), TenKH(ten), SDT(sdt) {
}

void CKhachHang::Nhap() {
    cout << "Nhap ma KH (0 de thoat): ";
    getline(cin, MaKH);
    if (KiemTraThoat(MaKH)) return;

    cout << "Nhap ten: "; getline(cin, TenKH);
    cout << "Nhap SDT: "; getline(cin, SDT);
}

void CKhachHang::Xuat() const {
    cout << left << setw(10) << MaKH
        << setw(25) << TenKH
        << setw(15) << SDT << endl;
}

// ============================
// Hoá đơn + phân trang 
// ============================
void CDanhSachHoaDon::XuatDanhSachTheoTrang() const {
    const int perPage = 5;
    int tong = ds.size();
    if (tong == 0) {
        cout << "Danh sach rong!";
        return;
    }

    int tongTrang = (tong + perPage - 1) / perPage;
    int trang = 1;

    while (true) {
        ClearScreen();
        cout << "===== DANH SACH HOA DON =====\n";

        int start = (trang - 1) * perPage;
        int index = 0;

        for (auto& hd : ds) {
            if (index >= start && index < start + perPage)
                hd.Xuat();
            index++;
        }

        XuatDanhSachTheoTrang(tong, trang, tongTrang);

        char ch; cin >> ch; cin.ignore();
        if (ch == 'N' || ch == 'n') { if (trang < tongTrang) trang++; }
        else if (ch == 'P' || ch == 'p') { if (trang > 1) trang--; }
        else if (ch == 'Q' || ch == 'q') break;
    }
}

// ============================
// Menu chính + tiêu đề điều hướng
// ============================
void CQuanLyQuanCaPhe::MenuDoUong() {
    int ch;
    do {
        TieuDeChucNang("Quan ly do uong");
        cout << "1. Them do uong\n";
        cout << "2. Xoa do uong\n";
        cout << "3. Sua do uong\n";
        cout << "4. Xem danh sach (phan trang)\n";
        cout << "0. Thoat\n";
        cout << "Nhap: "; cin >> ch; cin.ignore();

        switch (ch) {
        case 1: TieuDeChucNang("Quan ly do uong --> Them do uong"); dsDoUong.Them(); DungManHinh(); break;
        case 2: TieuDeChucNang("Quan ly do uong --> Xoa do uong"); XoaDoUong(); break;
        case 3: TieuDeChucNang("Quan ly do uong --> Sua do uong"); SuaDoUong(); break;
        case 4: dsDoUong.XuatDanhSachTheoTrang(); DungManHinh(); break;
        }

    } while (ch != 0);
}

// ============================
// MENU CHÍNH TỔNG
// ============================
void CQuanLyQuanCaPhe::MenuChinh() {
    int ch;
    do {
        TieuDeChucNang("QUAN LY QUAN CA PHE");

        cout << "1. Quan ly do uong\n";
        cout << "2. Quan ly khach hang\n";
        cout << "3. Quan ly hoa don\n";
        cout << "4. Luu du lieu\n";
        cout << "5. Doc du lieu\n";
        cout << "0. Thoat\n";

        cout << "Nhap lua chon: "; cin >> ch; cin.ignore();

        switch (ch) {
        case 1: MenuDoUong(); break;
        case 2: MenuKhachHang(); break;
        case 3: HienThiHoaDon(); break;
        case 4: LuuDanhSach(); break;
        case 5: DocDanhSach(); break;
        }
    } while (ch != 0);
}
int main() {
    CQuanLyQuanCaPhe app; 
    app.DocDanhSach(); // load data nếu có 
    app.MenuChinh();
    app.LuuDanhSach(); // lưu trước khi thoát 
    return 0;

