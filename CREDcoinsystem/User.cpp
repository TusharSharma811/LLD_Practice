#include <string>
#include <unordered_map>
using namespace std;

class User{
    string id ;
    string name ;
    string email ;
    int coins = 0 ;
    public:
    User() = default;
    User(string uid, string uname, string uemail) : id(uid), name(uname), email(uemail) {}
    string get_id() const { return id; }
    string get_name() const { return name; }
    string get_email() const { return email; }
    void set_name(const string &uname) { name = uname; }
    void set_email(const string &uemail) { email = uemail; }
    int get_coins() const { return coins; }
    void set_coins(int c) { coins = c; }
};