
struct Gladiator{
    string name 
    int rank 
    int stamina  
    int wins 
    bool isChampion 
}


struct Weapon{
    string name 
    int power 
    int level 
    int day 
}


class Team{
    string name 
    //Gladiators in a team
    vector<Gladiator> gladiators
    //day -> weapon mapping 
    map<int,Weapon> weaponsByDay
    int score
    int gold
}

class Arena{
    // teams in arena , teamName -> Team
    map<string , Team> teams

}