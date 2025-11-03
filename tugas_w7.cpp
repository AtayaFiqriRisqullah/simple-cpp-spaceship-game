#include<iostream>
#include<string>
#include<vector>
#include<thread>
#include<cstdlib>
#include<chrono>
using namespace std;

bool you_win = false;
int highestLevel = 0;
int maxSpaceship = 5;
int score =     0;
float coins = 0;
float coinsTotal = 0;
int crewtotal = 0;
float mission_duration = 0;
struct spaceship{
    string name;
    int crew_count;
    int fuel_level;
    int hull_integrity;
    int maxFuel = 100;
    int maxHull = 100;
    int level = 1;
    bool needFuel = false;
    bool needRepair = false;
    bool failed = false;
};

void cekKebutuhan(vector<spaceship>& fleet){
    for(int i=0; i<fleet.size(); i++){
        if(fleet[i].fuel_level<=30){
            fleet[i].needFuel = true;
        }
        else{
            fleet[i].needFuel = false;
        }
        
        if(fleet[i].hull_integrity<=30){
            fleet[i].needRepair = true;
        }
        else{
            fleet[i].needRepair = false;
        }
        if(fleet[i].hull_integrity<=0||fleet[i].fuel_level<=0 ){
            fleet[i].failed = true;
        }
    }
    
}
void isiBensin(vector<spaceship>& fleet){
    int addFuel;
    int spaceshipChoose;
    char confirm = 'y';
    do{
        cout << "anda ingin mengisi bensin spaceship ke berapa?: "; 
        cin >> spaceshipChoose;
        if (cin.fail()) {
            cout << "Input tidak valid! Harap masukkan angka." << endl;
            cin.clear(); 
            cin.ignore(10000, '\n');
            this_thread::sleep_for(chrono::seconds(2));
            spaceshipChoose = -1;
            continue; 
        }
        if (spaceshipChoose<1 || spaceshipChoose>fleet.size()){
            cout << "spaceship yang anda masukkan tidak valid" << endl;
            this_thread::sleep_for(chrono::seconds(2));
        }
    }while(spaceshipChoose<1 || spaceshipChoose>fleet.size());
    if (confirm != 'n' && confirm != 'N'){
        if (fleet[spaceshipChoose-1].failed){
            cout << "anda memerlukan biaya 300 koin untuk perbaikan karena mesin spaceship telah gagal(fuel=0/hull=0)" << endl;
            cout << "apakah anda ingin memperbaiki kapal yang rusak?";
            cin >> confirm;
            if(confirm=='y' || confirm=='Y'){
                coins-=300;
                fleet[spaceshipChoose-1].failed = false;
                if (fleet[spaceshipChoose-1].fuel_level<30){
                    fleet[spaceshipChoose-1].fuel_level = 30;
                }
                if (fleet[spaceshipChoose-1].hull_integrity<30){
                    fleet[spaceshipChoose-1].hull_integrity = 30;
                }
                cout << fleet[spaceshipChoose-1].name << " | ";
                cout << "Fuel: " << fleet[spaceshipChoose-1].fuel_level << "%/" 
                << fleet[spaceshipChoose-1].maxFuel << "% | ";
                cout << "Hull: " << fleet[spaceshipChoose-1].hull_integrity << "%/" 
                << fleet[spaceshipChoose-1].maxHull << "%" << endl;
                cout << "\t#Need Fuel!!" << endl;
                cout << "\t#Need Repair!!" << endl << endl;
                cout << "anda telah memperbaiki kapal yang rusak!!" << endl;
                cout << "koin tersisa: " << coins;
                this_thread::sleep_for(chrono::seconds(4));
                return;
            }
        }
            cout << "berapa persen anda mengisi bensin? : "; 
            cin >> addFuel;
            if (cin.fail()) {
                cout << "Input tidak valid! Harap masukkan angka." << endl;
                cin.clear(); 
                cin.ignore(10000, '\n');
                this_thread::sleep_for(chrono::seconds(2));
                return; 
            }
        if (coins<addFuel/2.0){
            cout << "coin anda tidak cukup untuk mengisi bensin!";
            this_thread::sleep_for(chrono::seconds(2));
        }
        else if((fleet[spaceshipChoose-1].fuel_level+addFuel)>fleet[spaceshipChoose-1].maxFuel){
            cout << "fuel yang ingin anda isi melebihi batas penyimpanan fuel";
            cout << "batas fuel yang bisa anda isi: "
            << fleet[spaceshipChoose-1].maxFuel - fleet[spaceshipChoose-1].fuel_level << "%";
            this_thread::sleep_for(chrono::seconds(2));
            return;
        }
        else{
            fleet[spaceshipChoose-1].fuel_level += addFuel;
            coins -= addFuel/2.0;
            cout << "fuel spaceship anda telah terisi!!";
            cout << "koin tersisa: " << coins;
            this_thread::sleep_for(chrono::seconds(2));
        }
    }
}
void perbaiki(vector<spaceship>& fleet){
    int addRepair;
    int spaceshipChoose;
    char confirm = 'y';
    do{
        cout << "anda ingin memprebaiki mesin spaceship ke berapa? : "; 
        cin >> spaceshipChoose;

        if (cin.fail()) {
        cout << "Input tidak valid! Harap masukkan angka." << endl;
        cin.clear(); 
        cin.ignore(10000, '\n');
        this_thread::sleep_for(chrono::seconds(2));
        spaceshipChoose = -1;
        continue; 
        }
        if (spaceshipChoose<1 || spaceshipChoose>fleet.size()){
            cout << "spaceship yang anda masukkan tidak valid" << endl;
            this_thread::sleep_for(chrono::seconds(2));
        }
    }while(spaceshipChoose<1 || spaceshipChoose>fleet.size());
    if (confirm != 'n' && confirm != 'N'){
        if (fleet[spaceshipChoose-1].failed){
            cout << "anda memerlukan biaya 300 koin untuk perbaikan karena mesin spaceship telah gagal(fuel=0/hull=0)" << endl;
            cout << "apakah anda ingin memperbaiki kapal yang rusak?";
            cin >> confirm;
            if(confirm=='y' || confirm=='Y'){
                coins-=300;
                fleet[spaceshipChoose-1].failed = false;
                if (fleet[spaceshipChoose-1].fuel_level<30){
                    fleet[spaceshipChoose-1].fuel_level = 30;
                }
                if (fleet[spaceshipChoose-1].hull_integrity<30){
                    fleet[spaceshipChoose-1].hull_integrity = 30;
                }
                cout << fleet[spaceshipChoose-1].name << " | ";
                cout << "Fuel: " << fleet[spaceshipChoose-1].fuel_level << "%/" 
                     << fleet[spaceshipChoose-1].maxFuel << "% | ";
                cout << "Hull: " << fleet[spaceshipChoose-1].hull_integrity << "%/" 
                     << fleet[spaceshipChoose-1].maxHull << "%" << endl;
                cout << "\t#Need Fuel!!" << endl;
                cout << "\t#Need Repair!!" << endl << endl;
                cout << "anda telah memperbaiki kapal yang rusak!!" << endl;
                cout << "koin tersisa: " << coins;
                this_thread::sleep_for(chrono::seconds(4));
                return;
            }
        }
        else{
            cout << "berapa persen anda memperbaiki mesin spaceship? : "; 
            cin >> addRepair;
            if (cin.fail()) {
                cout << "Input tidak valid! Harap masukkan angka." << endl;
                cin.clear(); 
                cin.ignore(10000, '\n');
                this_thread::sleep_for(chrono::seconds(2));
                return; 
            }
            if (coins<addRepair){
                cout << "coin anda tidak cukup untuk memperbaiki mesin spaceship!";
                this_thread::sleep_for(chrono::seconds(2));
            }
            else if((fleet[spaceshipChoose-1].hull_integrity+addRepair)>fleet[spaceshipChoose-1].maxHull){
                cout << "mesin yang ingin anda perbaiki melebihi batas durability spaceship";
                cout << "batas durability spaceship yang bisa anda tambahkan: " 
                << fleet[spaceshipChoose-1].maxHull - fleet[spaceshipChoose-1].hull_integrity <<"%";
                this_thread::sleep_for(chrono::seconds(2));
                return;
            }
            else{
                fleet[spaceshipChoose-1].hull_integrity += addRepair;
                coins -= addRepair;
                cout << "spaceship berhasil diperbaiki!" << endl;
                cout << "koin tersisa: " << coins;
                this_thread::sleep_for(chrono::seconds(2));
            }
        }
    }
}
void status(vector<spaceship>& fleet){
    cout << "-fleet status-" << endl;
    for (int i=0;i<fleet.size();i++){
        cout << i+1 << ". ";
        cout << fleet[i].name << " | ";
        if (fleet[i].failed){
            cout << "[failed] | ";
            cout << endl;
            continue;
        }
        cout << "Crew: " << fleet[i].crew_count << " | ";
        cout << "Fuel: " << fleet[i].fuel_level << "%/" << fleet[i].maxFuel << "% | ";
        cout << "Hull: " << fleet[i].hull_integrity << "%/" << fleet[i].maxHull << "%" << endl;

        if (fleet[i].needFuel == true){
            cout << "\t#Need Fuel!!" << endl;
        }
        if (fleet[i].needRepair == true){
            cout << "\t#Need Repair!!" << endl;
        }
    }   
}
void newShip(vector<spaceship>& fleet){
    if (fleet.size() >= maxSpaceship) {
        cout << "Armada Anda sudah penuh! (Maks " << maxSpaceship << " kapal)" << endl;
        this_thread::sleep_for(chrono::seconds(2));
        return;
    }
    
    char konfirmasi;
    cout << "Anda akan menggunakan 500 koin untuk membeli spaceship baru (Biaya: 500), apakah anda yakin? (y/n): "; 
    cin >> konfirmasi;
    
    if ( (konfirmasi == 'y' || konfirmasi == 'Y') && coins >= 500 ){
        coins -= 500;
        
        spaceship newShip;
        cout << "selamat atas spaceship barunya:D" << endl;
        cout << "Nama: "; cin >> newShip.name;
        newShip.fuel_level = 100;
        newShip.hull_integrity = 100;
        newShip.failed = false;
        newShip.crew_count = 0;
        newShip.maxFuel = 100;
        newShip.maxHull = 100;
        newShip.level = 1;
        
        fleet.push_back(newShip); 
        
        cout << "Kapal berhasil ditambahkan!" << endl;
        cout << "koin tersisa: " << coins;
        this_thread::sleep_for(chrono::seconds(2));
    }
    else if (coins < 500) {
        cout << "Koin tidak cukup!" << endl;
        cout << "koin saat ini: " << coins;
        this_thread::sleep_for(chrono::seconds(2));
    }
}
void upgradeShip(vector<spaceship>& fleet){
    int spaceshipChoose;
    do {
        cout << "Spaceship berapa yang ingin anda upgrade? (1-" << fleet.size() << "): "; 
        cin >> spaceshipChoose;
        if (cin.fail()) {
            cout << "Input tidak valid! Harap masukkan angka." << endl;
            cin.clear(); 
            cin.ignore(10000, '\n');
            this_thread::sleep_for(chrono::seconds(2));
            spaceshipChoose = -1;
            continue; 
        }
        if (spaceshipChoose<1 || spaceshipChoose>fleet.size()){
            cout << "spaceship yang anda masukkan tidak valid" << endl;
            this_thread::sleep_for(chrono::seconds(2));
        }
    } while (spaceshipChoose < 1 || spaceshipChoose > fleet.size());

    cout << "Upgrade akan melipatgandakan kapasitas fuel dan ketahanan (+100%) dengan biaya 1.000 koin (y/n): ";
    char konfirmasi;
        cin >> konfirmasi;

    if ((konfirmasi == 'y' || konfirmasi == 'Y') && coins >= 1000) {
        coins -= 1000;
        fleet[spaceshipChoose-1].maxHull += 100;
        fleet[spaceshipChoose-1].maxFuel += 100;
        fleet[spaceshipChoose-1].level++; 
        cout << "Spaceship " << fleet[spaceshipChoose-1].name << " berhasil di-upgrade ke Lv. " << fleet[spaceshipChoose-1].level << "!";
        cout << "koin tersisa: " << coins;
        this_thread::sleep_for(chrono::seconds(2));
    } 
    else if (coins < 1000) {
        cout << "Koin tidak cukup!" << endl;
        cout << "koin saat ini: " << coins;
        this_thread::sleep_for(chrono::seconds(2));
    }
}
void mission(vector<spaceship>& fleet){
    system("cls");
    cout << "=== MISI DIMULAI ===" << endl;
    cout << "Bertahan selama " << mission_duration << " detik!" << endl;
    this_thread::sleep_for(chrono::seconds(2)); 

    for(int i=0; i<fleet.size(); i++){
        fleet[i].failed = false;
    }
  
    vector<int> damage_taken(fleet.size(), 0);
    
    for (int t = 1; t <= mission_duration; t++){
        system("cls");
        cout << "Waktu Misi: " << t << " / " << mission_duration << " detik" << endl;
        cout << "-----------------------------------" << endl;
    
        int failed_ships_count = 0; 
    
        for (int i = 0; i < fleet.size(); i++){
            damage_taken[i] = 0;

            if (fleet[i].failed == true) {
                failed_ships_count++;
                continue; 
            }

            fleet[i].fuel_level -= 1;
            if (fleet[i].fuel_level < 0) fleet[i].fuel_level = 0;
            
            
            int chance = rand() % 100; 
            if (chance < 30) { 
                int damage = (rand() % 3) + 1; 
                fleet[i].hull_integrity -= damage;
                damage_taken[i] = damage; 
                if (fleet[i].hull_integrity < 0) fleet[i].hull_integrity = 0;
            }
            
            if (fleet[i].fuel_level <= 0 || fleet[i].hull_integrity <= 0) {
                if (fleet[i].fuel_level <= 0) cout << "MISI GAGAL! " << fleet[i].name << " kehabisan bensin!" << endl;
                if (fleet[i].hull_integrity <= 0) cout << "MISI GAGAL! " << fleet[i].name << " hancur!" << endl;
                
                fleet[i].failed = true; 
                failed_ships_count++;
            }
        }
        status(fleet); 
        
        for(int i=0; i < fleet.size(); i++){
            if(damage_taken[i] > 0) {
                cout << fleet[i].name << " TERKENA ASTEROID! (-" << damage_taken[i] << " Hull)" << endl;
            }
        }
        
        if (failed_ships_count == fleet.size()) {
            cout << "\n!!! SEMUA KAPAL TELAH HANCUR !!!" << endl;
            cout << "Misi berakhir..." << endl;
            cin.ignore(1000, '\n'); 
            cin.get();  
            return; 
        }
        
        this_thread::sleep_for(chrono::seconds(1));
    } 
  
    system("cls");
    cout << "=== MISI SELESAI ===" << endl;
    
    int coins_gained = 0;
    int score_gained = 0; 
    int survivors = 0;
    
    coins_gained += mission_duration*3; 
    
    for(int i=0; i<fleet.size(); i++){
        if (fleet[i].failed == false) {
        survivors++;
        coins_gained += fleet[i].crew_count*3;
        score_gained += fleet[i].crew_count*2; 
        crewtotal += fleet[i].crew_count;
        }
    }
    
    if (survivors > 0) {
        cout << survivors << " dari " << fleet.size() << " kapal berhasil selamat!" << endl;
    } else {
        cout << "Tidak ada kapal yang selamat dari misi ini." << endl;
    }
    
    coins += coins_gained;
    coinsTotal += coins_gained;
    score += score_gained;
    
    cout << "Anda bertahan selama " << mission_duration << " detik!" << endl;
    cout << "Skor + " << score_gained << " (Total: " << score << ")" << endl;
    cout << "Koin + " << coins_gained << " (Total: " << coins << ")" << endl;
    cout << "\nTekan Enter untuk kembali ke menu...";
        cin.ignore(1000, '\n'); 
        cin.get();
}

int main(){
    system("cls");
    srand(time(0));
    vector<spaceship> fleet;

    spaceship firstShip; 
    cout << "masukkan data untuk spaceship pertama anda!!" << endl;
    cout << "Nama: "; cin >> firstShip.name;
    firstShip.fuel_level = 100;
    firstShip.hull_integrity = 100;
    firstShip.level = 1;
    fleet.push_back(firstShip);
    
    int pilihan;
    do{
        
        for (int i=0;i<fleet.size();i++){
            if(fleet[i].level > highestLevel){
                highestLevel = fleet[i].level;
            }
            fleet[i].crew_count = (50 + (rand() % (100 - 49))*fleet[i].level);
        }
        mission_duration = (10 + (rand() % (30-9) * (1 + rand() % highestLevel)));
        
        system("cls");
        
        cekKebutuhan(fleet);
        status(fleet);
        
        if (score>=10000){
            you_win=true;
            cout << endl << "!!! SELAMAT !!!" << endl;
            cout << "Anda telah mencapai 10.000 skor dan memenangkan permainan!" << endl;
            pilihan = 6; 
            this_thread::sleep_for(chrono::seconds(4));
        }
        else{
            cout << endl << "coins: " << coins << " | score: " << score;
            cout << endl << "===Milky Way Space Defense System===" << endl;
            cout << "-Menu-" << endl;
            cout << "1.Start a mission" << endl;
            cout << "2.Refuel a ship (Cost 0.5 coin/1%)" << endl;
            cout << "3.Repair a ship (Cost 1 coin/1% || Cost 300 if ship failed)" << endl;
            cout << "4.Buy a ship (Cost 500 coins)" << endl;
            cout << "5.Upgrade a ship Cost (1.000 coins)" << endl;
            cout << "6.Exit & Show mission report" << endl;
            cout << endl << "Misi selanjutnya akan berjalan selama " << mission_duration << " detik!!" << endl;
            cin >> pilihan;
            if (cin.fail()) {
                cout << "Input tidak valid! Harap masukkan angka." << endl;
                cin.clear(); 
                cin.ignore(10000, '\n');
                pilihan = -1;
                this_thread::sleep_for(chrono::seconds(2));
                continue; 
            }
        }
        switch(pilihan){
            case 1:
                mission(fleet);
                break;
            case 2:
                isiBensin(fleet);
                break;
            case 3:
                perbaiki(fleet);
                break;
            case 4:
                newShip(fleet);
                break;
            case 5:
                upgradeShip(fleet);
                break;
            case 6:
                if (score>10000){
                    you_win=true;
                }
                else if(score<10000){
                    you_win=false;
                }

                system("cls");
                if(you_win==true){
                    cout << "--======!!!CONGRATULATION!!!======--" << endl;
                    cout << "      YOU FINISHED THE MISSION      " << endl << endl;
                }
                else if(you_win==false){
                    cout << "duh you failed to get 10.000 score..." << endl;
                }
                cout << "----=======|Mission report|=======----" << endl;
                cout << "Total Score: " << score << endl;
                cout << "Total Crew sent: " << crewtotal << endl;
                cout << "Total Coins gained: " << coinsTotal << endl;
                cout << "Total Spaceship: " << fleet.size() << endl;
                for (int i=0;i<fleet.size();i++){
                    cout << i+1 << ". " << fleet[i].name; 
                    if(fleet[i].failed){
                        cout << " (Failed)";
                    }
                    cout << endl;
                }
                break;
            default:
                cout << "pilihan tidak valid!!" << endl;
                this_thread::sleep_for(chrono::seconds(1));
                break;
        }
    }while(pilihan!=6);
}