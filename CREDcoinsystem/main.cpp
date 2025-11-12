/*************************************************
 * CREDCoins System - Test Suite
 * 10/11/2025 6:35 PM IST
 *
 * This file contains a comprehensive test suite
 * for the CREDCoins reward system, validating
 * user management, transaction recording, offer
 * management, and redemption functionalities.
 *************************************************/
#include "solution.hpp"

// --------------------------- TESTING UTILITIES ---------------------------
int passed = 0, failed = 0;
vector<string> failed_tests;

void run_test(const string &name, function<void()> func) {
    try {
        func();
        cout << "✅ " << name << " - PASSED\n";
        passed++;
    } catch (const exception &e) {
        cout << "❌ " << name << " - FAILED: " << e.what() << "\n";
        failed++;
        failed_tests.push_back(name + ": " + e.what());
    }
}

time_t days_from_now(int days) {
    return time(nullptr) + days * 24 * 60 * 60;
}

time_t make_date(int y, int m, int d) {
    tm t{};
    t.tm_year = y - 1900;
    t.tm_mon = m - 1;
    t.tm_mday = d;
    return mktime(&t);
}

// --------------------------- MAIN TEST SUITE ---------------------------
int main() {
    cout << "\n========== CREDCoins System Test Suite ==========\n\n";

    CREDCoinsSystem system;

    run_test("Test 1 Add User", [&]() {
        system.set_user_details("u1", "Alice", "alice@cred.com");
        if (system.get_user("u1").get_name() != "Alice") throw runtime_error("User not added correctly");
    });

    run_test("Test 2 Update User", [&]() {
        system.set_user_details("u1", "Alice B", "aliceb@cred.com");
        if (system.get_user("u1").get_name() != "Alice B") throw runtime_error("User not updated");
    });

    run_test("Test 3 Add Second User", [&]() {
        system.set_user_details("u2", "Bob", "bob@cred.com");
    });

    run_test("Test 4 Record Txn Alice", [&]() {
        system.record_transaction("t1", "u1", 1250, make_date(2025, 10, 1));
        if (system.get_user("u1").get_coins() != 125) throw runtime_error("Incorrect coin total after txn");
    });

    run_test("Test 5 Multiple Txns", [&]() {
        system.record_transaction("t2", "u1", 750, make_date(2025, 10, 2));
        system.record_transaction("t3", "u1", 123, make_date(2025, 10, 3));
        if (system.get_user("u1").get_coins() != 262) throw runtime_error("Incorrect coin total after multiple txns");
    });

    run_test("Test 6 Add Offers", [&]() {
        system.add_or_update_offer("o1", "Amazon ₹500", 150, days_from_now(30));
        system.add_or_update_offer("o2", "Zomato Gold", 200, days_from_now(5));
    });

    run_test("Test 7 List Active Offers", [&]() {
        auto offers = system.get_active_offers_for_user("u1");
        if (offers.size() != 2) throw runtime_error("Active offers not matching expected count");
    });

    run_test("Test 8 Redeem Offer", [&]() {
        system.redeem_offer("u1", "o1");
        if (system.get_user("u1").get_coins() != 112) throw runtime_error("Coin balance incorrect after redemption");
    });

    run_test("Test 9 Insufficient Coins", [&]() {
        try {
            system.redeem_offer("u1", "o2");
            throw runtime_error("Should have failed due to insufficient coins");
        } catch (const exception &e) {
            if (string(e.what()).find("Insufficient") == string::npos) throw;
        }
    });

    run_test("Test 10 Expired Offer", [&]() {
        system.add_or_update_offer("o3", "Old Offer", 100, days_from_now(-1));
        try {
            system.redeem_offer("u1", "o3");
            throw runtime_error("Should have failed for expired offer");
        } catch (const exception &e) {
            if (string(e.what()).find("expired") == string::npos) throw;
        }
    });

    run_test("Test 11 Inactive Offer", [&]() {
        system.add_or_update_offer("o4", "Inactive Deal", 50, days_from_now(5), false);
        try {
            system.redeem_offer("u1", "o4");
            throw runtime_error("Should have failed for inactive offer");
        } catch (const exception &e) {
            if (string(e.what()).find("not active") == string::npos) throw;
        }
    });

    run_test("Test 12 Txn Bob", [&]() {
        system.record_transaction("t4", "u2", 1000, make_date(2025, 9, 15));
        if (system.get_user("u2").get_coins() != 100) throw runtime_error("Incorrect coins for Bob");
    });

    run_test("Test 13 Redeem Bob Offer", [&]() {
        system.add_or_update_offer("o5", "Spotify Premium", 100, days_from_now(60));
        system.redeem_offer("u2", "o5");
        if (system.get_user("u2").get_coins() != 0) throw runtime_error("Incorrect Bob coin balance");
    });

    run_test("Test 14 Nonexistent Offer", [&]() {
        try {
            system.redeem_offer("u1", "o999");
            throw runtime_error("Should fail for nonexistent offer");
        } catch (const exception &e) {
            if (string(e.what()).find("not found") == string::npos) throw;
        }
    });

    run_test("Test 15 Update Offer", [&]() {
        system.add_or_update_offer("o2", "Zomato Gold - Updated", 250, days_from_now(10));
        if (system.get_offer("o2").get_title().find("Updated") == string::npos) throw runtime_error("Offer not updated");
    });

    run_test("Test 16 Update User 2", [&]() {
        system.set_user_details("u2", "Bob Jr", "bobjr@cred.com");
        if (system.get_user("u2").get_name() != "Bob Jr") throw runtime_error("User 2 not updated");
    });

    run_test("Test 17 Txn Order", [&]() {
        auto txns = system.get_transaction_history("u1");
        vector<string> ids;
        for (auto &t : txns) ids.push_back(t.get_txn_id());
        if (ids.size() < 3 || ids[0] != "t3" || ids[1] != "t2" || ids[2] != "t1")
            throw runtime_error("Transactions not sorted correctly");
    });

    run_test("Test 18 Invalid User Txn", [&]() {
        try {
            system.record_transaction("t5", "u999", 500, time(nullptr));
            throw runtime_error("Should fail for invalid user");
        } catch (const exception &e) {
            if (string(e.what()).find("not found") == string::npos) throw;
        }
    });

    run_test("Test 19 Invalid User Offers", [&]() {
        try {
            system.get_active_offers_for_user("u999");
            throw runtime_error("Should fail for invalid user");
        } catch (const exception &e) {
            if (string(e.what()).find("not found") == string::npos) throw;
        }
    });

    run_test("Test 20 New Txn and Offers", [&]() {
        system.record_transaction("t6", "u1", 2500, make_date(2025, 11, 10));
        auto offers = system.get_active_offers_for_user("u1");
        if (offers.empty()) throw runtime_error("User should have available offers");
    });

    // ---------------- SUMMARY ----------------
    int total = passed + failed;
    double pass_rate = (double)passed / total * 100.0;
    cout << "\n========== TEST SUMMARY ==========\n";
    cout << "✅ Passed: " << passed << "/" << total
         << "  |  ❌ Failed: " << failed << "/" << total << "\n";
    cout << "📊 Pass Rate: " << fixed << setprecision(2) << pass_rate << "%\n";

    if (failed > 0) {
        cout << "\n❗ Failed Tests:\n";
        for (auto &s : failed_tests) cout << "  - " << s << "\n";
    } else {
        cout << "\n🎉 All tests passed successfully!\n";
    }

    return 0;
}