#include "XuLyTongQuan.h"

#include <cstring>

double tinhTongThu(const DanhSachGiaoDich& ds, int thang, int nam) {
    double tongThu = 0.0;
    for (int i = 0; i < ds.soLuong; i++){
        if (ds.danhSach[i].loaiGiaoDich == LOAITHU) {
            if ((thang == 0 || ds.danhSach[i].ngayThucHien.thang == thang) && (nam == 0 || ds.danhSach[i].ngayThucHien.nam == nam)){
                tongThu+=ds.danhSach[i].soTien;
            }
        }
    }
    return tongThu;
}

double tinhTongChi(const DanhSachGiaoDich& ds, int thang, int nam) {
    double tongChi = 0.0;
    for (int i = 0; i < ds.soLuong; i++){
        if (ds.danhSach[i].loaiGiaoDich == LOAICHI) {
            if ((thang == 0 || ds.danhSach[i].ngayThucHien.thang == thang) && (nam == 0 || ds.danhSach[i].ngayThucHien.nam == nam)){
                tongChi+=ds.danhSach[i].soTien;
            }
        }
    }
    return tongChi;
}

int timGiaoDichChiLonNhat(const DanhSachGiaoDich& ds, int thang, int nam, GiaoDich& ketQua) {
    int coTimThay = 0;
    std::memset(&ketQua, 0, sizeof(ketQua));
    for (int i = 0; i < ds.soLuong; i++){
        if (ds.danhSach[i].loaiGiaoDich == LOAICHI) {
            if ((thang == 0 || ds.danhSach[i].ngayThucHien.thang == thang) && (nam == 0 || ds.danhSach[i].ngayThucHien.nam == nam)){
                if (!coTimThay || ds.danhSach[i].soTien > ketQua.soTien){
                    ketQua = ds.danhSach[i];
                    coTimThay = 1;
                }
            }
        }
    }
    return coTimThay;
}

static int demSoGiaoDich(const DanhSachGiaoDich& ds, int thang, int nam){
    int soLuong = 0;
    for (int i = 0; i<ds.soLuong; i++){
        if ((thang == 0 || ds.danhSach[i].ngayThucHien.thang == thang) && (nam == 0 || ds.danhSach[i].ngayThucHien.nam == nam)){
            soLuong++;
        }
    }
    return soLuong;
}

ThongTinTongQuan tinhThongTinTongQuan(const DuLieuUngDung& duLieu, int thangHienTai, int namHienTai) {
    ThongTinTongQuan ketQua;
    std::memset(&ketQua, 0, sizeof(ketQua));
    ketQua.tongChi = tinhTongChi(duLieu.danhSachGiaoDich, thangHienTai, namHienTai);
    ketQua.tongThu = tinhTongThu(duLieu.danhSachGiaoDich, thangHienTai, namHienTai);

    ketQua.soDu = ketQua.tongThu - ketQua.tongChi;
    if (thangHienTai!=0&&namHienTai!=0){
        ketQua.tongChiThangHienTai = ketQua.tongChi;
    }

    if (duLieu.caiDat.hanMucThang > 0) {
        ketQua.phanTramHanMuc = (ketQua.tongChiThangHienTai/duLieu.caiDat.hanMucThang) * 100.0;
        ketQua.vuotHanMuc = (ketQua.tongChiThangHienTai>duLieu.caiDat.hanMucThang) ? 1 : 0;
    } else {
        ketQua.phanTramHanMuc = 0.0;
        ketQua.vuotHanMuc = 0;
    }


    ketQua.tongSoGiaoDich = demSoGiaoDich(duLieu.danhSachGiaoDich, thangHienTai, namHienTai);

    if (timGiaoDichChiLonNhat(duLieu.danhSachGiaoDich, thangHienTai, namHienTai, ketQua.giaoDichChiLonNhat)) {
        ketQua.coGiaoDichChiLonNhat = 1;
    } else {
        ketQua.coGiaoDichChiLonNhat = 0;
    }

    return ketQua;
}
