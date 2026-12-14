#include <iostream>
#include <vector>
#include <string>
#include <iomanip>

using namespace std;

// Structure to hold details of each policy sold
struct Policy {
    string policyType; // "First-Year" or "Renewal"
    double premium;
};

// ==========================================
// 1. Base Class: Agent
// ==========================================
class Agent {
protected:
    int id;
    string name;
    string category;
    vector<Policy> policies;
    const double MIN_COMMISSION; // 3. Constant member for minimum commission

public:
    // Constructor with initializer list for the const member
    Agent(int agentId, string agentName, string agentCategory, double minComm = 500.0)
        : id(agentId), name(agentName), category(agentCategory), MIN_COMMISSION(minComm) {}

    // Virtual destructor (good practice when using base-class pointers)
    virtual ~Agent() {}

    // Add a policy sold by the agent
    void addPolicy(string type, double premium) {
        policies.push_back({type, premium});
    }

    // 2. Virtual function to calculate commission (to be overridden)
    virtual double commission() const = 0; 

    // Helper functions to calculate First-Year and Renewal components separately
    virtual double firstYearCommission() const = 0;
    virtual double renewalCommission() const = 0;

    // 4. Function Overloading: Summary Report (No parameters)
    void report() const {
        cout << left << setw(6) << id 
             << setw(18) << name 
             << setw(14) << category 
             << setw(10) << policies.size() 
             << "$" << fixed << setprecision(2) << commission() << endl;
    }

    // 4. Function Overloading: Detailed Report (Boolean flag parameter)
    void report(bool detailed) const {
        if (!detailed) {
            report(); // Call summary version if false
            return;
        }

        cout << "\n======================================================\n";
        cout << "DETAILED COMMISSION STATEMENT\n";
        cout << "======================================================\n";
        cout << "Agent ID   : " << id << " | Name: " << name << " (" << category << ")\n";
        cout << "Min Guarantee: $" << fixed << setprecision(2) << MIN_COMMISSION << "\n";
        cout << "------------------------------------------------------\n";
        cout << left << setw(15) << "Policy #" << setw(20) << "Type" << "Premium\n";
        cout << "------------------------------------------------------\n";

        for (size_t i = 0; i < policies.size(); ++i) {
            cout << left << setw(15) << (i + 1)
                 << setw(20) << policies[i].policyType
                 << "$" << fixed << setprecision(2) << policies[i].premium << "\n";
        }

        double fy = firstYearCommission();
        double ren = renewalCommission();
        double total = commission();

        cout << "------------------------------------------------------\n";
        cout << "First-Year Commission : $" << fy << "\n";
        cout << "Renewal Commission    : $" << ren << "\n";
        if ((fy + ren) < MIN_COMMISSION) {
            cout << "* Minimum commission guarantee applied!\n";
        }
        cout << "FINAL PAYABLE         : $" << total << "\n";
        cout << "======================================================\n";
    }
};

// ==========================================
// 2. Derived Class: LifeAgent
// Rules: 25% on First-Year, 5% on Renewal
// ==========================================
class LifeAgent : public Agent {
public:
    LifeAgent(int id, string name, double minComm = 1000.0)
        : Agent(id, name, "Life", minComm) {}

    double firstYearCommission() const override {
        double sum = 0;
        for (const auto& p : policies) {
            if (p.policyType == "First-Year") sum += p.premium * 0.25;
        }
        return sum;
    }

    double renewalCommission() const override {
        double sum = 0;
        for (const auto& p : policies) {
            if (p.policyType == "Renewal") sum += p.premium * 0.05;
        }
        return sum;
    }

    double commission() const override {
        double total = firstYearCommission() + renewalCommission();
        return (total < MIN_COMMISSION) ? MIN_COMMISSION : total;
    }
};

// ==========================================
// 2. Derived Class: GeneralAgent
// Rules: 15% on First-Year, 10% on Renewal
// ==========================================
class GeneralAgent : public Agent {
public:
    GeneralAgent(int id, string name, double minComm = 800.0)
        : Agent(id, name, "General", minComm) {}

    double firstYearCommission() const override {
        double sum = 0;
        for (const auto& p : policies) {
            if (p.policyType == "First-Year") sum += p.premium * 0.15;
        }
        return sum;
    }

    double renewalCommission() const override {
        double sum = 0;
        for (const auto& p : policies) {
            if (p.policyType == "Renewal") sum += p.premium * 0.10;
        }
        return sum;
    }

    double commission() const override {
        double total = firstYearCommission() + renewalCommission();
        return (total < MIN_COMMISSION) ? MIN_COMMISSION : total;
    }
};

// ==========================================
// 2. Derived Class: HealthAgent
// Rules: 20% on First-Year, 8% on Renewal
// ==========================================
class HealthAgent : public Agent {
public:
    HealthAgent(int id, string name, double minComm = 750.0)
        : Agent(id, name, "Health", minComm) {}

    double firstYearCommission() const override {
        double sum = 0;
        for (const auto& p : policies) {
            if (p.policyType == "First-Year") sum += p.premium * 0.20;
        }
        return sum;
    }

    double renewalCommission() const override {
        double sum = 0;
        for (const auto& p : policies) {
            if (p.policyType == "Renewal") sum += p.premium * 0.08;
        }
        return sum;
    }

    double commission() const override {
        double total = firstYearCommission() + renewalCommission();
        return (total < MIN_COMMISSION) ? MIN_COMMISSION : total;
    }
};

// ==========================================
// Controller Class: CommissionDesk
// 5. Processes agents via base-class pointers
// ==========================================
class CommissionDesk {
private:
    vector<Agent*> agents; // Array/Vector of Base-Class Pointers

public:
    ~CommissionDesk() {
        for (Agent* a : agents) {
            delete a; // Clean up dynamically allocated memory
        }
    }

    void addAgent(Agent* agent) {
        agents.push_back(agent);
    }

    void printSummaryReport() const {
        cout << "\n================ SUMMARY COMMISSION REPORT ================\n";
        cout << left << setw(6) << "ID" 
             << setw(18) << "Agent Name" 
             << setw(14) << "Category" 
             << setw(10) << "Policies" 
             << "Total Commission\n";
        cout << "-----------------------------------------------------------\n";
        
        for (const Agent* a : agents) {
            a->report(); // Calls overloaded summary report()
        }
        cout << "===========================================================\n";
    }

    void printAllDetailedReports() const {
        for (const Agent* a : agents) {
            a->report(true); // Calls overloaded detailed report(bool)
        }
    }
};

// ==========================================
// Main Function (Console App for 5 Agents)
// ==========================================
int main() {
    CommissionDesk desk;

    // Creating 5 agents using Base-Class Pointers
    Agent* a1 = new LifeAgent(101, "Aarav Sharma");
    a1->addPolicy("First-Year", 12000);
    a1->addPolicy("Renewal", 8000);

    Agent* a2 = new GeneralAgent(102, "Priya Patel");
    a2->addPolicy("First-Year", 15000);
    a2->addPolicy("Renewal", 10000);

    Agent* a3 = new HealthAgent(103, "Rohan Verma");
    a3->addPolicy("First-Year", 2000); // Low premium to trigger MIN_COMMISSION
    a3->addPolicy("Renewal", 1000);

    Agent* a4 = new LifeAgent(104, "Sneha Gupta");
    a4->addPolicy("First-Year", 20000);
    a4->addPolicy("First-Year", 5000);

    Agent* a5 = new HealthAgent(105, "Vikram Singh");
    a5->addPolicy("Renewal", 18000);
    a5->addPolicy("First-Year", 6000);

    // Registering agents at the CommissionDesk
    desk.addAgent(a1);
    desk.addAgent(a2);
    desk.addAgent(a3);
    desk.addAgent(a4);
    desk.addAgent(a5);

    int choice;
    do {
        cout << "\n--- INSURANCE COMMISSION DESK ---\n";
        cout << "1. View Summary Report (All 5 Agents)\n";
        cout << "2. View Detailed Commission Statements\n";
        cout << "3. Enter a New Policy for an Agent\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) {
            desk.printSummaryReport();
        } 
        else if (choice == 2) {
            desk.printAllDetailedReports();
        } 
        else if (choice == 3) {
            int agentIdx, typeChoice;
            double prem;
            cout << "Select Agent (1=Aarav, 2=Priya, 3=Rohan, 4=Sneha, 5=Vikram): ";
            cin >> agentIdx;
            cout << "Policy Type (1=First-Year, 2=Renewal): ";
            cin >> typeChoice;
            cout << "Enter Premium Amount: $";
            cin >> prem;

            string pType = (typeChoice == 1) ? "First-Year" : "Renewal";
            
            if (agentIdx == 1) a1->addPolicy(pType, prem);
            else if (agentIdx == 2) a2->addPolicy(pType, prem);
            else if (agentIdx == 3) a3->addPolicy(pType, prem);
            else if (agentIdx == 4) a4->addPolicy(pType, prem);
            else if (agentIdx == 5) a5->addPolicy(pType, prem);
            else cout << "Invalid agent!\n";

            cout << "Policy added successfully!\n";
        }
    } while (choice != 0);

    return 0;
}
