#include <iostream>
#include <fstream>
#include <cstring>
using namespace std;

char R[4], IR[4];
int IC;
bool C;
int SI;
char mem[100][4];
char buffer[40];

void init(){
    IC = 0;
    C = false;
    SI = 0;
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
    while(i < data.length()){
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

void terminate(ofstream &fout){
    fout << "\n\n";
}

void mastermode(ifstream &fin, ofstream &fout){
    switch(SI){
        case 1: read(fin); break;
        case 2: write(fout); break;
        case 3: terminate(fout); break;
    }
}

void executeprog(ifstream &fin, ofstream &fout){
    int addr;
    string temp;
    while(true){
        temp = "";
        addr = 0;
        for(int i = 0; i < 4; i++) IR[i] = mem[IC][i];

        string opcode = "";
        opcode += IR[0];
        opcode += IR[1];

        if(IR[0] == 'H'){
            SI = 3; IC++;
            mastermode(fin, fout);
            break;
        }

        if(opcode == "GD"){
            SI = 1; IC++;
            mastermode(fin, fout);
        }
        else if(opcode == "PD"){
            SI = 2; IC++;
            mastermode(fin, fout);
        }
        else if(opcode == "LR"){
            IC++;
            temp = "";
            temp += IR[2]; temp += IR[3];
            addr = stoi(temp);
            for(int i = 0; i < 4; i++) R[i] = mem[addr][i];
        }
        else if(opcode == "SR"){
            IC++;
            temp = "";
            temp += IR[2]; temp += IR[3];
            addr = stoi(temp);
            for(int i = 0; i < 4; i++) mem[addr][i] = R[i];
        }
        else if(opcode == "CR"){
            IC++;
            temp = "";
            temp += IR[2]; temp += IR[3];
            addr = stoi(temp);
            C = true;
            for(int i = 0; i < 4; i++){
                if(R[i] != mem[addr][i]){ C = false; break; }
            }
        }
        else if(opcode == "BT"){
            if(C){
                temp = "";
                temp += IR[2]; temp += IR[3];
                addr = stoi(temp);
                IC = addr;
            }
            else IC++;
        }
    }
}

void displaymem(){
    for(int i = 0; i < 100; i++){
        if(i % 10 == 0 && i != 0)
            cout << "-----------------------------------------------------------------" << endl;
        cout << i << "\t" << mem[i][0] << mem[i][1] << mem[i][2] << mem[i][3] << endl;
    }
    cout << endl << endl << endl;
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
        else if(word == "$END"){ displaymem(); continue; }
        else{
            int len = line.length();
            while(len > 0 && (line[len-1] == ' ' || line[len-1] == '\r')) len--;
            line = line.substr(0, len);
            char instructions[line.length()];
            for(int i = 0; i < line.length(); i++) instructions[i] = line[i];
            for(int i = 0; i < line.length(); i++) buffer[i] = instructions[i];

            for(int i = 0; i < line.length(); i++){
                if(instcnt != 0 && instcnt % 4 == 0) lineptr++;
                if(instructions[i] == 'H'){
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
