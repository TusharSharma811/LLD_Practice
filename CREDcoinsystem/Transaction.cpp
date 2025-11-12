
#include <string>
#include <ctime>
using namespace std;
class Transaction{
    string txn_id ;
    string user_id ;
    double amount ;
    time_t txn_date ;
    public:
    Transaction() = default;
    Transaction(string t_id, string u_id, double amt, time_t t_date) : txn_id(t_id), user_id(u_id), amount(amt), txn_date(t_date) {}
    string get_txn_id() const { return txn_id; }
    string get_user_id() const { return user_id; }
    double get_amount() const { return amount; }
    time_t get_txn_date() const { return txn_date; }
};