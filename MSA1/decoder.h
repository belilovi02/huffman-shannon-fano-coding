#pragma once
#include <vector>
#include <map>
#include <string>

using namespace std;

// Funkcija koja kodira niz simbola u binarni string koristeci date kodne rijeci
string encode_sequence(const vector<int>& seq, const map<int,string>& codes);

// Funkcija koja dekodira binarni string u niz simbola koristeci date kodne rijeci
vector<int> decode_by_codes(const string& bits, const map<int,string>& codes);
