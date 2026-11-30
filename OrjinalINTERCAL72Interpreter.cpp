#include <iostream>
#include <sstream>
#include <fstream>
#include <bitset>
#include <algorithm>
#include <map>
#include <stdint.h>
#include <windows.h>
#include <vector>
using namespace std;
void WaitExit() {
	Sleep(3500);
	exit(0);
}
bool sayilardanOlusuyorMu(string s) {
	bool val = true;
	string sayilar = "1234567890";
	for (char c : s) {
		if (sayilar.find(c) != string::npos) {
			continue;
		} else val = false;
	} return val;
}
int main() {
	vector<int> cagriyigini;
	map<string,int> ornek;
	cout << "Enter a .ick file to run it on The Original INTERCAL (1972) Interpreter: (note: This is not fully INTERCAL Interpreter)" << endl;
	string f;
	getline(cin,f);
	ifstream oku(f);
	if (!oku.is_open()) {
		cout << "Error: File could not open." << endl;
		WaitExit();
	} else if (oku.is_open() && f.substr(f.size()-4) != ".ick") {
		cout << "Error: File's extension is not .ick" << endl;
		WaitExit();
	} map<string,int> intdegiskenler;
	map<string,vector<int>> strdegiskenler;
	map<string,int> etiketler;
	vector<int> etiketyigini;
	vector<string> etiketadiyigini;
	map<string,string> unutulanlar;
	map<string,vector<int>> stryedekler;
	map<string,int> intyedekler;
	stringstream fr;
	fr << oku.rdbuf();
	string kod = fr.str();
	vector<int> karaliste;
	int pleasesayisi = 0;
	int satirsayisi = 0;
	string sayilar = "0123456789";
	stringstream ss(kod);
	string i;
	vector<string> kodlar;
	while (getline(ss,i,'\n')) {
		if (i.find("PLEASE") != string::npos) pleasesayisi++;
		satirsayisi++;
		kodlar.push_back(i);
	} double oran = double(pleasesayisi) / double(satirsayisi);
	if (oran < 0.20) {
		cout << "[ERROR] PROGRAMMER IS INSUFFICIENTLY POLITE" << endl;
		WaitExit();
	} else if (oran > double(1.0 / 3)+0.00001) {
		cout << "[ERROR] PROGRAMMER IS OVERLY POLITE" << endl;
		WaitExit();
	} if (kodlar.back() != "DO GIVE UP" && kodlar.back() != "PLEASE DO GIVE UP") {
		cout << "[ERROR] PROGRAMMER HAS GOTTEN LOST" << endl;
		WaitExit();
	}
	int pc = 0;
	for (int u = 0; u < kodlar.size(); u++) {
		if (kodlar[u][0] == '(' && kodlar[u].find(')') != string::npos) {
			string etiket = kodlar[u].substr(kodlar[u].find('(')+1, kodlar[u].find(')')-1);
			if (sayilardanOlusuyorMu(etiket)) {
				string buffer = "(" + etiket + ")";
				etiketler[buffer] = u;
				etiketyigini.push_back(u);
				etiketadiyigini.push_back(buffer);
			}
		}
	}
	while (pc < kodlar.size()) {
		string s = kodlar[pc];
		if (count(karaliste.begin(),karaliste.end(),pc) == 0) {
			if (s.find("DO .") != string::npos) {
				string degisken = s.substr(s.find('.'));
				degisken = degisken.substr(0,degisken.find(' '));
				if (unutulanlar.count(degisken) == 0) {
					if (sayilardanOlusuyorMu(degisken.substr(1))) {
						degisken = degisken.substr(0, degisken.find(' '));
						string val = s.substr(s.find("<- #")+4);
						intdegiskenler[degisken] = stoi(val);
					}
				}
			} if (s.find("DO READ OUT .") != string::npos) {
				string degisken = s.substr(s.find('.'));
				int deger = intdegiskenler[degisken];
				int bolu3 = deger / 10;
				int mod3 = (deger % 10) % 5;
				int bolu4 = (deger % 10) / 5;
				for (int j = 0; j < bolu3; j++) cout << 'X';
				for (int j = 0; j < bolu4; j++) cout << 'V';
				for (int j = 0; j < mod3; j++) cout << 'I';
				cout << endl;
			} if (s.find("DO ,") != string::npos) {
				string degisken = s.substr(s.find(','));
				degisken = degisken.substr(0, degisken.find(' '));
				if (unutulanlar.count(degisken) == 0) {
					if (s.find("SUB #") != string::npos) {
						string kisim = s.substr(s.find('#')+1);
						kisim = kisim.substr(0, kisim.find(' '));
						int intkisim = stoi(kisim);
						string sayi = s.substr(s.find("<- #")+4);
						int sayiint = stoi(sayi);
						intkisim--;
						strdegiskenler[degisken][intkisim] = sayiint;
					}
					else {
						if (sayilardanOlusuyorMu(degisken.substr(1))) {
							string val = s.substr(s.find("<- #")+4);
							int stoiv = stoi(val);
							for (int j = 0; j < stoiv; j++) strdegiskenler[degisken].push_back(0);
						}
					}
				}
			} if (s.find("DO READ OUT ,") != string::npos) {
				string degisken = s.substr(s.find(','));
				for (int j = 0; j < strdegiskenler[degisken].size(); j++) {
					int deger = strdegiskenler[degisken][j];
					int bolu = deger / 10;
					int mod = (deger % 10) % 5;
					int bolu2 = (deger % 10) / 5;
					for (int jj = 0; jj < bolu; jj++) cout << 'X';
					for (int jj = 0; jj < bolu2; jj++) cout << 'V';
					for (int jj = 0; jj < mod; jj++) cout << 'I';
					cout << endl;
				}
			} if (s.find("DO WRITE IN .") != string::npos) {
				string degisken = s.substr(s.find('.'));
				if (unutulanlar.count(degisken) == 0) {
					string girdi;
					getline(cin, girdi);
					string buffer = "";
					stringstream bol(girdi);
					string a;
					while (bol >> a) {
						if (a == "ZERO") buffer += "0";
						else if (a == "ONE") buffer += "1";
						else if (a == "TWO") buffer += "2";
						else if (a == "THREE") buffer += "3";
						else if (a == "FOUR") buffer += "4";
						else if (a == "FIVE") buffer += "5";
						else if (a == "SIX") buffer += "6";
						else if (a == "SEVEN") buffer += "7";
						else if (a == "EIGHT") buffer += "8";
						else if (a == "NINE") buffer += "9";
					} int sayi = stoi(buffer);
					intdegiskenler[degisken] = sayi;
				}
			} if (s.find("DO ABSTAIN FROM (") != string::npos) {
				string etiket = s.substr(s.find("FROM (")+5);
				if (count(etiketadiyigini.begin(),etiketadiyigini.end(),etiket) == 1) karaliste.push_back(etiketler[etiket]);
			} if (s.find("DO REINSTATE FROM (") != string::npos) {
				string etiket = s.substr(s.find("FROM (")+5);
				int aranan = etiketler[etiket];
				int index = find(karaliste.begin(), karaliste.end(), aranan) - karaliste.begin();
				if (count(etiketadiyigini.begin(),etiketadiyigini.end(),etiket) == 1) karaliste.erase(index + karaliste.begin());
			} if (s.find("DO IGNORE .") != string::npos) {
				string degisken = s.substr(s.find('.'));
				unutulanlar[degisken] = degisken;
			} if (s.find("DO REMEMBER .") != string::npos) {
				string degisken = s.substr(s.find('.'));
				unutulanlar.erase(degisken);
			} if (s.find("DO IGNORE ,") != string::npos) {
				string degisken = s.substr(s.find(','));
				unutulanlar[degisken] = degisken;
			} if (s.find("DO REMEMBER ,") != string::npos) {
				string degisken = s.substr(s.find(','));
				unutulanlar.erase(degisken);
			} if (s.find("DO (") != string::npos) {
				string etiket = s.substr(s.find("DO (")+3);
				etiket = etiket.substr(0,etiket.find(')')+1);
				if (s.substr(s.find(')')+2) == "NEXT") {
					if (count(etiketadiyigini.begin(),etiketadiyigini.end(),etiket) == 1) { pc = etiketler[etiket]; pc -= 1; }
					cagriyigini.push_back(pc);
				}
			} if (s.find("DO STASH .") != string::npos) {
				string degisken = s.substr(s.find('.'));
				intyedekler[degisken] = intdegiskenler[degisken];
			} if (s.find("DO RETRIEVE .") != string::npos) {
				string degisken = s.substr(s.find('.'));
				intdegiskenler[degisken] = intyedekler[degisken];
			} if (s.find("DO STASH ,") != string::npos) {
				string degisken = s.substr(s.find(','));
				stryedekler[degisken] = strdegiskenler[degisken];
			} if (s.find("DO RETRIEVE ,") != string::npos) {
				string degisken = s.substr(s.find(','));
				strdegiskenler[degisken] = stryedekler[degisken];
			} if (s == "DO RESUME" || s == "PLEASE DO RESUME") {
				if (!cagriyigini.empty()) { pc = cagriyigini.back(); pc--;  cagriyigini.pop_back(); }
			} if (s.find("DO FORGET #") != string::npos) {
				string sayi = s.substr(s.find('#')+1);
				int intversiyon = stoi(sayi);
				for (int j = 0; j < intversiyon; j++) {
					if (!cagriyigini.empty()) cagriyigini.pop_back();
				}
			} if (s.find("DO FORGET .") != string::npos) {
				string degisken = s.substr(s.find('.'));
				int deger = intdegiskenler[degisken];
				for (int j = 0; j < deger; j++) {
					if (!cagriyigini.empty()) cagriyigini.pop_back();
				}
			}
		}
		pc++;
	} WaitExit();
}
