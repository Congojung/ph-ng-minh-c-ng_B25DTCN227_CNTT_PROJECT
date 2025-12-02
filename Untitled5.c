#include <stdio.h>
#include <string.h>
#include <stdlib.h>

struct Account {
    char accountId[20];
    char fullName[50];
    char phone[15];
    double balance;
    int status;
};

struct Transaction {
    char transId[20];
    char senderId[20];
    char receiverId[20];
    double amount;
    char type[10];
    char date[20];
};

struct Account accounts[100] = {
    {"ACC001", "User 1",  "0900000001", 500000000, 1},
    {"ACC002", "User 2",  "0900000002", 15000000000, 1},
    {"ACC003", "User 3",  "0900000003", 2000000000, 1},
    {"ACC004", "User 4",  "0900000004", 700000000, 1},
    {"ACC005", "User 5",  "0900000005", 5040000000, 1},
    {"ACC006", "User 6",  "0900000006", 9000000000, 1},
    {"ACC007", "User 7",  "0900000007", 70800000000, 1},
    {"ACC008", "User 8",  "0900000008", 90000000000, 1},
    {"ACC009", "User 9",  "0900000009", 909000000, 1},
    {"ACC010", "User 10", "0900000010", 5007000000, 1}
};
struct Transaction transactions[1000];
int transCount = 0;

void tachHoTen(char *fullName, char *ho, char *ten) {
    int len = strlen(fullName);
    int i, lastSpace = -1;

    // tim dau cach cuoi cung
    for (i = 0; i < len; i++) {
        if (fullName[i] == ' ')
            lastSpace = i;
    }

    // khong tim thay dau cach ten trung voi fullName
    if (lastSpace == -1) {
        strcpy(ho, "");
        strcpy(ten, fullName);
        return;
    }

    // copy ho
    strncpy(ho, fullName, lastSpace);
    ho[lastSpace] = '\0';

    // copy ten
    strcpy(ten, fullName + lastSpace + 1);
}

// ham hoi
int askContinue() {
    char ans[10];
    while (1) {
        printf("Ban co muon tiep tuc khong? (y/n): ");
        fgets(ans, sizeof(ans), stdin);

        if (ans[0] == 'y' || ans[0] == 'Y')
            return 1;
        else if (ans[0] == 'n' || ans[0] == 'N')
            return 0;
        else
            printf("Chi duoc nhap y hoac n!\n");
    }
}
//HOI CO CHAC CHAN
int askContinue1() {
    char ans[10];
    while (1) {
        printf("BAN CO CHAC CHAN VOI LUA CHON CUA BAN (y/n): ");
        fgets(ans, sizeof(ans), stdin);

        if (ans[0] == 'y' || ans[0] == 'Y')
            return 1;
        else if (ans[0] == 'n' || ans[0] == 'N')
            return 0;
        else
            printf("Chi duoc nhap y hoac n!\n");
    }
}
int accountCount = 10;

// ham kiem tra chuoi rong
int isEmpty(char *s) {
    return s[0] == '\0';
}

// ham kiem tra dau cach
int hasSpace(char *s) {
    for (int i = 0; s[i] != '\0'; i++) {
        if (s[i] == ' ') return 1;
    }
    return 0;
}
// ktra sdt
int isValidPhone(char *s) {
    int len = strlen(s);
    if (len != 10) return 0;
    for (int i = 0; i < 10; i++) {
        if (s[i] < '0' || s[i] > '9') return 0;
    }
    return 1;
}
void printTableLine() {
    printf("+----------+--------------------------+-------------+----------------+------------+\n");
}
//case 1
void addAccount() {
    struct Account acc;
    printf("\nThem tai khoan\n");

    // nhap id ko dc trung
    while (1) {
        printf("Nhap ID: ");
        fgets(acc.accountId, sizeof(acc.accountId), stdin);
        acc.accountId[strcspn(acc.accountId, "\n")] = '\0';

        if (isEmpty(acc.accountId)) {
            printf(" ID khong duoc de trong!\n");
            continue;
        }
        if (hasSpace(acc.accountId)) {
            printf(" ID khong duoc chua dau cach!\n");
            continue;
        }

        int duplicateID = 0;
        for (int i = 0; i < accountCount; i++) {
            if (strcmp(accounts[i].accountId, acc.accountId) == 0) {
                duplicateID = 1;
                break;
            }
        }

        if (duplicateID) {
            printf(" ID da duoc su dung! Nhap lai.\n");
        } else break;
    }

    // nhap ho & ten
    char ho[30], ten[30];

    // Nhap ho
    while (1) {
        printf("Nhap ho: ");
        fgets(ho, sizeof(ho), stdin);
        ho[strcspn(ho, "\n")] = '\0';

        if (isEmpty(ho)) {
            printf(">> Ho khong duoc de trong!\n");
            continue;
            }
    break;
    }

   //Nhap ten
    while (1) {
        printf("Nhap ten: ");
        fgets(ten, sizeof(ten), stdin);
        ten[strcspn(ten, "\n")] = '\0';

        if (isEmpty(ten)) {
            printf(">> Ten khong duoc de trong!\n");
            continue;
        }
    break;
   }

    // ghep thanh fullName
   sprintf(acc.fullName, "%s %s", ho, ten);

    //sdt khong dc trung lap
    while (1) {
        printf("Nhap so dien thoai: ");
        fgets(acc.phone, sizeof(acc.phone), stdin);
        acc.phone[strcspn(acc.phone, "\n")] = '\0';

        if (isEmpty(acc.phone)) {
            printf(" SDT khong duoc de trong!\n");
            continue;
        }
        if (hasSpace(acc.phone)) {
            printf(" SDT khong duoc co dau cach!\n");
            continue;
        }
        if (!isValidPhone(acc.phone)) {
            printf(" SDT phai gom dung 10 so!\n");
            continue;
        }

        //kiem tra tung sdt
        int duplicatePhone = 0;
        for (int i = 0; i < accountCount; i++) {
            if (strcmp(accounts[i].phone, acc.phone) == 0) {
                duplicatePhone = 1;
                break;
            }
        }
    
        if (duplicatePhone) {
            printf("SDT da duoc su dung! Nhap SDT khac.\n");
            continue;
        }

        break;
    }

    acc.balance = 0;
    acc.status = 1;

    accounts[accountCount++] = acc;

    printf(" Them tai khoan thanh cong!\n");
}

//case 2
void updateAccount() {
    while (1) {
        char ID[20];
        printf("\nCap nhat thong tin tai khoan\n");

        // nhap id neu rong thi hoi co muon tiep tuc
        while (1) {
            printf("Nhap ID: ");
            fgets(ID, sizeof(ID), stdin);
            ID[strcspn(ID, "\n")] = '\0';

            if (isEmpty(ID)) {
                printf("ID khong duoc de trong!\n");
                if (!askContinue()) return;
                continue;
            }
            break;
        }

        int found = -1;
        for (int i = 0; i < accountCount; i++)
            if (strcmp(accounts[i].accountId, ID) == 0)
                found = i;

        if (found == -1) {
            printf("Khong tim thay tai khoan!\n");
            if (!askContinue()) return;
            continue;
        }

        // tach ho va ten cu ra
        char ho[50], ten[50];
        tachHoTen(accounts[found].fullName, ho, ten);

        printf("\nThong tin hien tai:\n");
        printf("Ho: %s\n", ho);
        printf("Ten: %s\n", ten);
        printf("SDT: %s\n", accounts[found].phone);

        // cap nhat ho
        char newHo[50];
        printf("Nhap ho moi (Enter = giu nguyen): ");
        fgets(newHo, sizeof(newHo), stdin);
        newHo[strcspn(newHo, "\n")] = '\0';
        if (!isEmpty(newHo))
            strcpy(ho, newHo);

        // cap nhat ten
        char newTen[50];
        printf("Nhap ten moi (Enter = giu nguyen): ");
        fgets(newTen, sizeof(newTen), stdin);
        newTen[strcspn(newTen, "\n")] = '\0';
        if (!isEmpty(newTen))
            strcpy(ten, newTen);

        // ghep lai
        sprintf(accounts[found].fullName, "%s %s", ho, ten);

        // nhap nhat sdt
        char newPhone[15];
        printf("Nhap SDT moi (Enter = giu nguyen): ");
        fgets(newPhone, sizeof(newPhone), stdin);
        newPhone[strcspn(newPhone, "\n")] = '\0';

        if (!isEmpty(newPhone)) {
            if (!isValidPhone(newPhone))
                printf("SDT moi khong hop le. Giu SDT cu.\n");
            else
                strcpy(accounts[found].phone, newPhone);
        }

        printf("Cap nhat thanh cong!\n");

        if (!askContinue()) return;
    }
}


//case 3
void manageStatus() {
    while (1) {

        char ID[20];
        printf("\nQuan Ly Trang Thai Tai Khoan\n");

        while (1) {
            printf("Nhap ID ma ban muon tim : ");
            fgets(ID, sizeof(ID), stdin);
            ID[strcspn(ID, "\n")] = '\0';

            if (isEmpty(ID)) {
                printf("Khong duoc de trong!\n");
                if (!askContinue()) return;
                continue;
            }
            if (hasSpace(ID)) {
                printf("ID khong duoc co dau cach!\n");
                continue;
            }
            break;
        }

        int found = -1;
        for (int i = 0; i < accountCount; i++) {
            if (strcmp(accounts[i].accountId, ID) == 0) {
                found = i;
                break;
            }
        }

        if (found == -1) {
            printf("Khong tim thay tai khoan!\n");
            if (!askContinue()) return;
            else continue;
        }

        printf("\nTrang thai hien tai cua tai khoan:\n");
        if (accounts[found].status == 1)
            printf("Trang thai: Dang hoat dong\n");
        else
            printf("Trang thai: Dang khoa\n");

        char input[10];
        int newStatus;

        while (1) {
            printf("Nhap trang thai moi (1 = mo, 0 = khoa): ");
            fgets(input, sizeof(input), stdin);

            if (input[0] == '\n') {
                printf("Khong duoc de trong!\n");
                continue;
            }

            if (input[0] != '0' && input[0] != '1') {
                printf("Chi duoc nhap 0 hoac 1!\n");
                continue;
            }

            newStatus = input[0] - '0';
            break;
        }

        accounts[found].status = newStatus;
        if (!askContinue1()) return;
        printf("Cap nhat trang thai thanh cong!\n");
        if (!askContinue()) return;
    }
}
//case4
void searchAccount() {
    while (1) {

        char choice[10];
        char keyword[50];
        int found = 0;

        printf("\nTim kiem tai khoan\n");

        while (1) {
            printf("1. Tim theo ID\n");
            printf("2. Tim theo Ten\n");
            printf("Nhap lua chon: ");
            fgets(choice, sizeof(choice), stdin);

            if (choice[0] == '\n') {
                printf("Khong duoc de trong!\n");
                if (!askContinue()) return;
                continue;
            }

            if (choice[0] != '1' && choice[0] != '2') {
                printf("Chi duoc nhap 1 hoac 2!\n");
                continue;
            }

            break;
        }

        if (choice[0] == '1') {
        // tim bang id
            while (1) {
                printf("Nhap ID can tim: ");
                fgets(keyword, sizeof(keyword), stdin);
                keyword[strcspn(keyword, "\n")] = '\0';

                if (isEmpty(keyword)) {
                    printf(">> ID khong duoc de trong!\n");
                    continue;
                }
                if (hasSpace(keyword)) {
                    printf(">> ID khong duoc chua dau cach!\n");
                    continue;
                }

                break;
            }

            for (int i = 0; i < accountCount; i++) {
                if (strcmp(accounts[i].accountId, keyword) == 0) {
                    printf("ID: %s | Ten: %s | SDT: %s | So du: %.0f | %s\n",
                        accounts[i].accountId,
                        accounts[i].fullName,
                        accounts[i].phone,
                        accounts[i].balance,
                        accounts[i].status == 1 ? "Hoat dong" : "Khoa"
                    );
                    found = 1;
                }
            }
        }
        //tim bang ten
        else if (choice[0] == '2') {

            while (1) {
                printf("Nhap ten can tim: ");
                fgets(keyword, sizeof(keyword), stdin);
                keyword[strcspn(keyword, "\n")] = '\0';

                if (isEmpty(keyword)) {
                    printf(">> Ten tim kiem khong duoc de trong!\n");
                    continue;
                }
                break;
            }

            for (int i = 0; i < accountCount; i++) {
                if (strstr(accounts[i].fullName, keyword) != NULL) {
                    printf("ID: %s | Ten: %s | SDT: %s | So du: %.0f | %s\n",
                        accounts[i].accountId,
                        accounts[i].fullName,
                        accounts[i].phone,
                        accounts[i].balance,
                        accounts[i].status == 1 ? "Hoat dong" : "Khoa"
                    );
                    found = 1;
                }
            }
        }

        if (!found)
            printf("Khong co ket qua phu hop!\n");

        if (!askContinue()) return;
    }
}
//case 5
void listPaging() {
    int page_size;

    printf("\n===== XEM DANH SACH THEO TRANG =====\n");

    // hien tai khoan hien co
    printf("Hien co %d tai khoan trong he thong.\n", accountCount);

    if (accountCount == 0) {
        printf("Khong co du lieu!\n");
        return;
    }

    // nhap so luong phan tu
    while (1) {
        char buf[20];
        printf("Nhap so luong phan tu tren 1 trang (page_size): ");
        fgets(buf, sizeof(buf), stdin);

        if (buf[0] == '\n') {
            printf("Page size khong duoc de trong!\n");
            continue;
        }
        // KIEM TRA SO
        int valid = 1;
        for (int i = 0; i < strlen(buf) - 1; i++) {
            if (buf[i] < '0' || buf[i] > '9') {
                valid = 0;
                break;
            }
        }

        if (!valid) {
            printf("Page size phai la so!\n");
            continue;
        }

        page_size = atoi(buf);
        if (page_size <= 0) {
            printf("Page size phai > 0!\n");
            continue;
        }
        break;
    }

    int totalPages = (accountCount + page_size - 1) / page_size;
    int page_number = 1;  //bat dau tu 1

    while (1) {

        int start_index = (page_number - 1) * page_size;
        int end_index = start_index + page_size;
        if (end_index > accountCount) end_index = accountCount;

        printf("\n--- Trang %d / %d ---\n", page_number, totalPages);

        // 
        printTableLine();
        printf("| %-8s | %-24s | %-11s | %-14s | %-10s |\n",
               "ID", "Ho Ten", "SDT", "So Du", "TrangThai");
        printTableLine();

        for (int i = start_index; i < end_index; i++) {
            printf("| %-8s | %-24s | %-11s | %-14.0f | %-10s |\n",
                   accounts[i].accountId,
                   accounts[i].fullName,
                   accounts[i].phone,
                   accounts[i].balance,
                   accounts[i].status == 1 ? "Hoat dong" : "Khoa");
            printTableLine();
        }

        // hoi nguoi dung muon lam gi tiep
        char cmd[10];
        printf("\n(n) trang sau | (p) trang truoc | (g) den trang | (q) thoat : ");
        fgets(cmd, sizeof(cmd), stdin);

        if (cmd[0] == '\n') {
            printf("Khong duoc de trong!\n");
            continue;
        }

        // THOAT
        if (cmd[0] == 'q' || cmd[0] == 'Q') {
            printf("Thoat phan trang...\n");
            return;
        }

        // TRANG SAU
        else if (cmd[0] == 'n' || cmd[0] == 'N') {
            if (page_number == totalPages) {
                printf("Day la trang cuoi cung!\n");
            } else {
                page_number++;
            }
        }

        // TRANG TRUOC
        else if (cmd[0] == 'p' || cmd[0] == 'P') {
            if (page_number == 1) {
                printf("Day la trang dau tien!\n");
            } else {
                page_number--;
            }
        }

        // GOTO PAGE
        else if (cmd[0] == 'g' || cmd[0] == 'G') {
            char buf[20];
            int target;

            printf("Nhap so trang muon den: ");
            fgets(buf, sizeof(buf), stdin);

            if (buf[0] == '\n') {
                printf("So trang khong duoc de trong!\n");
                continue;
            }

            int valid = 1;
            for (int i = 0; i < strlen(buf) - 1; i++) {
                if (buf[i] < '0' || buf[i] > '9') valid = 0;
            }

            if (!valid) {
                printf("So trang phai la so!\n");
                continue;
            }

            target = atoi(buf);

            if (target < 1 || target > totalPages) {
                printf("Trang khong hop le!\n");
            } else {
                page_number = target;
            }
        }

        else {
            printf("Lenh khong hop le!\n");
        }
    }
}
//case 6
void sortAccounts() {

    if (accountCount == 0) {
        printf("Khong co du lieu can sap xep!\n");
        return;
    }

    char opt[10];
    int choice;

    // chon cach sap xep
    while (1) {
        printf("\n=== SAP XEP DANH SACH ===\n");
        printf("1. Theo so du giam dan\n");
        printf("2. Theo ten A-Z\n");
        printf("Nhap lua chon: ");
        fgets(opt, sizeof(opt), stdin);

        if (opt[0] == '\n') {
            printf("Khong duoc de trong!\n");
            if (!askContinue()) return;
            continue;
        }

        if (opt[0] != '1' && opt[0] != '2') {
            printf("Chi duoc nhap 1 hoac 2!\n");
            continue;
        }

        choice = opt[0] - '0';
        break;
    }

    // theo so du
    if (choice == 1) {
        for (int i = 0; i < accountCount - 1; i++) {
            for (int j = i + 1; j < accountCount; j++) {
                if (accounts[i].balance < accounts[j].balance) {
                    struct Account tmp = accounts[i];
                    accounts[i] = accounts[j];
                    accounts[j] = tmp;
                }
            }
        }
        printf("Da sap xep theo so du giam dan!\n");
    }

    // sap xep theo ten
    if (choice == 2) {
        for (int i = 0; i < accountCount - 1; i++) {
            for (int j = i + 1; j < accountCount; j++) {

                char *n1 = strrchr(accounts[i].fullName, ' ');
                char *n2 = strrchr(accounts[j].fullName, ' ');

                if (!n1) n1 = accounts[i].fullName; else n1++;
                if (!n2) n2 = accounts[j].fullName; else n2++;

                if (strcmp(n1, n2) > 0) {
                    struct Account tmp = accounts[i];
                    accounts[i] = accounts[j];
                    accounts[j] = tmp;
                }
            }
        }
        printf("Da sap xep theo ten A-Z!\n");
    }

    // hoi xem co in ra ko
    char ask[10];
    while (1) {
        printf("Ban co muon in danh sach da sap xep (y/n): ");
        fgets(ask, sizeof(ask), stdin);

        if (ask[0] == 'y' || ask[0] == 'Y') break;
        if (ask[0] == 'n' || ask[0] == 'N') return;

        printf("Chi duoc nhap y hoac n!\n");
    }

    // phan trang
    int page_size;

    while (1) {
        char buf[20];
        printf("Nhap so phan tu moi trang: ");
        fgets(buf, sizeof(buf), stdin);

        if (buf[0] == '\n') {
            printf("Page size khong duoc de trong!\n");
            continue;
        }

        int valid = 1;
        for (int i = 0; i < strlen(buf) - 1; i++) {
            if (buf[i] < '0' || buf[i] > '9') valid = 0;
        }

        if (!valid) {
            printf("Page size phai la so!\n");
            continue;
        }

        page_size = atoi(buf);
        if (page_size <= 0) {
            printf("Page size khong hop le!\n");
            continue;
        }
        break;
    }

    int totalPages = (accountCount + page_size - 1) / page_size;
    int page = 1;
    char cmd[10];

    while (1) {
        int start = (page - 1) * page_size;
        int end = start + page_size;
        if (end > accountCount) end = accountCount;

        printf("\n--- Trang %d / %d ---\n", page, totalPages);

        printTableLine();
        printf("| %-8s | %-24s | %-11s | %-14s | %-10s |\n",
               "ID", "Ho Ten", "SDT", "So Du", "TrangThai");
        printTableLine();

        for (int i = start; i < end; i++) {
            printf("| %-8s | %-24s | %-11s | %-14.0f | %-10s |\n",
                   accounts[i].accountId,
                   accounts[i].fullName,
                   accounts[i].phone,
                   accounts[i].balance,
                   accounts[i].status == 1 ? "Hoat dong" : "Khoa");
            printTableLine();
        }

        printf("(n) trang sau | (p) trang truoc | (g) den trang | (q) thoat: ");
        fgets(cmd, sizeof(cmd), stdin);

        if (cmd[0] == '\n') {
            printf("Khong duoc de trong!\n");
            continue;
        }

        // THOAT
        if (cmd[0] == 'q' || cmd[0] == 'Q') break;

        // TRANG SAU
        else if (cmd[0] == 'n' || cmd[0] == 'N') {
            if (page == totalPages) {
                printf("Day la trang cuoi cung!\n");
            } else {
                page++;
            }
        }

        // TRANG TRUOC
        else if (cmd[0] == 'p' || cmd[0] == 'P') {
            if (page == 1) {
                printf("Day la trang dau tien!\n");
            } else {
                page--;
            }
        }

        // DEN TRANG
        else if (cmd[0] == 'g' || cmd[0] == 'G') {
            char buf[20];
            int target;

            printf("Nhap so trang muon den: ");
            fgets(buf, sizeof(buf), stdin);

            if (buf[0] == '\n') {
                printf("So trang khong duoc de trong!\n");
                continue;
            }

            int valid = 1;
            for (int i = 0; i < strlen(buf) - 1; i++) {
                if (buf[i] < '0' || buf[i] > '9') valid = 0;
            }

            if (!valid) {
                printf("So trang phai la so!\n");
                continue;
            }

            target = atoi(buf);

            if (target < 1 || target > totalPages) {
                printf("Trang khong hop le!\n");
            } else {
                page = target;
            }
        }

        else {
            printf("Lenh khong hop le!\n");
        }
    }

    return;
}
//case 7: 
void transferMoney() {
    char senderId[20], receiverId[20];
    double amount;
    char moneyInput[50];

    printf("\n===== GIAO DICH CHUYEN KHOAN =====\n");

    // NHAP SENDER
    while (1) {
        printf("Nhap ID nguoi gui: ");
        fgets(senderId, sizeof(senderId), stdin);
        senderId[strcspn(senderId, "\n")] = '\0';

        if (isEmpty(senderId)) {
            printf("ID khong duoc de trong!\n");
            continue;
        }
        if (hasSpace(senderId)) {
            printf("ID khong duoc chua dau cach!\n");
            continue;
        }
        break;
    }

    // NHAP RECEIVER
    while (1) {
        printf("Nhap ID nguoi nhan: ");
        fgets(receiverId, sizeof(receiverId), stdin);
        receiverId[strcspn(receiverId, "\n")] = '\0';

        if (isEmpty(receiverId)) {
            printf("ID khong duoc de trong!\n");
            continue;
        }
        if (hasSpace(receiverId)) {
            printf("ID khong duoc chua dau cach!\n");
            continue;
        }
        if (strcmp(senderId, receiverId) == 0) {
            printf("Khong duoc chuyen cho chinh minh!\n");
            if (!askContinue()) return;
            continue;
        }
        break;
    }

    // TIM KIEM ACCOUNT
    int senderIndex = -1, receiverIndex = -1;

    for (int i = 0; i < accountCount; i++) {
        if (strcmp(accounts[i].accountId, senderId) == 0)
            senderIndex = i;
        if (strcmp(accounts[i].accountId, receiverId) == 0)
            receiverIndex = i;
    }

    if (senderIndex == -1 || receiverIndex == -1) {
        printf("Mot trong hai tai khoan khong ton tai!\n");
        if (!askContinue()) return;
        return;
    }

    if (accounts[senderIndex].status == 0 || accounts[receiverIndex].status == 0) {
        printf("Mot trong hai tai khoan dang bi khoa!\n");
        if (!askContinue()) return;
        return;
    }

    // NHAP SO TIEN
    while (1) {
        printf("Nhap so tien muon chuyen: ");
        fgets(moneyInput, sizeof(moneyInput), stdin);
        moneyInput[strcspn(moneyInput, "\n")] = '\0';

        if (isEmpty(moneyInput)) {
            printf(">> Khong duoc de trong!\n");
            continue;
        }
        if (hasSpace(moneyInput)) {
            printf(" Khong duoc chua dau cach!\n");
            continue;
        }

        amount = atof(moneyInput);

        if (amount <= 0) {
            printf("So tien phai lon hon 0!\n");
            continue;
        }
        if (amount > accounts[senderIndex].balance) {
            printf("So du khong du!\n");
            continue;
        }
        break;
    }

    // XAC NHAN
    if (!askContinue1()) return;

    // THUC HIEN GIAO DICH
    accounts[senderIndex].balance -= amount;
    accounts[receiverIndex].balance += amount;

    printf("Chuyen khoan thanh cong!\n");

    // LUU GIAO DICH
    sprintf(transactions[transCount].transId, "T%04d", transCount + 1);
    strcpy(transactions[transCount].senderId, senderId);
    strcpy(transactions[transCount].receiverId, receiverId);
    transactions[transCount].amount = amount;
    strcpy(transactions[transCount].type, "SEND");   //LPAI GD
    strcpy(transactions[transCount].date, "2025-12-05");
    transCount++;

    if (!askContinue()) return;
}

//case 8 
void viewTransactionHistory() {

    if (transCount == 0) {
        printf("\nChua co giao dich nao!\n");
        return;
    }

    char choice[10];

    while (1) {
        printf("\n===== LICH SU GIAO DICH =====\n");
        printf("1. Xem giao dich cua 1 tai khoan\n");
        printf("2. In toan bo danh sach giao dich\n");
        printf("Nhap lua chon: ");

        fgets(choice, sizeof(choice), stdin);

        if (choice[0] == '\n') {
            printf("Khong duoc de trong!\n");
            continue;
        }
        if (choice[0] != '1' && choice[0] != '2') {
            printf("Chi duoc nhap 1 hoac 2!\n");
            continue;
        }
        break;
    }

    // 1) XEM GIAO DICH THEO ID
  
    if (choice[0] == '1') {

        char targetId[20];

        while (1) {
            printf("Nhap ID tai khoan: ");
            fgets(targetId, sizeof(targetId), stdin);
            targetId[strcspn(targetId, "\n")] = '\0';

            if (isEmpty(targetId)) {
                printf("ID khong duoc de trong!\n");
                continue;
            }
            if (hasSpace(targetId)) {
                printf(" Khong duoc chua dau cach!\n");
                continue;
            }
            break;
        }

        // KT ton tai
        int exists = 0;
        for (int i = 0; i < accountCount; i++)
            if (strcmp(accounts[i].accountId, targetId) == 0)
                exists = 1;

        if (!exists) {
            printf("Tai khoan khong ton tai!\n");
            return;
        }

        // KT co giao dich ko
        int total = 0;
        for (int i = 0; i < transCount; i++)
            if (strcmp(transactions[i].senderId, targetId) == 0 ||
                strcmp(transactions[i].receiverId, targetId) == 0)
                total++;

        if (total == 0) {
            printf("Tai khoan nay chua co giao dich nao!\n");
            return;
        }

        // PHAN TRANG
        int pageSize, page = 1;

        while (1) {
            printf("Nhap so dong moi trang: ");
            scanf("%d", &pageSize);
            getchar();
            if (pageSize > 0) break;
            printf("Page size phai > 0!\n");
        }

        int totalPages = (total + pageSize - 1) / pageSize;
        char cmd[10];

        while (1) {

            printf("\n--- Trang %d / %d ---\n", page, totalPages);
            printTableLine();
            printf("| %-8s | %-10s | %-10s | %-10s | %-8s | %-10s |\n",
                   "TransID", "Sender", "Receiver", "Amount", "Type", "Date");
            printTableLine();

            int skip = (page - 1) * pageSize;
            int printed = 0;

            for (int i = 0; i < transCount; i++) {

                int match =
                    strcmp(transactions[i].senderId, targetId) == 0 ||
                    strcmp(transactions[i].receiverId, targetId) == 0;

                if (!match) continue;

                if (skip > 0) { skip--; continue; }
                if (printed == pageSize) break;

                // TU XAC DINH LOAI GIAO DICH
                char typeShow[10];
                if (strcmp(transactions[i].senderId, targetId) == 0)
                    strcpy(typeShow, "SEND");
                else
                    strcpy(typeShow, "RECEIVE");

                printf("| %-8s | %-10s | %-10s | %-10.0f | %-8s | %-10s |\n",
                       transactions[i].transId,
                       transactions[i].senderId,
                       transactions[i].receiverId,
                       transactions[i].amount,
                       typeShow,
                       transactions[i].date);
                printTableLine();

                printed++;
            }

            printf("(n) sau | (p) truoc | (g) den trang | (q) thoat: ");
            fgets(cmd, sizeof(cmd), stdin);

            if (cmd[0] == 'q'||'Q') return;
            if (cmd[0] == 'n'||'N') {
                if (page < totalPages) page++;
                else printf("Ban dang o trang cuoi!\n");
            }
            else if (cmd[0] == 'p'||'P') {
                if (page > 1) page--;
                else printf("Ban dang o trang dau!\n");
            }
            else if (cmd[0] == 'g'||'G') {
                int newPage;
                printf("Nhap trang muon den: ");
                scanf("%d", &newPage);
                getchar();
                if (newPage >= 1 && newPage <= totalPages) page = newPage;
                else printf("Trang khong hop le!\n");
            }
            else printf("Lenh khong hop le!\n");
        }
    }


    // 2) IN TOAN BO GD

    else if (choice[0] == '2') {

        int pageSize, page = 1;

        while (1) {
            printf("Nhap so dong moi trang: ");
            scanf("%d", &pageSize);
            getchar();
            if (pageSize > 0) break;
            printf("Page size phai > 0!\n");
        }

        int totalPages = (transCount + pageSize - 1) / pageSize;
        char cmd[10];

        while (1) {

            int start = (page - 1) * pageSize;
            int end = start + pageSize;
            if (end > transCount) end = transCount;

            printf("\n--- Trang %d / %d ---\n", page, totalPages);

            printTableLine();
            printf("| %-8s | %-10s | %-10s | %-10s | %-8s | %-10s |\n",
                   "TransID", "Sender", "Receiver", "Amount", "Type", "Date");
            printTableLine();

            for (int i = start; i < end; i++) {

                printf("| %-8s | %-10s | %-10s | %-10.0f | %-8s | %-10s |\n",
                       transactions[i].transId,
                       transactions[i].senderId,
                       transactions[i].receiverId,
                       transactions[i].amount,
                       transactions[i].type,  
                       transactions[i].date);
                printTableLine();
            }

            printf("(n) sau | (p) truoc | (g) den trang | (q) thoat: ");
            fgets(cmd, sizeof(cmd), stdin);

            if (cmd[0] == 'q'||'Q') return;
            if (cmd[0] == 'n'||'N') {
                if (page < totalPages) page++;
                else printf("Ban dang o trang cuoi!\n");
            }
            else if (cmd[0] == 'p'||'P') {
                if (page > 1) page--;
                else printf("Ban dang o trang dau!\n");
            }
            else if (cmd[0] == 'g'||'G') {
                int newPage;
                printf("Nhap trang muon den: ");
                scanf("%d", &newPage);
                getchar();
                if (newPage >= 1 && newPage <= totalPages) page = newPage;
                else printf("Trang khong hop le!\n");
            }
            else printf("Lenh khong hop le!\n");
        }
    }
}


int main() {
    int choice;
    char input[50];

    while (1) {
        printf("\n  ----------QuanLyNganHang----------\n");
        printf(" I     1.Them Tai Khoan             I\n");
        printf(" I     2.Cap Nhat Thong Tin         I\n");
        printf(" I     3.Quan Ly Trang Thai         I\n");
        printf(" I     4.Tra Cuu                    I\n");
        printf(" I     5.Danh Sach                  I\n");
        printf(" I     6.Sap Xep Danh Sach          I\n");
        printf(" I     7.Giao Dich Chuyen Khoan     I\n");
        printf(" I     8.Lich Su Giao Dich          I\n");
        printf(" I     9.Thoat                      I\n");
        printf("  ----------------------------------\n");
        printf("Nhap su lua chon cua ban: ");

        fgets(input, sizeof(input), stdin);

        if (input[0] == '\n') {
            printf(">> Lua chon khong duoc de trong!\n");
            continue;
        }

        int valid = 1;
        for (int i = 0; i < strlen(input) - 1; i++) {
            if (input[i] < '0' || input[i] > '9') valid = 0;
        }

        if (!valid) {
            printf(">> Lua chon phai la so!\n");
            continue;
        }

        choice = atoi(input);

        if (choice < 1 || choice > 9) {
            printf(">Lua chon khong hop le! Chi nhap tu 1-9.\n");
            continue;
        }

        printf("Ban da chon: %d\n", choice);

        switch (choice) {
            case 1:
                addAccount();
                break;

            case 2:
                updateAccount();
                break;

            case 3:
                manageStatus();
                break;
            case 4:
                searchAccount();
                break;
            case 5:
                listPaging();
                break;
            case 6:
                sortAccounts();
                break;
            case 7:
            	transferMoney();
            	break;
            case 8:
            	viewTransactionHistory();
            	break;	
            case 9:
                printf("Thoat chuong trinh...\n");
                return 0;

            default:
                printf("Nhap lua chon khong hop le\n");
                break;
        }
    }
}


