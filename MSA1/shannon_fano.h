#pragma once
#include <vector>
#include <map>
#include <string>

using namespace std;

// Funkcija koja kodira simbole koristeci Shannon-Fano algoritam
map<int,string> shannon_fano_encode(const vector<double>& probs);
