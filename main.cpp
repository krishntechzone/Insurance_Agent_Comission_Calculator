#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

// Base Class
class Agent {
protected:
    int agentID;
    string name;
    double premium;
    const double minCommission;

public:
    Agent(int id, string n, double p)
        : agentID(id), name(n), premium(p), minCommission(100) {}

    virtual double commission() {
        return 0;
    }

    virtual double renewalCommission() {
        return 0;
    }

    // Short Report
    void report() {
        cout << "\nAgent ID: " << agentID;
        cout << "\nAgent Name: " << name;
        cout << "\nTotal Premium: Rs. " << premium << endl;
    }

    // Detailed Report (Function Overloading)
    void report(bool detailed) {
        report();

        if (detailed) {
            cout << "First Year Commission: Rs. "
                 << commission() << endl;

            cout << "Renewal Commission: Rs. "
                 << renewalCommission() << endl;

            cout << "Total Commission: Rs. "
                 << commission() + renewalCommission() << endl;
        }
    }

    virtual string getType() {
        return "General Agent";
    }

    virtual ~Agent() {}
};

// Derived Class 1: Life Agent
class LifeAgent : public Agent {
public:
    LifeAgent(int id, string n, double p)
        : Agent(id, n, p) {}

    double commission() override {
        double amount = premium * 0.15;
        return (amount < minCommission) ? minCommission : amount;
    }

    double renewalCommission() override {
        return premium * 0.05;
    }

    string getType() override {
        return "Life Agent";
    }
};

// Derived Class 2: General Agent
class GeneralAgent : public Agent {
public:
    GeneralAgent(int id, string n, double p)
        : Agent(id, n, p) {}

    double commission() override {
        double amount = premium * 0.10;
        return (amount < minCommission) ? minCommission : amount;
    }

    double renewalCommission() override {
        return premium * 0.03;
    }

    string getType() override {
        return "General Agent";
    }
};

// Derived Class 3: Health Agent
class HealthAgent : public Agent {
public:
    HealthAgent(int id, string n, double p)
        : Agent(id, n, p) {}

    double commission() override {
        double amount = premium * 0.12;
        return (amount < minCommission) ? minCommission : amount;
    }

    double renewalCommission() override {
        return premium * 0.04;
    }

    string getType() override {
        return "Health Agent";
    }
};

// Commission Desk
class CommissionDesk {
private:
    Agent* agents[5];

public:
    void addAgent(int index, Agent* a) {
        agents[index] = a;
    }

    void displayReports() {
        cout << "\n========== COMMISSION REPORT ==========\n";

        for (int i = 0; i < 5; i++) {
            cout << "\nAgent Type: " << agents[i]->getType();

            agents[i]->report(true);

            cout << "---------------------------------------\n";
        }
    }
};

// Main Function
int main() {
    Agent* agents[5];

    int id;
    string name;
    double premium;
    int choice;

    cout << "=====================================\n";
    cout << " INSURANCE AGENT COMMISSION CALCULATOR\n";
    cout << "=====================================\n";

    for (int i = 0; i < 5; i++) {

        cout << "\nEnter Details of Agent " << i + 1 << endl;

        cout << "Enter Agent ID: ";
        cin >> id;

        cout << "Enter Agent Name: ";
        cin >> ws;
        getline(cin, name);

        cout << "\nSelect Agent Type:\n";
        cout << "1. Life Agent\n";
        cout << "2. General Agent\n";
        cout << "3. Health Agent\n";

        cout << "Enter Choice: ";
        cin >> choice;

        cout << "Enter Total Premium: Rs. ";
        cin >> premium;

        if (choice == 1) {
            agents[i] = new LifeAgent(id, name, premium);
        }
        else if (choice == 2) {
            agents[i] = new GeneralAgent(id, name, premium);
        }
        else if (choice == 3) {
            agents[i] = new HealthAgent(id, name, premium);
        }
        else {
            cout << "Invalid Choice! Creating General Agent.\n";
            agents[i] = new GeneralAgent(id, name, premium);
        }
    }

    CommissionDesk desk;

    for (int i = 0; i < 5; i++) {
        desk.addAgent(i, agents[i]);
    }

    desk.displayReports();

    // Free dynamically allocated memory
    for (int i = 0; i < 5; i++) {
        delete agents[i];
    }

    return 0;
}
