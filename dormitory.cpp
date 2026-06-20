 #include "dormitory.h"
#include <algorithm> 
#include <iostream>
Dormitory::Dormitory(const std::string &name, int capacity, const std::string& restaurantName, int restaurantCapacity) : name(name),
      capacity(capacity),restaurant(restaurantName, restaurantCapacity)

{
    setCapacity(capacity);
}
void Dormitory ::setCapacity(int capacity)
{
    this->capacity = capacity > 0 ? capacity : 0;
}
int Dormitory ::getCapacity() const
{
    return capacity;
}
void Dormitory::setName(const std::string & n){
    name = n ;
}
std::string Dormitory ::getName() const
{
    return name;
}
bool Dormitory ::isFull() const
{
    return rooms.size() >= static_cast<size_t>(capacity);
}
bool Dormitory::isEmpty() const
{
    return rooms.empty();
}
bool Dormitory::addStudent(std::shared_ptr<Student> student)
{

    for (const auto &room : rooms)
    {
        if (room->addStudent(student))
        {
            return true;
        }
    }

    return false;
}
bool Dormitory::removeStudent(std::shared_ptr<Student> student)
{
    for (auto &room : rooms)
    {
       if( room->removeStudent(student)){
          return true ;
       }
    }
    return false ;
}
void Dormitory::display() const
{
    std::cout << "the name of the dorm is " << name << std::endl;
    std::cout << "the total number of rooms " << capacity << std::endl;
    std::cout << "the room info are " << std::endl;

    for (const auto &room : rooms)
    {
        room->display();
    }
}

bool Dormitory::addRoom(std::unique_ptr<Room> r)
{
    if (!isFull())
    {
        rooms.push_back(std::move(r));
        return true;
    }
    return false;
}
const std::vector<std::unique_ptr<Room>> &Dormitory::getRooms() const
{
    return rooms;
}
std::string Dormitory::findStudentRoomById(int id) const
{
    for (const auto &room : rooms)
    {
        if (room->findStudentById(id))
            return room->getRoomNumber();
    }
    return "";
}
bool Dormitory ::removeRoom(const std::string &roomNumber)
{
    auto it = remove_if(rooms.begin(), rooms.end(), [&roomNumber](const std::unique_ptr<Room> &room)
                        { return room->getRoomNumber() == roomNumber; });
    if (it == rooms.end())
    {
        return false;
    }
    rooms.erase(it, rooms.end());
    return true;
}
 Room * Dormitory ::findRoom (const std::string & roomNumber)const {
    for(const auto & room :rooms ){
        if(room->getRoomNumber()==roomNumber){
            return room.get();//return the row pointer inside the samrt pointer 
        }
    }
    return nullptr;
}
Restaurant& Dormitory::getRestaurant()
{
    return restaurant;
}

const Restaurant& Dormitory::getRestaurant() const
{
    return restaurant;
}
 bool Dormitory::addStudentToRestaurant(int id){
    auto student=findStudent(id);
     if (!student){
         
     
         return false;
     }
       

    return restaurant.addStudent(student);
 }
 std::shared_ptr<Student>  Dormitory::findStudent(int id){
    for(const auto& room : rooms){
         for (const auto & student :room->getStudents()) {
            auto s =student.lock();
            if(s && s->getId()==id){
               
               return s ;
            }

         }
    }
    
   
    return nullptr ;
 }
 