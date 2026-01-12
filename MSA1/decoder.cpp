#include "decoder.h"
#include <map>

using namespace std;

// Funkcija koja kodira niz simbola u binarni string
// Za svaki simbol iz niza, pronalazi njegov kod i dodaje ga u string
string encode_sequence(const vector<int>& seq, const map<int,string>& codes) {
    string out = "";
    
    // Za svaki simbol u nizu
    for (int i = 0; i < (int)seq.size(); ++i) {
        int symbol = seq[i];
        
        // Pronadi kod za taj simbol u mapi
        map<int,string>::const_iterator it = codes.find(symbol);
        
        // Ako simbol postoji u mapi, dodaj njegov kod
        if (it != codes.end()) {
            out = out + it->second;
        }
    }
    
    return out;
}

// Ovjde je funkcija koja dekodira binarni string u niz simbola
// kreira obrnutu mapu (od koda ka simbolu), zatim cita bite jedan po jedan
vector<int> decode_by_codes(const string& bits, const map<int,string>& codes) {
    // Kreiraj obrnutu mapu: kljuc je kod, vrijednost je simbol
    map<string,int> rev;
    map<int,string>::const_iterator it;
    for (it = codes.begin(); it != codes.end(); ++it) {
        rev[it->second] = it->first;
    }
    
    // Vektor za rezultate
    vector<int> out;
    
    // Trenutni kod koji gradimo bit po bit
    string cur = "";
    
    // Citaj svaki bit iz binarnog stringa
    for (int i = 0; i < (int)bits.size(); ++i) {
        char bit = bits[i];
        
        // Dodaj bit trenutnom kodu
        cur = cur + bit;
        
        // Provjeri da li je trenutni kod validan kod
        map<string,int>::iterator rev_it = rev.find(cur);
        
        // Ako je pronadjeni kod, dodaj simbol i ocisti trenutni kod
        if (rev_it != rev.end()) {
            out.push_back(rev_it->second);
            cur = "";
        }
    }
    
    return out;
}
