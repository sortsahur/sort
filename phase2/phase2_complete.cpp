#include <iostream>
#include <fstream>
#include <cstring>
#include <cstdlib>
#include <ctime>
#include <vector>
#include <algorithm>
using namespace std;

char R[4], IR[4];
int IC;
bool C;
int SI, TI, PI;
char mem[300][4];
char buffer[40];
char PTR[4];

int numinstr;
int TLC, TTL, LLC, TLL;
int gdcall, srcall;
int framevpf;
vector<int> framenums;
int frameidx;
int pagenum;
int pgtableloc;
int pagetableAT;
int LLE, OOD;

struct PCB{
    int pid;
    int TTL;
    int TLL;
    int completiontime;
    int linesprinted;
    string currentstat;
};

PCB pro;

int allocate(){
    int n = framenums[frameidx];
    frameidx++;
    return n;
}

void init(ofstream &fout){
    IC = 0; C = false;
    SI = 0; TI = 0; PI = 0;
    TLC = 0; LLC = 0;
    pagenum = 49;
    numinstr = 0;
    LLE = 0; OOD = 0;
    gdcall = 0; srcall = 0;
    framevpf = 0; frameidx = 0;

    memset(R, 0, 4);
    memset(IR, 0, 4);

    framenums.clear();
    for(int i = 0; i < 30; i++) framenums.push_back(i);
    srand(time(0));
    random_shuffle(framenums.begin(), framenums.end());

    int temp = allocate();
    pgtableloc = temp * 10;
    string frame;
    if(temp < 10) frame = "00" + to_string(temp) + "0";
    else frame = "0" + to_string(temp) + "0";
    PTR[0] = frame[0]; PTR[1] = frame[1]; PTR[2] = frame[2]; PTR[3] = frame[3];

    for(int i = 0; i < 300; i++) for(int j = 0; j < 4; j++) mem[i][j] = '-';
    for(int i = 0; i < 40; i++) buffer[i] = '-';
}

void terminate(string message, ifstream &fin, ofstream &fout);
void mastermode(ifstream &fin, ofstream &fout);

int addresstranslate(string va, ifstream &fin, ofstream &fout){
    int VA = 0;
    try{ VA = stoi(va); }
    catch(...){ PI = 2; mastermode(fin, fout); }

    string pageTable = "";
    pageTable += PTR[0]; pageTable += PTR[1]; pageTable += PTR[2]; pageTable += PTR[3];
    int ptrval = stoi(pageTable);
    int pte = ptrval + (VA / 10);
    pagetableAT = pte;

    if(mem[pte][0] != 'P'){
        PI = 3;
        mastermode(fin, fout);
        if(PI != 3){
            int RA = framevpf * 10 + VA % 10;
            return RA;
        }
        else return -1;
    }
    else{
        string temp = ""; temp += mem[pte][2]; temp += mem[pte][3];
        int framenum = stoi(temp);
        int RA = (framenum * 10) + (VA % 10);
        srcall = 0;
        return RA;
    }
}

void readfn(ifstream &fin, ofstream &fout){
    string data;
    getline(fin, data);
    while(data.length() > 0 && (data.back() == '\r' || data.back() == ' ')) data.pop_back();

    string subdata;
    if(data.length() > 4) subdata = data.substr(0, 4);
    else subdata = data;

    if(subdata == "$END"){
        OOD = 1;
        terminate("Out of data", fin, fout);
    }
    else{
        string temp2 = ""; temp2 += IR[2]; temp2 += IR[3];
        gdcall = 1;
        int block = addresstranslate(temp2, fin, fout);
        int arraycnt = 0, memcnt = 0;
        while(arraycnt != (int)data.length()){
            if(memcnt % 4 == 0 && memcnt != 0) block++;
            mem[block][memcnt % 4] = data[arraycnt];
            arraycnt++; memcnt++;
        }
    }
}

void writefn(ifstream &fin, ofstream &fout){
    LLC++;
    pro.linesprinted = LLC;
    if(LLC > TLL){
        LLE = 1;
        terminate("Line Limit Exceeded", fin, fout);
    }
    else{
        string temp = ""; temp += IR[2]; temp += IR[3];
        int block = addresstranslate(temp, fin, fout);
        if(block != -1 && OOD != 1){
            string data = "";
            for(int i = block; i < block + 10; i++){
                for(int j = 0; j < 4; j++){
                    if(mem[i][j] != '-') data += mem[i][j];
                    else data += ' ';
                }
                if(mem[i][3] == '-') data += ' ';
            }
            fout << data << "\n";
        }
    }
}

void terminate(string message, ifstream &fin, ofstream &fout){
    string IRcontent = ""; IRcontent += IR[0]; IRcontent += IR[1]; IRcontent += IR[2]; IRcontent += IR[3];
    string ICcontent = to_string(IC);
    string temp = "SI : " + to_string(SI) + "  PI : " + to_string(PI) + "  TI : " + to_string(TI) + "   IR : " + IRcontent + "   IC : " + ICcontent;

    if(OOD == 1){
        fout << message << "\n" << temp << "\n\n\n";
        IC = numinstr;
    }
    else if(LLE == 1 || PI != 0 || TI == 2){
        fout << message << "\n" << temp << "\n\n\n";
        string card, subcard;
        do{
            getline(fin, card);
            if(card.length() > 4) subcard = card.substr(0, 4);
            else subcard = card;
            IC = numinstr;
        } while(subcard != "$END");
    }
    else fout << message << "\n" << temp << "\n\n\n";

    cout << "===========PCB===========" << endl;
    cout << "Process ID : " << pro.pid << endl;
    cout << "Total Time Limit : " << pro.TTL << endl;
    cout << "Total Line Limit : " << pro.TLL << endl;
    cout << "Time Given : " << pro.completiontime << endl;
    cout << "Lines Printed : " << pro.linesprinted << endl;
    cout << "Current Status : " << pro.currentstat << endl << endl;
}

void mastermode(ifstream &fin, ofstream &fout){
    if(TLC >= TTL) TI = 2;
    if(TI == 0 && SI == 1){ SI = 0; readfn(fin, fout); }
    else if(TI == 0 && SI == 2){ SI = 0; writefn(fin, fout); }
    else if(TI == 0 && SI == 3) terminate("Process exited with status 0", fin, fout);
    else if(TI == 2 && SI == 1) terminate("Time Limit Exceeded", fin, fout);
    else if(TI == 2 && SI == 2){ writefn(fin, fout); terminate("Time Limit Exceeded", fin, fout); }
    else if(TI == 2 && SI == 3) terminate("Process exited with status 0", fin, fout);
    else if(TI == 0 && PI == 1) terminate("Opcode Error", fin, fout);
    else if(TI == 0 && PI == 2) terminate("Operand Error", fin, fout);
    else if(TI == 0 && PI == 3){
        if(gdcall == 1 || srcall == 1){
            int who = (gdcall == 1) ? 0 : 1;
            gdcall = 0; srcall = 0;
            int frametofill = allocate();
            string idk = to_string(frametofill);
            if(frametofill < 10) idk = "0" + idk;
            mem[pagetableAT][0] = 'P';
            mem[pagetableAT][1] = (char)pagenum;
            pagenum++;
            mem[pagetableAT][2] = idk[0];
            mem[pagetableAT][3] = idk[1];
            framevpf = frametofill;
            TLC++;
            PI = 0;
        }
        else terminate("Invalid Page Fault", fin, fout);
    }
    else if(TI == 2 && PI == 1) terminate("Time Limit Exceeded\nOpcode Error", fin, fout);
    else if(TI == 2 && PI == 2) terminate("Time Limit Exceeded\nOperand Error", fin, fout);
    else if(TI == 2 && PI == 3) terminate("Time Limit Exceeded\nInvalid Page Fault", fin, fout);
}

void executeprog(ifstream &fin, ofstream &fout){
    int addr, RA;
    string temp;
    try{
        while(IC != numinstr){
            pro.completiontime = TLC;
            if(TLC >= TTL) TI = 2;

            temp = "";
            addr = 0;
            string temp2 = to_string(IC);
            RA = addresstranslate(temp2, fin, fout);

            for(int i = 0; i < 4; i++) IR[i] = mem[RA][i];

            string opcode = ""; opcode += IR[0]; opcode += IR[1];

            if(IR[0] == 'H'){
                IC++; SI = 3;
                mastermode(fin, fout);
                TLC++;
                break;
            }

            if(opcode == "GD"){
                IC++; SI = 1;
                mastermode(fin, fout);
                TLC++;
            }
            else if(opcode == "PD"){
                IC++; SI = 2;
                mastermode(fin, fout);
                TLC++;
            }
            else if(opcode == "LR"){
                IC++;
                temp = ""; temp += IR[2]; temp += IR[3];
                addr = stoi(temp);
                addr = addresstranslate(temp, fin, fout);
                for(int i = 0; i < 4; i++) R[i] = mem[addr][i];
                TLC++;
            }
            else if(opcode == "SR"){
                IC++;
                temp = ""; temp += IR[2]; temp += IR[3];
                addr = stoi(temp);
                srcall = 1;
                addr = addresstranslate(temp, fin, fout);
                for(int i = 0; i < 4; i++) mem[addr][i] = R[i];
                TLC++;
            }
            else if(opcode == "CR"){
                IC++;
                temp = ""; temp += IR[2]; temp += IR[3];
                addr = stoi(temp);
                addr = addresstranslate(temp, fin, fout);
                C = true;
                for(int i = 0; i < 4; i++){
                    if(R[i] != mem[addr][i]){ C = false; break; }
                }
                TLC++;
            }
            else if(opcode == "BT"){
                if(C){
                    temp = ""; temp += IR[2]; temp += IR[3];
                    addr = stoi(temp);
                    IC = addr;
                }
                else IC++;
                TLC++;
            }
            else{
                PI = 1;
                mastermode(fin, fout);
            }
        }
    }
    catch(exception &e){
        cout << e.what() << endl;
    }
}

void displaymem(){
    for(int i = 0; i < 300; i++){
        if(i % 10 == 0 && i != 0)
            cout << "-----------------------------------------------------------------" << endl;
        cout << i << "\t" << mem[i][0] << mem[i][1] << mem[i][2] << mem[i][3] << endl;
    }
    cout << endl;
    cout << "===========PCB===========" << endl;
    cout << "Process ID : " << pro.pid << endl;
    cout << "Total Time Limit : " << pro.TTL << endl;
    cout << "Total Line Limit : " << pro.TLL << endl;
    cout << "Time Given : " << pro.completiontime << endl;
    cout << "Lines Printed : " << pro.linesprinted << endl;
    cout << "Current Status : " << pro.currentstat << endl << endl;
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
    int frametofill;

    while(getline(fin, line)){
        while(line.length() > 0 && (line.back() == '\r' || line.back() == ' ')) line.pop_back();

        if(line.length() > 4) word = line.substr(0, 4);
        else word = line;

        if(word == "$AMJ"){
            lineptr = 0; instcnt = 0;
            numinstr = stoi(line.substr(8, 4));
            pro.pid = stoi(line.substr(4, 4));
            TTL = stoi(line.substr(8, 4));
            pro.TTL = TTL;
            TLL = stoi(line.substr(12));
            pro.TLL = TLL;
            init(fout);
        }
        else if(word == "$DTA"){ pro.currentstat = "EXECUTE"; executeprog(fin, fout); }
        else if(word == "$END"){ pro.currentstat = "FINISHED"; displaymem(); continue; }
        else{
            pro.currentstat = "FETCH";
            instcnt = 0;

            for(int i = 0; i < (int)line.length(); i++) buffer[i] = line[i];

            frametofill = allocate();
            string idk = to_string(frametofill);
            if(frametofill < 10) idk = "0" + idk;
            mem[pgtableloc][0] = 'P';
            mem[pgtableloc][1] = (char)pagenum;
            pagenum++;
            mem[pgtableloc][2] = idk[0];
            mem[pgtableloc][3] = idk[1];
            pgtableloc++;
            lineptr = frametofill * 10;

            for(int i = 0; i < (int)line.length(); i++){
                if(instcnt != 0 && instcnt % 4 == 0){
                    lineptr++;
                    numinstr++;
                }
                if(line[i] == 'H'){
                    mem[lineptr][instcnt % 4] = buffer[i];
                    numinstr++;
                    instcnt = ((instcnt / 4) + 1) * 4;
                }
                else{
                    mem[lineptr][instcnt % 4] = buffer[i];
                    instcnt++;
                    if(i == (int)line.length() - 1) numinstr++;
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
