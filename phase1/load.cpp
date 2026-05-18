#include <iostream>
#include <fstream>
#include <cstring>
using namespace std;

char mem[100][4];
char buffer[40];
char IR[4];

void init(){
    for(int i = 0; i < 100; i++) for(int j = 0; j < 4; j++) mem[i][j] = '-';
    for(int i = 0; i < 40; i++) buffer[i] = '-';
}

void displaymem(){
    for(int i = 0; i < 100; i++){
        if(i % 10 == 0 && i != 0)
            cout << "-----------------------------------------------------------------" << endl;
        cout << i << "\t" << mem[i][0] << mem[i][1] << mem[i][2] << mem[i][3] << endl;
    }
    cout << endl;
}

void load(){
    string inputfile;
    cout << "Enter input file name: ";
    cin >> inputfile;

    ifstream fin(inputfile);
    string line, word;
    int lineptr = 0, instcnt = 0;

    while(getline(fin, line)){
        if(line.length() > 4) word = line.substr(0, 4);
        else word = line;

        if(word == "$AMJ"){
            lineptr = 0; instcnt = 0;
            init();
            cout << "Job card found. Memory initialized." << endl;
        }
        else if(word == "$DTA"){
            cout << "Data card found. Loading complete." << endl;
            displaymem();
            break;
        }
        else if(word == "$END") continue;
        else{
            int len = line.length();
            while(len > 0 && (line[len-1] == ' ' || line[len-1] == '\r')) len--;
            line = line.substr(0, len);

            for(int i = 0; i < (int)line.length(); i++) buffer[i] = line[i];

            for(int i = 0; i < (int)line.length(); i++){
                if(instcnt != 0 && instcnt % 4 == 0) lineptr++;
                if(line[i] == 'H'){
                    mem[lineptr][0] = 'H';
                    instcnt = ((instcnt / 4) + 1) * 4;
                }
                else{
                    mem[lineptr][instcnt % 4] = buffer[i];
                    instcnt++;
                }
            }

            for(int i = 0; i < 40; i++) buffer[i] = '-';
        }
    }

    fin.close();
}

int main(){
    load();
    return 0;
}
