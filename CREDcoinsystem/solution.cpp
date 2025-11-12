#include "solution.hpp"






void CREDCoinsSystem::set_user_details(const string &user_id, const string &name, const string &email) {
    if (users.find(user_id) != users.end()) {
        users[user_id].set_name(name);
        users[user_id].set_email(email);
    } else {
        users[user_id] = User(user_id, name, email);
    }
}
void CREDCoinsSystem::record_transaction(const string &txn_id, const string &user_id, double amount, time_t txn_date) {
    transactions[txn_id] = Transaction(txn_id, user_id, amount, txn_date);
    if (users.find(user_id) != users.end()) {
        int coins_earned = static_cast<int>(amount / 10); 
        users[user_id].set_coins(users[user_id].get_coins() + coins_earned);
    }
    
}

void CREDCoinsSystem::add_or_update_offer(const string &offer_id, const string &title, int required_coins, time_t expiry_date, bool is_active) {
    if (offers.find(offer_id) != offers.end()) {
        offers[offer_id].set_title(title);
        offers[offer_id].set_required_coins(required_coins);
        offers[offer_id].set_expiry_date(expiry_date);
        offers[offer_id].set_is_active(is_active);
    } else {
        offers[offer_id] = Offer(offer_id, title, required_coins, expiry_date, is_active);
    }
}

void CREDCoinsSystem::redeem_offer(const string &user_id, const string &offer_id) {
    if (users.find(user_id) != users.end() && offers.find(offer_id) != offers.end()) {
        User &user = users[user_id];
        Offer &offer = offers[offer_id];
        if (offer.get_is_active() && user.get_coins() >= offer.get_required_coins()) {
            user.set_coins(user.get_coins() - offer.get_required_coins());
        }
    }
}

vector<Offer> CREDCoinsSystem::get_active_offers_for_user(const string &user_id) {
    vector<Offer> active_offers;
    if (users.find(user_id) != users.end()) {
        int user_coins = users[user_id].get_coins();
        time_t current_time = time(0);
        for (const auto &pair : offers) {
            const Offer &offer = pair.second;
            if (offer.get_is_active() && offer.get_expiry_date() > current_time && user_coins >= offer.get_required_coins()) {
                active_offers.push_back(offer);
            }
        }
    }
    return active_offers;
}

vector<Transaction> CREDCoinsSystem::get_transaction_history(const string &user_id) {
    vector<Transaction> user_transactions;
    for (const auto &pair : transactions) {
        const Transaction &txn = pair.second;
        if (txn.get_user_id() == user_id) {
            user_transactions.push_back(txn);
        }
    }
    sort(user_transactions.begin(), user_transactions.end(), [](const Transaction &a, const Transaction &b) {
        return a.get_txn_date() > b.get_txn_date();
    });
    return user_transactions;
}