#include <iostream>
#include <string>
#include <vector>

using namespace std;

// Lớp cơ sở Phương tiện
class PhuongTien {
protected:
    string tuyenDuong;
    int sucChua;
    string trangThai; // "dung gio", "tre", "huy"
    int soChoDaDung;
    
public:
    PhuongTien(string tuyen, int sucChua) 
        : tuyenDuong(tuyen), sucChua(sucChua), trangThai("dung gio"), soChoDaDung(0) {}
    
    virtual ~PhuongTien() {}
    
    string getTuyenDuong() { return tuyenDuong; }
    int getSucChua() { return sucChua; }
    string getTrangThai() { return trangThai; }
    int getSoChoDaDung() { return soChoDaDung; }
    
    void setTrangThai(string status) { trangThai = status; }
    
    bool conChoTrong() {
        return soChoDaDung < sucChua;
    }
    
    bool datCho() {
        if (conChoTrong()) {
            soChoDaDung++;
            return true;
        }
        return false;
    }
    
    void huyCho() {
        if (soChoDaDung > 0) {
            soChoDaDung--;
        }
    }
    
    virtual double tinhThoiGianDiChuyen(double khoangCach) {
        return khoangCach / 40.0; // Giả sử tốc độ trung bình 40 km/h
    }
    
    virtual void hienThiThongTin() {
        cout << "Tuyen: " << tuyenDuong << ", Suc chua: " << sucChua;
        cout << ", Cho da dung: " << soChoDaDung << ", Trang thai: " << trangThai;
    }
};

// Lớp Xe buýt tốc hành kế thừa từ Phương tiện
class XeBuytTocHanh : public PhuongTien {
private:
    int soDungGiam; // Số điểm dừng ít hơn xe thường
    
public:
    XeBuytTocHanh(string tuyen, int sucChua, int soDungGiam) 
        : PhuongTien(tuyen, sucChua), soDungGiam(soDungGiam) {}
    
    double tinhThoiGianDiChuyen(double khoangCach) override {
        // Xe tốc hành nhanh hơn 20% so với xe thường
        return (khoangCach / 40.0) * 0.8;
    }
    
    void hienThiThongTin() override {
        cout << "Xe buyt toc hanh - ";
        PhuongTien::hienThiThongTin();
        cout << ", So diem dung giam: " << soDungGiam << endl;
    }
    
    int getSoDungGiam() { return soDungGiam; }
};

// Lớp Tàu hỏa
class TauHoa : public PhuongTien {
private:
    int soToa;
    
public:
    TauHoa(string tuyen, int sucChua, int soToa) 
        : PhuongTien(tuyen, sucChua), soToa(soToa) {}
    
    void hienThiThongTin() override {
        cout << "Tau hoa - ";
        PhuongTien::hienThiThongTin();
        cout << ", So toa: " << soToa << endl;
    }
    
    int getSoToa() { return soToa; }
};

// Lớp Trạm
class Tram {
private:
    string tenTram;
    string viTri;
    string loaiTram; // "xe buyt", "tau hoa"
    vector<PhuongTien*> lichTrinh;
    
public:
    Tram(string ten, string viTri, string loai) 
        : tenTram(ten), viTri(viTri), loaiTram(loai) {}
    
    ~Tram() {
        // Không xóa các phương tiện vì chúng được quản lý ở nơi khác
        lichTrinh.clear();
    }
    
    string getTenTram() { return tenTram; }
    string getViTri() { return viTri; }
    string getLoaiTram() { return loaiTram; }
    
    bool themLichTrinh(PhuongTien* phuongTien) {
        if (lichTrinh.size() >= 20) { // Giới hạn 20 lịch trình mỗi ngày
            cout << "Khong the them lich trinh. Tram da qua tai!" << endl;
            return false;
        }
        
        lichTrinh.push_back(phuongTien);
        return true;
    }
    
    void hienThiLichTrinh() {
        cout << "\nLich trinh cua tram " << tenTram << " (" << loaiTram << "):" << endl;
        for (int i = 0; i < lichTrinh.size(); i++) {
            cout << i+1 << ". ";
            lichTrinh[i]->hienThiThongTin();
        }
    }
    
    int getSoLuongLichTrinh() {
        return lichTrinh.size();
    }
};

// Lớp Hành khách
class HanhKhach {
private:
    string ten;
    string id;
    vector<PhuongTien*> veDaDat;
    
public:
    HanhKhach(string ten, string id) : ten(ten), id(id) {}
    
    string getTen() { return ten; }
    string getId() { return id; }
    
    bool datVe(PhuongTien* phuongTien) {
        if (phuongTien->datCho()) {
            veDaDat.push_back(phuongTien);
            cout << "Dat ve thanh cong cho " << ten << " tren tuyen " 
                 << phuongTien->getTuyenDuong() << endl;
            return true;
        } else {
            cout << "Khong the dat ve. Phuong tien da het cho!" << endl;
            return false;
        }
    }
    
    void huyVe(PhuongTien* phuongTien) {
        for (auto it = veDaDat.begin(); it != veDaDat.end(); ++it) {
            if (*it == phuongTien) {
                phuongTien->huyCho();
                veDaDat.erase(it);
                cout << "Huy ve thanh cong cho " << ten << " tren tuyen " 
                     << phuongTien->getTuyenDuong() << endl;
                return;
            }
        }
        cout << "Khong tim thay ve de huy!" << endl;
    }
    
    void hienThiVeDaDat() {
        cout << "\nVe da dat cua hanh khach " << ten << ":" << endl;
        for (int i = 0; i < veDaDat.size(); i++) {
            cout << i+1 << ". Tuyen: " << veDaDat[i]->getTuyenDuong() 
                 << ", Trang thai: " << veDaDat[i]->getTrangThai() << endl;
        }
    }
};

// Hàm main
int main() {
    cout << "=== HE THONG QUAN LY TRAM GIAO THONG CONG CONG ===" << endl;
    
    // Tạo các phương tiện
    PhuongTien xe1("Tuyen 10", 50);
    XeBuytTocHanh xe2("Tuyen 15", 40, 5);
    TauHoa tau1("Tuyen S1", 200, 4);
    
    // Tạo các trạm
    Tram tram1("Ben Thanh", "Quan 1", "xe buyt");
    Tram tram2("Ga Sai Gon", "Quan 3", "tau hoa");
    
    // Tạo hành khách
    HanhKhach khach1("Nguyen Van A", "HK001");
    HanhKhach khach2("Tran Thi B", "HK002");
    
    // Thêm lịch trình vào trạm
    tram1.themLichTrinh(&xe1);
    tram1.themLichTrinh(&xe2);
    tram2.themLichTrinh(&tau1);
    
    // Đặt vé cho hành khách
    khach1.datVe(&xe1);
    khach1.datVe(&tau1);
    khach2.datVe(&xe2);
    
    // Hiển thị thông tin
    cout << "\n=== THONG TIN PHUONG TIEN ===" << endl;
    xe1.hienThiThongTin(); cout << endl;
    xe2.hienThiThongTin(); 
    tau1.hienThiThongTin(); 
    
    cout << "\n=== THONG TIN TRAM ===" << endl;
    tram1.hienThiLichTrinh();
    tram2.hienThiLichTrinh();
    
    cout << "\n=== THONG TIN HANH KHACH ===" << endl;
    khach1.hienThiVeDaDat();
    khach2.hienThiVeDaDat();
    
    // Minh họa tính đa hình
    cout << "\n=== TINH THOI GIAN DI CHUYEN (MINH HOA DA HINH) ===" << endl;
    double khoangCach = 60; // 60 km
    
    cout << "Thoi gian di chuyen cua xe buyt thuong: " 
         << xe1.tinhThoiGianDiChuyen(khoangCach) << " gio" << endl;
    
    cout << "Thoi gian di chuyen cua xe buyt toc hanh: " 
         << xe2.tinhThoiGianDiChuyen(khoangCach) << " gio" << endl;
    
    // Thử đặt vé khi hết chỗ
    cout << "\n=== TEST HET CHO ===" << endl;
    // Tạo một xe có sức chứa nhỏ để test
    PhuongTien xeTest("Tuyen Test", 2);
    Tram tramTest("Tram Test", "Test", "xe buyt");
    tramTest.themLichTrinh(&xeTest);
    
    HanhKhach khachTest1("Test 1", "T001");
    HanhKhach khachTest2("Test 2", "T002");
    HanhKhach khachTest3("Test 3", "T003");
    
    khachTest1.datVe(&xeTest);
    khachTest2.datVe(&xeTest);
    khachTest3.datVe(&xeTest); // Sẽ thất bại vì hết chỗ
    
    // Hủy vé và thử lại
    cout << "\n=== TEST HUY VE ===" << endl;
    khachTest1.huyVe(&xeTest);
    khachTest3.datVe(&xeTest); // Lần này sẽ thành công
    
    cout << "\n=== KET THUC CHUONG TRINH ===" << endl;
    return 0;
}