#include <iostream>
#include "Account.h"
#include "AdminAccount.h"
#include <windows.h> 
using namespace std;

int main() {
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);
    std::cout << "--- Демонстрація класу Account та AdminAccount ---\n\n";

    // 1. Створення об'єктів Account та AdminAccount
    std::cout << "1. Створення об'єктів:\n";
    Account user1("pass123", "user_alpha");
    Account user2("qwerty", "user_beta");
    Account user3; // Використання конструктора за замовчуванням
    AdminAccount admin1("admin_pwd", "boss_admin");

    std::cout << "\nПоточний лічильник Account: " << Account::getCounter() << std::endl;
    user1.info();
    user2.info();
    user3.info();
    admin1.info();

    // 2. Демонстрація аутентифікації
    std::cout << "\n2. Демонстрація аутентифікації:\n";
    std::cout << "Спробуємо авторизувати user1 (введіть 'user_alpha' та 'pass123'):\n";
    if (user1.auth()) {
        std::cout << "Авторизація user1 успішна!\n";
    }
    else {
        std::cout << "Авторизація user1 не вдалася.\n";
    }
    user1.info();

    std::cout << "\nСпробуємо авторизувати admin1 (введіть 'boss_admin' та 'admin_pwd'):\n";
    if (admin1.auth()) {
        std::cout << "Авторизація admin1 успішна!\n";
    }
    else {
        std::cout << "Авторизація admin1 не вдалася.\n";
    }
    admin1.info();

    // 3. Зміна пароля
    std::cout << "\n3. Демонстрація зміни пароля:\n";
    std::cout << "user1 змінює свій пароль (потрібна авторизація).\n";
    user1.changePass(); // Попросить ввести новий пароль (якщо авторизований)
    user1.info();

    std::cout << "\nadmin1 змінює пароль user2:\n";
    // Щоб AdminAccount міг знайти Account, нам потрібна колекція.
    // Для цього прикладу, AdminAccount::changeUserPassword приймає пряму посилання на об'єкт.
    admin1.changeUsrPass(user2);
    user2.info(); // Перевіряємо, чи змінився пароль user2

    // 4. Демонстрація статичних методів для масиву Account
    std::cout << "\n4. Демонстрація статичних методів (масив):\n";
    Account accounts_arr[] = { Account("p1", "login1"), Account("p3", "login3"), Account("p2", "login2") };
    int arr_size = sizeof(accounts_arr) / sizeof(accounts_arr[0]);

    std::cout << "Масив до сортування:\n";
    for (int i = 0; i < arr_size; ++i) accounts_arr[i].info();

    Account::sortDec(accounts_arr, arr_size);
    std::cout << "Масив після сортування (спадний порядок по ID):\n";
    for (int i = 0; i < arr_size; ++i) accounts_arr[i].info();

    Account::reverseById(accounts_arr, arr_size);
    std::cout << "Масив після реверсу:\n";
    for (int i = 0; i < arr_size; ++i) accounts_arr[i].info();

    // 5. Демонстрація статичних методів для вектора Account
    std::cout << "\n5. Демонстрація статичних методів (вектор):\n";
    std::vector<Account> accounts_vec;
    int vec_size = 0; // Початковий розмір

    Account::push_back(accounts_vec, vec_size, Account("vec_pass1", "vec_user1"));
    Account::push_back(accounts_vec, vec_size, Account("vec_pass2", "vec_user2"));
    Account::push_back(accounts_vec, vec_size, Account("vec_pass3", "vec_user3"));

    std::cout << "Вектор до реверсу:\n";
    for (Account& acc : accounts_vec) acc.info();

    Account::reverseById(accounts_vec, vec_size);
    std::cout << "Вектор після реверсу:\n";
    for (Account& acc : accounts_vec) acc.info();

    // 6. Демонстрація перевантажених операторів
    std::cout << "\n6. Демонстрація перевантажених операторів:\n";
    Account op_test_acc("op_pass", "op_login");
    op_test_acc.info();

    op_test_acc + 5; // operator+
    op_test_acc.info();

    Account assigned_acc;
    assigned_acc = op_test_acc; // operator=
    assigned_acc.info();

    try {
        std::cout << "Перший символ логіна op_test_acc: " << op_test_acc[0] << std::endl; // operator[]
        op_test_acc[0] = 'X';
        std::cout << "Логін op_test_acc після зміни: " << op_test_acc.getLogin() << std::endl;
        // std::cout << op_test_acc[100] << std::endl; // Спровокувати виняток
    }
    catch (const std::out_of_range& e) {
        std::cerr << "Помилка: " << e.what() << std::endl;
    }

    - op_test_acc; // operator-
    op_test_acc.info();

    int id_as_int = op_test_acc; // operator int()
    std::cout << "ID op_test_acc як int: " << id_as_int << std::endl;

    op_test_acc++; // operator++(int)
    op_test_acc.info();

    op_test_acc--; // operator--(int)
    op_test_acc.info();

    // 7. Демонстрація getPass() - пам'ятаємо, що він інтерактивний
    std::cout << "\n7. Демонстрація getPass() (потребує авторизації):\n";
    std::cout << "Спробуємо отримати пароль user1 (введіть 'user_alpha' та 'new_secure_pass_for_beta' якщо змінювали):\n";
    std::string retrieved_pass = user1.getPass();
    if (!retrieved_pass.empty()) {
        std::cout << "Отриманий пароль user1: " << retrieved_pass << std::endl;
    }
    else {
        std::cout << "Пароль user1 не отримано (неавторизовано).\n";
    }

    std::cout << "\n--- Демонстрація завершена ---\n";

    return 0;
}
