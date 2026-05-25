#include <iostream>
#include <vector>
#include <string>
#include <memory>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <iomanip>
#include <utility>
#include <list>
#include <map>
#include <limits>
#include <stdexcept>
#include <windows.h>
#include <conio.h>
using namespace std;

// ================= EXCEPTION ESC =================
struct EscException {};

// ================= TOA DO DONG =================
int LEFT_BOX_X, LEFT_BOX_Y, LEFT_BOX_W, LEFT_BOX_H;
int RIGHT_BOX_X, RIGHT_BOX_Y, RIGHT_BOX_W, RIGHT_BOX_H;
int HUONG_DAN_DONG;

void layKichThuocConsole(int& cols, int& rows) {
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi);
    cols = csbi.srWindow.Right  - csbi.srWindow.Left + 1;
    rows = csbi.srWindow.Bottom - csbi.srWindow.Top  + 1;
}

void capNhatKichThuoc() {
    int cols, rows;
    layKichThuocConsole(cols, rows);
    if (cols < 80)  cols = 80;
    if (rows < 20)  rows = 20;
    LEFT_BOX_X = 1;
    LEFT_BOX_Y = 1;
    LEFT_BOX_W = cols * 33 / 100;
    LEFT_BOX_H = rows - 4;
    RIGHT_BOX_X = LEFT_BOX_X + LEFT_BOX_W + 2;
    RIGHT_BOX_Y = 1;
    RIGHT_BOX_W = cols - RIGHT_BOX_X - 2;
    RIGHT_BOX_H = rows - 4;
    HUONG_DAN_DONG = RIGHT_BOX_Y + RIGHT_BOX_H - 2;
}

// ================= TIEN ICH GIAO DIEN =================
void mau(int color) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}

void gotoxy(int x, int y) {
    COORD c; c.X = x; c.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), c);
}

void anConTro(bool an) {
    CONSOLE_CURSOR_INFO ci;
    GetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &ci);
    ci.bVisible = !an;
    SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &ci);
}

void veKhung(int x, int y, int width, int height) {
    for (int i = x; i <= x + width; i++) {
        gotoxy(i, y);          cout << char(205);
        gotoxy(i, y + height); cout << char(205);
    }
    for (int i = y; i <= y + height; i++) {
        gotoxy(x, i);          cout << char(186);
        gotoxy(x + width, i);  cout << char(186);
    }
    gotoxy(x, y);                    cout << char(201);
    gotoxy(x + width, y);            cout << char(187);
    gotoxy(x, y + height);           cout << char(200);
    gotoxy(x + width, y + height);   cout << char(188);
}

void veDuongKe(int x, int y, int width) {
    gotoxy(x, y);       cout << char(204);
    for (int i = x + 1; i < x + width; i++) {
        gotoxy(i, y); cout << char(205);
    }
    gotoxy(x + width, y); cout << char(185);
}

void xoaKhungPhai() {
    mau(7);
    for (int i = RIGHT_BOX_Y + 1; i < HUONG_DAN_DONG - 1; i++) {
        gotoxy(RIGHT_BOX_X + 1, i);
        cout << string(RIGHT_BOX_W - 1, ' ');
    }
}

void veGocESC() {
    mau(8);
    string hint = "[ESC] Quay lai";
    int hx = RIGHT_BOX_X + RIGHT_BOX_W - (int)hint.size() - 1;
    if (hx < RIGHT_BOX_X + 1) hx = RIGHT_BOX_X + 1;
    gotoxy(hx, RIGHT_BOX_Y + 1);
    cout << hint;
}

void veHuongDan() {
    mau(8);
    veDuongKe(RIGHT_BOX_X, HUONG_DAN_DONG - 1, RIGHT_BOX_W);
    gotoxy(RIGHT_BOX_X + 1, HUONG_DAN_DONG);
    cout << string(RIGHT_BOX_W - 1, ' ');
    mau(6);
    string hd = " [^][v] Di chuyen   [Enter] Chon   [Any] Tiep tuc   [ESC] Quay lai / Thoat menu";
    if ((int)hd.length() > RIGHT_BOX_W - 2)
        hd = hd.substr(0, RIGHT_BOX_W - 2);
    gotoxy(RIGHT_BOX_X + 1, HUONG_DAN_DONG);
    cout << hd;
}

void inCanGiuaKhungPhai(const string& text, int dongY, int mauChu) {
    int x = RIGHT_BOX_X + (RIGHT_BOX_W - (int)text.length()) / 2;
    if (x < RIGHT_BOX_X + 1) x = RIGHT_BOX_X + 1;
    gotoxy(x, dongY);
    mau(mauChu);
    cout << text;
}

void veKhungChinh() {
    system("cls");
    mau(11);
    veKhung(LEFT_BOX_X, LEFT_BOX_Y, LEFT_BOX_W, LEFT_BOX_H);
    veKhung(RIGHT_BOX_X, RIGHT_BOX_Y, RIGHT_BOX_W, RIGHT_BOX_H);
    gotoxy(LEFT_BOX_X + 4, LEFT_BOX_Y + 2);
    mau(11); cout << "QUAN LY CUA HANG";
    gotoxy(LEFT_BOX_X + 4, LEFT_BOX_Y + 3);
    mau(8); cout << string(LEFT_BOX_W - 6, char(196));
}

void veManHinhGioiThieu() {
    xoaKhungPhai();
    int marginH = RIGHT_BOX_W / 8;
    int bx = RIGHT_BOX_X + marginH;
    int by = RIGHT_BOX_Y + 3;
    int bw = RIGHT_BOX_W - marginH * 2;
    int bh = min(12, RIGHT_BOX_H - 8);
    mau(3);
    for (int i = bx; i <= bx + bw; i++) {
        gotoxy(i, by);       cout << char(196);
        gotoxy(i, by + bh);  cout << char(196);
    }
    for (int i = by; i <= by + bh; i++) {
        gotoxy(bx, i);       cout << char(179);
        gotoxy(bx + bw, i);  cout << char(179);
    }
    gotoxy(bx, by);           cout << char(218);
    gotoxy(bx + bw, by);      cout << char(191);
    gotoxy(bx, by + bh);      cout << char(192);
    gotoxy(bx + bw, by + bh); cout << char(217);

    inCanGiuaKhungPhai("* * * * * * * * * *",          by + 2,  14);
    inCanGiuaKhungPhai("[ QUAN LY CUA HANG ]",          by + 4,  11);
    inCanGiuaKhungPhai("He Thong Quan Ly San Pham",     by + 6,  10);
    inCanGiuaKhungPhai("Lap Trinh Huong Doi Tuong C++", by + 8,   7);
    inCanGiuaKhungPhai("* * * * * * * * * *",          by + 10, 14);
    inCanGiuaKhungPhai("Ver 1.0  |  OOP C++  |  2026", RIGHT_BOX_Y + RIGHT_BOX_H - 4, 8);
    veHuongDan();
}

// ================= NHAP CHUOI CO HO TRO ESC =================
bool nhapChuoi(string& out) {
    out = "";
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi);
    int x = csbi.dwCursorPosition.X;

    anConTro(false);
    while (true) {
        int ch = _getch();
        if (ch == 27) { anConTro(true); throw EscException(); }
        if (ch == 13) break;
        if ((ch == 8 || ch == 127) && !out.empty()) {
            out.pop_back();
            CONSOLE_SCREEN_BUFFER_INFO c2;
            GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &c2);
            int cx = c2.dwCursorPosition.X - 1;
            int cy = c2.dwCursorPosition.Y;
            if (cx < x) cx = x;
            gotoxy(cx, cy); cout << ' '; gotoxy(cx, cy);
        } else if (ch >= 32 && ch < 127) {
            out += (char)ch;
            cout << (char)ch;
        } else if (ch == 0 || ch == 224) { _getch(); }
    }
    anConTro(true);
    return true;
}

bool kiemTraChuoi(string s) {
    for (int i = 0; i < (int)s.length(); i++)
        if (s[i] == '|' || s[i] == ',' || s[i] == ':') return false;
    return true;
}

void datConTroNhap(int xGoc, int dong) {
    if (xGoc < RIGHT_BOX_X + 2) xGoc = RIGHT_BOX_X + 2;
    if (dong < RIGHT_BOX_Y + 1) dong = RIGHT_BOX_Y + 1;
    if (dong >= HUONG_DAN_DONG - 1) dong = HUONG_DAN_DONG - 2;
    gotoxy(xGoc, dong);
}

int nhapSoNguyen(const string& nhanCau, int xGoc, int dong) {
    while (true) {
        datConTroNhap(xGoc, dong);     cout << string(55, ' ');
        datConTroNhap(xGoc, dong);     mau(11); cout << nhanCau;
        string s; nhapChuoi(s);
        try { int v = stoi(s); return v; }
        catch (...) {
            datConTroNhap(xGoc, dong+1); mau(12); cout << "Vui long nhap so nguyen!"; mau(11);
        }
    }
}

double nhapSoThuc(const string& nhanCau, int xGoc, int dong) {
    while (true) {
        datConTroNhap(xGoc, dong);     cout << string(55, ' ');
        datConTroNhap(xGoc, dong);     mau(11); cout << nhanCau;
        string s; nhapChuoi(s);
        try { double v = stod(s); return v; }
        catch (...) {
            datConTroNhap(xGoc, dong+1); mau(12); cout << "Vui long nhap so thuc!"; mau(11);
        }
    }
}

// ============================================================
//   DANG NHAP ADMIN
//   Thiet ke: khung don gian, it mau, co dau nhac /> kieu terminal
//   - Dung: vao he thong
//   - Sai: bao loi, quay lai form
//   - ESC: thoat chuong trinh (return false)
// ============================================================
bool dangNhap() {
    const string ADMIN_USER = "admin";
    const string ADMIN_PASS = "admin123";

    int cols, rows;
    layKichThuocConsole(cols, rows);
    if (cols < 80) cols = 80;
    if (rows < 20) rows = 20;

    // Kich thuoc khung login: chiều rộng 52, chiều cao 18
    const int W  = 52;
    const int H  = 18;
    const int bx = (cols - W) / 2;
    const int by = (rows - H) / 2;

    // Ky tu khung doi (char 186, 205, 201, 187, 200, 188)
    auto veKhungLogin = [&]() {
        system("cls");
        mau(8); // xam - toan bo nen
        // Ve khung ngoai bang ky tu double-line
        gotoxy(bx, by); cout << char(201);
        for (int i = 1; i < W; i++) cout << char(205);
        cout << char(187);

        for (int r = by + 1; r < by + H; r++) {
            gotoxy(bx, r);     cout << char(186);
            gotoxy(bx + W, r); cout << char(186);
        }

        gotoxy(bx, by + H); cout << char(200);
        for (int i = 1; i < W; i++) cout << char(205);
        cout << char(188);

        // Dong ke ngang sau tieu de (dong by+3)
        gotoxy(bx, by + 3);     cout << char(204);
        for (int i = 1; i < W; i++) gotoxy(bx + i, by + 3), cout << char(205);
        gotoxy(bx + W, by + 3); cout << char(185);

        // Dong ke ngang truoc cac nut (dong by+14)
        gotoxy(bx, by + 14);     cout << char(204);
        for (int i = 1; i < W; i++) gotoxy(bx + i, by + 14), cout << char(205);
        gotoxy(bx + W, by + 14); cout << char(185);
    };

    auto inGiua = [&](const string& s, int row, int col) {
        int px = bx + (W - (int)s.size()) / 2;
        gotoxy(px, row); mau(col); cout << s;
    };

    auto xoaVung = [&](int row) {
        gotoxy(bx + 1, row); mau(7); cout << string(W - 1, ' ');
    };

    while (true) {
        veKhungLogin();

        // --- Tieu de ---
        inGiua("HE THONG QUAN LY CUA HANG", by + 1, 7);
        inGiua("[ DANG NHAP ]",             by + 2, 11);

        // --- Nhan Ten dang nhap ---
        gotoxy(bx + 4, by + 5);  mau(8);  cout << "TEN DANG NHAP";
        gotoxy(bx + 4, by + 6);  mau(8);  cout << "/> ";
        mau(7);

        // Nhap ten dang nhap
        string user = "";
        anConTro(false);
        {
            int inputX = bx + 7;
            gotoxy(inputX, by + 6);
            while (true) {
                int ch = _getch();
                if (ch == 27) { anConTro(true); mau(7); return false; }
                if (ch == 13) break;
                if ((ch == 8 || ch == 127) && !user.empty()) {
                    user.pop_back();
                    CONSOLE_SCREEN_BUFFER_INFO ci;
                    GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &ci);
                    int cx = ci.dwCursorPosition.X - 1;
                    if (cx < inputX) cx = inputX;
                    gotoxy(cx, by + 6); cout << ' '; gotoxy(cx, by + 6);
                } else if (ch >= 32 && ch < 127) {
                    user += (char)ch; cout << (char)ch;
                } else if (ch == 0 || ch == 224) { _getch(); }
            }
        }

        // --- Nhan Mat khau ---
        gotoxy(bx + 4, by + 9);  mau(8);  cout << "MAT KHAU";
        gotoxy(bx + 4, by + 10); mau(8);  cout << "/> ";
        mau(7);

        // Nhap mat khau (hien dau *)
        string pass = "";
        {
            int inputX = bx + 7;
            gotoxy(inputX, by + 10);
            while (true) {
                int ch = _getch();
                if (ch == 27) { anConTro(true); mau(7); return false; }
                if (ch == 13) break;
                if ((ch == 8 || ch == 127) && !pass.empty()) {
                    pass.pop_back();
                    CONSOLE_SCREEN_BUFFER_INFO ci;
                    GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &ci);
                    int cx = ci.dwCursorPosition.X - 1;
                    if (cx < inputX) cx = inputX;
                    gotoxy(cx, by + 10); cout << ' '; gotoxy(cx, by + 10);
                } else if (ch >= 32 && ch < 127) {
                    pass += (char)ch; cout << '*';
                } else if (ch == 0 || ch == 224) { _getch(); }
            }
        }
        anConTro(true);

        // --- Nut ---
        gotoxy(bx + 4,      by + 15); mau(10); cout << "[1] Dang nhap";
        gotoxy(bx + 20,     by + 15); mau(8);  cout << "[2] Quen mat khau";
        gotoxy(bx + W - 14, by + 15); mau(12); cout << "[0] Thoat";

        // --- Dong huong dan ---
        gotoxy(bx + 2, by + 17); mau(8);
        cout << "ENTER xac nhan  |  ESC thoat chuong trinh";

        // --- Kiem tra ---
        if (user == ADMIN_USER && pass == ADMIN_PASS) {
            // Thanh cong
            xoaVung(by + 12);
            int okX = bx + (W - 34) / 2;
            gotoxy(okX, by + 12); mau(10);
            cout << char(251) << " Xac thuc thanh cong! Dang tai...";
            Sleep(1000);
            mau(7);
            return true;
        } else {
            // That bai - hien thong bao, sau do lap lai
            xoaVung(by + 12);
            int errX = bx + (W - 34) / 2;
            gotoxy(errX, by + 12); mau(12);
            cout << "X Sai tai khoan hoac mat khau!";
            gotoxy(errX, by + 13); mau(8);
            cout << "  Thu lai sau 1.5 giay...";
            Sleep(1500);
            // Vong lap tiep tuc - tu dong quay lai form
        }
    }
}

// ============================================================
//   CAC CLASS SAN PHAM, KHACH HANG, HOA DON, CUA HANG 
// ============================================================

class SanPham {
protected:
    string maSP, tenSP;
    double giaBan;
    int soLuongKho;
public:
    SanPham() { maSP = tenSP = ""; giaBan = 0; soLuongKho = 0; }
    SanPham(string maSP, string tenSP, double giaBan, int soLuongKho) {
        if (giaBan < 0 || soLuongKho < 0) throw runtime_error("Du lieu khong hop le!");
        this->maSP = maSP; this->tenSP = tenSP;
        this->giaBan = giaBan; this->soLuongKho = soLuongKho;
    }
    virtual ~SanPham() {}
    virtual void nhap() = 0;
    virtual void xuat() = 0;
    virtual string chuyenThanhCSV() = 0;

    void setTenSP(string t)      { if (t.empty()) throw runtime_error("Ten khong duoc rong!"); tenSP = t; }
    void setGiaBan(double g)     { if (g <= 0) throw runtime_error("Gia ban khong hop le!"); giaBan = g; }
    void setSoLuongKho(int sl)   { if (sl < 0) throw runtime_error("So luong kho khong hop le!"); soLuongKho = sl; }
    string getMaSP()    const { return maSP; }
    string getTenSP()   const { return tenSP; }
    double getGiaBan()  const { return giaBan; }
    int getSoLuongKho() const { return soLuongKho; }
    void giamSL(int sl) {
        if (sl <= 0 || sl > soLuongKho) throw runtime_error("So luong khong hop le!");
        soLuongKho -= sl;
    }
};

class MayTinh : public SanPham {
private:
    string cpu;
    int ram;
public:
    MayTinh() : SanPham() { cpu = " "; ram = 0; }
    MayTinh(string maSP, string tenSP, double giaBan, int soLuongKho, string cpu, int ram)
        : SanPham(maSP, tenSP, giaBan, soLuongKho) { this->cpu = cpu; this->ram = ram; }

    void nhap() override {
        int xGoc = RIGHT_BOX_X + 4;
        mau(11);
        datConTroNhap(xGoc, RIGHT_BOX_Y + 2); cout << "--- NHAP THONG TIN MAY TINH --- (ESC: quay lai)";
        int r = RIGHT_BOX_Y + 4;

        do {
            datConTroNhap(xGoc, r); cout << string(55, ' ');
            datConTroNhap(xGoc, r); mau(11); cout << "Ma SP: ";
            nhapChuoi(maSP);
            if (maSP.empty() || !kiemTraChuoi(maSP)) {
                datConTroNhap(xGoc, r+1); mau(12); cout << "Ma khong hop le!"; mau(11); maSP = "";
            } else { datConTroNhap(xGoc, r+1); cout << string(55, ' '); }
        } while (maSP.empty());
        r += 3;

        do {
            datConTroNhap(xGoc, r); cout << string(55, ' ');
            datConTroNhap(xGoc, r); mau(11); cout << "Ten SP: ";
            nhapChuoi(tenSP);
            if (tenSP.empty() || !kiemTraChuoi(tenSP)) {
                datConTroNhap(xGoc, r+1); mau(12); cout << "Ten khong hop le!"; mau(11); tenSP = "";
            } else { datConTroNhap(xGoc, r+1); cout << string(55, ' '); }
        } while (tenSP.empty());
        r += 3;

        while (true) {
            giaBan = nhapSoThuc("Gia ban: ", xGoc, r);
            if (giaBan < 0) { datConTroNhap(xGoc, r+1); mau(12); cout << "Gia ban khong hop le!"; mau(11); }
            else { datConTroNhap(xGoc, r+1); cout << string(55, ' '); break; }
        }
        r += 3;

        while (true) {
            soLuongKho = nhapSoNguyen("So luong: ", xGoc, r);
            if (soLuongKho < 0) { datConTroNhap(xGoc, r+1); mau(12); cout << "So luong khong hop le!"; mau(11); }
            else { datConTroNhap(xGoc, r+1); cout << string(55, ' '); break; }
        }
        r += 3;

        do {
            datConTroNhap(xGoc, r); cout << string(55, ' ');
            datConTroNhap(xGoc, r); mau(11); cout << "CPU: ";
            nhapChuoi(cpu);
            if (cpu.empty() || !kiemTraChuoi(cpu)) {
                datConTroNhap(xGoc, r+1); mau(12); cout << "CPU khong hop le!"; mau(11); cpu = "";
            } else { datConTroNhap(xGoc, r+1); cout << string(55, ' '); }
        } while (cpu.empty());
        r += 3;

        while (true) {
            ram = nhapSoNguyen("RAM (GB): ", xGoc, r);
            if (ram < 0) { datConTroNhap(xGoc, r+1); mau(12); cout << "RAM khong hop le!"; mau(11); }
            else { datConTroNhap(xGoc, r+1); cout << string(55, ' '); break; }
        }
    }

    void xuat() override {
        cout << left  << setw(10) << "MayTinh"
             << setw(8)  << maSP
             << setw(18) << tenSP
             << right << setw(12) << fixed << setprecision(0) << giaBan
             << right << setw(8)  << soLuongKho
             << left  << string(2, ' ') << (cpu + " | " + to_string(ram) + "GB");
    }

    string chuyenThanhCSV() override {
        stringstream ss;
        ss << "MAYTINH," << maSP << "," << tenSP << ","
           << giaBan << "," << soLuongKho << "," << cpu << "," << ram;
        return ss.str();
    }
};

class LinhKien : public SanPham {
private:
    string loaiLK;
public:
    LinhKien() : SanPham() { loaiLK = ""; }
    LinhKien(string maSP, string tenSP, double giaBan, int soLuongKho, string loaiLK)
        : SanPham(maSP, tenSP, giaBan, soLuongKho) { this->loaiLK = loaiLK; }

    void nhap() override {
        int xGoc = RIGHT_BOX_X + 4;
        mau(11);
        datConTroNhap(xGoc, RIGHT_BOX_Y + 2); cout << "--- NHAP THONG TIN LINH KIEN --- (ESC: quay lai)";
        int r = RIGHT_BOX_Y + 4;

        do {
            datConTroNhap(xGoc, r); cout << string(55, ' ');
            datConTroNhap(xGoc, r); mau(11); cout << "Ma SP: ";
            nhapChuoi(maSP);
            if (maSP.empty() || !kiemTraChuoi(maSP)) {
                datConTroNhap(xGoc, r+1); mau(12); cout << "Ma khong hop le!"; mau(11); maSP = "";
            } else { datConTroNhap(xGoc, r+1); cout << string(55, ' '); }
        } while (maSP.empty());
        r += 3;

        do {
            datConTroNhap(xGoc, r); cout << string(55, ' ');
            datConTroNhap(xGoc, r); mau(11); cout << "Ten SP: ";
            nhapChuoi(tenSP);
            if (tenSP.empty() || !kiemTraChuoi(tenSP)) {
                datConTroNhap(xGoc, r+1); mau(12); cout << "Ten khong hop le!"; mau(11); tenSP = "";
            } else { datConTroNhap(xGoc, r+1); cout << string(55, ' '); }
        } while (tenSP.empty());
        r += 3;

        while (true) {
            giaBan = nhapSoThuc("Gia ban: ", xGoc, r);
            if (giaBan < 0) { datConTroNhap(xGoc, r+1); mau(12); cout << "Gia ban khong hop le!"; mau(11); }
            else { datConTroNhap(xGoc, r+1); cout << string(55, ' '); break; }
        }
        r += 3;

        while (true) {
            soLuongKho = nhapSoNguyen("So luong: ", xGoc, r);
            if (soLuongKho < 0) { datConTroNhap(xGoc, r+1); mau(12); cout << "So luong khong hop le!"; mau(11); }
            else { datConTroNhap(xGoc, r+1); cout << string(55, ' '); break; }
        }
        r += 3;

        do {
            datConTroNhap(xGoc, r); cout << string(55, ' ');
            datConTroNhap(xGoc, r); mau(11); cout << "Loai linh kien: ";
            nhapChuoi(loaiLK);
            if (loaiLK.empty() || !kiemTraChuoi(loaiLK)) {
                datConTroNhap(xGoc, r+1); mau(12); cout << "Loai khong hop le!"; mau(11); loaiLK = "";
            } else { datConTroNhap(xGoc, r+1); cout << string(55, ' '); }
        } while (loaiLK.empty());
    }

    void xuat() override {
        cout << left  << setw(10) << "LinhKien"
             << setw(8)  << maSP
             << setw(18) << tenSP
             << right << setw(12) << fixed << setprecision(0) << giaBan
             << right << setw(8)  << soLuongKho
             << left  << string(2, ' ') << setw(10) << loaiLK;
    }

    string chuyenThanhCSV() override {
        stringstream ss;
        ss << "LINHKIEN," << maSP << "," << tenSP << ","
           << giaBan << "," << soLuongKho << "," << loaiLK;
        return ss.str();
    }
};

class ConNguoi {
protected:
    string hoTen, sdt;
public:
    ConNguoi() { hoTen = sdt = ""; }
    virtual void nhap() = 0;
    virtual void xuat() const = 0;
    virtual ~ConNguoi() {}
    string getHoTen() const { return hoTen; }
    string getSdt()   const { return sdt; }
};

class KhachHang : public ConNguoi {
private:
    string maKH;
public:
    KhachHang() : ConNguoi() { maKH = ""; }
    KhachHang(string maKH, string hoTen, string sdt) {
        this->maKH = maKH; this->hoTen = hoTen; this->sdt = sdt;
    }
    bool isSDT(string s) {
        if (s.length() != 10 || s[0] != '0') return false;
        for (char c : s) if (c < '0' || c > '9') return false;
        return true;
    }
    void nhap() override {
        int xGoc = RIGHT_BOX_X + 4;
        mau(11);
        datConTroNhap(xGoc, RIGHT_BOX_Y + 2); cout << "--- THONG TIN KHACH HANG --- (ESC: quay lai)";
        int r = RIGHT_BOX_Y + 4;

        do {
            datConTroNhap(xGoc, r); cout << string(55, ' ');
            datConTroNhap(xGoc, r); mau(11); cout << "Ma KH: ";
            nhapChuoi(maKH);
            if (maKH.empty() || !kiemTraChuoi(maKH)) {
                datConTroNhap(xGoc, r+1); mau(12); cout << "Ma KH khong hop le!"; mau(11); maKH = "";
            } else { datConTroNhap(xGoc, r+1); cout << string(55, ' '); }
        } while (maKH.empty());
        r += 3;

        do {
            datConTroNhap(xGoc, r); cout << string(55, ' ');
            datConTroNhap(xGoc, r); mau(11); cout << "Ho ten: ";
            nhapChuoi(hoTen);
            if (hoTen.empty() || !kiemTraChuoi(hoTen)) {
                datConTroNhap(xGoc, r+1); mau(12); cout << "Ho ten khong hop le!"; mau(11); hoTen = "";
            } else { datConTroNhap(xGoc, r+1); cout << string(55, ' '); }
        } while (hoTen.empty());
        r += 3;

        do {
            datConTroNhap(xGoc, r); cout << string(55, ' ');
            datConTroNhap(xGoc, r); mau(11); cout << "SDT: ";
            nhapChuoi(sdt);
            if (!isSDT(sdt)) {
                datConTroNhap(xGoc, r+1); mau(12); cout << "SDT khong hop le (10 so bat dau 0)!"; mau(11); sdt = "";
            } else { datConTroNhap(xGoc, r+1); cout << string(55, ' '); }
        } while (!isSDT(sdt));
    }
    void xuat() const override { cout << maKH << " - " << hoTen << " - " << sdt; }
    string getMaKH()     const { return maKH; }
    string getThongTin() const { return maKH + " | " + hoTen + " | " + sdt; }
};

class ChiTietMua {
private:
    string maSP, tenSP;
    double giaBan;
    int soLuong;
public:
    ChiTietMua() { giaBan = 0; soLuong = 0; }
    ChiTietMua(string maSP, string tenSP, double giaBan, int soLuong)
        : maSP(maSP), tenSP(tenSP), giaBan(giaBan), soLuong(soLuong) {}
    string getMaSP()    const { return maSP; }
    string getTenSP()   const { return tenSP; }
    double getGiaBan()  const { return giaBan; }
    int    getSoLuong() const { return soLuong; }
    double thanhTien()  const { return giaBan * soLuong; }
};

class HoaDon {
private:
    KhachHang kh;
    string maHD, ngayTao;
    vector<ChiTietMua> dsMua;
public:
    HoaDon() : maHD(""), ngayTao("") {}
    HoaDon(const KhachHang& kh, const string& maHD, const string& ngayTao)
        : kh(kh), maHD(maHD), ngayTao(ngayTao) {}
    void themSP(shared_ptr<SanPham> sp, int soLuong) {
        if (!sp || soLuong <= 0) throw runtime_error("San pham hoac so luong khong hop le!");
        dsMua.emplace_back(sp->getMaSP(), sp->getTenSP(), sp->getGiaBan(), soLuong);
    }
    void themChiTiet(const ChiTietMua& ct) { dsMua.push_back(ct); }
    double tongTien() const {
        double tong = 0;
        for (const auto& ct : dsMua) tong += ct.thanhTien();
        return tong;
    }
    string chuyenThanhCSV() const {
        stringstream ss;
        ss << maHD << "," << ngayTao << ","
           << kh.getMaKH() << "," << kh.getHoTen() << "," << kh.getSdt() << ","
           << tongTien() << ",";
        for (size_t i = 0; i < dsMua.size(); i++) {
            const auto& ct = dsMua[i];
            ss << ct.getMaSP() << ":" << ct.getTenSP() << ":" << ct.getSoLuong();
            if (i != dsMua.size() - 1) ss << "|";
        }
        return ss.str();
    }
    string getMaHD()    const { return maHD; }
    string getNgayTao() const { return ngayTao; }
    const KhachHang& getKH() const { return kh; }
    const vector<ChiTietMua>& getDsMua() const { return dsMua; }
};

template <class T>
class QuanLyDanhSach {
private:
    vector<T> ds;
public:
    void them(const T& x) { ds.push_back(x); }
    vector<T>& getDS()    { return ds; }
    void xoaHet()         { ds.clear(); }
};

class CuaHang {
private:
    QuanLyDanhSach<shared_ptr<SanPham>> kho;
    vector<HoaDon> dsHoaDon;

    string toThuong(string s) {
        for (int i = 0; i < (int)s.size(); i++)
            if (s[i] >= 'A' && s[i] <= 'Z') s[i] += 32;
        return s;
    }
    shared_ptr<SanPham> timTheoMa(string ma) {
        for (auto& sp : kho.getDS())
            if (sp->getMaSP() == ma) return sp;
        return nullptr;
    }
    vector<shared_ptr<SanPham>> timKiemTheoTen(string ten) {
        ten = toThuong(ten);
        vector<shared_ptr<SanPham>> ketQua;
        for (const auto& sp : kho.getDS()) {
            string tenSP = toThuong(sp->getTenSP());
            if (tenSP.find(ten) != string::npos) ketQua.push_back(sp);
        }
        return ketQua;
    }
    void inTieuDeKho(int xGoc, int dong) {
        datConTroNhap(xGoc, dong); mau(11);
        cout << left << setw(10) << "Loai" << setw(8) << "Ma" << setw(18) << "Ten"
             << right << setw(12) << "Gia" << setw(8) << "SL"
             << left  << string(2, ' ') << "Thong tin";
        datConTroNhap(xGoc, dong + 1);
        cout << string(RIGHT_BOX_W - 8, '-');
    }
    int hienThiDanhSachTrongKhung(const vector<shared_ptr<SanPham>>& ds, int xGoc, int dongBatDau) {
        int line = dongBatDau;
        for (const auto& sp : ds) {
            if (line >= HUONG_DAN_DONG - 3) break;
            datConTroNhap(xGoc, line++); mau(7); sp->xuat();
        }
        return line;
    }

public:
    void themSanPham() {
        xoaKhungPhai(); veGocESC();
        int xGoc = RIGHT_BOX_X + 4;
        int loai = 0;
        datConTroNhap(xGoc, RIGHT_BOX_Y + 2); mau(11); cout << "=== CHON LOAI SAN PHAM === (ESC: quay lai)";
        datConTroNhap(xGoc, RIGHT_BOX_Y + 4); cout << "1. May tinh";
        datConTroNhap(xGoc, RIGHT_BOX_Y + 5); cout << "2. Linh kien";

        while (loai != 1 && loai != 2) {
            try { loai = nhapSoNguyen("Chon (1-2): ", xGoc, RIGHT_BOX_Y + 7); }
            catch (EscException&) { throw; }
            if (loai != 1 && loai != 2) {
                datConTroNhap(xGoc, RIGHT_BOX_Y + 8); mau(12); cout << "Khong hop le. Nhap lai!"; mau(11);
                loai = 0;
            }
        }

        xoaKhungPhai(); veGocESC();
        shared_ptr<SanPham> sp;
        if (loai == 1) sp = make_shared<MayTinh>();
        else           sp = make_shared<LinhKien>();
        sp->nhap();

        if (timTheoMa(sp->getMaSP()) != nullptr) {
            datConTroNhap(xGoc, HUONG_DAN_DONG - 4); mau(12); cout << "Ma san pham da ton tai! Khong the them.";
            return;
        }
        kho.them(sp); luuFile();
        datConTroNhap(xGoc, HUONG_DAN_DONG - 4); mau(10); cout << "Them san pham thanh cong!";
    }

    void hienThiKho() {
        xoaKhungPhai(); veGocESC();
        int xGoc = RIGHT_BOX_X + 2;
        datConTroNhap(xGoc, RIGHT_BOX_Y + 2); mau(14); cout << "======== DANH SACH SAN PHAM TRONG KHO ========";
        inTieuDeKho(xGoc, RIGHT_BOX_Y + 4);
        hienThiDanhSachTrongKhung(kho.getDS(), xGoc, RIGHT_BOX_Y + 6);
    }

    void timKiemSP() {
        xoaKhungPhai(); veGocESC();
        int xGoc = RIGHT_BOX_X + 4;
        string ten;
        datConTroNhap(xGoc, RIGHT_BOX_Y + 2); mau(11); cout << "Nhap ten san pham can tim: (ESC: quay lai)";
        do {
            datConTroNhap(xGoc, RIGHT_BOX_Y + 3); cout << string(55, ' ');
            datConTroNhap(xGoc, RIGHT_BOX_Y + 3); mau(11);
            nhapChuoi(ten);
            if (ten.empty()) { datConTroNhap(xGoc, RIGHT_BOX_Y + 4); mau(12); cout << "Ten san pham khong duoc rong!"; mau(11); }
        } while (ten.empty());

        auto dsKetQua = timKiemTheoTen(ten);
        if (dsKetQua.empty()) { datConTroNhap(xGoc, RIGHT_BOX_Y + 5); mau(12); cout << "Khong tim thay san pham!"; return; }
        datConTroNhap(xGoc, RIGHT_BOX_Y + 5); mau(10);
        cout << "===== KET QUA (" << dsKetQua.size() << " san pham) =====";
        inTieuDeKho(xGoc, RIGHT_BOX_Y + 7);
        hienThiDanhSachTrongKhung(dsKetQua, xGoc, RIGHT_BOX_Y + 9);
    }

    void suaSP() {
        xoaKhungPhai(); veGocESC();
        int xGoc = RIGHT_BOX_X + 4;
        string ten;
        datConTroNhap(xGoc, RIGHT_BOX_Y + 2); mau(11); cout << "Nhap ten san pham can sua: (ESC: quay lai)";
        do {
            datConTroNhap(xGoc, RIGHT_BOX_Y + 3); cout << string(55, ' ');
            datConTroNhap(xGoc, RIGHT_BOX_Y + 3); mau(11);
            nhapChuoi(ten);
            if (ten.empty()) { datConTroNhap(xGoc, RIGHT_BOX_Y + 4); mau(12); cout << "Ten san pham khong duoc rong!"; mau(11); }
        } while (ten.empty());

        auto dsKetQua = timKiemTheoTen(ten);
        if (dsKetQua.empty()) { datConTroNhap(xGoc, RIGHT_BOX_Y + 5); mau(12); cout << "Khong tim thay san pham!"; return; }

        inTieuDeKho(xGoc, RIGHT_BOX_Y + 5);
        int line = RIGHT_BOX_Y + 7;
        for (int i = 0; i < (int)dsKetQua.size() && line < HUONG_DAN_DONG - 6; i++) {
            datConTroNhap(xGoc, line++); mau(7); cout << i + 1 << ". "; dsKetQua[i]->xuat();
        }

        shared_ptr<SanPham> sp;
        if (dsKetQua.size() == 1) { sp = dsKetQua[0]; }
        else {
            int chon = 0;
            while (chon < 1 || chon > (int)dsKetQua.size()) {
                try { chon = nhapSoNguyen("Chon SP can sua (1-" + to_string(dsKetQua.size()) + "): ", xGoc, line); }
                catch (EscException&) { throw; }
                if (chon < 1 || chon > (int)dsKetQua.size()) {
                    datConTroNhap(xGoc, line+1); mau(12); cout << "Lua chon khong hop le!"; mau(11); chon = 0;
                }
            }
            sp = dsKetQua[chon - 1]; line += 2;
        }

        bool nhapThanhCong = false;
        do {
            string tenMoi; double giaMoi; int slMoi;
            do {
                datConTroNhap(xGoc, line); cout << string(55, ' ');
                datConTroNhap(xGoc, line); mau(11); cout << "Ten moi: ";
                nhapChuoi(tenMoi);
                if (tenMoi.empty() || !kiemTraChuoi(tenMoi)) {
                    datConTroNhap(xGoc, line+1); mau(12); cout << "Ten khong hop le!"; mau(11); tenMoi = "";
                }
            } while (tenMoi.empty());

            while (true) {
                giaMoi = nhapSoThuc("Gia moi: ", xGoc, line+2);
                if (giaMoi < 0) { datConTroNhap(xGoc, line+3); mau(12); cout << "Gia khong hop le!"; mau(11); }
                else { datConTroNhap(xGoc, line+3); cout << string(55, ' '); break; }
            }
            while (true) {
                slMoi = nhapSoNguyen("So luong moi: ", xGoc, line+4);
                if (slMoi < 0) { datConTroNhap(xGoc, line+5); mau(12); cout << "So luong khong hop le!"; mau(11); }
                else { datConTroNhap(xGoc, line+5); cout << string(55, ' '); break; }
            }
            try {
                sp->setTenSP(tenMoi); sp->setGiaBan(giaMoi); sp->setSoLuongKho(slMoi);
                luuFile();
                datConTroNhap(xGoc, line+6); mau(10); cout << "Sua thanh cong!";
                nhapThanhCong = true;
            } catch (exception& e) {
                datConTroNhap(xGoc, line+6); mau(12); cout << "Loi: " << e.what() << " - Nhap lai!"; mau(11);
            }
        } while (!nhapThanhCong);
    }

    void xoaSP() {
        xoaKhungPhai(); veGocESC();
        int xGoc = RIGHT_BOX_X + 4;
        string ten;
        datConTroNhap(xGoc, RIGHT_BOX_Y + 2); mau(11); cout << "Nhap ten san pham can xoa: (ESC: quay lai)";
        do {
            datConTroNhap(xGoc, RIGHT_BOX_Y + 3); cout << string(55, ' ');
            datConTroNhap(xGoc, RIGHT_BOX_Y + 3); mau(11);
            nhapChuoi(ten);
            if (ten.empty()) { datConTroNhap(xGoc, RIGHT_BOX_Y + 4); mau(12); cout << "Ten khong duoc rong!"; mau(11); }
        } while (ten.empty());

        auto dsKetQua = timKiemTheoTen(ten);
        if (dsKetQua.empty()) { datConTroNhap(xGoc, RIGHT_BOX_Y + 5); mau(12); cout << "Khong tim thay san pham!"; return; }

        inTieuDeKho(xGoc, RIGHT_BOX_Y + 5);
        int line = RIGHT_BOX_Y + 7;
        for (int i = 0; i < (int)dsKetQua.size() && line < HUONG_DAN_DONG - 5; i++) {
            datConTroNhap(xGoc, line++); mau(7); cout << i + 1 << ". "; dsKetQua[i]->xuat();
        }

        shared_ptr<SanPham> sp;
        if (dsKetQua.size() == 1) { sp = dsKetQua[0]; }
        else {
            int chon = 0;
            while (chon < 1 || chon > (int)dsKetQua.size()) {
                try { chon = nhapSoNguyen("Chon SP can xoa (1-" + to_string(dsKetQua.size()) + "): ", xGoc, line); }
                catch (EscException&) { throw; }
                if (chon < 1 || chon > (int)dsKetQua.size()) {
                    datConTroNhap(xGoc, line+1); mau(12); cout << "Lua chon khong hop le!"; mau(11); chon = 0;
                }
            }
            sp = dsKetQua[chon - 1];
        }

        datConTroNhap(xGoc, line+2); mau(14); cout << "Xac nhan xoa [Y/N]: ";
        string xacNhan; nhapChuoi(xacNhan);
        if (xacNhan != "Y" && xacNhan != "y") {
            datConTroNhap(xGoc, line+3); mau(8); cout << "Huy xoa."; return;
        }

        auto& ds = kho.getDS();
        ds.erase(remove_if(ds.begin(), ds.end(),
            [&](shared_ptr<SanPham> s) { return s->getMaSP() == sp->getMaSP(); }), ds.end());
        luuFile(); luuFileHD();
        datConTroNhap(xGoc, line+3); mau(10); cout << "Xoa san pham thanh cong!";
    }

    void banHang() {
        xoaKhungPhai(); veGocESC();
        int xGoc = RIGHT_BOX_X + 4;
        mau(11);

        KhachHang kh; kh.nhap();

        string maHD;
        int r = RIGHT_BOX_Y + 12;
        do {
            datConTroNhap(xGoc, r); cout << string(55, ' ');
            datConTroNhap(xGoc, r); mau(11); cout << "Nhap ma don hang: ";
            nhapChuoi(maHD);
            if (maHD.empty()) { datConTroNhap(xGoc, r+1); mau(12); cout << "Ma hoa don khong duoc rong!"; mau(11); continue; }
            bool trung = false;
            for (auto& hd : dsHoaDon) if (hd.getMaHD() == maHD) { trung = true; break; }
            if (trung) { datConTroNhap(xGoc, r+1); mau(12); cout << "Ma hoa don da ton tai!"; mau(11); maHD = ""; }
            else { datConTroNhap(xGoc, r+1); cout << string(55, ' '); }
        } while (maHD.empty());

        r += 3;
        string ngay;
        do {
            datConTroNhap(xGoc, r); cout << string(55, ' ');
            datConTroNhap(xGoc, r); mau(11); cout << "Nhap ngay tao (dd/mm/yyyy): ";
            nhapChuoi(ngay);
            if (ngay.empty()) { datConTroNhap(xGoc, r+1); mau(12); cout << "Ngay khong duoc rong!"; mau(11); }
            else { datConTroNhap(xGoc, r+1); cout << string(55, ' '); }
        } while (ngay.empty());

        HoaDon hd(kh, maHD, ngay);
        bool coMuaHang = false;
        xoaKhungPhai(); veGocESC();

        bool tiepTuc = true;
        while (tiepTuc) {
            datConTroNhap(xGoc, RIGHT_BOX_Y + 2); mau(14); cout << "=== CHON SAN PHAM MUA === (ESC: quay lai)";
            string tenSP;
            int ln = RIGHT_BOX_Y + 4;
            do {
                datConTroNhap(xGoc, ln); cout << string(55, ' ');
                datConTroNhap(xGoc, ln); mau(11); cout << "Nhap ten san pham muon mua: ";
                nhapChuoi(tenSP);
                if (tenSP.empty()) { datConTroNhap(xGoc, ln+1); mau(12); cout << "Ten san pham khong duoc rong!"; mau(11); }
            } while (tenSP.empty());

            auto dsKetQua = timKiemTheoTen(tenSP);
            if (dsKetQua.empty()) {
                datConTroNhap(xGoc, ln+2); mau(12); cout << "Khong tim thay san pham!";
                datConTroNhap(xGoc, ln+4); mau(14); cout << "Tiep tuc mua hang? (c/k): ";
                string tc; nhapChuoi(tc);
                tiepTuc = (tc == "c" || tc == "C");
                xoaKhungPhai(); veGocESC(); continue;
            }

            inTieuDeKho(xGoc, ln+2);
            int line = ln+4;
            for (int i = 0; i < (int)dsKetQua.size() && line < HUONG_DAN_DONG - 7; i++) {
                datConTroNhap(xGoc, line++); mau(7); cout << i + 1 << ". "; dsKetQua[i]->xuat();
            }

            shared_ptr<SanPham> spTim;
            if (dsKetQua.size() == 1) { spTim = dsKetQua[0]; }
            else {
                int chon = 0;
                while (chon < 1 || chon > (int)dsKetQua.size()) {
                    try { chon = nhapSoNguyen("Chon SP muon mua (1-" + to_string(dsKetQua.size()) + "): ", xGoc, line); }
                    catch (EscException&) { throw; }
                    if (chon < 1 || chon > (int)dsKetQua.size()) {
                        datConTroNhap(xGoc, line+1); mau(12); cout << "Lua chon khong hop le!"; mau(11); chon = 0;
                    }
                }
                spTim = dsKetQua[chon - 1]; line += 2;
            }

            int sl = 0;
            while (true) {
                try { sl = nhapSoNguyen("Nhap so luong mua: ", xGoc, line); }
                catch (EscException&) { throw; }
                if (sl == 0 && spTim->getSoLuongKho() == 0) {
                    datConTroNhap(xGoc, line+1); mau(12); cout << "San pham da het hang!"; mau(11); break;
                } else if (sl <= 0) {
                    datConTroNhap(xGoc, line+1); mau(12); cout << "So luong phai la so duong!"; mau(11);
                } else if (sl > spTim->getSoLuongKho()) {
                    datConTroNhap(xGoc, line+1); mau(12); cout << "Khong du hang! Kho con: " << spTim->getSoLuongKho(); mau(11);
                } else break;
            }

            if (sl > 0) {
                try {
                    spTim->giamSL(sl); hd.themSP(spTim, sl);
                    datConTroNhap(xGoc, line+2); mau(10);
                    cout << "Da them " << spTim->getTenSP() << " vao gio hang!";
                    coMuaHang = true;
                } catch (exception& e) {
                    datConTroNhap(xGoc, line+2); mau(12); cout << "Loi: " << e.what();
                }
            }

            datConTroNhap(xGoc, line+4); mau(14); cout << "Tiep tuc mua them? (c/k): ";
            string tc; nhapChuoi(tc);
            tiepTuc = (tc == "c" || tc == "C");
            xoaKhungPhai(); veGocESC();
        }

        xoaKhungPhai();
        if (coMuaHang) {
            dsHoaDon.push_back(hd); luuFileHD(); luuFile();
            datConTroNhap(xGoc, RIGHT_BOX_Y + 4); mau(10); cout << "Giao dich hoan tat va luu file thanh cong!";
        } else {
            datConTroNhap(xGoc, RIGHT_BOX_Y + 4); mau(12); cout << "Khong co san pham nao duoc mua. Huy don hang!";
        }
    }

    struct DongHienThi { string noiDung; int mauChu; };

    void hienThiHoaDon() {
        xoaKhungPhai();
        int xGoc = RIGHT_BOX_X + 2;

        if (dsHoaDon.empty()) {
            datConTroNhap(xGoc, RIGHT_BOX_Y + 3); mau(12); cout << "Chua co giao dich nao de hien thi!"; return;
        }

        vector<DongHienThi> cacDong;
        int sepW = RIGHT_BOX_W - 4;
        string sep(sepW, '=');
        cacDong.push_back({ "  DANH SACH HOA DON (" + to_string(dsHoaDon.size()) + " hoa don)", 14 });
        cacDong.push_back({ sep, 8 });

        for (size_t idx = 0; idx < dsHoaDon.size(); idx++) {
            const HoaDon& hd = dsHoaDon[idx];
            cacDong.push_back({ "  HOA DON #" + to_string(idx + 1), 11 });
            cacDong.push_back({ "  Ma HD    : " + hd.getMaHD(),              7 });
            cacDong.push_back({ "  Ngay tao : " + hd.getNgayTao(),           7 });
            cacDong.push_back({ "  Khach    : " + hd.getKH().getThongTin(),  7 });
            string tieuDeCot = "  ";
            { stringstream ss;
              ss << left << setw(20) << "Ten SP" << setw(6) << "SL"
                 << setw(14) << "Don gia" << setw(14) << "Thanh tien";
              tieuDeCot += ss.str(); }
            string gach(sepW, '-');
            cacDong.push_back({ gach, 8 });
            cacDong.push_back({ tieuDeCot, 11 });
            cacDong.push_back({ gach, 8 });
            for (const auto& ct : hd.getDsMua()) {
                stringstream ss;
                ss << "  " << left << setw(20) << ct.getTenSP()
                   << setw(6) << ct.getSoLuong()
                   << right << setw(14) << fixed << setprecision(0) << ct.getGiaBan()
                   << setw(14) << fixed << setprecision(0) << ct.thanhTien();
                cacDong.push_back({ ss.str(), 7 });
            }
            { stringstream ss;
              ss << "  TONG TIEN: " << fixed << setprecision(0) << hd.tongTien() << " VND";
              cacDong.push_back({ gach, 8 });
              cacDong.push_back({ ss.str(), 10 });
              cacDong.push_back({ sep, 8 }); }
        }

        int soHang  = HUONG_DAN_DONG - RIGHT_BOX_Y - 5;
        int tongDong = (int)cacDong.size();
        int scrollTop = 0;

        auto veNoiDung = [&]() {
            for (int i = RIGHT_BOX_Y + 1; i < HUONG_DAN_DONG - 1; i++) {
                gotoxy(RIGHT_BOX_X + 1, i); cout << string(RIGHT_BOX_W - 1, ' ');
            }
            datConTroNhap(xGoc, RIGHT_BOX_Y + 1); mau(6);
            cout << " [^][v]/[PgUp][PgDn] Cuon  [ESC] Quay lai";
            int dongVe = RIGHT_BOX_Y + 3;
            for (int i = scrollTop; i < min(scrollTop + soHang, tongDong); i++) {
                datConTroNhap(xGoc, dongVe++); mau(cacDong[i].mauChu);
                string nd = cacDong[i].noiDung;
                int maxW = RIGHT_BOX_W - 3;
                if ((int)nd.size() > maxW) nd = nd.substr(0, maxW);
                cout << nd;
            }
            datConTroNhap(xGoc, HUONG_DAN_DONG - 3); mau(8);
            cout << " Dong " << (scrollTop + 1) << " - "
                 << min(scrollTop + soHang, tongDong) << " / " << tongDong
                 << "  (" << (int)dsHoaDon.size() << " hoa don)";
        };

        veNoiDung();
        while (true) {
            int key = _getch();
            bool changed = false;
            if (key == 224 || key == 0) {
                key = _getch();
                if      (key == 72 && scrollTop > 0) { scrollTop--; changed = true; }
                else if (key == 80 && scrollTop + soHang < tongDong) { scrollTop++; changed = true; }
                else if (key == 73) { scrollTop -= soHang; if (scrollTop < 0) scrollTop = 0; changed = true; }
                else if (key == 81) {
                    scrollTop += soHang;
                    if (scrollTop + soHang > tongDong) scrollTop = max(0, tongDong - soHang);
                    changed = true;
                }
            } else if (key == 27) { throw EscException(); }
            else { break; }
            if (changed) veNoiDung();
        }
    }

    void sapXepTheoGia() {
        xoaKhungPhai();
        auto& ds = kho.getDS();
        sort(ds.begin(), ds.end(),
            [](shared_ptr<SanPham> a, shared_ptr<SanPham> b) { return a->getGiaBan() < b->getGiaBan(); });
        luuFile();
        datConTroNhap(RIGHT_BOX_X + 4, RIGHT_BOX_Y + 4); mau(10); cout << "Da sap xep theo gia tang dan!";
    }

    double tinhDoanhThu() {
        double tong = 0;
        for (auto& hd : dsHoaDon) tong += hd.tongTien();
        return tong;
    }

    void topSanPhamBanChay(int topN) {
        xoaKhungPhai();
        int xGoc = RIGHT_BOX_X + 4;
        map<string, pair<string, int>> thongKe;
        for (auto& hd : dsHoaDon)
            for (const auto& ct : hd.getDsMua()) {
                thongKe[ct.getMaSP()].first   = ct.getTenSP();
                thongKe[ct.getMaSP()].second += ct.getSoLuong();
            }
        if (thongKe.empty()) { datConTroNhap(xGoc, RIGHT_BOX_Y + 4); mau(12); cout << "Chua co du lieu ban hang!"; return; }
        vector<pair<string, pair<string, int>>> v(thongKe.begin(), thongKe.end());
        sort(v.begin(), v.end(), [](auto& a, auto& b) { return a.second.second > b.second.second; });
        datConTroNhap(xGoc, RIGHT_BOX_Y + 2); mau(14); cout << "===== TOP " << topN << " SAN PHAM BAN CHAY =====";
        datConTroNhap(xGoc, RIGHT_BOX_Y + 4); mau(11);
        cout << left << setw(10) << "MaSP" << setw(25) << "TenSP" << setw(10) << "SoLuong";
        datConTroNhap(xGoc, RIGHT_BOX_Y + 5); cout << string(45, '-');
        int idx = RIGHT_BOX_Y + 6;
        for (int i = 0; i < min(topN, (int)v.size()); i++) {
            datConTroNhap(xGoc, idx++); mau(7);
            cout << left << setw(10) << v[i].first << setw(25) << v[i].second.first << setw(10) << v[i].second.second;
        }
    }

    void luuFile() {
        ofstream file("sanpham.csv");
        if (!file) throw runtime_error("Khong mo duoc file sanpham.csv!");
        file << "Loai,MaSP,TenSP,GiaBan,SoLuongKho,ThongTin" << endl;
        for (const auto& sp : kho.getDS()) file << sp->chuyenThanhCSV() << endl;
        file.close();
    }

    void docFile() {
        ifstream file("sanpham.csv");
        if (!file) return;
        string line; kho.xoaHet();
        bool isTieuDe = true;
        while (getline(file, line)) {
            if (isTieuDe) { isTieuDe = false; continue; }
            stringstream ss(line);
            vector<string> data; string temp;
            while (getline(ss, temp, ',')) data.push_back(temp);
            if (data.empty()) continue;
            try {
                if (data[0] == "MAYTINH" && data.size() >= 7)
                    kho.them(make_shared<MayTinh>(data[1], data[2], stod(data[3]), stoi(data[4]), data[5], stoi(data[6])));
                else if (data[0] == "LINHKIEN" && data.size() >= 6)
                    kho.them(make_shared<LinhKien>(data[1], data[2], stod(data[3]), stoi(data[4]), data[5]));
            } catch (...) {}
        }
        file.close();
    }

    void luuFileHD() {
        ofstream file("hoadon.csv");
        if (!file) return;
        file << "MaHD,NgayTao,MaKH,HoTen,SDT,TongTien,ChiTietSP" << endl;
        for (auto& it : dsHoaDon) file << it.chuyenThanhCSV() << endl;
        file.close();
    }

    void docFileHD() {
        dsHoaDon.clear();
        ifstream file("hoadon.csv");
        if (!file) return;
        string line; bool isTieuDe = true;
        while (getline(file, line)) {
            if (isTieuDe) { isTieuDe = false; continue; }
            stringstream ss(line);
            string maHD, ngayTao, maKH, hoTen, sdt, tongTienStr, dsSPStr;
            getline(ss, maHD,       ',');
            getline(ss, ngayTao,    ',');
            getline(ss, maKH,       ',');
            getline(ss, hoTen,      ',');
            getline(ss, sdt,        ',');
            getline(ss, tongTienStr,',');
            getline(ss, dsSPStr);
            KhachHang khT(maKH, hoTen, sdt);
            HoaDon hd(khT, maHD, ngayTao);
            stringstream ssDSSP(dsSPStr);
            string doiTuong;
            while (getline(ssDSSP, doiTuong, '|')) {
                if (doiTuong.empty()) continue;
                stringstream ssDoiTuong(doiTuong);
                string mSP, tSP, sSL;
                getline(ssDoiTuong, mSP, ':');
                getline(ssDoiTuong, tSP, ':');
                getline(ssDoiTuong, sSL, ':');
                if (mSP.empty() || sSL.empty()) continue;
                try {
                    int sl = stoi(sSL);
                    if (sl <= 0) continue;
                    shared_ptr<SanPham> sp = timTheoMa(mSP);
                    double gia = (sp != nullptr) ? sp->getGiaBan() : 0.0;
                    hd.themChiTiet(ChiTietMua(mSP, tSP, gia, sl));
                } catch (...) { continue; }
            }
            dsHoaDon.push_back(hd);
        }
        file.close();
    }

    ~CuaHang() { kho.xoaHet(); }
};

// ======================== MENU ========================
void inDanhSachMenu(const vector<string>& ds, int chon) {
    for (size_t i = 0; i < ds.size(); i++) {
        gotoxy(LEFT_BOX_X + 3, LEFT_BOX_Y + 5 + (int)i);
        if (i == (size_t)chon) mau(240);
        else                   mau(10);
        string item = ds[i];
        int maxLen = LEFT_BOX_W - 5;
        if ((int)item.length() > maxLen) item = item.substr(0, maxLen);
        cout << item;
    }
}

int menu(bool& isFirstLoad) {
    vector<string> ds = {
        "Them san pham",
        "Hien thi kho",
        "Tim kiem san pham",
        "Sua san pham",
        "Xoa san pham",
        "Ban hang",
        "Hien thi hoa don",
        "Sap xep theo gia",
        "Tong doanh thu",
        "Luu file",
        "Top SP ban chay",
        "Thoat"
    };
    static int chon = 0;
    static int lastCols = 0, lastRows = 0;

    int cols, rows;
    layKichThuocConsole(cols, rows);
    if (cols != lastCols || rows != lastRows) {
        lastCols = cols; lastRows = rows;
        capNhatKichThuoc();
        isFirstLoad = true;
    }
    if (isFirstLoad) {
        capNhatKichThuoc();
        veKhungChinh();
        veManHinhGioiThieu();
        isFirstLoad = false;
    }

    while (true) {
        layKichThuocConsole(cols, rows);
        if (cols != lastCols || rows != lastRows) {
            lastCols = cols; lastRows = rows;
            capNhatKichThuoc();
            veKhungChinh();
            veManHinhGioiThieu();
        }
        inDanhSachMenu(ds, chon);
        int key = _getch();
        if (key == 224) {
            key = _getch();
            if      (key == 72) { chon--; if (chon < 0) chon = (int)ds.size() - 1; }
            else if (key == 80) { chon++; if (chon >= (int)ds.size()) chon = 0; }
        } else if (key == 27) {
            veManHinhGioiThieu();
        } else if (key == 13) {
            return chon + 1;
        }
    }
}

// ======================== MAIN ========================
int main() {
    SetConsoleOutputCP(437);
    system("mode con: cols=130 lines=38");
    capNhatKichThuoc();

    // ---- DANG NHAP TRUOC KHI VAO HE THONG ----
    if (!dangNhap()) {
        mau(7);
        return 0;
    }

    CuaHang ch;
    ch.docFile();
    ch.docFileHD();

    int chon;
    bool isFirstLoad = true;

    do {
        anConTro(true);
        chon = menu(isFirstLoad);
        anConTro(false);

        try {
            switch (chon) {
            case 1:  ch.themSanPham(); break;
            case 2:  ch.hienThiKho();  break;
            case 3:  ch.timKiemSP();   break;
            case 4:  ch.suaSP();       break;
            case 5:  ch.xoaSP();       break;
            case 6:  ch.banHang();     break;
            case 7:  ch.hienThiHoaDon(); break;
            case 8:  ch.sapXepTheoGia(); break;
            case 9:
                xoaKhungPhai();
                datConTroNhap(RIGHT_BOX_X + 4, RIGHT_BOX_Y + 4); mau(11);
                cout << "Tong doanh thu: " << fixed << setprecision(0) << ch.tinhDoanhThu() << " VND";
                break;
            case 10:
                xoaKhungPhai();
                ch.luuFile(); ch.luuFileHD();
                datConTroNhap(RIGHT_BOX_X + 4, RIGHT_BOX_Y + 4); mau(10); cout << "Da luu ca kho SP va hoa don!";
                break;
            case 11: {
                xoaKhungPhai(); veGocESC();
                int n = 0;
                datConTroNhap(RIGHT_BOX_X + 4, RIGHT_BOX_Y + 2); mau(11); cout << "Hien thi top bao nhieu san pham?";
                while (true) {
                    try { n = nhapSoNguyen("So luong top: ", RIGHT_BOX_X + 4, RIGHT_BOX_Y + 4); }
                    catch (EscException&) { throw; }
                    if (n <= 0) { datConTroNhap(RIGHT_BOX_X + 4, RIGHT_BOX_Y + 5); mau(12); cout << "So khong hop le!"; mau(11); }
                    else break;
                }
                ch.topSanPhamBanChay(n);
                break;
            }
            case 12:
                xoaKhungPhai();
                datConTroNhap(RIGHT_BOX_X + 4, RIGHT_BOX_Y + 4); mau(14); cout << "Tam biet va hen gap lai!";
                break;
            }
        } catch (EscException&) {
            veKhungChinh();
            veManHinhGioiThieu();
            isFirstLoad = false;
            continue;
        } catch (exception& e) {
            xoaKhungPhai();
            datConTroNhap(RIGHT_BOX_X + 4, RIGHT_BOX_Y + 4); mau(12);
            cout << "LOI HE THONG: " << e.what();
        }

        if (chon != 12) {
            datConTroNhap(RIGHT_BOX_X + 4, HUONG_DAN_DONG - 3);
            mau(14); cout << "An phim bat ky de tiep tuc...";
            anConTro(true);
            _getch();
            anConTro(false);
            veManHinhGioiThieu();
        }
    } while (chon != 12);

    mau(7);
    return 0;
}
