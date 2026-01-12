#pragma once
#include <vector>
#include <map>
#include <string>
#include <unordered_map>

using namespace std;

// Funkcija koja kodira simbole koristeci standardni Huffmanov algoritam
map<int,string> huffman_encode(const vector<double>& probs);

// Funkcija koja kodira simbole koristeci skraceni Huffmanov algoritam
map<int,string> huffman_encode_short(const vector<double>& probs);
