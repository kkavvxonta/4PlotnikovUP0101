#pragma once
#include <string>
#include <vector>

struct Employee {
    int id = 0;
    std::string name;
    std::string position;
    std::string department;
    double salary = 0;
};

struct Product {
    int id = 0;
    std::string code;
    std::string name;
    double price = 0;
    int stock = 0;
};

struct Order {
    int id = 0;
    std::string number;
    std::string date;
    std::string customer;
    double total = 0;
    std::string status;
};