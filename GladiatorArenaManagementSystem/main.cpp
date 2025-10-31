#include <bits/stdc++.h>
using namespace std;

struct Gladiator {
    string name;
    int rank;      
    int stamina;   
    int wins;      
    bool isChampion;

    Gladiator() = default;
    Gladiator(const string &n, int r)
        : name(n), rank(r), stamina(100), wins(0), isChampion(false) {}
};

struct Weapon {
    string name;
    int level;             
    unsigned int day;      

    Weapon() = default;
    Weapon(const string &n, unsigned int d)
        : name(n), level(1), day(d) {}

    int power() const {
        return 10 * level;  
    }

    int upgradeCost() const {
        return 20 * level;  
    }
};

class Team {
    public :
    string name;
    int maxMembers = 5;
    vector<Gladiator> gladiators;
    map<unsigned int, Weapon> weaponsByDay; 
    int score = 0;
    int gold = 0;

    Team() = default;
    Team(const string &n) : name(n) {}


    // Sum of all weapon powers
    int totalWeaponPower() const {
        int sum = 0;
        for (const auto &p : weaponsByDay) sum += p.second.power();
        return sum;
    }

    // total stamina across gladiators
    int totalStamina() const {
        int sum = 0;
        for (const auto &g : gladiators) sum += g.stamina;
        return sum;
    }

    // average gladiator rank; if no gladiators => 0
    double averageRank() const {
        if (gladiators.empty()) return 0.0;
        double s = 0;
        for (const auto &g : gladiators) s += g.rank;
        return s / gladiators.size();
    }

    // find gladiator by name; returns index or -1
    int findGladiatorIndex(const string &gname) const {
        for (int i = 0; i < (int)gladiators.size(); ++i)
            if (gladiators[i].name == gname) return i;
        return -1;
    }

    // find weapon by name; returns iterator or end
    map<unsigned int, Weapon>::iterator findWeaponByName(const string &wname) {
        for (auto it = weaponsByDay.begin(); it != weaponsByDay.end(); ++it) {
            if (it->second.name == wname) return it;
        }
        return weaponsByDay.end();
    }

 

    // reset team to defaults (except name and maxMembers)
    void reset() {
        gladiators.clear();
        weaponsByDay.clear();
        score = 0;
        gold = 0;
    }

    // top ranker (gladiator with highest wins). If tie, pick first encountered.
    pair<string,int> topRanker() const {
        if (gladiators.empty()) return {"-", 0};
        const Gladiator *top = &gladiators[0];
        for (const auto &g : gladiators) {
            if (g.wins > top->wins) top = &g;
        }
        return {top->name, top->wins};
    }
};

class Arena {
private:
    unordered_map<string, Team> teams;

    Team& ensureTeamExists(const string &teamName) {
        if (teams.find(teamName) == teams.end()) {
            teams.emplace(teamName, Team(teamName));
        }
        return teams.at(teamName);
    }

public:
    // Enroll Gladiator
    // returns false if team full or duplicate name exists, true on success
    bool enrollGladiator(const string &teamName, const string &name) {
        Team &t = ensureTeamExists(teamName);
        if (t.gladiators.size() >= 6) {
            return false;
        }
        if (t.findGladiatorIndex(name) != -1) {
            return false;
        }
        int newRank = t.gladiators.size() + 1;
        t.gladiators.emplace_back(name, newRank);
        return true;
    }

    // Add Weapon (one per day per team)
    void addWeapon(const string &teamName, const string &weaponName, unsigned int day) {
        Team &t = ensureTeamExists(teamName);
        if (t.weaponsByDay.find(day) != t.weaponsByDay.end()) {
            cout << "Team " << teamName << " already learned a weapon on day " << day << ". Skipping add.\n";
            return;
        }
        Weapon w(weaponName, day);
        t.weaponsByDay.emplace(day, w);
    }

    void conductBattle(const string &team1, const string &team2) {
        if (teams.find(team1) == teams.end() || teams.find(team2) == teams.end()) {
            cout << "One or both teams do not exist. Battle cannot proceed.\n";
            return;
        }
        Team &A = teams[team1];
        Team &B = teams[team2];

        int powerA = A.totalWeaponPower();
        int powerB = B.totalWeaponPower();

        cout << "Battle: " << team1 << " (power=" << powerA << ") vs " << team2 << " (power=" << powerB << ")\n";

        if (powerA == powerB) {
            cout << "It's a tie! No score/gold changes.\n";
            return;
        }

        Team *winner = (powerA > powerB) ? &A : &B;
        Team *loser  = (powerA > powerB) ? &B : &A;
        string winnerName = (powerA > powerB) ? team1 : team2;
        string loserName  = (powerA > powerB) ? team2 : team1;

        // award winner
        winner->score += 50;
        winner->gold += 50;
        // increment wins for all gladiators in winner team
        for (auto &g : winner->gladiators) g.wins += 1;

        cout << "Winner: " << winnerName << " (+50 score, +50 gold). Loser: " << loserName << "\n";

        // loser loses 20 stamina per gladiator
        for (auto &g : loser->gladiators) {
            g.stamina -= 20;
            if (g.stamina < 0) g.stamina = 0;
        }

        // If a team's total stamina < 50 after a loss, reset the team
        if (loser->totalStamina() < 50) {
            cout << "Team " << loserName << " total stamina < 50 -> resetting team.\n";
            loser->reset();
        }
    }

    bool upgradeWeapon(const string &teamName, const string &weaponName) {
        if (teams.find(teamName) == teams.end()) return false;
        Team &t = teams.at(teamName);
        auto it = t.findWeaponByName(weaponName);
        if (it == t.weaponsByDay.end()) return false;
        Weapon &w = it->second;
        int cost = w.upgradeCost();
        if (t.gold < cost) return false;
        t.gold -= cost;
        w.level += 1; 
        return true;
    }

    void promoteChampion(const string &teamName) {
        if (teams.find(teamName) == teams.end()) return;
        Team &t = teams[teamName];
        for (auto &g : t.gladiators) {
            if (!g.isChampion) {
                g.isChampion = true;
                cout << "Gladiator " << g.name << " from team " << teamName << " is promoted to Champion.\n";
                return;
            }
        }
        cout << "No eligible gladiator to promote in team " << teamName << ".\n";
    }

    void exileGladiator(const string &teamName, const string &byName, const string &targetName) {
        if (teams.find(teamName) == teams.end()) {
            cout << "Team " << teamName << " does not exist.\n";
            return;
        }
        Team &t = teams.at(teamName);
        int idxBy = t.findGladiatorIndex(byName);
        int idxTarget = t.findGladiatorIndex(targetName);
        if (idxBy == -1 || idxTarget == -1) {
            cout << "Either exiler or target does not exist in team " << teamName << ".\n";
            return;
        }
        if (!t.gladiators[idxBy].isChampion) {
            cout << "Exiler " << byName << " is not a Champion and cannot exile.\n";
            return;
        }
        if (t.gladiators[idxTarget].isChampion) {
            cout << "Target " << targetName << " is a Champion and cannot be exiled.\n";
            return;
        }
        // remove target
        cout << "Gladiator " << targetName << " exiled from team " << teamName << " by " << byName << ".\n";
        t.gladiators.erase(t.gladiators.begin() + idxTarget);

        for (int i = 0; i < (int)t.gladiators.size(); ++i) {
            t.gladiators[i].rank = i + 1;
        }
    }

    // Show all team stats
    void showTeamStats() const {
        cout << "=== TEAM STATS ===\n";
        if (teams.empty()) {
            cout << "No teams available.\n";
            return;
        }
        for (const auto &kv : teams) {
            const Team &t = kv.second;
            auto top = t.topRanker();
            cout << "Team: " << t.name << "\n";
            cout << "  Gladiators: " << t.gladiators.size() << "\n";
            cout << "  Score: " << t.score << "\n";
            cout << "  Gold: " << t.gold << "\n";
            cout << "  Weapons learned: " << t.weaponsByDay.size() << "\n";
            cout << "  Top ranker: " << top.first << " (wins=" << top.second << ")\n";
            cout << "-------------------------\n";
        }
    }

    // Displays all weapons learned between given days (inclusive) by each team
    void showWeapons(unsigned int startDay, unsigned int endDay) const {
        cout << "=== WEAPONS LEARNED FROM DAY " << startDay << " TO " << endDay << " ===\n";
        for (const auto &kv : teams) {
            const Team &t = kv.second;
            cout << "Team: " << t.name << "\n";
            bool any = false;
            for (const auto &p : t.weaponsByDay) {
                unsigned int day = p.first;
                if (day >= startDay && day <= endDay) {
                    const Weapon &w = p.second;
                    cout << "  Day " << day << " -> " << w.name << " (level=" << w.level << ", power=" << w.power() << ")\n";
                    any = true;
                }
            }
            if (!any) cout << "  None\n";
            cout << "-------------------------\n";
        }
    }

    // Show Leaderboard: Rank teams based on Score + (Average Gladiator Rank × 10), descending
    void showLeaderboard() const {
        cout << "=== LEADERBOARD ===\n";
        if (teams.empty()) {
            cout << "No teams to rank.\n";
            return;
        }
        // create vector of pairs (teamName, scoreMetric)
        vector<pair<string, double>> ranking;
        for (const auto &kv : teams) {
            const Team &t = kv.second;
            double metric = t.score + (t.averageRank() * 10.0);
            ranking.emplace_back(t.name, metric);
        }
        sort(ranking.begin(), ranking.end(), [](const auto &a, const auto &b) {
            if (a.second != b.second) return a.second > b.second;
            return a.first < b.first; 
        });

        int pos = 1;
        for (const auto &p : ranking) {
            cout << pos << ". " << p.first << " -> RankMetric: " << fixed << setprecision(2) << p.second << "\n";
            pos++;
        }
        cout << "-------------------------\n";
    }

    
    void printTeamDetail(const string &teamName) const {
        if (teams.find(teamName) == teams.end()) {
            cout << "Team " << teamName << " does not exist.\n";
            return;
        }
        const Team &t = teams.at(teamName);
        cout << "Team: " << t.name << "\n";
        cout << "Score: " << t.score << ", Gold: " << t.gold << "\n";
        cout << "Gladiators (" << t.gladiators.size() << "):\n";
        for (const auto &g : t.gladiators) {
            cout << "  " << g.name << " (rank=" << g.rank << ", stamina=" << g.stamina << ", wins=" << g.wins
                 << ", champion=" << (g.isChampion ? "yes" : "no") << ")\n";
        }
        cout << "Weapons (" << t.weaponsByDay.size() << "):\n";
        for (const auto &p : t.weaponsByDay) {
            const Weapon &w = p.second;
            cout << "  day " << p.first << " : " << w.name << " (lvl=" << w.level << ", power=" << w.power() << ")\n";
        }
        cout << "-------------------------\n";
    }
};

int main() {
 

    Arena a;
    // sample usage from your prompt
    a.enrollGladiator("Titans", "Maximus");
    a.enrollGladiator("Titans", "Leonidas");
    a.addWeapon("Titans", "Spear", 1);
    a.addWeapon("Titans", "Sword", 2);

    a.enrollGladiator("Spartans", "Ajax");
    a.addWeapon("Spartans", "Axe", 1);

    cout << "\n-- BEFORE BATTLE DETAILS --\n";
    a.printTeamDetail("Titans");
    a.printTeamDetail("Spartans");

    a.conductBattle("Titans", "Spartans");

    cout << "\n-- AFTER BATTLE DETAILS --\n";
    a.printTeamDetail("Titans");
    a.printTeamDetail("Spartans");

    // Attempt upgrade (may fail if not enough gold)
    bool up = a.upgradeWeapon("Titans", "Sword");
    cout << "Upgrade Sword for Titans: " << (up ? "Success" : "Failed (insufficient gold or not found)") << "\n";

    a.promoteChampion("Titans");
    // Exile Leonidas by Maximus (only valid if Maximus is champion and Leonidas not champion)
    a.exileGladiator("Titans", "Maximus", "Leonidas");

    cout << "\n-- TEAM STATS --\n";
    a.showTeamStats();

    cout << "\n-- WEAPONS BETWEEN DAYS 1 AND 3 --\n";
    a.showWeapons(1, 3);

    cout << "\n-- LEADERBOARD --\n";
    a.showLeaderboard();

    return 0;
}
