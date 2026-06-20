#ifndef UNIVERSITY_H
#define UNIVERSITY_H
#include "student.h"
#include "dormitory.h"

#include <memory>
#include <vector>
#include <sstream>
#include <fstream>
#include <string>
#include <cctype>
class University
{
    std::string name;
    int capacity;
    int numberOfDorms;
    std::vector<std::shared_ptr<Student>> students;
    std::vector<std::unique_ptr<Dormitory>> dorms;

public:
    University(const std::string & = " unkown ", int = 0, int = 0);
    bool addStudent(std::shared_ptr<Student>);
    bool removeStudent(std::shared_ptr<Student>);
    void setCapacity(int);
    void setNumberOfDorms(int);
    void display() const;
    bool addDorm(std::unique_ptr<Dormitory>);
    bool isFull() const;
    bool isEmpty() const;
    void saveStudentsInFile() const;
    void loadStudentsFromFile();
    void saveDormsInFile() const;
    void loadDormsFromFile();
    const std::vector<std::shared_ptr<Student>> &getStudents() const;
    bool removeStudentById(int id);
    const std::vector<std::unique_ptr<Dormitory>> &getDorms() const;
    bool removeDorm(const std::string &);
};
#endif