#include <iostream>
#include <fstream>
#include <cstring>
using namespace std;

char R[4], IR[4];
int IC, SI, TI, PI;
bool C;
char mem[300][4];
int TLC, TTL, LLC, TLL;
int LLE, OOD;

struct PCB{
    int pid, TTL, TLL, completiontime, linesprinted;
    string currentstat;
};
PCB pro;

void terminate(string message, ifstream &fin, ofstream &fout){
    string ir = ""; ir += IR[0]; ir += IR[1]; ir += IR[2]; ir += IR[3];
    string info = "SI : " + to_string(SI) + "  PI : " + to_string(PI) + "  TI : " + to_string(TI) + "   IR : " + ir + "   IC : " + to_string(IC);
    if(OOD == 1){ fout << message << "\n" << info << "\n\n\n"; return; }
    if(LLE == 1 || PI != 0 || TI == 2){
        fout << message << "\n" << info << "\n\n\n";
        string card, sub;
        do{ getline(fin, card); sub = (card.length() > 4) ? card.substr(0,4) : card; } while(sub != "$END");
    }
    else fout << message << "\n" << info << "\n\n\n";
    cout << "==PCB== PID:" << pro.pid << " TTL:" << pro.TTL << " TLL:" << pro.TLL
         << " Time:" << pro.completiontime << " Lines:" << pro.linesprinted << endl;
}

void mastermode(ifstream &fin, ofstream &fout){
    if(TLC >= TTL) TI = 2;
    if(TI == 0 && SI == 3) terminate("Process exited with status 0", fin, fout);
    else if(TI == 2 && SI == 1) terminate("Time Limit Exceeded", fin, fout);
    else if(TI == 2 && SI == 3) terminate("Process exited with status 0", fin, fout);
    else if(TI == 0 && PI == 1) terminate("Opcode Error", fin, fout);
    else if(TI == 0 && PI == 2) terminate("Operand Error", fin, fout);
    else if(TI == 2 && PI == 1) terminate("Time Limit Exceeded\nOpcode Error", fin, fout);
    else if(TI == 2 && PI == 2) terminate("Time Limit Exceeded\nOperand Error", fin, fout);
}

int main(){
    cout << "Phase 2 Error Handling Demo" << endl;
    cout << "This module handles: Opcode Error (PI=1), Operand Error (PI=2)," << endl;
    cout << "Time Limit Exceeded (TI=2), Line Limit Exceeded, Out of Data" << endl;
    cout << "\nEnter input file name: ";
    string inf, outf;
    cin >> inf;
    cout << "Enter output file name: ";
    cin >> outf;

    ifstream fin(inf);
    ofstream fout(outf);

    SI = 0; TI = 0; PI = 1;
    TTL = 5; TLL = 1; TLC = 0;
    IR[0] = 'X'; IR[1] = 'Y'; IR[2] = '0'; IR[3] = '0';
    IC = 0;
    pro.pid = 1; pro.TTL = TTL; pro.TLL = TLL;
    pro.completiontime = 0; pro.linesprinted = 0;
    terminate("Opcode Error", fin, fout);

    TI = 2; PI = 0; SI = 1;
    IR[0] = 'G'; IR[1] = 'D'; IR[2] = '1'; IR[3] = '0';
    IC = 5;
    terminate("Time Limit Exceeded", fin, fout);

    fin.close(); fout.close();
    cout << "Errors written to " << outf << endl;
    return 0;
}
