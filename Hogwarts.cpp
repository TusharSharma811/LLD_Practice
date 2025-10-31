#include <iostream>
#include <bits/stdc++.h>

using namespace std;

/*

class Student{

    string name;
    int trait ;
    bool promoted ;

    public:
        Student(string name, int trait);

}

class Spell{
    string name;
    int strength ;

    public:
        Spell(string spellname , int strength) ;
}

class House{

    string name ;
    int trait ;
    int health ;
    int maxHealth ;
    int lastPromoted ;

    vector<Student*> students ;
    map<int , Spell*> spells ;

    public:
        House(string name , int trait , int maxHealth) ;
        bool enrollStudent(string name , int trait);
        void addSpell(string spellName , int day) ;
        void checkSpells();
        void printStatus();
        void printSpells(int startDay , int endDay);
        void exile(string student1 , string student2);
        void promoteStudent() ;

}


class Hogwarts{
    // House name -> House Object Mapping
    unordered_map<string, House*> houses ;



    public :
        Hogwarts() ; //Constructor initialise all the house objects and store it in house map.
        bool enrollStudent(string name, int trait) ;
        void addSpell(string spellName, string houseName, int day);
        void checkSpells();
        void printSpells(int startday , int endDay);
        void promoteStudent(string houseName);
        void printStudents() ;
        void exile(string houseName , string student1 , string student2);

}



*/

bool checkPalindrome(string &str)
{
    int left = 0;
    int right = str.size() - 1;

    while (left <= right)
    {
        if (str[left] != str[right])
        {
            return false;
        }

        left++;
        right--;
    }
    return true;
}

class Student
{
public:
    string name;
    int trait;
    bool promoted;

    Student(string name, int trait)
    {
        this->name = name;
        this->trait = trait;
        this->promoted = false;
    }
};

class Spell
{
public:
    string name;
    int strength;

    Spell(string spellname, int strength)
    {
        this->name = spellname;
        this->strength = strength;
    }
};

class House
{
public:
    string name;
    int trait;
    int health;
    int maxHealth;
    int lastPromoted;
    int numberOfStudents;
    int numberOfCorrectSpells;

    vector<Student *> students;
    map<int, Spell *> spells;

    House(string name, int trait, int maxHealth)
    {
        this->name = name;
        this->trait = trait;
        this->maxHealth = maxHealth;
        this->health = maxHealth;
        this->lastPromoted = -1;
        this->numberOfStudents = 0;
        this->numberOfCorrectSpells = 0;
    }
    bool enrollStudent(string name, int trait)
    {
        if (numberOfStudents < 5)
        {
            Student *newStudent = new Student(name, trait);
            students.push_back(newStudent);
            this->numberOfStudents++;
            return true;
        }

        else
        {
            return false;
        }
    }
    void addSpell(string spellName, int day)
    {
        Spell *newSpell = new Spell(spellName, 20 * (this->numberOfStudents));
        spells[day] = newSpell;
        cout << "Spell added " << newSpell->name << '\n';
    }
   void checkSpells()
{
     numberOfCorrectSpells = 0;
    for (auto it = spells.begin(); it != spells.end();)
    {
        Spell *spell = it->second;
        if (!checkPalindrome(spell->name))
        {
            this->health -= spell->strength;
            delete spell;
            it = spells.erase(it); // safe erase and move

            if (this->health <= 0)
            {
                for (Student *s : students)
                    delete s;
                students.clear();

                for (auto &p : spells)
                    delete p.second;
                spells.clear();

                this->health = this->maxHealth;
                break; // exit early — house reset
            }
        }
        else
        {
            this->numberOfCorrectSpells++;
            ++it;
        }
    }
}
    void printStatus()
    {
        int totalSpells = this->spells.size();
        cout << '\n';
        cout << "House: " << this->name << '\n';
        cout << "Health: " << this->health << '\n';
        cout << "Students: " << this->numberOfStudents << '\n';
        cout << "Total Spells: " << totalSpells << '\n';
        cout << "Correct spells: " << this->numberOfCorrectSpells << '\n';
        cout << "Wrong Spells: " << totalSpells - numberOfCorrectSpells << '\n';
        if (totalSpells == 0)
    cout << "Accuracy: N/A (no spells)\n";
else
    cout << "Accuracy: " 
         << (static_cast<double>(numberOfCorrectSpells) / totalSpells) * 100 
         << "%\n";
    }
    void printSpells(int day)
    {
        if (spells.find(day) != spells.end())
            cout << this->name << "\n" << spells[day]->name << " " << spells[day]->strength << '\n';
    }
    void exile(string student1, string student2)
    {

        Student *st1 = nullptr;
        Student *st2 = nullptr;
        int removalIndx = -1;
        for (int i = 0; i < students.size(); i++)
        {

            if (students[i]->name == student1)
            {
                st1 = students[i];
            }
            else if (students[i]->name == student2)
            {
                st2 = students[i];
                removalIndx = i;
            }
        }
        if (st1 == nullptr || st2 == nullptr)
            return;
        if (st2->promoted)
        {
            cout << "Can not exile promoted student.\n";
            return;
        }
        else
        {
            students.erase(students.begin() + removalIndx);
            this->numberOfStudents--;
            cout << "Student exiled " << st2->name << '\n';
            delete st2;
        }
    }
    void promoteStudent()
    {
        this->lastPromoted++;
        if (lastPromoted >= students.size())
        {
            lastPromoted--;
            cout << "Can not promote more students\n";
            return;
        }
        students[lastPromoted]->promoted = true;
    }

    void printStudents()
    {
        cout << "\nHouse name : " << this->name << '\n';
        for (int i = 0; i < students.size(); i++)
        {
            cout << students[i]->name << '\n';
        }
    }
};

class Hogwarts
{
    // House name -> House Object Mapping
    map<string, House *> houses;

public:
    Hogwarts()
    {
        houses["Seekers"] = new House("Seekers", 1, 100);
        houses["Keepers"] = new House("Keepers", 2, 220);
        houses["Chasers"] = new House("Chasers", 4, 90);
        houses["Beaters"] = new House("Beaters", 8, 130);
    }
    bool enrollStudent(string name, int trait)
    {
        for (auto &house : houses)
        {
            if (house.second->trait == trait)
            {
                return house.second->enrollStudent(name, trait);
            }
            
        }
        return false;
    }
    void addSpell(string spellName, string houseName, int day)
    {
        houses[houseName]->addSpell(spellName, day);
    }
    void checkSpells()
    {
        for (auto &house : houses)
        {
            (house.second)->checkSpells();
        }
    }
    void printSpells(int startday, int endDay)
    {
        for (int i = startday; i <= endDay; i++)
        {
            for (auto &house : houses)
            {
                (house.second)->printSpells(i);
            }
            cout << '\n';
        }
    }
    void promoteStudent(string houseName)
    {
        houses[houseName]->promoteStudent();
        cout << "Student promoted\n";
    }
    void printStudents()
    {

        for (auto &house : houses)
        {
            (house.second)->printStudents();
        }
    }

    void printStatus()
    {

        for (auto &house : houses)
        {
            (house.second)->printStatus();
        }
    }
    void exile(string houseName, string student1, string student2)
    {
        houses[houseName]->exile(student1, student2);
    }
};

int main()
{

    Hogwarts hogwarts;

    size_t enrolledStudents = 0;
    enrolledStudents += hogwarts.enrollStudent("Harry", 1) ? 1 : 0;
    enrolledStudents += hogwarts.enrollStudent("Ron", 2) ? 1 : 0;
    enrolledStudents += hogwarts.enrollStudent("Hermione", 4) ? 1 : 0;
    enrolledStudents += hogwarts.enrollStudent("Draco", 8) ? 1 : 0;
    enrolledStudents += hogwarts.enrollStudent("Luna", 16) ? 1 : 0;
    enrolledStudents += hogwarts.enrollStudent("Luna", 10) ? 1 : 0;
    enrolledStudents += hogwarts.enrollStudent("Neville", 1) ? 1 : 0;
    enrolledStudents += hogwarts.enrollStudent("Fred", 1) ? 1 : 0;
    enrolledStudents += hogwarts.enrollStudent("George", 1) ? 1 : 0;
    enrolledStudents += hogwarts.enrollStudent("Ginny", 1) ? 1 : 0;
    enrolledStudents += hogwarts.enrollStudent("Parvati", 1) ? 1 : 0;
    enrolledStudents += hogwarts.enrollStudent("Seamus", 2) ? 1 : 0;
    enrolledStudents += hogwarts.enrollStudent("Dean", 2) ? 1 : 0;
    enrolledStudents += hogwarts.enrollStudent("Lavender", 8) ? 1 : 0;
    enrolledStudents += hogwarts.enrollStudent("Cho", 3) ? 1 : 0;
    cout << "Enrolled students: " << enrolledStudents << endl;

    hogwarts.promoteStudent("Seekers");
    hogwarts.promoteStudent("Keepers");
    hogwarts.promoteStudent("Keepers");

    hogwarts.addSpell("madams", "Seekers", 3);
    hogwarts.addSpell("aasaa", "Seekers", 1);
    hogwarts.addSpell("eve", "Keepers", 3);
    hogwarts.addSpell("ppooppoopp", "Beaters", 1);
    hogwarts.addSpell("yes", "Keepers", 2);
    hogwarts.addSpell("spelleps", "Chasers", 2);
    hogwarts.addSpell("accicca", "Beaters", 2);
    hogwarts.addSpell("fgdbjhka", "Chasers", 1);
    hogwarts.addSpell("racecar", "Chasers", 3);
    hogwarts.addSpell("wow", "Seekers", 2);
    hogwarts.addSpell("hello", "Beaters", 3);
    hogwarts.addSpell("da", "Keepers", 1);
    hogwarts.addSpell("wwoww", "Seekers", 2);

    hogwarts.exile("Seekers", "Harry", "Neville");
    hogwarts.addSpell("wwwowww", "Seekers", 4);

    hogwarts.enrollStudent("Maddie", 1);
    hogwarts.exile("Seekers", "Maddie", "Harry");

    hogwarts.printStudents();

    hogwarts.checkSpells();

    hogwarts.printStatus();

    hogwarts.printSpells(2, 4);

    hogwarts.printStudents();

    return 0;
}
