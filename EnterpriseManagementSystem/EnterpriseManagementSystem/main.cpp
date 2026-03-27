#include "Database.h"
#include <iostream>
#include <string>
#include <sstream>

using namespace std;

Database db;
bool loggedIn = false;
string currentUser;

// Функция для экранирования апострофов
string escape(const string& str) {
    string result;
    for (char c : str) {
        if (c == '\'') result += "''";
        else result += c;
    }
    return result;
}

// ==================== АВТОРИЗАЦИЯ ====================
bool login() {
    string username, password;

    cout << "========================================\n";
    cout << "   СИСТЕМА УПРАВЛЕНИЯ ПРЕДПРИЯТИЕМ\n";
    cout << "========================================\n\n";
    cout << "Логин: ";
    getline(cin, username);
    cout << "Пароль: ";
    getline(cin, password);

    // Удаляем все лишние символы
    while (!username.empty() && (username.back() == ' ' || username.back() == '\r' || username.back() == '\n'))
        username.pop_back();
    while (!password.empty() && (password.back() == ' ' || password.back() == '\r' || password.back() == '\n'))
        password.pop_back();

    // Простой запрос без N'' для латиницы
    stringstream sql;
    sql << "SELECT UserID, Username FROM Users WHERE Username = '" << username
        << "' AND PasswordHash = HASHBYTES('SHA2_256', '" << password << "')";

    cout << "\nSQL: " << sql.str() << "\n";

    vector<vector<string>> result;
    if (db.query(sql.str(), result) && !result.empty()) {
        currentUser = result[0][1];
        loggedIn = true;
        cout << "\n[+] Добро пожаловать, " << currentUser << "!\n";
        return true;
    }
    else {
        cout << "\n[-] Неверный логин или пароль!\n";
        return false;
    }
}

// ==================== ВСПОМОГАТЕЛЬНЫЕ ФУНКЦИИ ====================
void clearScreen() { system("cls"); }

void pause() {
    cout << "\nНажмите Enter...";
    cin.ignore();
    cin.get();
}

// ==================== УПРАВЛЕНИЕ СОТРУДНИКАМИ ====================
void showEmployees() {
    vector<vector<string>> rows;
    if (db.query("SELECT EmployeeID, LastName + ' ' + FirstName as FullName, Position, Salary FROM Employees WHERE IsActive = 1", rows)) {
        cout << "\n=== СПИСОК СОТРУДНИКОВ ===\n";
        cout << "ID\tФИО\t\t\tДолжность\t\tЗарплата\n";
        cout << "------------------------------------------------------------\n";
        for (auto& row : rows) {
            cout << row[0] << "\t" << row[1] << "\t\t" << row[2] << "\t\t" << row[3] << "\n";
        }
    }
    else {
        cout << "Нет данных\n";
    }
}

void addEmployee() {
    string firstName, lastName, middleName, position, email, phone;
    double salary;
    int departmentId;

    cout << "Фамилия: ";
    cin.ignore();
    getline(cin, lastName);
    cout << "Имя: ";
    getline(cin, firstName);
    cout << "Отчество (Enter - пропустить): ";
    getline(cin, middleName);
    cout << "Должность: ";
    getline(cin, position);
    cout << "ID отдела (1-4): ";
    cin >> departmentId;
    cout << "Зарплата: ";
    cin >> salary;
    cin.ignore();
    cout << "Email (Enter - пропустить): ";
    getline(cin, email);
    cout << "Телефон (Enter - пропустить): ";
    getline(cin, phone);

    string safeFirstName = escape(firstName);
    string safeLastName = escape(lastName);
    string safeMiddleName = escape(middleName);
    string safePosition = escape(position);
    string safeEmail = escape(email);
    string safePhone = escape(phone);

    stringstream sql;
    sql << "INSERT INTO Employees (";
    sql << "FirstName, LastName, MiddleName, Position, DepartmentID, ";
    sql << "HireDate, Salary, Email, Phone, IsActive";
    sql << ") VALUES (";
    sql << "N'" << safeFirstName << "', ";
    sql << "N'" << safeLastName << "', ";

    if (safeMiddleName.empty()) {
        sql << "NULL, ";
    }
    else {
        sql << "N'" << safeMiddleName << "', ";
    }

    sql << "N'" << safePosition << "', ";
    sql << departmentId << ", ";
    sql << "GETDATE(), ";
    sql << salary << ", ";

    if (safeEmail.empty()) {
        sql << "NULL, ";
    }
    else {
        sql << "N'" << safeEmail << "', ";
    }

    if (safePhone.empty()) {
        sql << "NULL, ";
    }
    else {
        sql << "N'" << safePhone << "', ";
    }

    sql << "1)";

    if (db.exec(sql.str())) {
        cout << "\n[+] Сотрудник добавлен!\n";
    }
    else {
        cout << "\n[-] Ошибка при добавлении сотрудника!\n";
    }
}

void deleteEmployee() {
    int id;
    cout << "Введите ID сотрудника для удаления: ";
    cin >> id;

    stringstream sql;
    sql << "UPDATE Employees SET IsActive = 0 WHERE EmployeeID = " << id;

    if (db.exec(sql.str())) {
        cout << "\n[+] Сотрудник удален!\n";
    }
    else {
        cout << "\n[-] Ошибка при удалении!\n";
    }
}

// ==================== УПРАВЛЕНИЕ ТОВАРАМИ ====================
void showProducts() {
    vector<vector<string>> rows;
    if (db.query("SELECT ProductID, ProductCode, ProductName, UnitPrice, StockQuantity FROM Products WHERE IsActive = 1", rows)) {
        cout << "\n=== СПИСОК ТОВАРОВ ===\n";
        cout << "ID\tКод\t\tНазвание\t\tЦена\tОстаток\n";
        cout << "------------------------------------------------------------\n";
        for (auto& row : rows) {
            cout << row[0] << "\t" << row[1] << "\t\t" << row[2] << "\t\t" << row[3] << "\t" << row[4] << "\n";
        }
    }
    else {
        cout << "Нет данных\n";
    }
}

void addProduct() {
    string code, name;
    double price;
    int stock;

    cout << "Код товара: ";
    cin.ignore();
    getline(cin, code);
    cout << "Название: ";
    getline(cin, name);
    cout << "Цена: ";
    cin >> price;
    cout << "Остаток: ";
    cin >> stock;

    stringstream sql;
    sql << "INSERT INTO Products (ProductCode, ProductName, CategoryID, UnitPrice, StockQuantity, IsActive) "
        << "VALUES (N'" << escape(code) << "', N'" << escape(name) << "', 1, " << price << ", " << stock << ", 1)";

    if (db.exec(sql.str())) {
        cout << "\n[+] Товар добавлен!\n";
    }
    else {
        cout << "\n[-] Ошибка при добавлении товара!\n";
    }
}

void deleteProduct() {
    int id;
    cout << "Введите ID товара для удаления: ";
    cin >> id;

    stringstream sql;
    sql << "UPDATE Products SET IsActive = 0 WHERE ProductID = " << id;

    if (db.exec(sql.str())) {
        cout << "\n[+] Товар удален!\n";
    }
    else {
        cout << "\n[-] Ошибка при удалении!\n";
    }
}

// ==================== УПРАВЛЕНИЕ ЗАКАЗАМИ ====================
void showOrders() {
    vector<vector<string>> rows;
    if (db.query("SELECT o.OrderID, o.OrderNumber, CONVERT(VARCHAR, o.OrderDate, 23), o.CustomerName, o.TotalAmount, s.StatusName "
        "FROM Orders o JOIN OrderStatuses s ON o.StatusID = s.StatusID", rows)) {
        cout << "\n=== СПИСОК ЗАКАЗОВ ===\n";
        cout << "ID\tНомер\t\tДата\t\tКлиент\t\tСумма\t\tСтатус\n";
        cout << "------------------------------------------------------------\n";
        for (auto& row : rows) {
            cout << row[0] << "\t" << row[1] << "\t" << row[2] << "\t" << row[3] << "\t" << row[4] << "\t" << row[5] << "\n";
        }
    }
    else {
        cout << "Нет данных\n";
    }
}

void createOrder() {
    string customer;
    cout << "Имя клиента: ";
    cin.ignore();
    getline(cin, customer);

    stringstream sql;
    sql << "INSERT INTO Orders (OrderNumber, OrderDate, CustomerName, StatusID, TotalAmount) "
        << "VALUES ('ORD' + CAST(GETDATE() AS VARCHAR), GETDATE(), N'" << escape(customer) << "', 1, 0)";

    if (db.exec(sql.str())) {
        cout << "\n[+] Заказ создан!\n";
    }
    else {
        cout << "\n[-] Ошибка при создании заказа!\n";
    }
}

void deleteOrder() {
    int id;
    cout << "Введите ID заказа для удаления: ";
    cin >> id;

    stringstream sql;
    sql << "DELETE FROM Orders WHERE OrderID = " << id;

    if (db.exec(sql.str())) {
        cout << "\n[+] Заказ удален!\n";
    }
    else {
        cout << "\n[-] Ошибка при удалении!\n";
    }
}

void updateOrderStatus() {
    int id, status;
    cout << "Введите ID заказа: ";
    cin >> id;
    cout << "Новый статус (1-Новый,2-В обработке,3-Отправлен,4-Доставлен,5-Отменен): ";
    cin >> status;

    stringstream sql;
    sql << "UPDATE Orders SET StatusID = " << status << " WHERE OrderID = " << id;

    if (db.exec(sql.str())) {
        cout << "\n[+] Статус заказа обновлен!\n";
    }
    else {
        cout << "\n[-] Ошибка при обновлении!\n";
    }
}

// ==================== ОТЧЕТЫ ====================
void reportEmployeesByDept() {
    vector<vector<string>> rows;
    if (db.query("SELECT d.DepartmentName, COUNT(e.EmployeeID) as Count, ISNULL(AVG(e.Salary), 0) as AvgSalary "
        "FROM Departments d LEFT JOIN Employees e ON d.DepartmentID = e.DepartmentID AND e.IsActive = 1 "
        "GROUP BY d.DepartmentName", rows)) {
        cout << "\n=== СОТРУДНИКИ ПО ОТДЕЛАМ ===\n";
        cout << "Отдел\t\tКол-во\tСр. зарплата\n";
        cout << "--------------------------------\n";
        for (auto& row : rows) {
            cout << row[0] << "\t\t" << row[1] << "\t" << row[2] << "\n";
        }
    }
}

void reportTopProducts() {
    vector<vector<string>> rows;
    if (db.query("SELECT TOP 5 p.ProductName, SUM(od.Quantity) as Sold, SUM(od.Quantity * od.UnitPrice) as Revenue "
        "FROM Products p JOIN OrderDetails od ON p.ProductID = od.ProductID "
        "GROUP BY p.ProductName ORDER BY Revenue DESC", rows)) {
        cout << "\n=== ТОП-5 ТОВАРОВ ===\n";
        cout << "Товар\t\tПродано\tВыручка\n";
        cout << "--------------------------------\n";
        for (auto& row : rows) {
            cout << row[0] << "\t\t" << row[1] << "\t" << row[2] << "\n";
        }
    }
}

void reportLowStock() {
    vector<vector<string>> rows;
    if (db.query("SELECT ProductName, StockQuantity, MinStockLevel FROM Products WHERE StockQuantity < MinStockLevel", rows)) {
        cout << "\n=== ТОВАРЫ С НИЗКИМ ОСТАТКОМ ===\n";
        cout << "Товар\t\tОстаток\tМин. уровень\n";
        cout << "--------------------------------\n";
        for (auto& row : rows) {
            cout << row[0] << "\t\t" << row[1] << "\t" << row[2] << "\n";
        }
    }
}

// ==================== ГЛАВНОЕ МЕНЮ ====================
void showMenu() {
    cout << "\n========================================\n";
    cout << "   СИСТЕМА УПРАВЛЕНИЯ ПРЕДПРИЯТИЕМ\n";
    cout << "========================================\n";
    cout << "Пользователь: " << currentUser << "\n";
    cout << "========================================\n";
    cout << "1. Сотрудники - показать всех\n";
    cout << "2. Сотрудники - добавить\n";
    cout << "3. Сотрудники - удалить\n";
    cout << "4. Товары - показать все\n";
    cout << "5. Товары - добавить\n";
    cout << "6. Товары - удалить\n";
    cout << "7. Заказы - показать все\n";
    cout << "8. Заказы - создать\n";
    cout << "9. Заказы - удалить\n";
    cout << "10. Заказы - изменить статус\n";
    cout << "11. Отчет - сотрудники по отделам\n";
    cout << "12. Отчет - топ-5 товаров\n";
    cout << "13. Отчет - товары с низким остатком\n";
    cout << "0. Выход\n";
    cout << "========================================\n";
    cout << "Выберите: ";
}

bool connectDB() {
    string server, dbname, user, pass;

    cout << "Сервер (по умолч. PC40\\SQLEXPRESS): ";
    getline(cin, server);
    if (server.empty()) server = "PC40\\SQLEXPRESS";

    cout << "База данных (по умолч. EnterpriseDB): ";
    getline(cin, dbname);
    if (dbname.empty()) dbname = "EnterpriseDB";

    cout << "Windows аутентификация? (y/n): ";
    string wa;
    getline(cin, wa);

    if (wa == "y" || wa == "Y") {
        return db.connect(server, dbname);
    }
    else {
        cout << "Логин: ";
        getline(cin, user);
        cout << "Пароль: ";
        getline(cin, pass);
        return db.connect(server, dbname, user, pass);
    }
}

int main() {
    // Устанавливаем кодировку для русского текста
    system("chcp 1251 > nul");
    setlocale(LC_ALL, "Russian");

    cout << "========================================\n";
    cout << "  Enterprise Management System v1.0\n";
    cout << "========================================\n\n";

    if (!connectDB()) {
        cout << "\nОшибка подключения к базе данных!\n";
        pause();
        return 1;
    }

    cout << "\n[+] Подключение к базе данных успешно!\n";
    pause();

    // Авторизация
    clearScreen();
    while (!loggedIn) {
        login();
        if (!loggedIn) {
            cout << "\nПовторить попытку? (y/n): ";
            string retry;
            getline(cin, retry);
            if (retry != "y" && retry != "Y") {
                return 0;
            }
            clearScreen();
        }
    }

    int choice;
    do {
        clearScreen();
        showMenu();
        cin >> choice;

        switch (choice) {
        case 1: showEmployees(); pause(); break;
        case 2: addEmployee(); pause(); break;
        case 3: deleteEmployee(); pause(); break;
        case 4: showProducts(); pause(); break;
        case 5: addProduct(); pause(); break;
        case 6: deleteProduct(); pause(); break;
        case 7: showOrders(); pause(); break;
        case 8: createOrder(); pause(); break;
        case 9: deleteOrder(); pause(); break;
        case 10: updateOrderStatus(); pause(); break;
        case 11: reportEmployeesByDept(); pause(); break;
        case 12: reportTopProducts(); pause(); break;
        case 13: reportLowStock(); pause(); break;
        case 0: cout << "До свидания, " << currentUser << "!\n"; break;
        default: cout << "Неверный выбор\n"; pause();
        }
    } while (choice != 0);

    return 0;
}