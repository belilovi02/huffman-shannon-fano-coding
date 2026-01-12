#include "stats.h"
#include <cmath>
#include <map>

using namespace std;

double entropy(const vector<double>& probs){
    double H = 0.0;
    for (int i = 0; i < (int)probs.size(); ++i) {
        double p = probs[i];
        if (p > 0.0) {
            H = H - p * log2(p);
        }
    }
    return H;
}

double average_length(const vector<double>& probs, const map<int,string>& codes){
    double L = 0.0;
    for (int i = 0; i < (int)probs.size(); ++i) {
        string code = "";
        auto it = codes.find(i);
        if (it != codes.end()) code = it->second;
        if (!code.empty()) {
            L = L + probs[i] * (double)code.size();
        }
    }
    return L;
}

bool kraft_check(const map<int,string>& codes){
    double sum = 0.0;
    for (auto it = codes.begin(); it != codes.end(); ++it) {
        string code = it->second;
        int len = (int)code.size();
        double add = pow(2.0, -len);
        sum = sum + add;
    }
    if (sum <= 1.0 + 1e-12) return true;
    return false;
}

StatsResult compute_stats(const vector<double>& probs, const map<int,string>& codes){
    StatsResult r;
    r.H = entropy(probs);
    r.L = average_length(probs, codes);
    if (r.L > 0.0) r.efficiency = r.H / r.L; else r.efficiency = 0.0;
    r.redundancy = 1.0 - r.efficiency;
    return r;
}
