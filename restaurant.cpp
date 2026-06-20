#include "restaurant.h"
Restaurant::Restaurant(const std::string &name, int capacity) : name(name)
{
    setCapacity(capacity);
 
}
void Restaurant::setCapacity(int capacity)
{
    this->capacity = capacity > 0 ? capacity : 0;
}
const std::string &  Restaurant ::getName() const
{
    return name;
}
int Restaurant::getCapacity() const
{
    return capacity;
}

bool Restaurant::isFull() const
{
   return students.size() >= static_cast<size_t>(capacity);
}


    bool Restaurant::isEmpty() const
{
    for (const auto& student : students)
    {
        if (student.lock())//convert the weak to shared pointer and then we check that it is not expired 
            return false;
    }

    return true;//the lock return nullptr for all pointers 
}

bool Restaurant ::addStudent(std::shared_ptr<Student> student)
{
    
    if (!student) return false;
    
    cleanUp();//check the correct size 
    if (!isFull())
    {
        for (const auto &s : students)
        {
            auto a = s.lock();//it can return nullptr so we need to check 
            if (a && a->getId() == student->getId())
            {
                
                return false;
                
            }
        }
        students.push_back(student);
       
        return true;
    }
    
    return false;
}
bool Restaurant ::removeStudent(int id)
{
    cleanUp();
    
        for (auto it = students.begin(); it != students.end(); ++it)
        {
            auto s = (*it).lock();
            if (s && s->getId() == id)
            {
                students.erase(it);
                return true;
            }
        }
    
    return false;
}
void Restaurant::display() const
{

  
    dailyMenu.display();
}
void Restaurant::cleanUp()
{
    students.erase(std::remove_if(students.begin(), students.end(), [](const std::weak_ptr<Student> &w)
                                  { return w.expired(); }),
                   students.end());
}
 Menu& Restaurant::getMenu() 
{
    return dailyMenu;
}
const std::vector<std::weak_ptr<Student>>& Restaurant::getStudents() const
{
    return students;
}
void Restaurant::setName(const std::string& name)
{
    this->name = name;
}
void Restaurant::saveToFile()const 
{
    std::ofstream file("menu.txt");
    if(!file) return;

    for(const auto &item : dailyMenu.getBreakfast())
        file << "Breakfast," << item << "\n";

    for(const auto &item : dailyMenu.getLunch())
        file << "Lunch," << item << "\n";

    for(const auto &item : dailyMenu.getDinner())
        file << "Dinner," << item << "\n";
}


  void Restaurant::loadFromFile()
{
    std::ifstream file("menu.txt");
    if(!file.is_open()) return;

    dailyMenu.clearAll();

    std::string line;
    while(std::getline(file, line))
    {
        std::stringstream ss(line);
        std::string category, item;

        std::getline(ss, category, ',');
        std::getline(ss, item);

        if(category == "Breakfast")
            dailyMenu.addBreakfast(item);
        else if(category == "Lunch")
            dailyMenu.addLunch(item);
        else if(category == "Dinner")
            dailyMenu.addDinner(item);
    }
}





 
