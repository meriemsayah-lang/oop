#include "university.h"
University::University(const std::string &name, int capacity, int numberOfDorms) : name(name)
{
    setCapacity(capacity);
    setNumberOfDorms(numberOfDorms);
}
void University::setCapacity(int capacity)
{
    this->capacity = capacity > 0 ? capacity : 0;
}
void University::setNumberOfDorms(int numberOfDorms)
{
    this->numberOfDorms = numberOfDorms > 0 ? numberOfDorms : 0;
}

bool University::addStudent(std::shared_ptr<Student> student)
{
    if (!student)
        return false;
    if (isFull())
    {
       return false;
    }
    for (const auto &s : students)
    {
        if (s->getId() == student->getId())
        {

            return false;
        }
    }

    students.push_back(student);

    return true;
}
bool University::removeStudent(std::shared_ptr<Student> student)
{
    if (!student)
        return false;

    // remove from the dorms
    for (auto &d : dorms)
    {
        if (d->removeStudent(student))
        {
            break;
        }
    }

    // remove from the university
    for (auto it = students.begin(); it != students.end(); ++it)
    {
        if ((*it)->getId() == student->getId())
        {
            students.erase(it);
            return true;
        }
    }

    return false;
}
void University::display() const
{

    for (const auto &dorm : dorms)
    {
        dorm->display();
    }
}
bool University ::addDorm(std::unique_ptr<Dormitory> d)
{
    if (dorms.size() >= numberOfDorms)
    {
        return false;
    }
    for (const auto &dorm : dorms)
    {
        if (d->getName() == dorm->getName())
        {

            return false;
        }
    }
    dorms.push_back(std::move(d));
    return true;
}
bool University::isFull() const
{
    return students.size() >= static_cast<size_t>(capacity);
}
bool University ::isEmpty() const
{
    return students.empty();
}
void University::saveStudentsInFile() const
{

    std::ofstream MyFile("students.txt");
    if (!MyFile)
    {

        return;
    }

    for (const auto &student : students)
    {
        MyFile << student->getName() << ",";
        MyFile << student->getId() << ",";
        MyFile << student->getAcademicYear() << ",";
        MyFile << (student->getIntOrExt() ? "true" : "false") << ",";
        std::string room = "";

        if (student->getIntOrExt())
        {
            for (const auto &dorm : dorms)
            {
                std::string r = dorm->findStudentRoomById(student->getId());
                if (!r.empty())
                {
                    room = r;
                    break;
                }
            }
        }
        MyFile << room;
        MyFile << std::endl;
    }
}

void University::loadStudentsFromFile()
{
    students.clear();

    std::ifstream file("students.txt");
    if (!file)
    {

        return;
    }

    std::string line;

    while (getline(file, line))
    {
        std::stringstream ss(line);
        std::string token;

        std::string name;
        int id;
        std::string year;
        bool internal;
        std::string roomNumber;

        getline(ss, name, ',');
        getline(ss, token, ',');

        if (token.empty() || !std::all_of(token.begin(), token.end(), ::isdigit))
        {

            continue;
        }

        id = std::stoi(token);

        getline(ss, year, ',');

        getline(ss, token, ',');
        internal = (token == "true");

        getline(ss, roomNumber, ',');

        auto student = std::make_shared<Student>(name, id, year, internal);
        students.push_back(student);

        bool found = false;
        if (internal && !roomNumber.empty())
        {
            for (auto &dorm : dorms)
            {
                for (auto &room : dorm->getRooms())
                {
                    if (room->getRoomNumber() == roomNumber)
                    {
                        room->addStudent(student);
                        found = true;
                        break;
                    }
                }
                if (found)
                {
                    break;
                }
            }
        }
    }
}

void University::saveDormsInFile() const
{
    std::ofstream file("dorms.txt");
    if (!file)
    {

        return;
    }
    for (const auto &dorm : dorms)
    {
        file << dorm->getName() << ",";
        file << dorm->getCapacity() << ",";
        file << dorm->getRestaurant().getName() << ",";
        file << dorm->getRestaurant().getCapacity() << std::endl;

        for (const auto &room : dorm->getRooms())
        {
            file << room->getRoomNumber() << ",";
            file << room->getCapacity() << std::endl;
        }
        file << std::endl;
    }
}
void University ::loadDormsFromFile()
{
    dorms.clear();
    std::ifstream file("dorms.txt");

    if (!file)
    {

        return;
    }
    std::string line;
    while (getline(file, line))
    {
        if (line.empty())
        {
            continue;
        }
        std::string token;
        std::string name;
        int dormcapacity = 0;
        std::string RestName;
        int RestCapacity = 0;

        std::stringstream ss(line);

        getline(ss, name, ',');

        getline(ss, token, ',');
        if (!token.empty() && std::all_of(token.begin(), token.end(), ::isdigit))
        {
            dormcapacity = std::stoi(token);
        }

        getline(ss, RestName, ',');

        getline(ss, token, ',');

        if (!token.empty() && std::all_of(token.begin(), token.end(), ::isdigit))
        {
            RestCapacity = std::stoi(token);
        }

        auto dorm = std::make_unique<Dormitory>(name, dormcapacity, RestName, RestCapacity);

        while (getline(file, line) && !line.empty())
        {
            std::stringstream ss(line);
            std::string token;

            getline(ss, token, ',');
            std::string roomNumber = token;

            getline(ss, token, ',');
            int roomcapacity = 0;
            if (!token.empty() && std::all_of(token.begin(), token.end(), ::isdigit))
                roomcapacity = std::stoi(token);

            auto room = std::make_unique<Room>(roomNumber, roomcapacity);
            dorm->addRoom(std::move(room));
        }
        addDorm(std::move(dorm));
    }
}

const std::vector<std::shared_ptr<Student>> &University::getStudents() const
{
    return students;
}
bool University::removeStudentById(int id)
{
    for (auto it = students.begin(); it != students.end(); ++it)
    {
        if ((*it)->getId() == id)
        {
            removeStudent(*it); // it is shared_ptr
            return true;
        }
    }
    return false;
}
bool University ::removeDorm(const std::string &dormName)
{
    auto it = remove_if(dorms.begin(), dorms.end(), [&dormName](const std::unique_ptr<Dormitory> &dorm)
                        { return dorm->getName() == dormName; });
    if (it == dorms.end())
    {
        return false;
    }
    dorms.erase(it, dorms.end());
    return true;
}
const std::vector<std::unique_ptr<Dormitory>> &University::getDorms() const
{
    return dorms;
}