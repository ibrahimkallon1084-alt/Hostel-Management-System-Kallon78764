#include "Student.h"

Student::Student() {
    id = 0;
    name = "";
    department = "";
    year = 0;
    contact = "";
}

Student::Student(int id, std::string name, std::string department,
                 int year, std::string contact) {
    this->id = id;
    this->name = name;
    this->department = department;
    this->year = year;
    this->contact = contact;
}

int Student::getId() const {
    return id;
}

std::string Student::getName() const {
    return name;
}

std::string Student::getDepartment() const {
    return department;
}

int Student::getYear() const {
    return year;
}

std::string Student::getContact() const {
    return contact;
}

void Student::setName(const std::string &name) {
    this->name = name;
}

void Student::setDepartment(const std::string &department) {
    this->department = department;
}

void Student::setYear(int year) {
    this->year = year;
}

void Student::setContact(const std::string &contact) {
    this->contact = contact;
}

void Student::display() const {
    std::cout << "Student ID: " << id << "\n";
    std::cout << "Name: " << name << "\n";
    std::cout << "Department: " << department << "\n";
    std::cout << "Year: " << year << "\n";
    std::cout << "Contact: " << contact << "\n";
}
