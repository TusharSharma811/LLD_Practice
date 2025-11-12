#include <string>
#include <ctime>
using namespace std;

class Offer{
    string offer_id;
    string title ;
    int required_coins ;
    time_t expiry_date ;
    bool is_active ;
    public:
    Offer() = default;
    Offer(string o_id, string o_title, int req_coins, time_t exp_date, bool active = true) : offer_id(o_id), title(o_title), required_coins(req_coins), expiry_date(exp_date), is_active(active) {}
    string get_offer_id() const { return offer_id; }
    string get_title() const { return title; }
    int get_required_coins() const { return required_coins; }
    time_t get_expiry_date() const { return expiry_date; }
    bool get_is_active() const { return is_active; }
    void set_title(const string &o_title) { title = o_title; }
    void set_required_coins(int req_coins) { required_coins = req_coins; }
    void set_expiry_date(time_t exp_date) { expiry_date = exp_date; }
    void set_is_active(bool active) { is_active = active; }
};
