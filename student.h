 #ifndef STUDENT_H
#define STUDENT_H
#include <iostream>
class Student
{
    std::string name;
    int id;
    std::string academicYear;
    bool internal;
   

public:
    Student(const std::string & = "unkown", int = 0, const std::string & = "0000-0000", bool = false);
    void setId(int);
    std::string getName() const;
    int getId() const;
    std::string getAcademicYear() const;
    bool getIntOrExt() const;
    void display() const;
    void setName(const std::string &);
    void setIntOrExt(bool);
    void setAcademicYear(const std::string &);
};

#endif 