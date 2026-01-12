#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <iomanip>
#include <map>
#include <cmath>
#include "shannon_fano.h"
#include "huffman.h"
#include "decoder.h"
#include "stats.h"

using namespace std;

// Pomocna funkcija za ispis tablice sa kodnim rijecima
void ispis_tablice_algoritma(const string& naziv, const vector<double>& probs, 
                              const map<int,string>& codes, 
                              const string& kodovani_bitovi, int original_size) {
    cout << "\n";
    cout << "====================================================================\n";
    cout << naziv << "\n";
    cout << "====================================================================\n\n";
    
    // Tablica sa simbolima, vjerojatnostima i kodnim rijecima
    cout << "SIMBOLI, VJEROJATNOSTI, KODNE RIJECI I DUZINE\n";
    cout << "----------------------------------------------------------------------\n";
    cout << left << setw(8) << "Simbol" << setw(12) << "Vjerojatnost" 
         << setw(15) << "Kodna rijec" << setw(10) << "Duzina\n";
    cout << "----------------------------------------------------------------------\n";
    
    // Ispis tablice
    double ukupna_duljina = 0.0;
    for (int i = 0; i < (int)probs.size(); ++i) {
        map<int,string>::const_iterator it = codes.find(i);
        string kod = "";
        int duzina = 0;
        if (it != codes.end()) {
            kod = it->second;
            duzina = (int)kod.size();
        }
        
        cout << left << setw(8) << ("S" + to_string(i))
             << setw(12) << fixed << setprecision(4) << probs[i]
             << setw(15) << kod
             << setw(10) << duzina << "\n";
        
        ukupna_duljina = ukupna_duljina + probs[i] * duzina;
    }
    
    cout << "----------------------------------------------------------------------\n\n";
    
    // Izracunaj entropiju
    double H = 0.0;
    for (int i = 0; i < (int)probs.size(); ++i) {
        double p = probs[i];
        if (p > 0.0) {
            H = H - p * log2(p);
        }
    }
    
    // Provjeri Kraft nejednakost
    double kraft_sum = 0.0;
    for (int i = 0; i < (int)probs.size(); ++i) {
        map<int,string>::const_iterator it = codes.find(i);
        if (it != codes.end()) {
            int duzina = (int)it->second.size();
            kraft_sum = kraft_sum + pow(2.0, -duzina);
        }
    }
    bool kraft_ok = kraft_sum <= 1.0 + 1e-12;
    
    // Efikasnost i redundancija
    double efikasnost = 0.0;
    if (ukupna_duljina > 0.0) {
        efikasnost = H / ukupna_duljina;
    }
    double redundancija = 1.0 - efikasnost;
    
    // Analiza raspodjele duljina kodova
    map<int,int> duljine_count;
    for (int i = 0; i < (int)probs.size(); ++i) {
        map<int,string>::const_iterator it = codes.find(i);
        if (it != codes.end()) {
            int duzina = (int)it->second.size();
            duljine_count[duzina]++;
        }
    }
    
    // Ispis rezultata
    cout << "STATISTIKA ALGORITMA\n";
    cout << "----------------------------------------------------------------------\n";
    cout << "Ukupna duzina kodnih rijeci (u bitima): " << (int)kodovani_bitovi.size() << "\n";
    cout << "Srednja duzina kodne rijeci (L): " << fixed << setprecision(6) << ukupna_duljina << " bita/simbol\n";
    cout << "Entropija izvora (H): " << fixed << setprecision(6) << H << " bita/simbol\n";
    cout << "Kraftova nejednakost: " << (kraft_ok ? "ZADOVOLJENA" : "NEISPUNJENA") << "\n";
    cout << "Efikasnost koda: " << fixed << setprecision(6) << efikasnost 
         << " (ili " << (efikasnost*100.0) << "%)\n";
    cout << "Redundantost: " << fixed << setprecision(6) << redundancija 
         << " (ili " << (redundancija*100.0) << "%)\n";
    
    cout << "\nRASPODJELA DULJINA KODOVA:\n";
    for (auto it = duljine_count.begin(); it != duljine_count.end(); ++it) {
        cout << "  Duljina " << it->first << " bita: " << it->second << " simbola\n";
    }
    cout << "\n";
}

// Funkcija za validaciju datoteke
bool validiraj_datoteku(const string& putanja) {
    ifstream f(putanja);
    if (!f.is_open()) {
        cout << "GRESKA: Datoteka " << putanja << " se ne moze otvoriti!\n";
        return false;
    }
    
    // Pročitaj sve znakove i broji
    char c;
    int broj_znakova = 0;
    while (f.get(c)) {
        if (c != '\n' && c != '\r') {
            broj_znakova++;
        }
    }
    f.close();
    
    if (broj_znakova == 0) {
        cout << "GRESKA: Datoteka je prazna!\n";
        return false;
    }
    
    cout << "Datoteka je VALIDNA!\n";
    cout << "Broj znakova: " << broj_znakova << "\n";
    cout << "Broj simbola (nakon konverzije): " << broj_znakova << "\n";
    
    return true;
}

// Funkcija za ucitavanje datoteke
bool ucitaj_datoteku(const string& putanja, vector<int>& seq) {
    ifstream in(putanja);
    if (!in) {
        cout << "GRESKA: Ne mogu otvoriti datoteku: " << putanja << "\n";
        return false;
    }
    
    string data = "";
    char c;
    while (in.get(c)) {
        data = data + c;
    }
    in.close();
    
    // Konvertiraj karaktere u simbole (id 0..11) - mapiranje karaktera modulo 12
    seq.clear();
    for (int i = 0; i < (int)data.size(); ++i) {
        char ch = data[i];
        // Prestopi nove linije
        if (ch == '\n' || ch == '\r') continue;
        
        int id = (int)(unsigned char)ch % 12;
        seq.push_back(id);
    }
    
    cout << "Datoteka ucitana! Broj simbola: " << seq.size() << "\n";
    return true;
}

// Interaktivni menu
void prikazi_menu() {
    cout << "\n";
    cout << "====================================================================\n";
    cout << "INTERAKTIVNI MENU - TESTIRANJE KODIRANJA\n";
    cout << "====================================================================\n";
    cout << "1. Koristi test datoteku (input_sequence.txt - 10000 simbola)\n";
    cout << "2. Unesi vlastitu datoteku\n";
    cout << "3. Validiraj datoteku prije testiranja\n";
    cout << "4. Izlaz\n";
    cout << "====================================================================\n";
    cout << "Odabir: ";
}

// Funkcija za uklanjanje navodnika iz putanje
string ocisti_putanju(const string& putanja) {
    string result = putanja;
    
    // Ukloni navodnike sa pocetka i kraja
    if (result.length() > 0 && result[0] == '"') {
        result = result.substr(1);
    }
    if (result.length() > 0 && result[result.length() - 1] == '"') {
        result = result.substr(0, result.length() - 1);
    }
    
    return result;
}

int main(){
    // Vjerojatnosti simbola
    vector<double> P;
    P.push_back(0.21);
    P.push_back(0.16);
    P.push_back(0.13);
    P.push_back(0.11);
    P.push_back(0.09);
    P.push_back(0.07);
    P.push_back(0.07);
    P.push_back(0.05);
    P.push_back(0.04);
    P.push_back(0.03);
    P.push_back(0.02);
    P.push_back(0.02);
    
    // Pozovi funkcije za kodiranje sa tri algoritma
    map<int,string> sf = shannon_fano_encode(P);
    map<int,string> hf = huffman_encode(P);
    map<int,string> hfs = huffman_encode_short(P);

    // Izracunaj statistiku za svaki algoritam
    StatsResult sfs = compute_stats(P, sf);
    StatsResult hfs_s = compute_stats(P, hf);
    StatsResult hfs_short_s = compute_stats(P, hfs);

    cout << "\n";
    cout << "====================================================================\n";
    cout << "ANALIZA ENTROPIJE IZVORA\n";
    cout << "====================================================================\n";
    cout << "Entropija H = " << fixed << setprecision(6) << sfs.H << " bita/simbol\n";
    cout << "====================================================================\n";

    cout << "\n";
    cout << "====================================================================\n";
    cout << "USPOREDBA TRI ALGORITMA\n";
    cout << "====================================================================\n";
    cout << "SHANNON-FANO:\n";
    cout << "  Srednja duzina (L): " << fixed << setprecision(6) << sfs.L << " bita/simbol\n";
    cout << "  Efikasnost: " << fixed << setprecision(6) << sfs.efficiency 
         << " (" << (sfs.efficiency*100.0) << "%)\n";
    cout << "  Redundancija: " << fixed << setprecision(6) << sfs.redundancy << "\n\n";
    
    cout << "HUFFMAN (OBICNI - BINARNI):\n";
    cout << "  Srednja duzina (L): " << fixed << setprecision(6) << hfs_s.L << " bita/simbol\n";
    cout << "  Efikasnost: " << fixed << setprecision(6) << hfs_s.efficiency 
         << " (" << (hfs_s.efficiency*100.0) << "%)\n";
    cout << "  Redundancija: " << fixed << setprecision(6) << hfs_s.redundancy << "\n\n";
    
    cout << "HUFFMAN (SKRACENI - TERNARY - kombinira 3 cvora odjednom):\n";
    cout << "  Srednja duzina (L): " << fixed << setprecision(6) << hfs_short_s.L << " bita/simbol\n";
    cout << "  Efikasnost: " << fixed << setprecision(6) << hfs_short_s.efficiency 
         << " (" << (hfs_short_s.efficiency*100.0) << "%)\n";
    cout << "  Redundancija: " << fixed << setprecision(6) << hfs_short_s.redundancy << "\n\n";
    
    cout << "RAZLIKE:\n";
    cout << "  Huffman obicni vs Shannon-Fano: " << fixed << setprecision(6) 
         << (hfs_s.L - sfs.L) << " bita/simbol\n";
    cout << "  Ternary vs Huffman obicni: " << fixed << setprecision(6) 
         << (hfs_short_s.L - hfs_s.L) << " bita/simbol\n";
    cout << "  Ternary vs Shannon-Fano: " << fixed << setprecision(6) 
         << (hfs_short_s.L - sfs.L) << " bita/simbol\n";
    cout << "====================================================================\n";

    // Interaktivni menu
    int odabir = 0;
    string putanja_datoteke = "";
    vector<int> seq;
    
    while (true) {
        prikazi_menu();
        cin >> odabir;
        cin.ignore(256, '\n');
        
        if (odabir == 1) {
            putanja_datoteke = "input_sequence.txt";
            cout << "\nKoristi se TEST datoteka: input_sequence.txt\n";
            if (ucitaj_datoteku(putanja_datoteke, seq)) {
                break;
            }
        } else if (odabir == 2) {
            cout << "Unesi PUTANJU do datoteke (bez navodnika):\n";
            cout << "Primjer: C:\\Users\\ime\\Desktop\\datoteka.txt\n";
            cout << "Putanja: ";
            getline(cin, putanja_datoteke);
            
            // Ocisti navodnike ako su uneseni
            putanja_datoteke = ocisti_putanju(putanja_datoteke);
            
            cout << "Ucitavanje datoteke: " << putanja_datoteke << "\n";
            if (ucitaj_datoteku(putanja_datoteke, seq)) {
                break;
            }
        } else if (odabir == 3) {
            cout << "Unesi PUTANJU do datoteke za validaciju (bez navodnika):\n";
            cout << "Primjer: C:\\Users\\ime\\Desktop\\datoteka.txt\n";
            cout << "Putanja: ";
            getline(cin, putanja_datoteke);
            
            // Ocisti navodnike ako su uneseni
            putanja_datoteke = ocisti_putanju(putanja_datoteke);
            
            validiraj_datoteku(putanja_datoteke);
        } else if (odabir == 4) {
            cout << "\nIzlazim iz programa...\n";
            return 0;
        } else {
            cout << "GRESKA: Pogresan odabir! Pokusaj ponovno.\n";
        }
    }

    cout << "\n====================================================================\n";
    cout << "TESTIRANJE KODIRANJA\n";
    cout << "====================================================================\n";
    cout << "Pročitana originalna sekvenca: " << seq.size() << " simbola\n\n";

    // Zapisi originalnu sekvencu u datoteku
    ofstream out_source("BelmaDj_0source.txt");
    for (int i = 0; i < (int)seq.size(); ++i) {
        out_source << seq[i];
    }
    out_source.close();

    // Kodiraj sekvencu sa sva tri algoritma
    string bits_sf = encode_sequence(seq, sf);
    string bits_hf = encode_sequence(seq, hf);
    string bits_hfs = encode_sequence(seq, hfs);

    // Ispis detaljne tablice za Shannon-Fano
    ispis_tablice_algoritma("SHANNON-FANO ALGORITAM", P, sf, bits_sf, seq.size());

    // Ispis detaljne tablice za Huffman
    ispis_tablice_algoritma("HUFFMAN ALGORITAM (obicni)", P, hf, bits_hf, seq.size());

    // Ispis detaljne tablice za skraceni Huffman
    ispis_tablice_algoritma("HUFFMAN ALGORITAM (skraceni)", P, hfs, bits_hfs, seq.size());

    // Zapisi sve kodne rijeci u datoteku
    ofstream out_encode("BelmaDj_2encode.txt");
    out_encode << "KODNE RIJECI\n";
    out_encode << "============\n\n";
    
    out_encode << "SHANNON-FANO\n";
    out_encode << "------------\n";
    for (int i = 0; i < 12; ++i) {
        map<int,string>::const_iterator it = sf.find(i);
        if (it != sf.end()) {
            out_encode << "S" << i << " = " << it->second << "\n";
        }
    }
    out_encode << "\n";

    out_encode << "HUFFMAN (obicni)\n";
    out_encode << "----------------\n";
    for (int i = 0; i < 12; ++i) {
        map<int,string>::const_iterator it = hf.find(i);
        if (it != hf.end()) {
            out_encode << "S" << i << " = " << it->second << "\n";
        }
    }
    out_encode << "\n";

    out_encode << "HUFFMAN (skraceni)\n";
    out_encode << "------------------\n";
    for (int i = 0; i < 12; ++i) {
        map<int,string>::const_iterator it = hfs.find(i);
        if (it != hfs.end()) {
            out_encode << "S" << i << " = " << it->second << "\n";
        }
    }
    out_encode.close();

    // Dekodiraj kodovane bitove sa sva tri algoritma
    vector<int> dec_sf = decode_by_codes(bits_sf, sf);
    vector<int> dec_hf = decode_by_codes(bits_hf, hf);
    vector<int> dec_hfs = decode_by_codes(bits_hfs, hfs);

    cout << "\n";
    cout << "====================================================================\n";
    cout << "REZULTATI TESTIRANJA - USPOREDBA ORIGINAL vs DEKODIRANO\n";
    cout << "====================================================================\n";

    // Poredi originalnu sekvencu sa dekodiranom sekvencijom
    int eq_sf = 0, eq_hf = 0, eq_hfs = 0;
    int n = (int)seq.size();
    
    for (int i = 0; i < n; ++i) {
        if (i < (int)dec_sf.size() && seq[i] == dec_sf[i]) {
            eq_sf = eq_sf + 1;
        }
    }
    
    for (int i = 0; i < n; ++i) {
        if (i < (int)dec_hf.size() && seq[i] == dec_hf[i]) {
            eq_hf = eq_hf + 1;
        }
    }
    
    for (int i = 0; i < n; ++i) {
        if (i < (int)dec_hfs.size() && seq[i] == dec_hfs[i]) {
            eq_hfs = eq_hfs + 1;
        }
    }

    cout << "\nShannon-Fano: " << eq_sf << "/" << n << " podudaranja (" 
         << fixed << setprecision(2) << (eq_sf*100.0/n) << "%)\n";
    cout << "Huffman (obicni): " << eq_hf << "/" << n << " podudaranja (" 
         << fixed << setprecision(2) << (eq_hf*100.0/n) << "%)\n";
    cout << "Huffman (skraceni): " << eq_hfs << "/" << n << " podudaranja (" 
         << fixed << setprecision(2) << (eq_hfs*100.0/n) << "%)\n";
    cout << "\n";

    // Zapisi dekodirane sekvence u datoteke
    ofstream out_decode("BelmaDj_3decode.txt");
    out_decode << "DEKODIRANE SEKVENCE\n";
    out_decode << "===================\n\n";
    
    out_decode << "SHANNON-FANO:\n";
    for (int i = 0; i < (int)dec_sf.size(); ++i) {
        out_decode << dec_sf[i];
    }
    out_decode << "\n\n";

    out_decode << "HUFFMAN (obicni):\n";
    for (int i = 0; i < (int)dec_hf.size(); ++i) {
        out_decode << dec_hf[i];
    }
    out_decode << "\n\n";

    out_decode << "HUFFMAN (skraceni):\n";
    for (int i = 0; i < (int)dec_hfs.size(); ++i) {
        out_decode << dec_hfs[i];
    }
    out_decode << "\n";
    out_decode.close();

    // Zapisi sve error datoteke
    ofstream err_sf("BelmaDj_4errorSF.txt");
    err_sf << "USPOREDBA ORIGINALNOG I DEKODIRANOG NIZA - SHANNON-FANO\n";
    err_sf << "======================================================\n";
    err_sf << "Ukupno simbola: " << n << "\n";
    err_sf << "Tocna podudaranja: " << eq_sf << "\n";
    err_sf << "Greske: " << (n - eq_sf) << "\n";
    err_sf << "Procenat tocnosti: " << fixed << setprecision(2) << (eq_sf*100.0/n) << "%\n";
    err_sf << "\nDETALJNA USPOREDBA (prvi 100 simbola):\n";
    int check_limit = n < 100 ? n : 100;
    for (int i = 0; i < check_limit; ++i) {
        err_sf << "Pozicija " << i << ": Original=" << seq[i];
        if (i < (int)dec_sf.size()) {
            err_sf << " Dekodirano=" << dec_sf[i];
            if (seq[i] != dec_sf[i]) err_sf << " GRESKA";
        }
        err_sf << "\n";
    }
    err_sf.close();

    ofstream err_hf("BelmaDj_4errorNH.txt");
    err_hf << "USPOREDBA ORIGINALNOG I DEKODIRANOG NIZA - HUFFMAN (obicni)\n";
    err_hf << "===========================================================\n";
    err_hf << "Ukupno simbola: " << n << "\n";
    err_hf << "Tocna podudaranja: " << eq_hf << "\n";
    err_hf << "Greske: " << (n - eq_hf) << "\n";
    err_hf << "Procenat tacnosti: " << fixed << setprecision(2) << (eq_hf*100.0/n) << "%\n";
    err_hf << "\nDETALJNA USPOREDBA (prvi 100 simbola):\n";
    for (int i = 0; i < check_limit; ++i) {
        err_hf << "Pozicija " << i << ": Original=" << seq[i];
        if (i < (int)dec_hf.size()) {
            err_hf << " Dekodirano=" << dec_hf[i];
            if (seq[i] != dec_hf[i]) err_hf << " GRESKA";
        }
        err_hf << "\n";
    }
    err_hf.close();

    ofstream err_hfs("BelmaDj_4errorTH.txt");
    err_hfs << "USPOREDBA ORIGINALNOG I DEKODIRANOG NIZA - HUFFMAN (skraceni)\n";
    err_hfs << "=============================================================\n";
    err_hfs << "Ukupno simbola: " << n << "\n";
    err_hfs << "Tocna podudaranja: " << eq_hfs << "\n";
    err_hfs << "Greske: " << (n - eq_hfs) << "\n";
    err_hfs << "Procenat tocnosti: " << fixed << setprecision(2) << (eq_hfs*100.0/n) << "%\n";
    err_hfs << "\nDETALJNA USPOREDBA (prvi 100 simbola):\n";
    for (int i = 0; i < check_limit; ++i) {
        err_hfs << "Pozicija " << i << ": Original=" << seq[i];
        if (i < (int)dec_hfs.size()) {
            err_hfs << " Dekodirano=" << dec_hfs[i];
            if (seq[i] != dec_hfs[i]) err_hfs << " GRESKA";
        }
        err_hfs << "\n";
    }
    err_hfs.close();

    cout << "====================================================================\n";
    cout << "DATOTEKE REZULTATA:\n";
    cout << "====================================================================\n";
    cout << "- BelmaDj_0source.txt (originalni niz)\n";
    cout << "- BelmaDj_2encode.txt (sve kodne rijeci)\n";
    cout << "- BelmaDj_3decode.txt (dekodirani nizovi)\n";
    cout << "- BelmaDj_4errorSF.txt (detaljne greske Shannon-Fano)\n";
    cout << "- BelmaDj_4errorNH.txt (detaljne greske Huffman obicni)\n";
    cout << "- BelmaDj_4errorTH.txt (detaljne greske Huffman skraceni)\n";
    cout << "====================================================================\n\n";

    return 0;
}
