#include <iostream>
#include <fstream>
#include <sstream>
#include <cstring>
#include <cstdio>
using namespace std;

const int MAX_FILM_TERKAIT = 40;
const char *CSV_FILE = "wordboxd_data.csv";

const int TOTAL_GENRE = 5;
const char *DAFTAR_GENRE[TOTAL_GENRE] = {"Action", "Drama", "Fiction", "Comedy", "Animated"};

struct Movie
{
    string nama;
    string genre[TOTAL_GENRE];
    int jumlahGenre;
    int jumlahEpisode;
    int jumlahSeason;
    string filmTerkait[MAX_FILM_TERKAIT];
    int jumlahFilmTerkait;
    string studio;
    int totalRating;
    double rating;
};

struct tree
{
    Movie *data;
    tree *left;
    tree *right;

    tree(Movie *namaFilm)
    {
        data = namaFilm;
        left = nullptr;
        right = nullptr;
    }
};

tree *rootTree = nullptr;

struct graph
{
    Movie *film;
    graph *next;
};

struct Genre
{
    string namaGenre;
    graph *daftarFilm = nullptr;
    Genre *nextHash = nullptr;
};

Genre *hashTable[TOTAL_GENRE];

void copyStr(char *hasil, const char *genre, int maxLen)
{
    strncpy(hasil, genre, maxLen);
    hasil[maxLen] = '\0';
}

void hapusSpasi(char *s)
{
    int start = 0;

    while (s[start] == ' ' || s[start] == '\t')
        start++;

    int end = strlen(s) - 1;

    while (end >= start &&
           (s[end] == ' ' ||
            s[end] == '\t' ||
            s[end] == '\n' ||
            s[end] == '\r'))
    {
        s[end--] = '\0';
    }

    int i = 0;

    while (s[start])
        s[i++] = s[start++];

    s[i] = '\0';
}

void hapusSpasi(string &s)
{
    int start = 0;
    while (start < (int)s.size() && (s[start] == ' ' || s[start] == '\t'))
        start++;
    int end = (int)s.size() - 1;
    while (end >= start && (s[end] == ' ' || s[end] == '\t' || s[end] == '\n' || s[end] == '\r'))
        end--;
    s = s.substr(start, end - start + 1);
}

int splitString(const string &text, string hasil[], int maxParts, char delimiter = ',')
{
    stringstream ss(text);
    string item;
    int count = 0;
    while (getline(ss, item, delimiter) && count < maxParts)
    {
        hapusSpasi(item);
        if (!item.empty())
        {
            hasil[count] = item;
            count++;
        }
    }
    return count;
}

// hasing
int hashGenre(const string &name)
{
    int totalASCII = 0;

    for (int i = 0; i < name.length(); i++)
        totalASCII += name[i];

    return totalASCII % TOTAL_GENRE;
}

Genre *cariGenre(const string &name)
{
    Genre *cari = hashTable[hashGenre(name)];
    while (cari)
    {
        if (cari->namaGenre == name)
            return cari;
        cari = cari->nextHash;
    }
    return nullptr;
}

void insertNodeGenre(const string &name)
{
    if (cariGenre(name))
        return;
    Genre *node = new Genre();
    node->namaGenre = name;
    int i = hashGenre(name);
    node->nextHash = hashTable[i];
    hashTable[i] = node;
}

void hubungkanFilmGenre(const string &genreName, Movie *film)
{
    Genre *genre = cariGenre(genreName);

    if (!genre)
        return;

    graph *edge = new graph();
    edge->film = film;
    edge->next = nullptr;

    if (!genre->daftarFilm)
    {
        genre->daftarFilm = edge;
        return;
    }

    graph *cur = genre->daftarFilm;

    while (cur->next)
        cur = cur->next;
    cur->next = edge;
}

int bandingkanString(const char *string1, const char *string2)
{
    while (*string1 && *string2)
    {
        char ca;
        char cb;

        if (*string1 >= 'A' && *string1 <= 'Z')
            ca = *string1 + 32;
        else
            ca = *string1;
        if (*string2 >= 'A' && *string2 <= 'Z')
            cb = *string2 + 32;
        else
            cb = *string2;
        if (ca != cb)
            return (int)ca - (int)cb;

        string1++;
        string2++;
    }
    return (int)*string1 - (int)*string2;
}

void insertTree(tree **root, tree *node)
{
    if ((*root) == nullptr)
    {
        node->left = nullptr;
        node->right = nullptr;
        (*root) = node;
    }
    else if (bandingkanString(node->data->nama.c_str(), (*root)->data->nama.c_str()) < 0)
        insertTree(&(*root)->left, node);
    else if (bandingkanString(node->data->nama.c_str(), (*root)->data->nama.c_str()) > 0)
        insertTree(&(*root)->right, node);
    else
        cout << "Data " << node->data->nama << " sudah ada!\n";
}

tree *bstSearch(tree *root, const string &nama)
{
    if (root == nullptr)
        return nullptr;
    else if (bandingkanString(nama.c_str(), root->data->nama.c_str()) < 0)
        return bstSearch(root->left, nama);
    else if (bandingkanString(nama.c_str(), root->data->nama.c_str()) > 0)
        return bstSearch(root->right, nama);
    else if (bandingkanString(nama.c_str(), root->data->nama.c_str()) == 0)
        return root;
    return nullptr;
}

void inOrder(tree *root, Movie **arr, int &i)
{
    if (!root)
        return;
    inOrder(root->left, arr, i);
    arr[i++] = root->data;
    inOrder(root->right, arr, i);
}

int hitungBst(tree *root)
{
    if (!root)
        return 0;
    return 1 + hitungBst(root->left) + hitungBst(root->right);
}

void isiDataGenre()
{
    for (int i = 0; i < TOTAL_GENRE; i++)
        hashTable[i] = nullptr;
    for (int i = 0; i < TOTAL_GENRE; i++)
        insertNodeGenre(DAFTAR_GENRE[i]);
}

void simpanTeks(ofstream &fileCSV, const char *s)
{
    for (int i = 0; s[i]; i++)
    {
        if (s[i] == '|')
            fileCSV << "\\|";
        else if (s[i] == ';')
            fileCSV << "\\;";
        else if (s[i] == '\n')
            fileCSV << ' ';
        else
            fileCSV << s[i];
    }
}

void simpanBST(ofstream &fileCSV, tree *root)
{
    if (!root)
        return;
    simpanBST(fileCSV, root->left);
    Movie *film = root->data;
    simpanTeks(fileCSV, film->nama.c_str());
    fileCSV << '|';
    for (int i = 0; i < film->jumlahGenre; i++)
    {
        if (i)
            fileCSV << ';';
        simpanTeks(fileCSV, film->genre[i].c_str());
    }
    fileCSV << '|';
    fileCSV << film->jumlahEpisode << '|' << film->jumlahSeason << '|';
    for (int i = 0; i < film->jumlahFilmTerkait; i++)
    {
        if (i)
            fileCSV << ';';
        simpanTeks(fileCSV, film->filmTerkait[i].c_str());
    }
    fileCSV << '|';
    simpanTeks(fileCSV, film->studio.c_str());
    fileCSV << '|';
    fileCSV << film->totalRating << '|';
    fileCSV << fixed;
    fileCSV.precision(1);
    fileCSV << film->rating << '\n';
    simpanBST(fileCSV, root->right);
}

void simpanData()
{
    ofstream fileCSV(CSV_FILE);

    if (!fileCSV.is_open())
    {
        cout << "Gagal menyimpan ke "
             << CSV_FILE << "\n";
        return;
    }

    fileCSV
        << "nama|genre|jumlah_episode|jumlah_season|film_terkait|studio|total_rating|rating\n";
    simpanBST(fileCSV, rootTree);
    fileCSV.close();
}

void loadData()
{
    ifstream fileCSV(CSV_FILE);

    if (!fileCSV.is_open())
        return;

    string line;
    bool firstLine = true;

    while (getline(fileCSV, line))
    {
        if (firstLine)
        {
            firstLine = false;
            continue;
        }

        if (line.empty())
            continue;

        stringstream ss(line);

        string nama;
        string genre;
        string episode;
        string season;
        string filmTerkait;
        string studio;
        string totalRating;
        string rating;

        getline(ss, nama, '|');
        getline(ss, genre, '|');
        getline(ss, episode, '|');
        getline(ss, season, '|');
        getline(ss, filmTerkait, '|');
        getline(ss, studio, '|');
        getline(ss, totalRating, '|');
        getline(ss, rating, '|');

        Movie *m = new Movie();

        m->nama = nama;
        m->jumlahEpisode = stoi(episode);
        m->jumlahSeason = stoi(season);
        m->studio = studio;
        m->totalRating = stoi(totalRating);
        m->rating = stod(rating);

        m->jumlahGenre = 0;
        m->jumlahFilmTerkait = 0;

        stringstream genreStream(genre);
        string item;

        while (getline(genreStream, item, ';'))
        {
            hapusSpasi(item);

            if (!item.empty())
            {
                m->genre[m->jumlahGenre] = item;
                m->jumlahGenre++;
            }
        }

        stringstream terkaitStream(filmTerkait);

        while (getline(terkaitStream, item, ';'))
        {
            hapusSpasi(item);

            if (!item.empty())
            {
                m->filmTerkait[m->jumlahFilmTerkait] = item;
                m->jumlahFilmTerkait++;
            }
        }

        tree *node = new tree(m);
        insertTree(&rootTree, node);

        for (int i = 0; i < m->jumlahGenre; i++)
            hubungkanFilmGenre(m->genre[i], m);
    }

    fileCSV.close();

    // perbaiki relasi simetris
    int total = hitungBst(rootTree);
    if (total == 0)
        return;

    Movie **all = new Movie *[total];
    int idx = 0;
    inOrder(rootTree, all, idx);

    for (int i = 0; i < total; i++)
    {
        Movie *m = all[i];
        for (int r = 0; r < m->jumlahFilmTerkait; r++)
        {
            tree *relNode = bstSearch(rootTree, m->filmTerkait[r]);
            if (!relNode)
                continue;

            Movie *rel = relNode->data;
            bool found = false;
            for (int j = 0; j < rel->jumlahFilmTerkait; j++)
                if (bandingkanString(rel->filmTerkait[j].c_str(), m->nama.c_str()) == 0)
                {
                    found = true;
                    break;
                }
            if (!found && rel->jumlahFilmTerkait < MAX_FILM_TERKAIT)
                rel->filmTerkait[rel->jumlahFilmTerkait++] = m->nama;
        }
    }

    delete[] all;
}

void tampilkanRating(Movie *film)
{
    if (film->totalRating == 0)
    {
        cout << "(belum ada rating)";
        return;
    }
    printf("%.1f", film->rating);
}

void tampilkanFilm(Movie *film)
{
    cout << "\n---- " << film->nama << " ----\n";
    cout << "Genre: ";
    for (int i = 0; i < film->jumlahGenre; i++)
    {
        cout << film->genre[i];
        if (i < film->jumlahGenre - 1)
            cout << ", ";
    }
    cout << "\n";

    if (film->jumlahEpisode == 0 && film->jumlahSeason == 0)
        cout << "Jumlah ep: -\nJumlah season: -\n";
    else
        cout << "Jumlah ep: " << film->jumlahEpisode << "\nJumlah season: " << film->jumlahSeason << "\n";
    if (film->jumlahFilmTerkait > 0)
    {
        cout << "Film yang terkait:\n";
        for (int i = 0; i < film->jumlahFilmTerkait; i++)
            cout << "\t- " << film->filmTerkait[i] << "\n";
    }
    else
        cout << "Film yang terkait: (tidak ada)\n";
    cout << "Studio: " << film->studio << "\n";
    cout << "Rating: ";
    tampilkanRating(film);
    cout << "\n";
}

void hitungRating(Movie *film)
{
    cout << "\n==== Rate " << film->nama << " ====\n";
    double r;
    while (true)
    {
        cout << "Rating: ";
        cin >> r;

        if (r >= 1.0 && r <= 10.0)
            break;

        cout << "Rating tidak valid (harus 1-10).\n";
    }

    film->rating =
        (film->rating * film->totalRating + r) / (film->totalRating + 1);
    film->totalRating++;

    cout << "Rating terbaru: ";
    tampilkanRating(film);
    cout << "\n";
    simpanData();
}

// rate dari menu semua film/series
void ratingDariSemua(Movie **filtered, int fc, bool seriesMode)
{
    cout << "\n==== Rate ";
    if (seriesMode)
        cout << "Series";
    else
        cout << "Film";
    cout << " ====\n";

    for (int i = 0; i < fc; i++)
    {
        cout << i + 1 << ". " << filtered[i]->nama << " | ";
        tampilkanRating(filtered[i]);
        cout << "\n";
    }

    if (seriesMode)
        cout << "Pilih Series: ";
    else
        cout << "Pilih film: ";
    int pilih;
    cin >> pilih;
    cin.ignore();
    if (pilih < 1 || pilih > fc)
    {
        cout << "Pilihan tidak valid.\n";
        return;
    }
    hitungRating(filtered[pilih - 1]);
}

// tampilin film sesuai genre yang dipilih
void menuViewFilmGenre(Genre *genreDipilih)
{
    int hitungFilm = 0;
    graph *filmTerpilih = genreDipilih->daftarFilm;
    while (filmTerpilih)
    {
        hitungFilm++;
        filmTerpilih = filmTerpilih->next;
    }
    if (hitungFilm == 0)
    {
        cout << "Tidak ada film dalam genre " << genreDipilih->namaGenre << ".\n";
        return;
    }

    Movie **listFilm = new Movie *[hitungFilm];
    int i = 0;
    filmTerpilih = genreDipilih->daftarFilm;
    while (filmTerpilih)
    {
        listFilm[i++] = filmTerpilih->film;
        filmTerpilih = filmTerpilih->next;
    }

    int j = 0;
    while (true)
    {
        cout << "\n==== Genre " << genreDipilih->namaGenre << " ====\n";
        tampilkanFilm(listFilm[j]);
        cout << "[N]ext, [P]revious, [C]lose, [R]ate\n> ";
        char pilih;
        cin >> pilih;
        cin.ignore();

        if (pilih == 'n' || pilih == 'N')
            j = (j + 1) % hitungFilm;
        else if (pilih == 'p' || pilih == 'P')
            j = (j - 1 + hitungFilm) % hitungFilm;
        else if (pilih == 'c' || pilih == 'C')
            break;
        else if (pilih == 'r' || pilih == 'R')
            hitungRating(listFilm[j]);
        else
            cout << "Input tidak dikenal.\n";
    }
    delete[] listFilm;
}

void genre()
{
    while (true)
    {
        cout << "\n==== Pilih Genre ====\n";

        for (int i = 0; i < TOTAL_GENRE; i++)
            cout << i + 1 << ". " << DAFTAR_GENRE[i] << "\n";
        cout << "Pilih genre : ";
        int pilihan;
        cin >> pilihan;
        cin.ignore();

        if (pilihan < 1 || pilihan > TOTAL_GENRE)
        {
            cout << "Pilihan anda tidak valid\n";
            continue;
        }

        Genre *genreDipilih = cariGenre(DAFTAR_GENRE[pilihan - 1]);

        if (genreDipilih)
            menuViewFilmGenre(genreDipilih);
    }
}

void semuaFilm(bool seriesMode)
{
    int total = hitungBst(rootTree);
    if (total == 0)
    {
        cout << "Database kosong.\n";
        return;
    }

    Movie **all = new Movie *[total];
    int j = 0;
    inOrder(rootTree, all, j);

    Movie **filter = new Movie *[total];
    int copy = 0;

    for (int i = 0; i < total; i++)
    {
        bool s = all[i]->jumlahEpisode > 0 || all[i]->jumlahSeason > 0;
        if (seriesMode == s)
            filter[copy++] = all[i];
    }

    if (copy == 0)
    {
        if (seriesMode)
            cout << "Tidak ada series di database.\n";
        else
            cout << "Tidak ada film di database.\n";

        delete[] all;
        delete[] filter;
        return;
    }
    if (seriesMode)
        cout << "\n==== Semua Series ====\n";
    else
        cout << "\n==== Semua Film ====\n";

    for (int i = 0; i < copy; i++)
    {
        cout << i + 1 << ". " << filter[i]->nama << " | ";
        tampilkanRating(filter[i]);
        cout << "\n";
    }
    cout << "[C]lose, [R]ate\n> ";
    char pilih;
    cin >> pilih;
    if (pilih == 'r' || pilih == 'R')
        ratingDariSemua(filter, copy, seriesMode);

    delete[] all;
    delete[] filter;
}

void search()
{
    cout << "\n==== Search Film / Series ====\n";
    cout << "Nama: ";
    string nama;
    getline(cin, nama);
    tree *node = bstSearch(rootTree, nama);
    if (!node)
    {
        cout << "Film / Series '" << nama << "' tidak ditemukan.\n";
        return;
    }
    tampilkanFilm(node->data);
    cout << "[C]lose, [R]ate\n> ";
    char pilih;
    cin >> pilih;
    cin.ignore();
    if (pilih == 'r' || pilih == 'R')
        hitungRating(node->data);
}

void tambahFilm()
{
    cout << "\n==== Tambah Film / Series ====\n";

    // kumpulkan semua input dulu
    string nama;
    cout << "Nama: ";
    getline(cin, nama);

    string genre;
    cout << "Genre (dipisah koma): ";
    getline(cin, genre);

    int ep;
    cout << "Jumlah Episode (0 jika film): ";
    cin >> ep;

    int se;
    cout << "Jumlah Season (0 jika film): ";
    cin >> se;

    cin.ignore();

    string filmTerkait;
    cout << "Film terkait (dipisah koma, kosongkan jika tidak ada): ";
    getline(cin, filmTerkait);

    string studioInput;
    cout << "Studio: ";
    getline(cin, studioInput);

    // cek duplikat atau engga
    if (bstSearch(rootTree, nama))
    {
        cout << nama << " sudah terdaftar di database.\n";
        return;
    }

    // validasi genre
    string daftarGenre[TOTAL_GENRE];
    int totalGenre = splitString(genre, daftarGenre, TOTAL_GENRE);
    string genreValid[TOTAL_GENRE];
    int totalGenreValid = 0;
    for (int i = 0; i < totalGenre; i++)
    {
        if (!cariGenre(daftarGenre[i]))
            cout << "Genre " << daftarGenre[i] << " tidak terdaftar\n";
        else
        {
            genreValid[totalGenreValid] = daftarGenre[i];
            totalGenreValid++;
        }
    }
    if (totalGenreValid == 0)
    {
        cout << "Semua genre tidak valid. Film ditolak.\n";
        return;
    }

    // buat Movie
    Movie *film = new Movie();
    film->nama = nama;
    for (int i = 0; i < totalGenreValid; i++)
        film->genre[i] = genreValid[i];
    film->jumlahEpisode = ep;
    film->jumlahSeason = se;
    film->totalRating = 0;
    film->rating = 0.0;
    film->jumlahGenre = totalGenreValid;
    film->jumlahFilmTerkait = 0;
    film->studio = studioInput;

    // validasi film terkait
    string filmTerkaitParts[MAX_FILM_TERKAIT];
    int totalTerkait = 0;
    if (!filmTerkait.empty())
        totalTerkait = splitString(filmTerkait, filmTerkaitParts, MAX_FILM_TERKAIT);

    for (int i = 0; i < totalTerkait; i++)
    {
        if (bandingkanString(filmTerkaitParts[i].c_str(), nama.c_str()) == 0)
        {
            cout << "Film " << filmTerkaitParts[i] << " tidak dapat dihubungkan ke dirinya sendiri\n";
            continue;
        }

        tree *nodeTerkait = bstSearch(rootTree, filmTerkaitParts[i]);
        if (!nodeTerkait)
        {
            cout << "Film " << filmTerkaitParts[i] << " tidak dapat ditemukan\n";
            continue;
        }

        Movie *terkait = nodeTerkait->data;
        bool relasi = false;
        for (int j = 0; j < film->jumlahFilmTerkait; j++)
            if (bandingkanString(film->filmTerkait[j].c_str(), terkait->nama.c_str()) == 0)
            {
                relasi = true;
                break;
            }
        if (!relasi && film->jumlahFilmTerkait < MAX_FILM_TERKAIT)
            film->filmTerkait[film->jumlahFilmTerkait++] = terkait->nama;

        bool duplikatRelasi = false;
        for (int j = 0; j < terkait->jumlahFilmTerkait; j++)
            if (bandingkanString(terkait->filmTerkait[j].c_str(), film->nama.c_str()) == 0)
            {
                duplikatRelasi = true;
                break;
            }
        if (!duplikatRelasi && terkait->jumlahFilmTerkait < MAX_FILM_TERKAIT)
            terkait->filmTerkait[terkait->jumlahFilmTerkait++] = film->nama;
    }

    tree *node = new tree(film);
    insertTree(&rootTree, node);
    for (int i = 0; i < film->jumlahGenre; i++)
        hubungkanFilmGenre(film->genre[i], film);

    cout << "\nFilm '" << film->nama << "' berhasil ditambahkan!\n";
    simpanData();
}

void tampilkanLeaderboard(Movie **film, int total, const string &judul, bool tampilTotal = false)
{
    int limit = total < 10 ? total : 10;

    cout << "\n==== " << judul << " ====\n";
    for (int i = 0; i < limit; i++)
    {
        cout << i + 1 << ". " << film[i]->nama << " | ";
        if (tampilTotal)
            cout << film[i]->totalRating;
        else
            tampilkanRating(film[i]);
        cout << "\n";
    }

    cout << "[C]lose, [R]ate\n> ";
    char pilih;
    cin >> pilih;
    cin.ignore();

    if (pilih == 'r' || pilih == 'R')
    {
        cout << "Pilih nomor film: ";
        int nomor;
        cin >> nomor;
        cin.ignore();
        if (nomor < 1 || nomor > limit)
            cout << "Pilihan tidak valid.\n";
        else
            hitungRating(film[nomor - 1]);
    }
}

void ratingTertinggi()
{
    int total = hitungBst(rootTree);
    if (total == 0)
    {
        cout << "Database kosong.\n";
        return;
    }

    Movie **film = new Movie *[total];
    int idx = 0;
    inOrder(rootTree, film, idx);

    Movie **rate = new Movie *[total];
    int rc = 0;
    for (int i = 0; i < total; i++)
        if (film[i]->totalRating > 0)
            rate[rc++] = film[i];

    // rating tertinggi di depan
    for (int i = 1; i < rc; i++)
    {
        Movie *key = rate[i];
        int j = i - 1;
        while (j >= 0 && rate[j]->rating < key->rating)
        {
            rate[j + 1] = rate[j];
            j--;
        }
        rate[j + 1] = key;
    }

    tampilkanLeaderboard(rate, rc, "TOP 10 - RATING TERTINGGI");

    delete[] film;
    delete[] rate;
}

void ratingTerbanyak()
{
    int total = hitungBst(rootTree);
    if (total == 0)
    {
        cout << "Database kosong.\n";
        return;
    }

    Movie **film = new Movie *[total];
    int idx = 0;
    inOrder(rootTree, film, idx);

    // totalRating terbanyak di depan
    for (int i = 1; i < total; i++)
    {
        Movie *key = film[i];
        int j = i - 1;
        while (j >= 0 && film[j]->totalRating < key->totalRating)
        {
            film[j + 1] = film[j];
            j--;
        }
        film[j + 1] = key;
    }

    tampilkanLeaderboard(film, total, "TOP 10 - RATING TERBANYAK", true);

    delete[] film;
}

void ratingTerendah()
{
    int total = hitungBst(rootTree);
    if (total == 0)
    {
        cout << "Database kosong.\n";
        return;
    }

    Movie **film = new Movie *[total];
    int idx = 0;
    inOrder(rootTree, film, idx);

    Movie **rate = new Movie *[total];
    int rc = 0;
    for (int i = 0; i < total; i++)
        if (film[i]->totalRating > 0)
            rate[rc++] = film[i];

    // rating terendah di depan
    for (int i = 1; i < rc; i++)
    {
        Movie *key = rate[i];
        int j = i - 1;
        while (j >= 0 && rate[j]->rating > key->rating)
        {
            rate[j + 1] = rate[j];
            j--;
        }
        rate[j + 1] = key;
    }

    tampilkanLeaderboard(rate, rc, "TOP 10 - RATING TERENDAH");

    delete[] film;
    delete[] rate;
}

void leaderboard()
{
    string lb;

    while (true)
    {
        cout << "\n==== LEADERBOARD (TOP 10) ====\n";
        cout << "1. Rating Tertinggi\n";
        cout << "2. Rating Terbanyak\n";
        cout << "3. Rating Terendah\n";
        cout << "4. Kembali\n";
        cout << "Pilihan: ";

        getline(cin, lb);

        if (lb == "1")
            ratingTertinggi();
        else if (lb == "2")
            ratingTerbanyak();
        else if (lb == "3")
            ratingTerendah();
        else if (lb == "4")
            break;
        else
            cout << "Pilihan tidak valid.\n";
    }
}

int main()
{
    isiDataGenre();
    loadData();

    string p, pw, c;

    while (true)
    {
        cout << "\n==== Wordboxd ====" << endl;
        cout << "1. Genre" << endl;
        cout << "2. Search Film / Series" << endl;
        cout << "3. Semua Film" << endl;
        cout << "4. Semua Series" << endl;
        cout << "5. Leaderboard" << endl;
        cout << "6. Keluar" << endl;
        cout << "Pilihan: ";

        getline(cin, p);

        if (p == "0")
        {
            cout << "\n==== Wordboxd Admin ====" << endl;
            cout << "Passphrase: ";
            getline(cin, pw);

            if (pw == "akuadmin727")
            {
                while (true)
                {
                    cout << "\n==== Wordboxd Admin ====" << endl;
                    cout << "1. Genre" << endl;
                    cout << "2. Search Film / Series" << endl;
                    cout << "3. Semua Film" << endl;
                    cout << "4. Semua Series" << endl;
                    cout << "5. Tambah Film / Series" << endl;
                    cout << "6. Leaderboard" << endl;
                    cout << "7. Keluar" << endl;
                    cout << "Pilihan: ";

                    getline(cin, c);

                    if (c == "1")
                        genre();
                    else if (c == "2")
                        search();
                    else if (c == "3")
                        semuaFilm(false);
                    else if (c == "4")
                        semuaFilm(true);
                    else if (c == "5")
                        tambahFilm();
                    else if (c == "6")
                        leaderboard();
                    else if (c == "7")
                    {
                        cout << "Anda keluar dari Admin Wordboxd\n";
                        break;
                    }
                    else
                        cout << "Pilihan tidak valid.\n";
                }
            }
            else
                cout << "Passphrase salah.\n";
        }
        else if (p == "1")
            genre();
        else if (p == "2")
            search();
        else if (p == "3")
            semuaFilm(false);
        else if (p == "4")
            semuaFilm(true);
        else if (p == "5")
            leaderboard();
        else if (p == "6")
        {
            cout << "Anda keluar dari Wordboxd\n";
            break;
        }
        else
            cout << "Pilihan tidak valid.\n";
    }

    return 0;
}
