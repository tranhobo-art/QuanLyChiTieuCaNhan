#include "XuLyCaNhanCaiDat.h"

#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <cstring>

static const int DODAIDUONGDAN = 512;
static const int DODAIDONG = 512;

static void saoChepChuoiAnToan(char dich[], const char nguon[], int kichThuoc) {
    if (dich == nullptr || kichThuoc <= 0) {
        return;
    }
    if (nguon == nullptr) {
        dich[0] = '\0';
        return;
    }
    strncpy(dich, nguon, (size_t)(kichThuoc - 1));
    dich[kichThuoc - 1] = '\0';
}

static int laChuoiRong(const char chuoi[]) {
    if (chuoi == nullptr) {
        return 1;
    }
    int i = 0;
    while (chuoi[i] != '\0') {
        if (!isspace((unsigned char)chuoi[i])) {
            return 0;
        }
        i++;
    }
    return 1;
}

static void xoaKyTuXuongDong(char dong[]) {
    if (dong == nullptr) {
        return;
    }
    size_t doDai = strlen(dong);
    while (doDai > 0 && (dong[doDai - 1] == '\n' || dong[doDai - 1] == '\r')) {
        dong[doDai - 1] = '\0';
        doDai--;
    }
}

static void catKhoangTrangHaiDau(char chuoi[]) {
    if (chuoi == nullptr) {
        return;
    }
    size_t viTriDau = 0;
    while (chuoi[viTriDau] != '\0' && isspace((unsigned char)chuoi[viTriDau])) {
        viTriDau++;
    }
    size_t doDai = strlen(chuoi + viTriDau);
    if (viTriDau > 0) {
        memmove(chuoi, chuoi + viTriDau, doDai + 1);
    }
    while (doDai > 0 && isspace((unsigned char)chuoi[doDai - 1])) {
        chuoi[doDai - 1] = '\0';
        doDai--;
    }
}

static void lamSachChuoiLuuTep(char dich[], const char nguon[], int kichThuoc) {
    if (dich == nullptr || kichThuoc <= 0) {
        return;
    }
    if (nguon == nullptr) {
        dich[0] = '\0';
        return;
    }
    int i = 0;
    while (i < kichThuoc - 1 && nguon[i] != '\0') {
        char kyTu = nguon[i];
        if (kyTu == '|' || kyTu == '\r' || kyTu == '\n') {
            kyTu = ' ';
        }
        dich[i] = kyTu;
        i++;
    }
    dich[i] = '\0';
}

static void taoDuongDanTep(char ketQua[], int kichThuoc, const char thuMuc[], const char tenTep[]) {
    if (ketQua == nullptr || kichThuoc <= 0) {
        return;
    }
    size_t doDaiThuMuc = strlen(thuMuc);
    if (doDaiThuMuc > 0 && (thuMuc[doDaiThuMuc - 1] == '/' || thuMuc[doDaiThuMuc - 1] == '\\')) {
        snprintf(ketQua, (size_t)kichThuoc, "%s%s", thuMuc, tenTep);
    } else {
        snprintf(ketQua, (size_t)kichThuoc, "%s/%s", thuMuc, tenTep);
    }
}

static int tachTruongTheoDauDoc(char dong[], char* danhSachTruong[], int toiDaTruong) {
    if (dong == nullptr || danhSachTruong == nullptr || toiDaTruong <= 0) {
        return 0;
    }
    int soTruong = 0;
    char* conTro = dong;
    while (soTruong < toiDaTruong) {
        danhSachTruong[soTruong] = conTro;
        soTruong++;

        char* viTriDau = strchr(conTro, '|');
        if (viTriDau == nullptr) {
            break;
        }
        *viTriDau = '\0';
        conTro = viTriDau + 1;
    }
    return soTruong;
}

void khoiTaoMacDinh(DuLieuUngDung& duLieu) {
    memset(&duLieu, 0, sizeof(DuLieuUngDung));

    duLieu.danhSachGiaoDich.soLuong = 0;
    duLieu.danhSachGiaoDich.maTiepTheo = 1;

    saoChepChuoiAnToan(duLieu.caiDat.tenNguoiDung, "NguoiDung", DODAITEN);
    duLieu.caiDat.hanMucThang = 5000000.0;
    saoChepChuoiAnToan(duLieu.caiDat.donViTienTe, "VND", DODAIDONVI);
    duLieu.caiDat.tyGiaUsd = 25000.0;
    duLieu.caiDat.cheDoToi = 0;

    duLieu.danhSachDanhMuc.soLuong = 0;
    themDanhMuc(duLieu.danhSachDanhMuc, "AnUong", LOAICHI);
    themDanhMuc(duLieu.danhSachDanhMuc, "DiChuyen", LOAICHI);
    themDanhMuc(duLieu.danhSachDanhMuc, "MuaSam", LOAICHI);
    themDanhMuc(duLieu.danhSachDanhMuc, "HocTap", LOAICHI);
    themDanhMuc(duLieu.danhSachDanhMuc, "GiaiTri", LOAICHI);
    themDanhMuc(duLieu.danhSachDanhMuc, "HoaDon", LOAICHI);
    themDanhMuc(duLieu.danhSachDanhMuc, "Luong", LOAITHU);
    themDanhMuc(duLieu.danhSachDanhMuc, "Thuong", LOAITHU);
}

int capNhatCaiDatCaNhan(CaiDatCaNhan& caiDat, const CaiDatCaNhan& moi) {
    if (moi.hanMucThang < 0.0 || moi.tyGiaUsd <= 0.0) {
        return 0;
    }
    if (moi.cheDoToi != 0 && moi.cheDoToi != 1) {
        return 0;
    }
    if (laChuoiRong(moi.tenNguoiDung) == 1) {
        return 0;
    }
    if (strcmp(moi.donViTienTe, "VND") != 0 && strcmp(moi.donViTienTe, "USD") != 0) {
        return 0;
    }

    char tenSach[DODAITEN];
    lamSachChuoiLuuTep(tenSach, moi.tenNguoiDung, DODAITEN);
    catKhoangTrangHaiDau(tenSach);
    if (laChuoiRong(tenSach) == 1) {
        return 0;
    }

    saoChepChuoiAnToan(caiDat.tenNguoiDung, tenSach, DODAITEN);
    caiDat.hanMucThang = moi.hanMucThang;
    saoChepChuoiAnToan(caiDat.donViTienTe, moi.donViTienTe, DODAIDONVI);
    caiDat.tyGiaUsd = moi.tyGiaUsd;
    caiDat.cheDoToi = moi.cheDoToi;
    return 1;
}

int themDanhMuc(DanhSachDanhMuc& ds, const char tenMoi[], int loaiDanhMuc) {
    if (ds.soLuong < 0 || ds.soLuong >= TOIDADANHMUC) {
        return 0;
    }
    if (tenMoi == nullptr) {
        return 0;
    }
    if (loaiDanhMuc != LOAICHI && loaiDanhMuc != LOAITHU) {
        return 0;
    }

    char tenSach[DODAIDANHMUC];
    lamSachChuoiLuuTep(tenSach, tenMoi, DODAIDANHMUC);
    catKhoangTrangHaiDau(tenSach);
    if (laChuoiRong(tenSach) == 1) {
        return 0;
    }

    for (int i = 0; i < ds.soLuong; i++) {
        if (ds.danhSach[i].loaiDanhMuc == loaiDanhMuc &&
            strcmp(ds.danhSach[i].tenDanhMuc, tenSach) == 0) {
            return 0;
        }
    }

    saoChepChuoiAnToan(ds.danhSach[ds.soLuong].tenDanhMuc, tenSach, DODAIDANHMUC);
    ds.danhSach[ds.soLuong].loaiDanhMuc = loaiDanhMuc;
    ds.soLuong++;
    return 1;
}

int xoaDanhMuc(DanhSachDanhMuc& ds, const char tenCanXoa[], int loaiDanhMuc) {
    if (ds.soLuong <= 0 || tenCanXoa == nullptr) {
        return 0;
    }

    int viTri = -1;
    for (int i = 0; i < ds.soLuong; i++) {
        if (ds.danhSach[i].loaiDanhMuc == loaiDanhMuc &&
            strcmp(ds.danhSach[i].tenDanhMuc, tenCanXoa) == 0) {
            viTri = i;
            break;
        }
    }
    if (viTri < 0) {
        return 0;
    }

    for (int i = viTri; i < ds.soLuong - 1; i++) {
        ds.danhSach[i] = ds.danhSach[i + 1];
    }
    ds.soLuong--;
    return 1;
}

double quyDoiTienHienThi(double soTienVnd, const CaiDatCaNhan& caiDat) {
    if (strcmp(caiDat.donViTienTe, "USD") == 0 && caiDat.tyGiaUsd > 0.0) {
        return soTienVnd / caiDat.tyGiaUsd;
    }
    return soTienVnd;
}

int luuToanBoDuLieu(const DuLieuUngDung& duLieu, const char thuMucDuLieu[]) {
    if (thuMucDuLieu == nullptr || laChuoiRong(thuMucDuLieu) == 1) {
        return 0;
    }

    char duongDanGiaoDich[DODAIDUONGDAN];
    char duongDanDanhMuc[DODAIDUONGDAN];
    char duongDanCaiDat[DODAIDUONGDAN];
    taoDuongDanTep(duongDanGiaoDich, DODAIDUONGDAN, thuMucDuLieu, "DuLieuGiaoDich.csv");
    taoDuongDanTep(duongDanDanhMuc, DODAIDUONGDAN, thuMucDuLieu, "DuLieuDanhMuc.txt");
    taoDuongDanTep(duongDanCaiDat, DODAIDUONGDAN, thuMucDuLieu, "DuLieuCaiDat.txt");

    FILE* tepGiaoDich = fopen(duongDanGiaoDich, "w");
    if (tepGiaoDich == nullptr) {
        return 0;
    }
    for (int i = 0; i < duLieu.danhSachGiaoDich.soLuong; i++) {
        const GiaoDich& gd = duLieu.danhSachGiaoDich.danhSach[i];
        char danhMucSach[DODAIDANHMUC];
        char ghiChuSach[DODAIGHICHU];
        lamSachChuoiLuuTep(danhMucSach, gd.danhMuc, DODAIDANHMUC);
        lamSachChuoiLuuTep(ghiChuSach, gd.ghiChu, DODAIGHICHU);

        fprintf(
            tepGiaoDich,
            "%d|%d|%.2f|%s|%d|%d|%d|%s\n",
            gd.maGiaoDich,
            gd.loaiGiaoDich,
            gd.soTien,
            danhMucSach,
            gd.ngayThucHien.ngay,
            gd.ngayThucHien.thang,
            gd.ngayThucHien.nam,
            ghiChuSach
        );
    }
    fclose(tepGiaoDich);

    FILE* tepDanhMuc = fopen(duongDanDanhMuc, "w");
    if (tepDanhMuc == nullptr) {
        return 0;
    }
    for (int i = 0; i < duLieu.danhSachDanhMuc.soLuong; i++) {
        const DanhMuc& dm = duLieu.danhSachDanhMuc.danhSach[i];
        char tenDanhMucSach[DODAIDANHMUC];
        lamSachChuoiLuuTep(tenDanhMucSach, dm.tenDanhMuc, DODAIDANHMUC);
        fprintf(tepDanhMuc, "%d|%s\n", dm.loaiDanhMuc, tenDanhMucSach);
    }
    fclose(tepDanhMuc);

    FILE* tepCaiDat = fopen(duongDanCaiDat, "w");
    if (tepCaiDat == nullptr) {
        return 0;
    }
    char tenNguoiDungSach[DODAITEN];
    char donViSach[DODAIDONVI];
    lamSachChuoiLuuTep(tenNguoiDungSach, duLieu.caiDat.tenNguoiDung, DODAITEN);
    if (laChuoiRong(duLieu.caiDat.donViTienTe) == 1) {
        saoChepChuoiAnToan(donViSach, "VND", DODAIDONVI);
    } else {
        lamSachChuoiLuuTep(donViSach, duLieu.caiDat.donViTienTe, DODAIDONVI);
    }

    fprintf(tepCaiDat, "%s\n", tenNguoiDungSach);
    fprintf(tepCaiDat, "%.2f\n", duLieu.caiDat.hanMucThang);
    fprintf(tepCaiDat, "%s\n", donViSach);
    fprintf(tepCaiDat, "%.2f\n", duLieu.caiDat.tyGiaUsd);
    fprintf(tepCaiDat, "%d\n", duLieu.caiDat.cheDoToi);
    fclose(tepCaiDat);

    return 1;
}

int docToanBoDuLieu(DuLieuUngDung& duLieu, const char thuMucDuLieu[]) {
    khoiTaoMacDinh(duLieu);

    if (thuMucDuLieu == nullptr || laChuoiRong(thuMucDuLieu) == 1) {
        return 0;
    }

    char duongDanGiaoDich[DODAIDUONGDAN];
    char duongDanDanhMuc[DODAIDUONGDAN];
    char duongDanCaiDat[DODAIDUONGDAN];
    taoDuongDanTep(duongDanGiaoDich, DODAIDUONGDAN, thuMucDuLieu, "DuLieuGiaoDich.csv");
    taoDuongDanTep(duongDanDanhMuc, DODAIDUONGDAN, thuMucDuLieu, "DuLieuDanhMuc.txt");
    taoDuongDanTep(duongDanCaiDat, DODAIDUONGDAN, thuMucDuLieu, "DuLieuCaiDat.txt");

    FILE* tepGiaoDich = fopen(duongDanGiaoDich, "r");
    FILE* tepDanhMuc = fopen(duongDanDanhMuc, "r");
    FILE* tepCaiDat = fopen(duongDanCaiDat, "r");

    if (tepGiaoDich == nullptr && tepDanhMuc == nullptr && tepCaiDat == nullptr) {
        return 1;
    }

    char dong[DODAIDONG];

    if (tepGiaoDich != nullptr) {
        int maLonNhat = 0;
        while (fgets(dong, DODAIDONG, tepGiaoDich) != nullptr) {
            xoaKyTuXuongDong(dong);
            if (laChuoiRong(dong) == 1) {
                continue;
            }

            char* danhSachTruong[8];
            int soTruong = tachTruongTheoDauDoc(dong, danhSachTruong, 8);
            if (soTruong < 7) {
                continue;
            }

            int maGiaoDich = atoi(danhSachTruong[0]);
            int loaiGiaoDich = atoi(danhSachTruong[1]);
            double soTien = strtod(danhSachTruong[2], nullptr);
            int ngay = atoi(danhSachTruong[4]);
            int thang = atoi(danhSachTruong[5]);
            int nam = atoi(danhSachTruong[6]);

            if (maGiaoDich <= 0 || (loaiGiaoDich != LOAICHI && loaiGiaoDich != LOAITHU) || soTien <= 0.0) {
                continue;
            }
            if (duLieu.danhSachGiaoDich.soLuong >= TOIDAGIAODICH) {
                break;
            }

            GiaoDich gd;
            memset(&gd, 0, sizeof(GiaoDich));
            gd.maGiaoDich = maGiaoDich;
            gd.loaiGiaoDich = loaiGiaoDich;
            gd.soTien = soTien;
            saoChepChuoiAnToan(gd.danhMuc, danhSachTruong[3], DODAIDANHMUC);
            gd.ngayThucHien.ngay = ngay;
            gd.ngayThucHien.thang = thang;
            gd.ngayThucHien.nam = nam;
            if (soTruong >= 8) {
                saoChepChuoiAnToan(gd.ghiChu, danhSachTruong[7], DODAIGHICHU);
            } else {
                gd.ghiChu[0] = '\0';
            }

            duLieu.danhSachGiaoDich.danhSach[duLieu.danhSachGiaoDich.soLuong] = gd;
            duLieu.danhSachGiaoDich.soLuong++;

            if (maGiaoDich > maLonNhat) {
                maLonNhat = maGiaoDich;
            }
        }
        duLieu.danhSachGiaoDich.maTiepTheo = (maLonNhat >= 1) ? (maLonNhat + 1) : 1;
        fclose(tepGiaoDich);
    }

    if (tepDanhMuc != nullptr) {
        duLieu.danhSachDanhMuc.soLuong = 0;
        while (fgets(dong, DODAIDONG, tepDanhMuc) != nullptr) {
            xoaKyTuXuongDong(dong);
            if (laChuoiRong(dong) == 1) {
                continue;
            }

            char* danhSachTruong[2];
            int soTruong = tachTruongTheoDauDoc(dong, danhSachTruong, 2);
            if (soTruong != 2) {
                continue;
            }

            int loaiDanhMuc = atoi(danhSachTruong[0]);
            themDanhMuc(duLieu.danhSachDanhMuc, danhSachTruong[1], loaiDanhMuc);
        }
        fclose(tepDanhMuc);
    }

    if (tepCaiDat != nullptr) {
        char dongTen[DODAIDONG];
        char dongHanMuc[DODAIDONG];
        char dongDonVi[DODAIDONG];
        char dongTyGia[DODAIDONG];
        char dongCheDoToi[DODAIDONG];

        if (fgets(dongTen, DODAIDONG, tepCaiDat) != nullptr &&
            fgets(dongHanMuc, DODAIDONG, tepCaiDat) != nullptr &&
            fgets(dongDonVi, DODAIDONG, tepCaiDat) != nullptr &&
            fgets(dongTyGia, DODAIDONG, tepCaiDat) != nullptr &&
            fgets(dongCheDoToi, DODAIDONG, tepCaiDat) != nullptr) {
            xoaKyTuXuongDong(dongTen);
            xoaKyTuXuongDong(dongHanMuc);
            xoaKyTuXuongDong(dongDonVi);
            xoaKyTuXuongDong(dongTyGia);
            xoaKyTuXuongDong(dongCheDoToi);
            catKhoangTrangHaiDau(dongDonVi);

            CaiDatCaNhan moi;
            memset(&moi, 0, sizeof(CaiDatCaNhan));
            saoChepChuoiAnToan(moi.tenNguoiDung, dongTen, DODAITEN);
            moi.hanMucThang = strtod(dongHanMuc, nullptr);
            saoChepChuoiAnToan(moi.donViTienTe, dongDonVi, DODAIDONVI);
            moi.tyGiaUsd = strtod(dongTyGia, nullptr);
            moi.cheDoToi = atoi(dongCheDoToi);

            capNhatCaiDatCaNhan(duLieu.caiDat, moi);
        }
        fclose(tepCaiDat);
    }

    return 1;
}

void datLaiDuLieuMacDinh(DuLieuUngDung& duLieu, const char thuMucDuLieu[]) {
    khoiTaoMacDinh(duLieu);
    luuToanBoDuLieu(duLieu, thuMucDuLieu);
}
