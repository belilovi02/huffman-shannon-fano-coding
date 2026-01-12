#include "shannon_fano.h"
#include <algorithm>
#include <cmath>
#include <map>
#include <string>

using namespace std;

// struktura za cuvanje simbola sa id-om i vjerojatnoscu
struct Sym { 
    int id; 
    double p; 
};

// ovjde imamo rekurzivnu funkciju koja gradi Shannon-Fano kod
// dijeli listu simbola na dva dijela sa priblizno jednakim sumama vjerojatnosti
void buildSF(vector<Sym>& items, std::map<int,std::string>& codes, std::string prefix){
    // provjerava da li je lista prazna, ako je, yavrsi
    if (items.empty()) return;
    
    // ao je samo jedan simbol u listi, dodjeli mu kod
    if (items.size() == 1) {
        if (prefix.empty()) {
            codes[items[0].id] = "0";
        } else {
            codes[items[0].id] = prefix;
        }
        return;
    }
    
    // ovdje racunamo ukupnu vjerojatnost
    double total = 0.0;
    for (int i = 0; i < (int)items.size(); ++i) {
        total = total + items[i].p;
    }
    
    // trazimo najbolju poziciju za podjelu (gdje su sume lijevog i desnog dijela najslicnije)
    double acc = 0.0;
    int split = 0;
    double bestDiff = 1e9;
    for (int i = 0; i < (int)items.size(); ++i) {
        acc = acc + items[i].p;
        double left_sum = acc;
        double right_sum = total - acc;
        double diff = left_sum - right_sum;
        if (diff < 0.0) diff = -diff;
        
        if (diff < bestDiff) {
            bestDiff = diff;
            split = i;
        }
    }
    
    // mapravit simbola za lijevu i desnu stranu podjele
    vector<Sym> left;
    vector<Sym> right;
    
    for (int i = 0; i <= split && i < (int)items.size(); ++i) {
        left.push_back(items[i]);
    }
    for (int i = split + 1; i < (int)items.size(); ++i) {
        right.push_back(items[i]);
    }
    
    // sada rekurzivno gradi kodove: dodaj "0" za lijevu stranu, "1" za desnu
    buildSF(left, codes, prefix + "0");
    buildSF(right, codes, prefix + "1");
}

// Glavna funkcija koja kreira Shannon-Fano kod
map<int,string> shannon_fano_encode(const vector<double>& probs){
    // Kreiraj listu simbola sa njihovim vjerojatnostima
    vector<Sym> items;
    for (int i = 0; i < (int)probs.size(); ++i) {
        Sym s;
        s.id = i;
        s.p = probs[i];
        items.push_back(s);
    }
    
    // Sortiraj simbole po vjerojatnosti opadajuce
    for (int i = 0; i < (int)items.size(); ++i) {
        for (int j = i + 1; j < (int)items.size(); ++j) {
            if (items[i].p < items[j].p) {
                Sym temp = items[i];
                items[i] = items[j];
                items[j] = temp;
            }
        }
    }
    
    // Gradi kodove pocevsi sa praznim prefiksom
    map<int,string> codes;
    buildSF(items, codes, "");
    
    return codes;
}
