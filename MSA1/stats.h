#pragma once
#include <vector>
#include <string>
#include <map>

using namespace std;

double entropy(const vector<double>& probs);
double average_length(const vector<double>& probs, const map<int,string>& codes);
bool kraft_check(const map<int,string>& codes);

struct StatsResult{ double H; double L; double efficiency; double redundancy; };

StatsResult compute_stats(const vector<double>& probs, const map<int,string>& codes);
