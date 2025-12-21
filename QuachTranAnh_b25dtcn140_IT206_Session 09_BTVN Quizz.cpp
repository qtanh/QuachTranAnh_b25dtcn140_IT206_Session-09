/*
 * Quiz Game: League of Legends Edition
 * Chýõng tr?nh quiz tr?c nghi?m v? LOL v?i ch?c nãng random câu h?i và lýu ði?m.
 * Tác gi?: AI Assistant
 * Ngày: 2023
 */

#include <stdio.h>    // Cho printf, scanf, fopen, fclose, fprintf, fscanf
#include <stdlib.h>   // Cho rand, srand
#include <time.h>     // Cho time, localtime, strftime
#include <string.h>   // Cho strftime (c?n cho time)
#include <ctype.h>    // Cho toupper

#define MAX_QUESTIONS 10  // S? câu h?i t?i ða
#define MAX_NAME_LEN 50   // Ð? dài t?i ða tên ngý?i chõi

// C?u trúc lýu thông tin câu h?i
typedef struct {
    char question[300];     // N?i dung câu h?i
    char options[4][100];   // 4 l?a ch?n A, B, C, D
    char correctAnswer;     // Ðáp án ðúng ('A', 'B', 'C', 'D')
} Question;

// Hàm tr?n m?ng ð? ch?n câu h?i ng?u nhiên (thu?t toán Fisher-Yates)
void shuffle(int arr[], int n) {
    for (int i = n - 1; i > 0; i--) {
        int j = rand() % (i + 1);  // Ch?n v? trí ng?u nhiên
        // Hoán ð?i arr[i] và arr[j]
        int temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
    }
}

// Hàm hi?n th? b?ng x?p h?ng t? file
void displayLeaderboard() {
    FILE *file = fopen("leaderboard.txt", "r");  // M? file ð? ð?c
    if (file == NULL) {
        printf("Chua co bang xep hang.\n");
        return;
    }

    printf("\n=== BANG XEP HANG ===\n");
    char name[MAX_NAME_LEN];
    int score;
    // Ð?c t?ng d?ng và in ra
    while (fscanf(file, "%s %d", name, &score) != EOF) {
        printf("%s: %d diem\n", name, score);
    }
    fclose(file);  // Ðóng file
}

// Hàm chõi quiz v?i s? câu h?i tùy ch?n
void playQuiz(char playerName[], Question questions[], int numQuestions, int numToPlay) {
    // T?o m?ng ch? s? [0, 1, 2, ..., numQuestions-1]
    int indices[MAX_QUESTIONS];
    for (int i = 0; i < numQuestions; i++) {
        indices[i] = i;
    }
    shuffle(indices, numQuestions);  // Tr?n ng?u nhiên

    // Ch?n numToPlay câu ð?u tiên sau khi tr?n
    int selectedQuestions[MAX_QUESTIONS];  // Gi? s? numToPlay <= MAX_QUESTIONS
    for (int i = 0; i < numToPlay; i++) {
        selectedQuestions[i] = indices[i];
    }

    int score = 0;       // Ði?m s? ban ð?u
    char userAnswer;     // Ðáp án ngý?i dùng nh?p

    printf("\n=== BAT DAU QUIZ LEAGUE OF LEGENDS (%d CAU) ===\n", numToPlay);
    printf("Tra loi bang A, B, C, hoac D.\n\n");

    // Duy?t qua t?ng câu h?i ðý?c ch?n
    for (int i = 0; i < numToPlay; i++) {
        int qIndex = selectedQuestions[i];  // Ch? s? câu h?i trong m?ng g?c
        printf("Cau %d: %s\n", i + 1, questions[qIndex].question);
        // In 4 l?a ch?n
        for (int j = 0; j < 4; j++) {
            printf("%s\n", questions[qIndex].options[j]);
        }
        printf("Dap an: ");
        scanf(" %c", &userAnswer);  // Ð?c k? t?, b? qua kho?ng tr?ng

        // Ki?m tra ðáp án (chuy?n v? ch? hoa ð? so sánh)
        if (toupper(userAnswer) == questions[qIndex].correctAnswer) {
            printf("Dung! +1 diem\n\n");
            score++;  // C?ng ði?m
        } else {
            printf("Sai! Dap an dung la %c\n\n", questions[qIndex].correctAnswer);
        }
    }

    // Hi?n th? k?t qu?
    printf("=== KET QUA ===\n");
    printf("Diem cua %s: %d/%d\n", playerName, score, numToPlay);

    // Lýu k?t qu? vào file leaderboard.txt
    FILE *file = fopen("leaderboard.txt", "a");  // M? ? ch? ð? append
    if (file != NULL) {
        // L?y th?i gian hi?n t?i
        time_t t = time(NULL);
        struct tm *tm_info = localtime(&t);
        char timeStr[20];
        strftime(timeStr, sizeof(timeStr), "%Y-%m-%d %H:%M", tm_info);
        // Ghi: tên ði?m th?i gian
        fprintf(file, "%s %d %s\n", playerName, score, timeStr);
        fclose(file);
        printf("Da luu ket qua vao bang xep hang!\n");
    } else {
        printf("Khong the luu ket qua.\n");
    }
}

int main() {
    // Kh?i t?o seed cho hàm rand() ð? random khác nhau m?i l?n ch?y
    srand(time(NULL));

    // Ngân hàng câu h?i v? League of Legends
    Question questions[MAX_QUESTIONS] = {
        {"Ai la tuong di rung manh nhat trong League of Legends?",
         {"A. Teemo", "B. Nidalee", "C. Vi", "D. Rengar"}, 'A'},
        {"Item nao tang toc chay nhanh nhat?",
         {"A. Boots of Speed", "B. Berserker's Greaves", "C. Ionian Boots of Lucidity", "D. Mercury's Treads"}, 'B'},
        {"Tuong nao co ky nang ban xa nhat?",
         {"A. Jinx", "B. Caitlyn", "C. Ashe", "D. Ezreal"}, 'C'},
        {"Loai sat thuong nao la 'True Damage'?",
         {"A. Physical", "B. Magic", "C. True Damage", "D. Mixed"}, 'C'},
        {"Tuong nao duoc goi la 'The Demon Jester'?",
         {"A. Shaco", "B. Jinx", "C. Twitch", "D. Yasuo"}, 'A'},
        {"Item nao tang mau nhieu nhat?",
         {"A. Warmog's Armor", "B. Thornmail", "C. Dragon's Claw", "D. Randuin's Omen"}, 'A'},
        {"Ky nang nao cua Ahri co the quyen ruu muc tieu?",
         {"A. Orb of Deception", "B. Fox-Fire", "C. Charm", "D. Spirit Rush"}, 'C'},
        {"Tuong nao la 'The Loose Cannon'?",
         {"A. Jinx", "B. Miss Fortune", "C. Tristana", "D. Ashe"}, 'A'},
        {"Item nao giam thoi gian hoi chieu?",
         {"A. Rabadon's Deathcap", "B. Void Staff", "C. Lich Bane", "D. Ionian Boots of Lucidity"}, 'D'},
        {"Tuong nao duoc goi la 'King of the Jungle'?",
         {"A. Lee Sin", "B. Udyr", "C. Rengar", "D. Nidalee"}, 'C'}
    };

    char playerName[MAX_NAME_LEN];  // Tên ngý?i chõi
    int choice;                     // L?a ch?n menu

    // V?ng l?p menu chính
    do {
        printf("\n===== MENU QUIZ LEAGUE OF LEGENDS =====\n");
        printf("1. Choi 3 cau\n");
        printf("2. Choi 5 cau\n");
        printf("3. Choi 10 cau\n");
        printf("4. Xem bang xep hang\n");
        printf("0. Thoat\n");
        printf("=======================================\n");
        printf("Chon: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:  // Chõi 3 câu
            case 2:  // Chõi 5 câu
            case 3:  // Chõi 10 câu
                printf("Nhap ten cua ban: ");
                scanf("%s", playerName);
                // Xác ð?nh s? câu d?a trên l?a ch?n
                int numToPlay = (choice == 1) ? 3 : (choice == 2) ? 5 : 10;
                playQuiz(playerName, questions, MAX_QUESTIONS, numToPlay);
                break;
            case 4:  // Xem b?ng x?p h?ng
                displayLeaderboard();
                break;
            case 0:  // Thoát
                printf("Tam biet!\n");
                break;
            default:  // L?a ch?n không h?p l?
                printf("Lua chon khong hop le!\n");
        }
    } while (choice != 0);  // L?p cho ð?n khi ch?n 0

    return 0;
}


