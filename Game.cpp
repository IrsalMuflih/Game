#include <iostream>
#include <unistd.h>
#include <ncurses.h>
#include <string>
#include <fstream>
#include <cstdlib>
#include <ctime>

using namespace std;

void loading() {
    clear();

    int max_y, max_x;
    getmaxyx(stdscr, max_y, max_x);

    int tengah = max_x / 2;

    attron(COLOR_PAIR(2));
    mvprintw(10, tengah - 5, "Loading....");
    mvprintw(11, tengah - 9, "-----------------");
    mvprintw(13, tengah - 9, "-----------------");
    attroff(COLOR_PAIR(2));

    attron(COLOR_PAIR(1));
    mvprintw(12, tengah - 9, "|                |");
    attroff(COLOR_PAIR(1));

    for (int f = 1; f < 17; f++) {
        attron(COLOR_PAIR(3));
        mvprintw(12, tengah - 9 + f, ">");
        attroff(COLOR_PAIR(3));

        refresh();
        napms(100);
    }
    clear();
}

struct player {
    string nama;
    int skor;
};

const int MAX_PLAYER = 5;
int jumlahPemain = 0;
player highScores[MAX_PLAYER];

void loadHighScore() {
    ifstream file("highscore.txt");
    string baris;

    jumlahPemain = 0;

    while (getline(file, baris) && jumlahPemain < MAX_PLAYER) {
        size_t posisi = baris.find('|');

        if (posisi != string::npos) {
            highScores[jumlahPemain].skor =
                stoi(baris.substr(0, posisi));

            highScores[jumlahPemain].nama =
                baris.substr(posisi + 1);

            jumlahPemain++;
        }
    }

    file.close();

    for (int i = 0; i < jumlahPemain - 1; i++) {
        for (int j = 0; j < jumlahPemain - i - 1; j++) {
            if (highScores[j].skor < highScores[j + 1].skor) {
                player sementara = highScores[j];
                highScores[j] = highScores[j + 1];
                highScores[j + 1] = sementara;
            }
        }
    }
}

void simpanHighScore() {
    ofstream file("highscore.txt");

    for (int i = 0; i < jumlahPemain; i++) {
        file << highScores[i].skor << "|"
             << highScores[i].nama << endl;
    }

    file.close();
}

void inputHighScore(int skor) {
    char nama[30];

    clear();

    int max_y, max_x;
    getmaxyx(stdscr, max_y, max_x);

    int tengah = max_x / 2;

    attron(COLOR_PAIR(2));
    mvprintw(8, tengah - 13, "=== MASUKKAN NAMA ANDA ===");
    attroff(COLOR_PAIR(2));

    attron(COLOR_PAIR(1));
    mvprintw(11, tengah - 20, "Nama pemain: ");
    mvprintw(13, tengah - 20, "Skor akhir: %d", skor);
    attroff(COLOR_PAIR(1));

    echo();
    curs_set(1);
    move(11, tengah - 7);
    getnstr(nama, 29);
    noecho();
    curs_set(0);

    string namaPemain = nama;

    if (namaPemain.empty()) {
        namaPemain = "Pemain";
    }

    if (jumlahPemain < MAX_PLAYER) {
        highScores[jumlahPemain].nama = namaPemain;
        highScores[jumlahPemain].skor = skor;
        jumlahPemain++;
    }

    else if (skor > highScores[jumlahPemain - 1].skor) {
        highScores[jumlahPemain - 1].nama = namaPemain;
        highScores[jumlahPemain - 1].skor = skor;
    }

    for (int i = 0; i < jumlahPemain - 1; i++) {
        for (int j = 0; j < jumlahPemain - i - 1; j++) {
            if (highScores[j].skor < highScores[j + 1].skor) {
                player sementara = highScores[j];
                highScores[j] = highScores[j + 1];
                highScores[j + 1] = sementara;
            }
        }
    }

    simpanHighScore();

    clear();

    attron(COLOR_PAIR(3));
    mvprintw(9, tengah - 17, "=== SCORE BERHASIL DISIMPAN! ===");
    attroff(COLOR_PAIR(3));

    attron(COLOR_PAIR(1));
    mvprintw(12, tengah - 20, "Nama pemain : %s", namaPemain.c_str());
    mvprintw(13, tengah - 20, "Skor akhir  : %d", skor);
    mvprintw(16, tengah - 20, "Silakan lihat High Score di menu utama.");
    mvprintw(18, tengah - 22, "Tekan tombol apa saja untuk kembali ke menu.");
    attroff(COLOR_PAIR(1));

    refresh();
    getch();
}

void tampilkanHighScores() {
    loadHighScore();
    clear();

    int max_y, max_x;
    getmaxyx(stdscr, max_y, max_x);

    int tengah = max_x / 2;

    attron(COLOR_PAIR(2));
    mvprintw(5, tengah - 10, "=== HIGH SCORES ===");
    attroff(COLOR_PAIR(2));

    attron(COLOR_PAIR(4));
    mvprintw(8, tengah - 30, "RANK");
    mvprintw(8, tengah - 18, "NAMA");
    mvprintw(8, tengah + 5, "SKOR");
    attroff(COLOR_PAIR(4));

    if (jumlahPemain == 0) {
        mvprintw(10, tengah - 15, "Belum ada data High Score.");
    }

    for (int i = 0; i < jumlahPemain; i++) {
        attron(COLOR_PAIR(1));
        mvprintw(10 + i, tengah - 30, "%d", i + 1);
        mvprintw(10 + i, tengah - 18, "%s", highScores[i].nama.c_str());
        mvprintw(10 + i, tengah + 5, "%d", highScores[i].skor);
        attroff(COLOR_PAIR(1));
    }

    attron(COLOR_PAIR(3));
    mvprintw(15, tengah - 18, "Tekan tombol apa saja untuk kembali.");
    attroff(COLOR_PAIR(3));

    refresh();
    getch();
    clear();
}

void animasiMenu(int frame, int max_y, int max_x) {
    int ground_y = max_y - 2;

    // Lantai
    attron(COLOR_PAIR(3));
    for (int i = 0; i < max_x; i++) {
        mvaddch(ground_y + 1, i, '=');
    }
    attroff(COLOR_PAIR(3));

    // Posisi stickman berjalan
    int stickman_x = 2 + (frame % (max_x - 5));

    attron(COLOR_PAIR(1));

    // Hapus posisi stickman sebelumnya
    static int old_stickman_x = -1;

    if (old_stickman_x != -1) {
        mvaddstr(ground_y - 2, old_stickman_x, "   ");
        mvaddstr(ground_y - 1, old_stickman_x, "   ");
        mvaddstr(ground_y, old_stickman_x, "   ");
    }

    // Kepala dan badan
    mvaddstr(ground_y - 2, stickman_x, " O ");
    mvaddstr(ground_y - 1, stickman_x, "/|\\");

    // Animasi kaki berjalan
    if ((frame / 4) % 2 == 0) {
        mvaddstr(ground_y, stickman_x, "/ \\");
    } else {
        mvaddstr(ground_y, stickman_x, "|| ");
    }

    old_stickman_x = stickman_x;

    attroff(COLOR_PAIR(1));

    // Posisi burung terbang
    int bird_x = max_x - 4 - (frame % (max_x - 6));
    int bird_y = max_y - 6;

    attron(COLOR_PAIR(2));

    // Hapus posisi burung sebelumnya
    static int old_bird_x = -1;

    if (old_bird_x != -1) {
        mvaddstr(bird_y, old_bird_x, "   ");
    }

    // Animasi burung
    if ((frame / 5) % 2 == 0) {
        mvaddstr(bird_y, bird_x, "<o>");
    } else {
        mvaddstr(bird_y, bird_x, "(o)");
    }

    old_bird_x = bird_x;

    attroff(COLOR_PAIR(2));
}

void tampilkanGameOver(int score);

int pause() {
    int max_y, max_x;
    getmaxyx(stdscr, max_y, max_x);

    int pilihan = 0;
    int tombol;
    int tengah = max_x / 2;

    nodelay(stdscr, FALSE);

    while (true) {

        attron(COLOR_PAIR(2));
        mvprintw(max_y / 2 - 3, tengah - 7, "=== PAUSED ===");
        attroff(COLOR_PAIR(2));

        if (pilihan == 0) {
            attron(COLOR_PAIR(3));
            mvprintw(max_y / 2, tengah - 12, "> Lanjutkan Game");
            attroff(COLOR_PAIR(3));
        } else {
            attron(COLOR_PAIR(1));
            mvprintw(max_y / 2, tengah - 12, "  Lanjutkan Game");
            attroff(COLOR_PAIR(1));
        }

        if (pilihan == 1) {
            attron(COLOR_PAIR(3));
            mvprintw(max_y / 2 + 2, tengah - 12, "> Kembali ke Menu");
            attroff(COLOR_PAIR(3));
        } else {
            attron(COLOR_PAIR(1));
            mvprintw(max_y / 2 + 2, tengah - 12, "  Kembali ke Menu");
            attroff(COLOR_PAIR(1));
        }

        refresh();

        tombol = getch();

        if (tombol == KEY_DOWN || tombol == 's' || tombol == 'S') {
            pilihan++;
            if (pilihan > 1)
                pilihan = 0;
        }
        else if (tombol == KEY_UP || tombol == 'w' || tombol == 'W') {
            pilihan--;
            if (pilihan < 0)
                pilihan = 1;
        }
        else if (tombol == 10 || tombol == KEY_ENTER || tombol == ' ') {
            nodelay(stdscr, TRUE);

            if (pilihan == 0) {
                return 0;
            }
            else {
                return 1;
            }
        }
    }
}


int runGame() {
    int max_y, max_x;
    getmaxyx(stdscr, max_y, max_x);

    int ground_y = max_y - 5;
    if (ground_y < 15) ground_y = 15;

    int stickman_x = 10;
    float stickman_y = ground_y - 1;
    float velocity_y = 0;
    float gravity = 0.4;
    bool is_jumping = false;
    bool is_ducking = false;
    int duck_frame = 0;
    const int duck_duration = 8;

    // Struktur untuk menyimpan rintangan
    struct Obstacle {
        int x;
        int type;
        bool aktif;
    };

    // Maksimal rintangan yang bisa aktif bersamaan
    const int MAX_OBSTACLE = 10;
    Obstacle obstacles[MAX_OBSTACLE];

    // Menonaktifkan semua rintangan saat game dimulai
    for (int i = 0; i < MAX_OBSTACLE; i++) {
        obstacles[i].aktif = false;
    }

    // Timer kemunculan rintangan pertama
    int spawn_timer = 20 + rand() % 26;

    int score = 0;
    bool game_over = false;
    int frame = 0;

    nodelay(stdscr, TRUE);

    while (!game_over) {
        int ch = getch();

        // Kontrol pemain
        if (ch == ' ' || ch == 'w' || ch == 'W' || ch == KEY_UP) {
            if (!is_jumping && !is_ducking) {
                velocity_y = -2.2;
                is_jumping = true;
            }
        }
        else if (ch == 's' || ch == 'S' || ch == KEY_DOWN) {
            if (!is_jumping && !is_ducking) {
                is_ducking = true;
                duck_frame = 0;
            }
        }
        else if (ch == 'q' || ch == 'Q') {
            nodelay(stdscr, FALSE);
            clear();
            return score;
        }
        else if (ch == 'p' || ch == 'P') {
            int hasil = pause();

            if (hasil == 1) {
                tampilkanGameOver(score);
                return score;
            }

            clear();
            nodelay(stdscr, TRUE);
        }
        else if (ch != ERR) {
            if (!is_jumping) {
                is_ducking = false;
            }
        }

        // Animasi menunduk
        if (is_ducking) {
            duck_frame++;

            if (duck_frame >= duck_duration) {
                is_ducking = false;
                duck_frame = 0;
            }
        }

        // Pergerakan melompat
        if (is_jumping) {
            stickman_y += velocity_y;
            velocity_y += gravity;

            if (stickman_y >= ground_y - 1) {
                stickman_y = ground_y - 1;
                is_jumping = false;
                velocity_y = 0;
            }
        }

        // Menggerakkan semua rintangan yang aktif
        for (int i = 0; i < MAX_OBSTACLE; i++) {
            if (obstacles[i].aktif) {
                obstacles[i].x--;

                // Jika rintangan keluar layar
                if (obstacles[i].x < -5) {
                    obstacles[i].aktif = false;
                    score += 10;
                }
            }
        }

        // Mengatur kemunculan rintangan baru
        spawn_timer--;

        if (spawn_timer <= 0) {
            bool berhasil_spawn = false;

            for (int i = 0; i < MAX_OBSTACLE; i++) {
                if (!obstacles[i].aktif) {
                    obstacles[i].x = max_x;
                    obstacles[i].type = rand() % 2;
                    obstacles[i].aktif = true;

                    berhasil_spawn = true;
                    break;
                }
            }

            // Jeda kemunculan berikutnya secara acak
            if (berhasil_spawn) {
                spawn_timer = 20 + rand() % 26;
            }
            else {
                spawn_timer = 5;
            }
        }

        // Pemeriksaan tabrakan
        int current_sy = (int)stickman_y;

        for (int i = 0; i < MAX_OBSTACLE; i++) {
            if (obstacles[i].aktif) {

                int obstacle_width;

                if (obstacles[i].type == 0) {
                    obstacle_width = 5;
                }
                else {
                    obstacle_width = 3;
                }

                // Memeriksa apakah posisi pemain dan rintangan bertabrakan
                bool collision =
                    obstacles[i].x <= stickman_x + 2 &&
                    obstacles[i].x + obstacle_width - 1 >= stickman_x;

                if (collision) {
                    if (obstacles[i].type == 0 &&
                        current_sy >= ground_y - 2) {
                        game_over = true;
                    }
                    else if (obstacles[i].type == 1 &&
                             !is_ducking) {
                        game_over = true;
                    }
                }
            }
        }

        // Menggambar ulang layar
        erase();

        // Lantai
        attron(COLOR_PAIR(3));

        for (int i = 0; i < max_x; i++) {
            mvaddch(ground_y + 1, i, '=');
        }

        attroff(COLOR_PAIR(3));

        // Menampilkan skor
        attron(COLOR_PAIR(2));
        mvprintw(2, 4, "SCORE: %d", score);
        attroff(COLOR_PAIR(2));

        // Petunjuk kontrol
        attron(COLOR_PAIR(4));
        mvprintw(2, max_x / 2 - 20,
                 "W/SPACE: Lompat | S: Tunduk | P: Pause | Q: Keluar");
        attroff(COLOR_PAIR(4));

        // Menggambar stickman
        attron(COLOR_PAIR(1));

        if (is_ducking) {
            mvaddstr(ground_y - 1, stickman_x, "<o>");
            mvaddstr(ground_y, stickman_x, "/=\\");
        }
        else {
            int sy = (int)stickman_y;

            mvaddstr(sy - 1, stickman_x, " O ");
            mvaddstr(sy, stickman_x, "/|\\");

            if ((frame / 4) % 2 == 0) {
                mvaddstr(sy + 1, stickman_x, "/ \\");
            }
            else {
                mvaddstr(sy + 1, stickman_x, "|| ");
            }
        }

        attroff(COLOR_PAIR(1));

        // Menggambar semua rintangan yang aktif
        attron(COLOR_PAIR(2));

        for (int i = 0; i < MAX_OBSTACLE; i++) {
            if (obstacles[i].aktif) {

                if (obstacles[i].type == 0) {
                    // Rintangan darat
                    mvaddstr(ground_y - 2, obstacles[i].x, "<---<");
                    mvaddstr(ground_y - 1, obstacles[i].x, "<---<");
                    mvaddstr(ground_y, obstacles[i].x, "<---<");
                }
                else {
                    // Rintangan burung
                    int bird_y = ground_y - 3;

                    if ((frame / 5) % 2 == 0) {
                        mvaddstr(bird_y, obstacles[i].x, "<o>");
                    }
                    else {
                        mvaddstr(bird_y, obstacles[i].x, "(o)");
                    }
                }
            }
        }

        attroff(COLOR_PAIR(2));

        refresh();

        // Kecepatan permainan
        int current_speed = 45000 - (score / 50) * 500;

        if (current_speed < 30000) {
            current_speed = 30000;
        }

        usleep(current_speed);
        frame++;
    }

    tampilkanGameOver(score);
    return score;
}



    void tampilkanGameOver(int score) {
    int max_y, max_x;
    getmaxyx(stdscr, max_y, max_x);
    nodelay(stdscr, FALSE);
    clear();

    attron(COLOR_PAIR(2));
    mvprintw(max_y / 2 - 2, max_x / 2 - 5, "GAME OVER!");
    mvprintw(max_y / 2, max_x / 2 - 9, "FINAL SCORE: %d", score);
    attroff(COLOR_PAIR(2));

    attron(COLOR_PAIR(1));
    mvprintw(max_y / 2 + 2, max_x / 2 - 20, "Tekan tombol apa saja untuk kembali...");
    attroff(COLOR_PAIR(1));

    refresh();
    getch();
}

void about(){

    int max_y, max_x;
    getmaxyx(stdscr, max_y, max_x);
    int tengah = max_x / 2;
    clear();
    attron(COLOR_PAIR(2));
    mvprintw(5, tengah - 39, "Game ini dibuat untuk memenuhi tugas proyek akhir Mata Kuliah Dasar Pemrograman & Algoritma.");
    attroff(COLOR_PAIR(2));

    attron(COLOR_PAIR(4));
    mvprintw(6, tengah - 25, "Dibuat oleh kelompok kami yang beranggotakan:");

    mvprintw(8, tengah - 22, "Raihan Belvananda Zuhair : NPM (2657052002)");
    mvprintw(9, tengah - 22, "Irsal Muflih             : NPM (2617052056)");
    mvprintw(10, tengah - 22, "Nur Kholifah             : NPM (2657052001)");
    mvprintw(11, tengah - 22, "Anisa Setiyawati         : NPM (2617052037)");

    mvprintw(13, tengah - 18, "Tekan tombol apa saja untuk kembali.");
    mvprintw(14, tengah - 8, "Game Version 1.0");
    attroff(COLOR_PAIR(4));

    refresh();
    nodelay(stdscr, FALSE);
    getch();
    nodelay(stdscr, TRUE);
    clear();
}

int main() {
    initscr();
    srand(time(0));
    cbreak();
    noecho();
    keypad(stdscr, TRUE);

    start_color();

    init_pair(1, COLOR_WHITE, COLOR_BLACK);
    init_pair(2, COLOR_YELLOW, COLOR_BLACK);
    init_pair(3, COLOR_GREEN, COLOR_BLACK);
    init_pair(4, COLOR_CYAN, COLOR_BLACK);

    bkgd(COLOR_PAIR(1));

    loadHighScore();

    int pilihan = 0;
    int tombol;

    loading();

    nodelay(stdscr, TRUE);

    int frame = 0;

    while (true) {

        int max_y, max_x;
        getmaxyx(stdscr, max_y, max_x);

        int tengah = max_x / 2;

        attron(COLOR_PAIR(2));
        mvprintw(5, tengah - 14, "=== STICKMAN RUNNER GAME ===");
        attroff(COLOR_PAIR(2));

        if (pilihan == 0) {
            attron(COLOR_PAIR(3));
            mvprintw(12, tengah - 33, "> Mulai Game");
            attroff(COLOR_PAIR(3));
        } else {
            attron(COLOR_PAIR(1));
            mvprintw(12, tengah - 33, "  Mulai Game");
            attroff(COLOR_PAIR(1));
        }

        if (pilihan == 1) {
            attron(COLOR_PAIR(3));
            mvprintw(12, tengah - 14, "> High Scores");
            attroff(COLOR_PAIR(3));
        } else {
            attron(COLOR_PAIR(1));
            mvprintw(12, tengah - 14, "  High Scores");
            attroff(COLOR_PAIR(1));
        }

        if (pilihan == 2) {
            attron(COLOR_PAIR(3));
            mvprintw(12, tengah + 5, "> Keluar");
            attroff(COLOR_PAIR(3));
        } else {
            attron(COLOR_PAIR(1));
            mvprintw(12, tengah + 5, "  Keluar");
            attroff(COLOR_PAIR(1));
        }

        if (pilihan == 3) {
            attron(COLOR_PAIR(3));
            mvprintw(12, tengah + 18, "> Tentang Game");
            attroff(COLOR_PAIR(3));
        } else {
            attron(COLOR_PAIR(1));
            mvprintw(12, tengah + 18, "  Tentang Game");
            attroff(COLOR_PAIR(1));
        }

        attron(COLOR_PAIR(4));
        mvprintw(15, tengah - 5, "Created by:");
        mvprintw(16, tengah - 35, "Raihan Belvananda Zuhair * Irsal Muflih * Nur Kholifah * Anisa Setiyawati");
        attroff(COLOR_PAIR(4));

        // Animasi stickman dan burung
        animasiMenu(frame, max_y, max_x);

        refresh();

        tombol = getch();

        napms(80);
        frame++;

        if (tombol == KEY_LEFT || tombol == 'a' || tombol == 'A') {
            pilihan--;
            if (pilihan < 0)
                pilihan = 3;
        } else if (tombol == KEY_RIGHT || tombol == 'd' || tombol == 'D') {
            pilihan++;
            if (pilihan > 3)
                pilihan = 0;
        } else if (tombol == 10 || tombol == KEY_ENTER || tombol == ' ') {
            if (pilihan == 0) {
                nodelay(stdscr, FALSE);
                loading();

                int finalScore = runGame();

                if (finalScore >= 0) {
                    inputHighScore(finalScore);
                }
                
                clear();
                nodelay(stdscr, TRUE);
            }
            else if (pilihan == 1) {
                nodelay(stdscr, FALSE);

                tampilkanHighScores();

                nodelay(stdscr, TRUE);
            }
            else if (pilihan == 2) {
                break;
            }
            else if (pilihan == 3) {
                about();
            }
        }
    }

    endwin();
    return 0;
}               