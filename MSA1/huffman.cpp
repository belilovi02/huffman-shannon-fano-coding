#include "huffman.h"
#include <cmath>
#include <vector>
#include <map>
#include <string>

using namespace std;

// Struktura za cuvanje cvora u Huffmanovom stablu
// p - vjerojatnost, id - id simbola (-1 ako je unutarnji cvor)
// lijevo i desno su pokazivaci na lijevo i desno dijete
struct Node {
    double p;
    int id;
    Node* lijevo;
    Node* desno;
    
    Node(double p_) {
        p = p_;
        id = -1;
        lijevo = NULL;
        desno = NULL;
    }
    
    Node(double p_, int id_) {
        p = p_;
        id = id_;
        lijevo = NULL;
        desno = NULL;
    }
};

// Pomozna struktura za poredjenje cvora (za prioritetni red)
struct CmpNode {
    bool operator()(Node* a, Node* b) {
        return a->p > b->p;
    }
};

// Pronadi cvor sa najmanjom vjerojatnoscu iz liste
Node* findMin(vector<Node*>& nodes) {
    if (nodes.empty()) return NULL;
    
    int minIdx = 0;
    for (int i = 1; i < (int)nodes.size(); ++i) {
        if (nodes[i]->p < nodes[minIdx]->p) {
            minIdx = i;
        }
    }
    
    Node* temp = nodes[minIdx];
    nodes[minIdx] = nodes[(int)nodes.size() - 1];
    nodes.pop_back();
    return temp;
}

// ovjde je rekurzivna funkcija koja kreira kodove od Huffmanovog stabla
// gdje ide kroz stablo i dodjeljuje "0" za lijevu granu i "1" za desnu granu
void buildHuffmanCodes(Node* node, map<int,string>& codes, string prefix) {
    // Ako cvor ne postoji, zavrsi
    if (node == NULL) return;
    
    // Ako je list (simbol), dodjeli mu kod
    if (node->id != -1) {
        if (prefix.empty()) {
            codes[node->id] = "0";
        } else {
            codes[node->id] = prefix;
        }
        return;
    }
    
    // Ako nije list, idi u lijevo i desno dijete
    buildHuffmanCodes(node->lijevo, codes, prefix + "0");
    buildHuffmanCodes(node->desno, codes, prefix + "1");
}

// Glavna funkcija za Huffmanov algoritam
map<int,string> huffman_encode(const vector<double>& probs) {
    // Kreiraj cvorove za svaki simbol
    vector<Node*> nodes;
    for (int i = 0; i < (int)probs.size(); ++i) {
        Node* n = new Node(probs[i], i);
        nodes.push_back(n);
    }
    
    // Dok ne ostane samo jedan cvor (korijen), kombinuj dva najmanja cvora
    while (nodes.size() > 1) {
        // Pronadi dva cvora sa najmanjom vjerojatnoscu
        Node* left = findMin(nodes);
        Node* right = findMin(nodes);
        
        // Kreiraj novi cvor kao roditelj
        Node* parent = new Node(left->p + right->p);
        parent->lijevo = left;
        parent->desno = right;
        
        // Dodaj novi cvor nazad u listu
        nodes.push_back(parent);
    }
    
    // Pronadi korijen stabla
    Node* root = nodes[0];
    
    // gradi kodove od stabla
    map<int,string> codes;
    buildHuffmanCodes(root, codes, "");
    
    return codes;
}

// Skraceni Huffmanov algoritam -kombiniramo 3 cvora odjednom
map<int,string> huffman_encode_short(const vector<double>& probs) {
    // Kreiraj cvorove za svaki simbol
    vector<Node*> nodes;
    for (int i = 0; i < (int)probs.size(); ++i) {
        Node* n = new Node(probs[i], i);
        nodes.push_back(n);
    }
    
    // Dok ne ostane samo jedan cvor (korijen), kombinuj tri najmanja cvora
    while (nodes.size() > 1) {
        // Pronadi tri cvora sa najmanjom vjerojatnoscu (ili manje ako ostaje < 3)
        Node* first = findMin(nodes);
        Node* second = findMin(nodes);
        Node* third = NULL;
        
        // Ako ima jos cvorova, pronadi treci; inace ga nema
        if (!nodes.empty()) {
            third = findMin(nodes);
        }
        
        // Kreiraj novi cvor kao roditelj
        Node* parent = new Node(0.0);
        parent->p = first->p + second->p;
        parent->lijevo = first;
        parent->desno = second;
        
        // Ako postoji treci cvor, trebas ga negdje staviti
        // Koristimo desno dijete da drzi taj cvor privremeno
        if (third != NULL) {
            parent->p = parent->p + third->p;
            // Za ovostablo, trebamo 3 grane - koristimo struktura sa 2 grane
            // Kreiramo pomocni cvor da drzim trecu granu
            Node* temp = parent->desno;
            parent->desno = new Node(0.0);
            parent->desno->p = temp->p + third->p;
            parent->desno->lijevo = temp;
            parent->desno->desno = third;
        }
        
        // Dodaj novi cvor nazad u listu
        nodes.push_back(parent);
    }
    
    // Pronadi korijen stabla
    Node* root = nodes[0];
    
    // fradi kodove od stabla
    map<int,string> codes;
    buildHuffmanCodes(root, codes, "");
    
    return codes;
}
