#include <fstream>
#include <iostream>
#include <string>
using namespace std;

class ATM {
	int amount;
	int pin;

public:
	ATM(int data, int security) {
		amount = data;
		pin = security;
	}

	bool CheckPin(int enteredPin) {
		return pin == enteredPin;
	}

	void DepositAmount(int deposit) {
		if (deposit <= 0) {
			cout << "Invalid Deposit Amount\n";
			return;
		}

		ofstream file("Statement.txt", ios::app);

		if (!file) {
			cout << "Error opening file!\n";
			return;
		}

		amount += deposit;

		file << "Deposit Amount: " << deposit
		     << " | Balance: " << amount << "\n";

		file.close();

		cout << "Deposit Successfully\n";
	}

	void WithdrawalAmount(int withdrawal) {
		if (withdrawal <= 0) {
			cout << "Invalid Withdrawal Amount\n";
			return;
		}

		if (withdrawal > amount) {
			cout << "Insufficient Balance\n";
			return;
		}

		ofstream file("Statement.txt", ios::app);

		if (!file) {
			cout << "Error opening file!\n";
			return;
		}

		amount -= withdrawal;

		file << "Withdrawal Amount: " << withdrawal
		     << " | Balance: " << amount << "\n";

		file.close();

		cout << "Withdrawal Successfully\n";
	}

	void CheckBalance() {
		cout << "Total Balance: " << amount << endl;
	}

	void MiniStatement() {
		ifstream file("Statement.txt");

		if (!file.is_open()) {
			cout << "No Statement Available\n";
			return;
		}

		string line;

		cout << "\n------ MINI STATEMENT ------\n";

		while (getline(file, line)) {
			cout << line << endl;
		}

		file.close();
	}
};

void Information(ATM &atm) {
	string name;
	int security;

	cout << "\nEnter Your Name: ";
	cin >> name;

	cout << "\n1. Deposit\n";
	cout << "2. Withdrawal\n";
	cout << "3. Check Balance\n";
	cout << "4. Mini Statement\n";
	cout << "Enter Choice: ";

	int n;
	cin >> n;

	cout << "Enter Security PIN: ";
	cin >> security;

	if (!atm.CheckPin(security)) {
		cout << "Incorrect PIN!\n";
		return;
	}

	switch (n) {
	case 1: {
		int deposit;
		cout << "Enter Deposit Amount: ";
		cin >> deposit;
		atm.DepositAmount(deposit);
		break;
	}

	case 2: {
		int withdrawal;
		cout << "Enter Withdrawal Amount: ";
		cin >> withdrawal;
		atm.WithdrawalAmount(withdrawal);
		break;
	}

	case 3:
		atm.CheckBalance();
		break;

	case 4:
		atm.MiniStatement();
		break;

	default:
		cout << "Invalid Choice\n";
	}
}

int main() {
	ATM atm(1000, 1234);

	int cnt = 5;

	while (cnt--) {
		Information(atm);
	}

	return 0;
}
