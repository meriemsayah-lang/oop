 #include "student.h"
Student::Student(const std::string &name, int id, const std::string &academicYear, bool internal ) : name(name), academicYear(academicYear), internal(internal)
{
    setId(id);
}
void Student::setId(int id)
{
    this->id = id > 0 ? id : 0;
}
std::string Student ::getName() const
{
    return name;
}
std::string Student::getAcademicYear() const
{
    return academicYear;
}
void Student::setAcademicYear(const std::string & e) 
{
    academicYear = e;
}
int Student::getId() const
{
    return id;
}
bool Student ::getIntOrExt() const
{
    return internal;
}
void Student ::display() const
{
    
    std::cout << "the name :            " << name << std::endl;
    std::cout << "the id is:            " << id << std::endl;
    std::cout << "the academic year is: " << academicYear << std::endl;
    if (internal)
    {
        std::cout << "the student is internal  " << std::endl;
       
    }
}

void Student ::setName(const std::string & name ){
    this->name=name; 
}
void Student ::setIntOrExt(bool internal ){
    this->internal =internal ; 
}
