#ifndef HOSTEL_STUDENT_H
#define HOSTEL_STUDENT_H

#include <string>
#include <iostream>

class Student {
private:
    int id;
    std::string name;
    std::string department;
    int year;
    std::string contact;

public:
    Student();
    Student(int id, std::string name, std::string department,
            int year, std::string contact);

    int getId() const;
    std::string getName() const;
    std::string getDepartment() const;
    int getYear() const;
    std::string getContact() const;

    void setName(const std::string &name);
    void setDepartment(const std::string &department);
    void setYear(int year);
    void setContact(const std::string &contact);

    void display() const;
};

#endif
