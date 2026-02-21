#include <iostream>
#include <ctime>
#include <string>
#include <vector>
#include <sstream>
#include <iomanip>
#include <cstdint>
#include <fstream>
#include <stdexcept>

#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

// Hashing function: FNV-1a 64-bit
static uint64_t fnv1a_64(const string& s) {
    uint64_t h = 14695981039346656037ull;
    for (unsigned char c : s) {
        h ^= static_cast<uint64_t>(c);
        h *= 1099511628211ull;
    }
    return h;
}

// Convert time_t to date string key (YYYY-MM-DD)
static string date_key_from_time(time_t t) {
    tm local{};
    #if defined(_WIN32)
    localtime_s(&local, &t);
    #else
    local = *localtime(&t);
    #endif

    int year = local.tm_year + 1900;
    int month = local.tm_mon + 1;
    int day = local.tm_mday;

    ostringstream oss;
    oss << setw(4) << setfill('0') << year << "-"
        << setw(2) << setfill('0') << month << "-"
        << setw(2) << setfill('0') << day;

    return oss.str();
}

// Load messages from a text file (one message per line)
static vector<string> load_messages(const string& path) {
    ifstream in(path);
    if (!in.is_open()) {
        throw runtime_error("Cannot open messages file: " + path);
    }

    vector<string> out;
    string line;
    while (getline(in, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        if (line.empty()) {
            continue;
        }

        for (size_t pos = 0; (pos = line.find("\\n", pos)) != string::npos; ) {
            line.replace(pos, 2, "\n");
            pos += 1;
        }

        out.push_back(line);
    }

    if (out.empty()) {
        throw runtime_error("Messages file is empty: " + path);
    }

    return out;
}

int main() {

    // Enable UTF-8 output on Windows console
    #ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    #endif

    // Salt used to reshuffle results when changed
    string salt = "v1";

    // Fortune cookie messages loaded from file
    vector<string> messages = load_messages("messages.txt");

    time_t now = time(nullptr);
    string key = date_key_from_time(now);

    // No-repeat window in days (capped at 30)
    size_t noRepeatDays = 0;
    if (messages.size() >= 3) {
        noRepeatDays = messages.size() - 2;
        if (noRepeatDays > 30) {
            noRepeatDays = 30;
        }
    }

    // Debug state
    uint64_t h = 0;
    size_t todayIndex = 0;

    // Pick an index for a given day, avoiding recent picks using deterministic retries
    auto pickIndexForDay = [&](time_t dayTime, const vector<size_t>& history) -> size_t {
        string dayKey = date_key_from_time(dayTime);

        vector<size_t> forbidden;
        if (noRepeatDays > 0 && !history.empty()) {
            size_t take = min(noRepeatDays, history.size());
            forbidden.assign(history.end() - take, history.end());
        }

        for (uint32_t attempt = 0; ; ++attempt) {
            uint64_t hh = fnv1a_64(dayKey + "|" + salt + "|" + to_string(attempt));
            size_t index = static_cast<size_t>(hh % messages.size());

            bool collision = false;
            for (size_t f : forbidden) {
                if (index == f) {
                    collision = true;
                    break;
                }
            }

            if (!collision) {
                return index;
            }
        }
    };

    // Simulate prior days so the no-repeat logic is stable without storing state
    vector<size_t> history;
    if (noRepeatDays == 0) {
        h = fnv1a_64(key + "|" + salt);
        todayIndex = static_cast<size_t>(h % messages.size());
    } else {
        time_t start = now - static_cast<time_t>(2 * noRepeatDays) * 24 * 60 * 60;

        for (time_t t = start; t <= now; t += 24 * 60 * 60) {
            size_t idx = pickIndexForDay(t, history);
            history.push_back(idx);
            todayIndex = idx;
        }

        h = fnv1a_64(key + "|" + salt + "|" + to_string(todayIndex));
    }

    cout << "Your fortune message for today is: " << endl << endl << messages[todayIndex] << endl;

    /*
    // Debug info
    cout << endl;
    cout << "-- Debug info --" << endl;
    cout << "Today is: " << key << endl;
    cout << "Hash value: " << h << endl;
    cout << "Salt: " << salt << endl;
    cout << "Index: " << todayIndex << endl;
    cout << "Array size: " << messages.size() << endl;
    cout << "No-repeat days: " << noRepeatDays << endl;
    cout << "Simulated history (last is most recent): ";
    for (size_t idx : history) {
        cout << idx << " ";
    }
    cout << endl;
    cout << "No-repeat window days:" << endl;
    cout << "Day 1 day ago: " << date_key_from_time(now - 24 * 60 * 60) << endl;
    cout << "Day 2 days ago: " << date_key_from_time(now - 2 * 24 * 60 * 60) << endl;
    cout << "Day 3 days ago: " << date_key_from_time(now - 3 * 24 * 60 * 60) << endl;
    cout << "Day 30 days ago: " << date_key_from_time(now - 30 * 24 * 60 * 60) << endl;
    */

    return 0;
}