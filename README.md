# 🏦 Insurance Agent Commission Calculator

A console-based **C++ application** that calculates insurance agent commissions using Object-Oriented Programming (OOP) concepts such as inheritance, virtual functions, function overriding, function overloading, and constant data members.

The system supports different types of insurance agents and generates commission statements based on policies sold, premiums, and policy types.

## 📌 Project Overview

The Insurance Agent Commission Calculator is designed to automate the calculation of commissions for insurance agents.

It supports three types of agents:

- **LifeAgent** – Handles life insurance policies.
- **GeneralAgent** – Handles general insurance policies.
- **HealthAgent** – Handles health insurance policies.

Each agent follows a different commission calculation rule. The program uses runtime polymorphism to calculate commissions through base-class pointers.

It also generates summary and detailed commission reports, including first-year and renewal commissions.

## 🎯 Objectives

- Implement inheritance using a base `Agent` class.
- Use virtual functions for commission calculations.
- Override `commission()` in derived classes.
- Use constant data members to maintain minimum commission requirements.
- Implement function overloading using different versions of `report()`.
- Process different agent types using base-class pointers.
- Generate commission statements for 5 insurance agents.

## 🛠️ Technologies Used

- **Programming Language:** C++
- **Programming Paradigm:** Object-Oriented Programming
- **Application Type:** Console-Based Application
- **Compiler:** GCC / MinGW / Visual Studio C++

## 🧠 OOP Concepts Implemented

| Concept | Implementation |
|---|---|
| Classes and Objects | Agent and derived agent classes |
| Inheritance | LifeAgent, GeneralAgent, HealthAgent inherit Agent |
| Virtual Functions | Virtual `commission()` function |
| Function Overriding | Each derived class implements its own commission rules |
| Constant Members | Minimum commission stored using `const` |
| Constructors | Initialize agent details and commission requirements |
| Function Overloading | Multiple `report()` functions |
| Runtime Polymorphism | Base-class pointers process different agents |

## 🏗️ Project Structure

```text
Insurance-Agent-Commission-Calculator/
│
├── main.cpp
├── README.md
└── output/
    └── commission_report.txt
```

## 📋 Main Classes

### 1. Agent (Base Class)
- Stores common agent information.
- Contains a virtual `commission()` function.
- Maintains the minimum commission as a constant member.
- Provides overloaded `report()` functions.

### 2. LifeAgent (Derived Class)
- Inherits from the Agent class.
- Overrides `commission()`.
- Calculates commission based on life insurance policies.

### 3. GeneralAgent (Derived Class)
- Inherits from the Agent class.
- Overrides `commission()`.
- Calculates commission based on general insurance policies.

### 4. HealthAgent (Derived Class)
- Inherits from the Agent class.
- Overrides `commission()`.
- Calculates commission based on health insurance policies.

### 5. CommissionDesk
- Manages agent records.
- Processes policies sold by agents.
- Calculates first-year and renewal commissions.
- Generates commission statements.

## ⚙️ Key Features

1. **Multiple Agent Categories:** Supports life, general, and health insurance agents.
2. **Dynamic Commission Calculation:** Commission rules depend on the agent type.
3. **Policy Management:** Accepts premium amounts and policy types.
4. **First-Year Commission:** Calculates commission earned during the first policy year.
5. **Renewal Commission:** Calculates commission earned on policy renewals.
6. **Minimum Commission:** Ensures the minimum commission requirement is maintained.
7. **Commission Reports:** Generates both summary and detailed reports.
8. **Polymorphism:** Processes different agent objects using base-class pointers.

## 🚀 How to Run the Project

### Step 1: Clone the Repository

```bash
git clone <your-repository-link>
```

### Step 2: Open the Project Directory

```bash
cd Insurance-Agent-Commission-Calculator
```

### Step 3: Compile the Program

Using GCC:

```bash
g++ main.cpp -o insurance
```

### Step 4: Run the Application

**Windows:**
```bash
insurance.exe
```

**Linux / macOS:**
```bash
./insurance
```

## 📊 Sample Output

```text
=========================================
   INSURANCE AGENT COMMISSION CALCULATOR
=========================================

Enter Agent Details:

Agent ID: 101
Agent Name: Rahul
Agent Type: Life Agent

Enter Number of Policies: 2

Policy 1:
Enter Premium Amount: 25000
Enter Policy Type: Life

Policy 2:
Enter Premium Amount: 40000
Enter Policy Type: Life

=========================================
          COMMISSION STATEMENT
=========================================

Agent ID       : 101
Agent Name     : Rahul
Agent Type     : Life Agent

Total Policies : 2
Total Premium  : 65000

First Year Commission : XXXX
Renewal Commission    : XXXX
Total Commission      : XXXX

=========================================
```

*Note: The commission values are placeholders. Actual values depend on the commission rates and calculation rules implemented in the program.*

## 📌 Project Requirements

The application is designed to process commission information for **5 insurance agents**.

For each agent, the program accepts:
- Agent ID
- Agent Name
- Agent Type
- Number of policies sold
- Premium amount
- Policy type

The program then calculates and displays the commission statement.

## 🔮 Future Improvements

- Add file handling to save commission records permanently.
- Introduce a database to manage agent information.
- Generate PDF commission statements.
- Add a graphical user interface (GUI).
- Implement agent performance ranking.
- Add monthly and yearly commission summaries.

## 👨‍💻 Author

**Krishna**  
Engineering Student  
Arya College of Engineering, Jaipur

## 📄 License

This project is created for educational purposes as part of a C++ Object-Oriented Programming project.
