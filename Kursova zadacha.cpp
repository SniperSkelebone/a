#include <iostream>
#include <string>

using namespace std;

class HospitalStaff {
protected:
    //atributi
    int staffID;
    string role;

public:
    //konstruktor po podrazbirane
    HospitalStaff() { 
        staffID = 0; role = "Staff"; 
    }

    //inicializirasht konstruktor s parametur po podrazbirane
    HospitalStaff(int id, string r = "General Staff") : staffID(id), role(r) {}

    virtual ~HospitalStaff() {}

    //virtualen metod za informaciq
    virtual void printInfo() = 0;

    //sobstveni metodi
    void checkAccess() { 
        cout << "[" << role << "] dostuput e razreshen" << endl; 
    }
    void logTime() { 
        cout << "Slujitel #" << staffID << " registrira nachalo na smqna" << endl; 
    }
};

class Nurse : public HospitalStaff {
protected:
    int shiftLength;
    string ward;
public:
    Nurse() : HospitalStaff(201, "Nurse"), shiftLength(8), ward("General") {}
    Nurse(int sl, string w, int id = 201) : HospitalStaff(id, "Nurse"), shiftLength(sl), ward(w) {}

    void printInfo() override {
        cout << "Med. sestra v otdelenie: " << ward << ", smqna: " << shiftLength << "h" << endl;
    }
    void monitorPatient() { 
        cout << "Sestra monitorira pacientite v " << ward << endl; 
    }
    void giveMeds() { 
        cout << "Razdavane na lekarstva v " << ward << endl; }
};

class EmergencyNurse : public Nurse {
protected:
    int traumaLevel;
    bool radioReady;
public:
    EmergencyNurse() : Nurse(12, "ER", 401), traumaLevel(1), radioReady(true) {}
    EmergencyNurse(int tl, bool rr, int s, string w) : Nurse(s, w, 401), traumaLevel(tl), radioReady(rr) {}
    void printInfo() override { 
        cout << "ER Sestra, Otdelenie: " << ward << ", Nivo trauma: " << traumaLevel << endl; 
    }
    void respondToEmergency() { 
        cout << "Speshna reakciq v otdelenie " << ward << "!" << endl; 
    }
    void triage() { 
        cout << "Izvurshvane na triaj" << endl; 
    }
};

class Doctor : public HospitalStaff {
protected:
    //atributi
    int experience;
    string name;

public:
    //konstruktor po podrazbirane
    Doctor() : HospitalStaff(101, "Doctor"), experience(0), name("Unknown") {}
    //inicializirasht konstruktor s parametur po podrazbirane
    Doctor(int exp, string n, int id = 101) : HospitalStaff(id, "Doctor"), experience(exp), name(n) {}

    void printInfo() override {
        cout << "Lekar: " << name << ", staj: " << experience << " godini" << endl;
    }
    //sobstveni metodi
    void diagnose() { 
        cout << "Dr. " << name << " postavq diagnoza" << endl; 
    }
    void prescribe() { 
        cout << "Dr. " << name << " predpisva terapiq" << endl; 
    }
};

//dpoulnitelen klas 1
class Pharmacist : public Nurse {
protected:
    string pharmacySection;
    int prescriptionsHandled;
public:
    Pharmacist() : Nurse(8, "Pharmacy", 501), pharmacySection("General"), prescriptionsHandled(0) {}
    Pharmacist(string section, int count, int sl, string w, int id = 501) : Nurse(sl, w, id), pharmacySection(section), prescriptionsHandled(count) {}

    void printInfo() override {
        cout << "Farmacevt v otdelenie " << ward << ", Sekciq: " << pharmacySection << ", Recepti: " << prescriptionsHandled << endl;
    }
    void prepareMedicine() { 
        cout << "Farmacevtut podgotvq lekarstvo v " << pharmacySection << endl; 
    }
    void checkInventory() { 
        cout << "Proverka na nalichnostite." << endl; 
    }
};

class Surgeon : public Doctor {
protected:
    int surgeriesCount;
    string specialty;

public:
    Surgeon() : Doctor(0, "Unknown", 301), surgeriesCount(0), specialty("General Surgery") {}
    Surgeon(int sc, string spec, int exp, string n) : Doctor(exp, n, 301), surgeriesCount(sc), specialty(spec) {}

    void printInfo() override {
        cout << "Hirurg: " << name << " (" << specialty << "), Operacii: " << surgeriesCount << endl;
    }
    void operate() { 
        cout << "Dr. " << name << " zapochva operaciq" << endl; 
    }
    void washHands() { 
        cout << "Podgotovka za sterilna sreda" << endl; 
    }
};

//dopulnitelen klas 2
class NeuroSurgeon : public Surgeon {
protected:
    int brainSurgeries;
    float microscopePrecision;

public:
    NeuroSurgeon() : Surgeon(0, "Neurosurgery", 0, "Unknown"), brainSurgeries(0), microscopePrecision(0.1f) {}
    NeuroSurgeon(int bs, float prec, int sc, int exp, string n) : Surgeon(sc, "Neurosurgery", exp, n), brainSurgeries(bs), microscopePrecision(prec) {}

    void printInfo() override {
        cout << "Nevrohirurg: " << name << ", Mozuchni operacii: " << brainSurgeries << ", Preciznost: " << microscopePrecision << "mm" << endl;
    }
    void analyzeMRI() { 
        cout << "Dr. " << name << " analizira MRI snimki" << endl; 
    }
    void neuralMapping() { 
        cout << "Izvurshvane na nevronno kartirane" << endl; 
    }
};

int main() {
    const int count = 6;
    HospitalStaff* staff[count]; //masiv ot obekti

    staff[0] = new Doctor(15, "Ivanov");
    staff[1] = new Nurse(12, "Pediatriq");
    staff[2] = new EmergencyNurse(5, true, 12, "Speshno");
    staff[3] = new Pharmacist("Antibiotici", 120, 8, "Bolnichna Apteka");
    staff[4] = new Surgeon(200, "KardioHirurgiq", 20, "Petrov");
    staff[5] = new NeuroSurgeon(45, 0.05f, 300, 25, "Georgiev");

    for (int i = 0; i < count; i++) {
        cout << "--- Danni za obekt " << i + 1 << " ---" << endl;
        staff[i]->printInfo(); //vizualizaciq

        if (Doctor* d = dynamic_cast<Doctor*>(staff[i])) {
            d->diagnose();
        }
        else if (Pharmacist* p = dynamic_cast<Pharmacist*>(staff[i])) {
            p->prepareMedicine();
        }
        if (NeuroSurgeon* ns = dynamic_cast<NeuroSurgeon*>(staff[i])) {
            ns->analyzeMRI();
        }
        else if (Surgeon* s = dynamic_cast<Surgeon*>(staff[i])) {
            s->operate();
        }
        cout << "-----------------------------------" << endl;
    }

    for (int i = 0; i < count; i++) delete staff[i];

    return 0;
}
