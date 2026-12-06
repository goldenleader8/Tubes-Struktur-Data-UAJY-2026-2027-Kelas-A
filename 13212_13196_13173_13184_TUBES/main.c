#include "header.h"

int main(){
	// var -------------------------------------
	addrParent parent_first;
	addrParent parent_temp1;
	addrChild child_temp1;
	dataParent data_sales;
	dataChild data_properti;

	string input1;
	
	int menu;
	int idx = 0;
	string type;
	bool result;
	
	// body ------------------------------------
	inisialisasi(&parent_first);

	while (1) {
		menu = mainMenu();

		switch (menu) {
			default: {
				CLEAR
				
				ERROR printf("menu invalid"); NEW_LINE NEW_LINE

				PAUSE
				break;
			}

			case 0: {
				CLEAR

				if (!isEmpty(parent_first)) {
					deleteAllParent(&parent_first);
				}
				NEW_LEFT_MARGIN LEFT_MARGIN printf(BACK_WHITE FORE_BLACK"250713212 - 250713196 - 250713173 - 250713184"END);
				
				NEW_LINE NEW_LINE
				PAUSE
				return 0;
			}
			
			case 1: {
				CLEAR
				
				// NIP <<<<<<<<<<<<<<<<<<<<<<<<<<<
				while (1) {
					CLEAR
					
					printf(BACK_BRIGHT_BLACK"ketik dan masukkan 0 kapanpun untuk keluar dari menu"END); NEW_LINE
					NEW_LEFT_MARGIN LEFT_MARGIN printf(BACK_WHITE FORE_BLACK" Kontrak Sales Baru "END);
					NEW_LEFT_MARGIN printf("Masukkan NIP Sales    : "); FLUSH gets(data_sales.NIP);
					if (strcmp(data_sales.NIP, "0") == 0) break;
					
					if (!isAllAngka(data_sales.NIP, 0))	{
						ERROR printf(FORE_RED "NIP harus berupa angka dan tidak kosong" END); NEW_LINE NEW_LINE
						PAUSE
					} else if (findParent(parent_first, data_sales.NIP) != NULL) {
						ERROR printf(FORE_RED "NIP <%s> sudah terdaftar" END, data_sales.NIP); NEW_LINE NEW_LINE
						PAUSE
					} else {
						break;
					}
				}
				if (strcmp(data_sales.NIP, "0") == 0) break;
				
				// NAMA <<<<<<<<<<<<<<<<<<<<<<<<<<<
				while (1) {
					CLEAR
					
					printf(BACK_BRIGHT_BLACK"ketik dan masukkan 0 kapanpun untuk keluar dari menu"END); NEW_LINE
					NEW_LEFT_MARGIN LEFT_MARGIN printf(BACK_WHITE FORE_BLACK" Kontrak Sales Baru "END);
					NEW_LEFT_MARGIN printf("NIP Sales             : %s", data_sales.NIP);
					NEW_LEFT_MARGIN printf("Masukkan Nama Sales   : "); FLUSH gets(data_sales.nama);
					if (strcmp(data_sales.nama, "0") == 0) break;
					
					if (strlen(data_sales.nama) <= 0) {
						ERROR printf(FORE_RED "nama tidak boleh kosong" END); NEW_LINE NEW_LINE
						PAUSE
					} else {
						break;
					}
				}
				if (strcmp(data_sales.nama, "0") == 0) break;
				
				// NO TELP <<<<<<<<<<<<<<<<<<<<<<<<<<<
				while (1) {
					CLEAR
					
					printf(BACK_BRIGHT_BLACK"ketik dan masukkan 0 kapanpun untuk keluar dari menu"END); NEW_LINE
					NEW_LEFT_MARGIN LEFT_MARGIN printf(BACK_WHITE FORE_BLACK" Kontrak Sales Baru "END);
					NEW_LEFT_MARGIN printf("NIP Sales             : %s", data_sales.NIP);
					NEW_LEFT_MARGIN printf("Nama Sales            : %s", data_sales.nama);
					NEW_LEFT_MARGIN printf("Masukkan No Telepon   : "); FLUSH gets(data_sales.telepon);
					if (strcmp(data_sales.telepon, "0") == 0) break;
					
					if (!isAllAngka(data_sales.telepon, 0)) {
						ERROR printf(FORE_RED"nomor telepon harus angka dan tidak kosong"END); NEW_LINE NEW_LINE
						PAUSE
					} else if (!isParentValid(parent_first, data_sales)) {
						ERROR printf(FORE_RED"nomor telepon <%s> sudah ada"END, data_sales.telepon); NEW_LINE NEW_LINE
						PAUSE
					} else {
						break;
					}
				}
				if (strcmp(data_sales.telepon, "0") == 0) break;
				
				// FINAL STRETCH <<<<<<<<<<<<<<<<<<<<<<<<<<<
				CLEAR
				printf(BACK_BRIGHT_BLACK"ketik dan masukkan 0 kapanpun untuk keluar dari menu"END); NEW_LINE
				NEW_LEFT_MARGIN LEFT_MARGIN printf(BACK_WHITE FORE_BLACK" Kontrak Sales Baru "END);
				NEW_LEFT_MARGIN printf("NIP Sales             : %s", data_sales.NIP);
				NEW_LEFT_MARGIN printf("Nama Sales            : %s", data_sales.nama);
				NEW_LEFT_MARGIN printf("No Telepon            : %s", data_sales.telepon);
				
				data_sales.totalPenjualan = 0;
				insertLastParent(&parent_first, data_sales);
				
				NEW_LEFT_MARGIN
				SUC_ADD printf(FORE_GREEN"sales [%s:%s] berhasil ditambahkan"END, data_sales.NIP, data_sales.nama); NEW_LINE NEW_LINE 
				
				PAUSE
				break;
			}
			
			case 2: {
				CLEAR
				
				if (isEmpty(parent_first)) {
					ERROR printf(FORE_RED"belum ada sales yang terdaftar"END); NEW_LINE NEW_LINE
					PAUSE
					break;
				}
				
				// PEMILIHAN SALES <<<<<<<<<<<<<<<<<<<<<<<<<<<
				parent_temp1 = selectSales(parent_first, "Tambah Properti ke Sales");
				if (parent_temp1 == NULL) break;
				
				// NO. PROPERTI <<<<<<<<<<<<<<<<<<<<<<<<<<<
				while (1) {
					CLEAR
					
					printf(BACK_BRIGHT_BLACK"ketik dan masukkan 0 kapanpun untuk keluar dari menu"END); NEW_LINE
					NEW_LEFT_MARGIN LEFT_MARGIN printf(BACK_WHITE FORE_BLACK" Tambah Properti ke Sales "END); NEW_LINE
					NEW_LEFT_MARGIN printf("Sales      : [%s] %s", parent_temp1->DataParent.NIP, parent_temp1->DataParent.nama); NEW_LINE
					NEW_LINE
					NEW_LEFT_MARGIN printf("Masukkan No Properti : "); FLUSH gets(input1);
					if (strcmp(input1, "0") == 0) break;
					
					if (!isAllAngka(input1, 0)) {
						ERROR printf(FORE_RED"nomor properti harus berupa angka"END); NEW_LINE NEW_LINE
						PAUSE
					} else if (!isNomorUnique(parent_first, stringToInteger(input1))) {
						ERROR printf(FORE_RED"nomor properti <%s> sudah ada di database"END, input1); NEW_LINE NEW_LINE
						PAUSE
					} else {
						data_properti.nomor = stringToInteger(input1);
						break;
					}
					
				}
				if (strcmp(input1, "0") == 0) break;
				
				// JENIS PROPERTI <<<<<<<<<<<<<<<<<<<<<<<<<<<
				result = selectJenisProperti("Tambah Properti ke Sales", data_properti.jenis);
				if (result == false) break;
				
				// ALAMAT <<<<<<<<<<<<<<<<<<<<<<<<<<<
				while (1) {
					CLEAR
					
					printf(BACK_BRIGHT_BLACK"ketik dan masukkan 0 kapanpun untuk keluar dari menu"END); NEW_LINE
					NEW_LEFT_MARGIN LEFT_MARGIN printf(BACK_WHITE FORE_BLACK" Tambah Properti ke Sales "END); NEW_LINE
					NEW_LEFT_MARGIN printf("Sales      : [%s] %s", parent_temp1->DataParent.NIP, parent_temp1->DataParent.nama); NEW_LINE
					NEW_LINE
					NEW_LEFT_MARGIN printf("Masukkan No Properti : %d", data_properti.nomor);
					NEW_LEFT_MARGIN printf("Jenis (tanah/rumah)  : %s", strcmpi(data_properti.jenis, "tanah")? "Rumah": "Tanah");
					NEW_LEFT_MARGIN printf("Masukkan Alamat      : "); FLUSH gets(data_properti.alamat);
					if (strcmp(data_properti.alamat, "0") == 0) break;
					
					if (strlen(data_properti.alamat) <= 0) {
						ERROR printf(FORE_RED"alamat tidak boleh kosong"END); NEW_LINE NEW_LINE
						PAUSE
					} else {
						break;
					}
					
				}
				if (strcmp(data_properti.alamat, "0") == 0) break;
				
				// HARGA <<<<<<<<<<<<<<<<<<<<<<<<<<<
				while (1) {
					CLEAR
					
					printf(BACK_BRIGHT_BLACK"ketik dan masukkan 0 kapanpun untuk keluar dari menu"END); NEW_LINE
					NEW_LEFT_MARGIN LEFT_MARGIN printf(BACK_WHITE FORE_BLACK" Tambah Properti ke Sales "END); NEW_LINE
					NEW_LEFT_MARGIN printf("Sales      : [%s] %s", parent_temp1->DataParent.NIP, parent_temp1->DataParent.nama); NEW_LINE
					NEW_LINE
					NEW_LEFT_MARGIN printf("Masukkan No Properti : %d", data_properti.nomor);
					NEW_LEFT_MARGIN printf("Jenis (tanah/rumah)  : %s", strcmpi(data_properti.jenis, "tanah")? "Rumah": "Tanah");
					NEW_LEFT_MARGIN printf("Alamat               : %s", data_properti.alamat);
					NEW_LEFT_MARGIN printf("Masukkan Harga       : Rp"); FLUSH gets(input1);
					if (strcmp(input1, "0") == 0) break;
					
					if (!isAllAngka(input1, 0)) {
						ERROR printf(FORE_RED"harga harus berupa angka"END); NEW_LINE NEW_LINE
						PAUSE
					} else {
						data_properti.harga = stringToDouble(input1);
						break;
					}
					
				}
				if (strcmp(input1, "0") == 0) break;
				
				// FINAL STRETCH <<<<<<<<<<<<<<<<<<<<<<<<<<<
				CLEAR
				
				printf(BACK_BRIGHT_BLACK"ketik dan masukkan 0 kapanpun untuk keluar dari menu"END); NEW_LINE
				NEW_LEFT_MARGIN LEFT_MARGIN printf(BACK_WHITE FORE_BLACK" Tambah Properti ke Sales "END); NEW_LINE
				NEW_LEFT_MARGIN printf("Sales      : [%s] %s", parent_temp1->DataParent.NIP, parent_temp1->DataParent.nama); NEW_LINE
				NEW_LINE
				NEW_LEFT_MARGIN printf("Masukkan No Properti : %d", data_properti.nomor);
				NEW_LEFT_MARGIN printf("Jenis (tanah/rumah)  : %s", strcmpi(data_properti.jenis, "tanah")? "Rumah": "Tanah");
				NEW_LEFT_MARGIN printf("Alamat               : %s", data_properti.alamat);
				NEW_LEFT_MARGIN printf("Harga                : Rp%.2f", data_properti.harga);
				
				insertLastChild(&parent_temp1->firstChild, data_properti);
				
				NEW_LEFT_MARGIN
				SUC_ADD printf(FORE_GREEN"properti [%d:%s] berhasil ditambahkan ke sales [%s] %s"END, data_properti.nomor, data_properti.alamat, parent_temp1->DataParent.NIP, parent_temp1->DataParent.nama); NEW_LINE NEW_LINE
				
				PAUSE
				break;
			}
			
			case 3: {
				CLEAR
				
				if (isEmpty(parent_first)) {
					ERROR printf(FORE_RED"belum ada sales yang terdaftar"END); NEW_LINE NEW_LINE
					PAUSE
					break;
				}
				
				// PEMILIHAN SALES <<<<<<<<<<<<<<<<<<<<<<<<<<<
				parent_temp1 = selectSales(parent_first, "Penjualan Properti");
				if (parent_temp1 == NULL) break;
				
				if (!haveChild(parent_temp1)) {
					ERROR printf(FORE_RED"sales [%s] %s belum mempunyai properti"END, parent_temp1->DataParent.NIP, parent_temp1->DataParent.nama); NEW_LINE NEW_LINE
					PAUSE
					break;
				}
				
				// NO. PROPERTI <<<<<<<<<<<<<<<<<<<<<<<<<<<
				child_temp1 = selectProperty(parent_temp1, "Penjualan Properti");
				if (child_temp1 == NULL) break;
				
				// SOLD <<<<<<<<<<<<<<<<<<<<<<<<<<<
				NEW_LEFT_MARGIN
				SUC_RM printf(FORE_GREEN"Properti [%d:%s] milik sales [%s] %s telah terjual (+Rp%.2f)"END, child_temp1->DataChild.nomor, child_temp1->DataChild.alamat, parent_temp1->DataParent.NIP, parent_temp1->DataParent.nama, child_temp1->DataChild.harga);
				deleteAtChild(&parent_temp1->firstChild, parent_temp1, child_temp1->DataChild.nomor);
				NEW_LEFT_MARGIN printf("   "FORE_GREEN" Total penjualan [%s] %s : Rp%.2f"END, parent_temp1->DataParent.NIP, parent_temp1->DataParent.nama, parent_temp1->DataParent.totalPenjualan); NEW_LINE NEW_LINE
				
				PAUSE
				break;
			}
			
			case 4: {
				CLEAR
				
				if (isEmpty(parent_first)) {
					ERROR printf(FORE_RED"belum ada sales yang terdaftar"END); NEW_LINE NEW_LINE
					PAUSE
					break;
				}
				
				parent_temp1 = selectSales(parent_first, "Pengunduran Diri Sales");
				if (parent_temp1 == NULL) break;
				
				data_sales = parent_temp1->DataParent;
				deleteAtParent(&parent_first, parent_first, parent_temp1->DataParent.NIP);
				
				NEW_LEFT_MARGIN
				SUC_RM printf(FORE_GREEN"sales [%s] %s telah mengundurkan diri"END, data_sales.NIP, data_sales.nama); NEW_LINE
				
				PAUSE
				break;
			}
			
			case 5: {
				CLEAR
				
				if (isEmpty(parent_first)) {
					ERROR printf(FORE_RED"belum ada sales yang terdaftar"END); NEW_LINE NEW_LINE
					PAUSE
					break;
				}
				
				NEW_LEFT_MARGIN LEFT_MARGIN printf(BACK_WHITE FORE_BLACK" Daftar Nama Sales "END); NEW_LINE
				NEW_LEFT_MARGIN LEFT_MARGIN printf(BORDER); NEW_LINE
				printNamaSales(parent_first, idx);
                NEW_LEFT_MARGIN LEFT_MARGIN printf(BORDER); NEW_LINE
				
				PAUSE
				break;
			}
			
			case 6: {
				CLEAR
				
				if (isEmpty(parent_first)) {
					ERROR printf(FORE_RED"belum ada sales yang terdaftar"END); NEW_LINE NEW_LINE
					PAUSE
					break;
				}
				
				parent_temp1 = selectSales(parent_first, "Properti Belum Terjual Per Sales");
				if (parent_temp1 == NULL) break;
				
				result = selectJenisProperti("Properti Belum Terjual Per Sales", type);
				if (result == false) break;
				
				CLEAR
				NEW_LEFT_MARGIN LEFT_MARGIN printf(BACK_WHITE FORE_BLACK" Properti Belum Terjual Per Sales "END); NEW_LINE
				NEW_LEFT_MARGIN LEFT_MARGIN printf("Sales : [%s] %s", parent_temp1->DataParent.NIP, parent_temp1->DataParent.nama);
				NEW_LEFT_MARGIN LEFT_MARGIN printf("Jenis : %s", type); NEW_LINE
				NEW_LEFT_MARGIN LEFT_MARGIN printf(BORDER BORDER BORDER); NEW_LINE
				printChildByJenis(parent_temp1->DataParent.nama, parent_temp1->firstChild, type, idx);
				NEW_LEFT_MARGIN LEFT_MARGIN printf(BORDER BORDER BORDER); NEW_LINE
				
				PAUSE
				break;
			}
			
			case 7: {
				CLEAR
				
				if (isEmpty(parent_first)) {
					ERROR printf(FORE_RED"belum ada sales yang terdaftar"END); NEW_LINE NEW_LINE
					PAUSE
					break;
				}
				else if(countChildByJenis(parent_first, "Rumah") + countChildByJenis(parent_first, "Tanah") == 0){
					ERROR printf(FORE_RED"belum ada properti yang terdaftar"END); NEW_LINE NEW_LINE
					PAUSE
					break;
				}
				
				CLEAR
				NEW_LEFT_MARGIN LEFT_MARGIN printf(BACK_WHITE FORE_BLACK" Jumlah Total Properti per Jenis "END); NEW_LINE
				NEW_LEFT_MARGIN LEFT_MARGIN printf(BORDER BORDER); NEW_LINE
				NEW_LEFT_MARGIN LEFT_MARGIN printf("Rumah : %d properti", countChildByJenis(parent_first, "Rumah")); NEW_LINE
				NEW_LEFT_MARGIN LEFT_MARGIN printf("Tanah : %d properti", countChildByJenis(parent_first, "Tanah")); NEW_LINE
				NEW_LEFT_MARGIN LEFT_MARGIN printf(BORDER2 BORDER2); NEW_LINE
				NEW_LEFT_MARGIN LEFT_MARGIN printf("Total : %d properti", countChildByJenis(parent_first, "Tanah") + countChildByJenis(parent_first, "Rumah")); NEW_LINE
				NEW_LEFT_MARGIN LEFT_MARGIN printf(BORDER BORDER); NEW_LINE NEW_LINE 
				
				PAUSE
				break;
			}
			
			case 8: {
				CLEAR
				
				if (isEmpty(parent_first)) {
					ERROR printf(FORE_RED"belum ada sales yang terdaftar"END); NEW_LINE NEW_LINE 
					PAUSE
					break;
				}
				
				CLEAR
				NEW_LEFT_MARGIN LEFT_MARGIN printf(BACK_WHITE FORE_BLACK" Tampilan Seluruh Data "END); NEW_LINE
				printAllParent(parent_first); NEW_LINE
				
				PAUSE
				break;
			}
		}
	}

	return 0;
}
