#pragma once
#include <string>
#include <vector>
class AdminAccount;
class Account {
protected:
	static int counter;
	int id;
	static const int maxPassSize; // Ініціалізація прямо в класі (якщо це цілочисельна константа)
	static const int maxLoginSize; // Ініціалізація прямо в класі (якщо це цілочисельна константа)
	std::string password;
	std::string login;
	bool authStatus;
public:
	Account(std::string password, std::string login = std::to_string(counter + 1));
	Account();
	bool auth();
	static void reverseById(Account* arr, int size);
	static void reverseById(std::vector<Account>& arr, int size);
	static void push_back(std::vector<Account>& arr, int& size, Account add);
	static void swap(Account& first, Account& second);
	static void sortDec(Account* arr, int size);
	void changePass();
	void changePass(AdminAccount& admin);
	void operator+(const int c);
	void operator=(Account& c);
	void operator-();
	operator int();
	void operator++(int);
	void operator--(int);
	char& operator[](const int c);
	void info();
	std::string getPass();
	bool getAuthStatus() const;
	int getId() const;
	static int getCounter();
	std::string getLogin() const;
};
