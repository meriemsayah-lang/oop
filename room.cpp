#include "room.h"
#include <QFileInfo>
#include <QMessageBox>
#include <QDebug>
Room::Room(const std::string &roomNumber, int capacity) : roomNumber(roomNumber)
{
    setCapacity(capacity);
}
void Room::setCapacity(int capacity)
{
    this->capacity = capacity > 0 ? capacity : 0;
}
int Room ::getCapacity() const
{
    return capacity;
}
std::string Room ::getRoomNumber() const
{
    return roomNumber;
}

bool Room::isFull() const
{
    return currentSize() >= capacity;
}
bool Room ::isEmpty() const
{
      for (const auto &w : students)
    {
        if (auto s = w.lock())
            return false;
    }
    return true;
}
bool Room::addStudent(std::shared_ptr<Student> student)

{
   
  
    if (currentSize() >= capacity)
        return false;
    

    for (const auto &w : students)
    {
        auto s = w.lock(); // make it shared to access the obj

        if (s && s->getId() == student->getId())
            return false;
    }

  
    students.push_back(student); // it will be weak

    return true;
}
int Room::currentSize() const
{
    int count = 0;

    for (const auto &w : students)
    {
        if (auto s = w.lock())
            count++;
    }

    return count;
}
bool Room::removeStudent(std::shared_ptr<Student> student)
{
   
    if (isEmpty())
        return false;
    for (auto it = students.begin(); it != students.end(); ++it)
    {
        auto s = (*it).lock();
        if (s && s->getId() == student->getId())
        {
          
            students.erase(it);
            return true;
        }
    }
    return false;
}
void Room ::display() const
{

    std::cout << "this is the room " << roomNumber << std::endl;
    std::cout << "it can hold " << capacity << " students " << std::endl;
    if(students.empty()){
         std::cout << "there is not occupants yet  " << std::endl;
         return ;
    }
    
    std::cout << "the current occupents are " << std::endl;

    for (const auto &student : students)
    {
        auto s = student.lock();

        if (s) // check that it is not expired
        {

            s->display();
        }
    }
  
}
void Room ::setRoomNumber(const  std::string & r){
    roomNumber = r ;
}

bool Room::findStudentById(int id) const{
    for(const auto & student : students){
        auto s = student.lock();
        if(s && s->getId()==id){
            return true ;
        }
    }
    return  false ;
}
std::vector<std::weak_ptr<Student>> Room::getStudents()const {
    return students ;
}