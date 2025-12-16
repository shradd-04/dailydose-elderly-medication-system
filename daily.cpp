#include <iostream>
#include <vector>
#include <string>
#include <ctime>
#include <cstdlib>
#include <iomanip>

using namespace std;

class med {
public:
    string name;
    int hour;
    med(string n, int h) : name(n), hour(h) {}
};

class Patient {
public:
    string name;
    vector<med> medications;
    vector<bool> doses;

    Patient(string n) : name(n) {}

    void addMeds(string medName, int hour) {
        medications.push_back(med(medName, hour));
        doses.push_back(false);
    }

    void resetDoses() {
        for (size_t i = 0; i < doses.size(); i++)
            doses[i] = false;
    }
};

class Sim {
private:
    vector<Patient> pat;
    int startHour;
    int endHour;
    double missedDoseProbability;

public:
    Sim(int start, int end, double missProb = 0.1)
        : startHour(start), endHour(end), missedDoseProbability(missProb) {
        srand(time(0)); 
    }

    void addPatient(Patient p) {
        pat.push_back(p);
    }

   void run() {
    cout << "Starting medication reminder System...\n";

    // Reset doses at start
    for (auto &p : pat) p.resetDoses();

    for (int hour = startHour; hour <= endHour; hour++) {
        cout << "\n----- Hour: " << hour << ":00 -----\n";

        for (size_t i = 0; i < pat.size(); i++) {
            Patient &p = pat[i];

            for (size_t j = 0; j < p.medications.size(); j++) {

                // If already taken, skip
                if (p.doses[j] == true) continue;

                med &m = p.medications[j];

                if (m.hour == hour) {

                    bool missed = ((double) rand() / RAND_MAX < missedDoseProbability);

                    if (!missed) {
                        p.doses[j] = true;
                        cout << "[Reminder] " << p.name << " takes " << m.name << ".\n";
                    } else {
                        cout << "[Missed] " << p.name << " missed " << m.name << ".\n";
                    }
                }
            }
        }
    }

    printStatistics();
}


    void printStatistics() {
        cout << "\n===== System Stats =====\n";
        for (Patient &p : pat) {
            int taken = 0;
            for (bool dose : p.doses)
                if (dose) taken++;
            double adherence = 100.0 * taken / p.medications.size();
            cout << fixed << setprecision(2);
            cout << p.name << " adherence: " << adherence << "% (" 
                 << taken << "/" << p.medications.size() << " doses taken)\n";
        }
    }
};

// Main function
int main() {
    // Create pat
    Patient patient1("Preeksha");
    patient1.addMeds("Diabetes", 8);
    patient1.addMeds("BP", 14);

    Patient patient2("Jayesh");
    patient2.addMeds("Painkiller", 7);

    Sim sim(6, 22, 0.2);
    sim.addPatient(patient1);
    sim.addPatient(patient2);

    sim.run();

    return 0;
}
