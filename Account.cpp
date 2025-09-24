#include "Account.h" // Включаємо хедер-файл для отримання оголошення класу
#include "AdminAccount.h" // Включаємо хедер-файл для отримання оголошення класу
#include <string>
#include <iostream>
#include <vector>

using namespace std; // Можна використовувати тут, оскільки це не хедер-файл

int Account::counter = 0;
const int Account::maxPassSize = 16;
const int Account::maxLoginSize = 64;



Account::Account(std::string password, std::string login) : id(counter++), password(password), login(login),authStatus(false) {
    if (this->login.size() > maxLoginSize) this->login = this->login.substr(0, maxLoginSize);
    if (this->password.size() > maxPassSize) this->password = this->password.substr(0, maxPassSize);
}

Account::Account() : id(counter++), password(""), login(to_string(id)), authStatus(false) {}

bool Account::auth() {
    cout << "Enter login:\n";
    std::string tmp;
    cin >> tmp;
    if (tmp != login) {
        cout << "Wrong login\n";
        return false;
    }
    cout << "Enter password:\n";
    cin >> tmp;
    if (tmp != password) {
        cout << "Wrong password\n";
        return false;
    }
    authStatus = true;
    return authStatus;
}
void Account::changePass() {
    std::string newpass;
    if (getAuthStatus()){
        cout << "\nenter new pass:";
    cin >> newpass;
    password = newpass;
    }
    else
        cout << "authorize first!";
}
void Account::changePass(AdminAccount &admin) {
    std::string newpass;
    if (admin.getAuthStatus()) {
        cout << "\nenter new pass:";
        cin >> newpass;
        password = newpass;
    }
    else
        cout << "authorize first!";
}

void Account::reverseById(Account* arr, int size) {
    Account uptmp;
    for (int i = 0, j = size - 1; i < size / 2; i++, j--) {
        uptmp = arr[i];
        arr[i] = arr[j];
        arr[j] = uptmp;
    }
}

void Account::reverseById(vector<Account>& arr, int size) {
    Account uptmp;
    for (int i = 0, j = size - 1; i < size / 2; i++, j--) {
        uptmp = arr[i];
        arr[i] = arr[j];
        arr[j] = uptmp;
    }
}

void Account::push_back(vector<Account>& arr, int& size, Account add) {
    arr.push_back(add);
    size = (int)(arr.size());
}

void Account::swap(Account& first, Account& second) {
    Account tmp = first;
    first = second;
    second = tmp;
}

void Account::sortDec(Account* arr, int size) {
    bool sort_or_not;
    do {
        sort_or_not = true;
        for (int i = 0; i < size - 1; i++) {
            if (arr[i].getId() < arr[i + 1].getId()) {
                swap(arr[i], arr[i + 1]);
                sort_or_not = false;
            }
        }
        for (int i = size - 1; i >= 1; i--) {
            if (arr[i].getId() > arr[i - 1].getId()) {
                swap(arr[i], arr[i - 1]);
                sort_or_not = false;
            }
        }
    } while (!sort_or_not);
}
void Account::operator+(const int c) {
    id += c;
}

void Account::operator=(Account& c) {
    id = c.id;
    login = c.getLogin();
    //password = c.getPass(); // Потрібно вирішити, чи копіювати пароль
}

char& Account::operator[](const int c) {
    if (c >= 0 && c < login.size()) {
        return login[c];
    }
    throw std::out_of_range("Index out of bounds");
}

void Account::operator-() {
    id = -id;
}

Account::operator int() {
    return id;
}

void Account::operator++(int) { // Постфіксний інкремент
    id++;
}

void Account::operator--(int) { // Постфіксний декремент
    id--;
}

void Account::info() {
    cout << "Account ID: " << id << ", Login: " << login << " Pass:" << password << endl;
}

string Account::getPass() {
    if (auth()) return password;
    return ""; // Або інше значення за замовчуванням, якщо авторизація не вдалася
}

bool Account::getAuthStatus() const {
    return authStatus;
}

int Account::getId() const {
    return id;
}

int Account::getCounter() {
    return counter;
}

string Account::getLogin() const {
    return login;
}

