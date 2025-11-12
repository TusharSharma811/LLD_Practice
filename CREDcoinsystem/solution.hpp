/***********************************************************************************************
 * CREDCoins System - Header File                                                              *
 * 10/11/2025 6:35 PM IST                                                                      *
 *                                                                                             *
 * This file defines the structures and methods for managing users, transactions, offers,      *
 * and the CREDCoins reward system.                                                            *
 **********************************************************************************************/

#ifndef CREDCOINS_HPP
#define CREDCOINS_HPP

#include <bits/stdc++.h>
#include "User.cpp"
#include "Offer.cpp"
#include "Transaction.cpp"
using namespace std;


class User ;
class Transaction ;
class Offer ;

class CREDCoinsSystem {

private:
    unordered_map<string, User> users;
    unordered_map<string, Transaction> transactions;
    unordered_map<string, Offer> offers;

public:
    // ========== Candidate Methods to Implement ==========

    // Create or update user details
    void set_user_details(const string &user_id, const string &name, const string &email);

    // Record transaction and award coins
    void record_transaction(const string &txn_id, const string &user_id, double amount, time_t txn_date);

    // Add or update offers
    void add_or_update_offer(const string &offer_id, const string &title, int required_coins, time_t expiry_date, bool is_active = true);

    // Redeem offer using user's coins
    void redeem_offer(const string &user_id, const string &offer_id);

    // Fetch available offers for a user
    vector<Offer> get_active_offers_for_user(const string &user_id);

    // Fetch user's transaction history (sorted by latest)
    vector<Transaction> get_transaction_history(const string &user_id);

    // Helpers for testing
    User &get_user(const string &user_id) { return users[user_id]; }
    Offer &get_offer(const string &offer_id) { return offers[offer_id]; }
};

#endif // CREDCOINS_HPP