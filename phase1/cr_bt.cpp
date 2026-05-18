#include <iostream>
#include <fstream>
#include <cstring>
using namespace std;

char R[4], IR[4];
int IC;
bool C;
char mem[100][4];
char buffer[40];

void init(){
    IC = 0; C = false;
    memset(R, 0, 4);
    memset(IR, 0, 4);
    for(int i = 0; i < 100; i++) for(int j = 0; j < 4; j++) mem[i][j] = '-';
    for(int i = 0; i < 40; i++) buffer[i] = '-';
}

void read(ifstream &fin){
    string data;
    getline(fin, data);
    int loc = (IR[2] - '0') * 10 + (IR[3] - '0');
    int i = 0, m = 0;
    while(i < (int)data.length()){
        if(i % 4 == 0 && m != 0) loc++;
        mem[loc][m % 4] = data[i];
        i++; m++;
    }
}

void write(ofstream &fout){
    int loc = (IR[2] - '0') * 10 + (IR[3] - '0');
    string data = "";
    for(int i = loc; i < loc + 10; i++){
        for(int j = 0; j < 4; j++){
            if(mem[i][j] != '-') data += mem[i][j];
            else data += ' ';
        }
    }
    while(data.back() == ' ') data.pop_back();
    fout << data << "\n";
}

void executeprog(ifstream &fin, ofstream &fout){
    while(true){
        for(int i = 0; i < 4; i++) IR[i] = mem[IC][i];
        string opcode = "";
        opcode += IR[0]; opcode += IR[1];
        string temp;
        int addr;

        if(IR[0] == 'H') break;

        if(opcode == "GD"){
            IC++;
            read(fin);
        }
        else if(opcode == "PD"){
            IC++;
            write(fout);
        }
        else if(opcode == "LR"){
            IC++;
            temp = ""; temp += IR[2]; temp += IR[3];
            addr = stoi(temp);
            for(int i = 0; i < 4; i++) R[i] = mem[addr][i];
        }
        else if(opcode == "SR"){
            IC++;
            temp = ""; temp += IR[2]; temp += IR[3];
            addr = stoi(temp);
            for(int i = 0; i < 4; i++) mem[addr][i] = R[i];
        }
        else if(opcode == "CR"){
            IC++;
            temp = ""; temp += IR[2]; temp += IR[3];
            addr = stoi(temp);
            C = true;
            for(int i = 0; i < 4; i++){
                if(R[i] != mem[addr][i]){ C = false; break; }
            }
            cout << "CR: Compared R with mem[" << addr << "] -> C = " << (C ? "true" : "false") << endl;
        }
        else if(opcode == "BT"){
            if(C){
                temp = ""; temp += IR[2]; temp += IR[3];
                addr = stoi(temp);
                IC = addr;
                cout << "BT: C is true, branching to IC = " << addr << endl;
            }
            else{
                IC++;
                cout << "BT: C is false, continuing to IC = " << IC << endl;
            }
        }
        else IC++;
    }
}

void load(){
    string inputfile, outputfile;
    cout << "Enter input file name: ";
    cin >> inputfile;
    cout << "Enter output file name: ";
    cin >> outputfile;

    ifstream fin(inputfile);
    ofstream fout(outputfile);

    string line, word;
    int lineptr = 0, instcnt = 0;

    while(getline(fin, line)){
        if(line.length() > 4) word = line.substr(0, 4);
        else word = line;

        if(word == "$AMJ"){
            lineptr = 0; instcnt = 0;
            init();
        }
        else if(word == "$DTA") executeprog(fin, fout);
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
    fout.close();
}

int main(){
    load();
    return 0;
}
