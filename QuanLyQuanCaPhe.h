#ifndef QUANLYQUANCAPHE_H
#define QUANLYQUANCAPHE_H

#include <iostream>
#include <string>
#include <list>
#include <fstream>
#include <iomanip>
using namespace std;

// -------------------------
// Các hàm tiện ích giao diện (BỔ SUNG THEO YÊU CẦU)
void ClearScreen();
void TieuDeChucNang(const string& title);
bool KiemTraThoat(const string& input);
void DungManHinh();
void XuatDanhSachTheoTrang(int soLuong, int& trang, int tongTrang);

// -------------------------
// Lớp Đồ uống
class CDoUong {
private:
    string MaDoUong;
    string TenDoUong;
    string LoaiDoUong;
    double GiaBan;
    int SoLuong;

public:
    CDoUong();
    CDoUong(string ma, string ten, string loai, double gia, int sl);

    void Nhap();
    void Xuat() const;
    bool KiemTraTonKho(int soLuongYeuCau) const;
    void CapNhatSoLuong(int thayDoi);

    string GetMaDoUong() const;
    string GetTenDoUong() const;
    string GetLoaiDoUong() const;
    double GetGiaBan() const;
    int GetSoLuong() const;

    void SetTenDoUong(string ten);
    void SetLoaiDoUong(string loai);
    void SetGiaBan(double gia);
    void SetSoLuong(int sl);
};

// -------------------------
// Lớp khách hàng cơ bản
class CKhachHang {
protected:
    string MaKH;
    string TenKH;
    string SDT;

public:
    CKhachHang();
    CKhachHang(string ma, string ten, string sdt);

    virtual void Nhap();
    virtual void Xuat() const;

    string GetMaKH() const;
    string GetTenKH() const;
    string GetSDT() const;
};

// -------------------------
// Lớp khách hàng VIP kế thừa
class CKhachHangVIP : public CKhachHang {
private:
    double HeSoGiamGia;

public:
    CKhachHangVIP();
    CKhachHangVIP(string ma, string ten, string sdt, double heso);

    void Nhap() override;
    void Xuat() const override;
    double TinhTienThanhToan(double tongTien) const;

    double GetHeSoGiamGia() const;
};

// -------------------------
// Lớp hóa đơn
struct ItemHoaDon {
    CDoUong doUong;
    int soLuong;
};

class CHoaDon {
private:
    string MaHD;
    string MaKH;
    list<ItemHoaDon> DanhSachDoUong;
    double TongTien;
    string TrangThai;

public:
    CHoaDon();
    CHoaDon(string maHD, string maKH);

    void ThemDoUong(const CDoUong& douong, int soLuong);
    void TinhTongTien(bool isVIP = false, double heSoGiamGia = 0.0);
    void Xuat() const;
    void CapNhatTrangThai(string trangThai);

    string GetMaHD() const;
    string GetMaKH() const;
    double GetTongTien() const;
    string GetTrangThai() const;
};

// -------------------------
// Danh sách đồ uống
class CDanhSachDoUong {
private:
    list<CDoUong> ds;

public:
    void Them();
    void Xoa(const string& ma);
    void Sua(const string& ma);
    CDoUong* TimKiem(const string& ma);
    void XuatDanhSach() const;

    // BỔ SUNG: Xuất danh sách theo trang
    void XuatDanhSachTheoTrang() const;

    void LuuFile(const string& tenFile);
    void DocFile(const string& tenFile);
};

// -------------------------
// Danh sách khách hàng
class CDanhSachKhachHang {
private:
    list<CKhachHang*> ds;

public:
    ~CDanhSachKhachHang();

    void Them();
    void Xoa(const string& ma);
    void Sua(const string& ma);
    CKhachHang* TimKiem(const string& ma);
    void XuatDanhSach() const;

    // BỔ SUNG phân trang
    void XuatDanhSachTheoTrang() const;

    void LuuFile(const string& tenFile);
    void DocFile(const string& tenFile);
};

// -------------------------
// Danh sách hóa đơn
class CDanhSachHoaDon {
private:
    list<CHoaDon> ds;

public:
    void Them(const CHoaDon& hd);
    CHoaDon* TimKiem(const string& ma);
    void XuatDanhSach() const;

    // BỔ SUNG phân trang
    void XuatDanhSachTheoTrang() const;

    double TinhTongDoanhThu() const;
    void LuuFile(const string& tenFile);
    void DocFile(const string& tenFile);
};

// -------------------------
// Lớp tổng hợp quản lý quán cà phê
class CQuanLyQuanCaPhe {
private:
    CDanhSachDoUong dsDoUong;
    CDanhSachKhachHang dsKhachHang;
    CDanhSachHoaDon dsHoaDon;

public:
    void MenuChinh();

    void ThemDoUong();
    void XoaDoUong();
    void SuaDoUong();
    void TimDoUong();
    void HienThiDoUong();

    void ThemKhachHang();
    void XoaKhachHang();
    void SuaKhachHang();
    void TimKhachHang();
    void HienThiKhachHang();

    void TaoHoaDon();
    void CapNhatTrangThaiHoaDon();
    void HienThiHoaDon();
    void ThongKeDoanhThu();

    void LuuDanhSach();
    void DocDanhSach();

    void MenuDoUong();
    void MenuKhachHang();
    void MenuLuuDoc();
};

#endif
