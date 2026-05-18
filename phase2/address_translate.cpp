#include <iostream>
#include <fstream>
#include <cstring>
#include <vector>
#include <algorithm>
#include <cstdlib>
#include <ctime>
using namespace std;

char mem[300][4];
char PTR[4];
char buffer[40];
vector<int> framenums;
int frameidx, pagenum, pgtableloc;

int allocate(){
    return framenums[frameidx++];
}

void init(){
    pagenum = 49; frameidx = 0;
    framenums.clear();
    for(int i = 0; i < 30; i++) framenums.push_back(i);
    srand(time(0));
    random_shuffle(framenums.begin(), framenums.end());
    int temp = allocate();
    pgtableloc = temp * 10;
    string frame = (temp < 10) ? "00" + to_string(temp) + "0" : "0" + to_string(temp) + "0";
    PTR[0] = frame[0]; PTR[1] = frame[1]; PTR[2] = frame[2]; PTR[3] = frame[3];
    cout << "PTR : " << PTR[0] << PTR[1] << PTR[2] << PTR[3] << endl;
    for(int i = 0; i < 300; i++) for(int j = 0; j < 4; j++) mem[i][j] = '-';
    for(int i = 0; i < 40; i++) buffer[i] = '-';
}

int addresstranslate(string va){
    int VA = stoi(va);
    string pt = ""; pt += PTR[0]; pt += PTR[1]; pt += PTR[2]; pt += PTR[3];
    int pte = stoi(pt) + (VA / 10);
    if(mem[pte][0] != 'P'){ cout << "Page fault at VA " << VA << endl; return -1; }
    string t = ""; t += mem[pte][2]; t += mem[pte][3];
    return (stoi(t) * 10) + (VA % 10);
}

void displaymem(){
    for(int i = 0; i < 300; i++){
        if(i % 10 == 0 && i != 0) cout << "---" << endl;
        cout << i << "\t" << mem[i][0] << mem[i][1] << mem[i][2] << mem[i][3] << endl;
    }
}

int main(){
    string inputfile;
    cout << "Enter input file name: ";
    cin >> inputfile;
    ifstream fin(inputfile);
    string line, word;
    int instcnt = 0, lineptr = 0;
    while(getline(fin, line)){
        while(line.length() > 0 && (line.back() == '\r' || line.back() == ' ')) line.pop_back();
        word = (line.length() > 4) ? line.substr(0, 4) : line;
        if(word == "$AMJ"){ instcnt = 0; init(); }
        else if(word == "$DTA"){ displaymem(); break; }
        else if(word == "$END") continue;
        else{
            instcnt = 0;
            for(int i = 0; i < (int)line.length(); i++) buffer[i] = line[i];
            int f = allocate();
            string idk = to_string(f); if(f < 10) idk = "0" + idk;
            mem[pgtableloc][0] = 'P'; mem[pgtableloc][1] = (char)pagenum++;
            mem[pgtableloc][2] = idk[0]; mem[pgtableloc][3] = idk[1]; pgtableloc++;
            lineptr = f * 10;
            for(int i = 0; i < (int)line.length(); i++){
                if(instcnt != 0 && instcnt % 4 == 0) lineptr++;
                if(line[i] == 'H'){ mem[lineptr][instcnt % 4] = 'H'; instcnt = ((instcnt/4)+1)*4; }
                else{ mem[lineptr][instcnt % 4] = buffer[i]; instcnt++; }
            }
            for(int i = 0; i < 40; i++) buffer[i] = '-';
        }
    }
    fin.close();
    cout << "\nTest: Enter VA (-1 to quit): ";
    int va;
    while(cin >> va && va != -1){
        int ra = addresstranslate(to_string(va));
        if(ra != -1) cout << "VA " << va << " -> RA " << ra << endl;
        cout << "Enter VA (-1 to quit): ";
    }
    return 0;
}
